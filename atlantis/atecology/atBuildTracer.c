/**************************************************************************//**
\file 

    File:		atBuildTracer.c
	Created:	26/5/2008
	Author:		Bec Gorton,   CSIRO Marine Laboratories,  2008
				Based on work by Beth Fulton.

	\brief:	Contains routines that are used to set up the tracer arrays
				before the initial values are read in.

   
    Revisions: 	14-06-3008 Bec Gorton
			
				Added code to build the bm->dinfo array from the functional groups 
				as specified in the functional group input file.
				This means that the diagnamelist array is no longer used, also the 
				diagnostic indeices are also no longer used and have been deleted.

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
extern Namelist  *epinamelist;
//extern Namelist  *diagnamelist;

/**
 *\brief Function to add a tracer to a given tracer array
 *
 *
 *	@param tracerArray - the tracer array to new tracer to
 *	@param index - the next position in the tracer array
 *	@param name - the name of the new tracer
 *	@param tracerIndex - the pointer to the tracer index. This is used to reference the 
 *	tracer in the various tracer arrays.
 *	@flux
 *	@tol
 *	@bio
 *
 */	
void addTracerToArray(Namelist **tracerArray, int index, char *name, int *tracerIndex, int flux, int tol, int bio)
{
	
	(*tracerArray)[index].name = (char *)malloc(sizeof(char) * 50);

	if(name == NULL)
	{
		(*tracerArray)[index].name = NULL;
		(*tracerArray)[index].index = NULL;
	}
	else
	{
		strcpy((*tracerArray)[index].name, name);
		(*tracerArray)[index].index = tracerIndex;
	}

	(*tracerArray)[index].Bio= bio;
	(*tracerArray)[index].Flux = flux;
	(*tracerArray)[index].Tol = tol;
}

/** 
 * \brief Free the trnamelist tracer array.
 *
 *
 */
void freeTracerArray(void)
{
	int index;
	int size = sizeof(trnamelist) / sizeof(Namelist);

	for(index = 0; index < size; index++)
		free(trnamelist[index].name);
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
	{"Ref_Det_N", &FunctGroupArray[DRguild_id].totNTracers[0], 0, 1, 0},
	{"Lab_Det_N", &FunctGroupArray[DLguild_id].totNTracers[0], 0, 1, 0},
	{"Carrion_N", &FunctGroupArray[DCguild_id].totNTracers[0], 0, 3, 0},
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

/**
 *	\brief Build the trenamelist tracer array.
 *
 *
 */
void buildTracerArray(MSEBoxModel *bm)
{
	int fgIndex, cohort;
	int size = 44;
	int index = 0;
	char str[100];


	printf("buildTracerArray\n");
	/* work out the number of tracers that should be found */

	for(fgIndex = 0; fgIndex < bm->K_num_tot_sp; fgIndex++){
		printf("FunctGroupArray[%d] = %s\n", fgIndex, FunctGroupArray[fgIndex].name);
		if(strcmp(FunctGroupArray[fgIndex].name, "")!=0){
			// add the totNTracers
			if(FunctGroupArray[fgIndex].isVertebrate ){
				size += 1;
				size += (FunctGroupArray[fgIndex].numCohorts * 3);
			}
		}
	}
    
    printf("num normal tracers = %d\n", size);
    

	trnamelist = (Namelist  *)malloc(size * sizeof(Namelist));

	addTracerToArray(&trnamelist, index++, "water", &Water_i, 0, 0, 0);
	addTracerToArray(&trnamelist, index++, "salt", &Salinity_i, 0, 0, 0);
	addTracerToArray(&trnamelist, index++, "Light_Adaptn_PL", &Light_Adaptn_PL_i, 0, 0, 0);
	addTracerToArray(&trnamelist, index++, "Light_Adaptn_PS", &Light_Adaptn_PS_i, 0, 0, 0);
	addTracerToArray(&trnamelist, index++, "Light_Adaptn_MB", &Light_Adaptn_MB_i, 0, 0, 0);
   // addTracerToArray(&trnamelist, index++, "Light_Adaptn_DF", &Light_Adaptn_DF_i, 0, 0, 0);

    for(fgIndex = 0; fgIndex < bm->K_num_tot_sp; fgIndex++){
        if(strcmp(FunctGroupArray[fgIndex].name, "")!=0){
            // add the totNTracers
            if( FunctGroupArray[fgIndex].habitat_type != EPIFAUNA){
                
                switch(FunctGroupArray[fgIndex].groupType)
                {
                    case AGE_STRUCTURED:
                        sprintf(str, "%s_N", FunctGroupArray[fgIndex].name);

                        addTracerToArray(&trnamelist, 
                            index++, 
                            str, 
                            &FunctGroupArray[fgIndex].totNTracers[0],
                            1,
                            0,
                            0
                            );
                        
                        break;
                    case   AGE_STRUCTURED_BIOMASS:
                        for(cohort = 0; cohort < FunctGroupArray[fgIndex].numCohorts; cohort++){
                            sprintf(str, "%s_N%d", FunctGroupArray[fgIndex].name, cohort + 1);

                            addTracerToArray(&trnamelist, 
                                index++, 
                                str, 
                                &FunctGroupArray[fgIndex].totNTracers[cohort],
                                0,
                                FunctGroupArray[fgIndex].diagTol,
                                1
                                );
                        }
                        break;
                    case BIOMASS:
                        sprintf(str, "%s_N", FunctGroupArray[fgIndex].diagName);

                        if(fgIndex == DCguild_id){
                             addTracerToArray(&trnamelist, 
                                index++, 
                                str, 
                                &FunctGroupArray[fgIndex].totNTracers[0],
                                0,
                                3,
                                0
                                );
                            
                        }
                        else if( fgIndex == DLguild_id || fgIndex == DRguild_id){
                            addTracerToArray(&trnamelist, 
                                index++, 
                                str, 
                                &FunctGroupArray[fgIndex].totNTracers[0],
                                0,
                                1,
                                0
                                );
                        }
                        else{
                            addTracerToArray(&trnamelist, 
                                index++, 
                                str, 
                                &FunctGroupArray[fgIndex].totNTracers[0],
                                0,
                                FunctGroupArray[fgIndex].diagTol,
                                1
                                );
                        }
                                    
                        break;
                    
                }
            }
        }
    }
    
	//addTracerToArray(&trnamelist, index++, "Diatom_N", &Diatom_N_i, 0, 1, 1);
	addTracerToArray(&trnamelist, index++, "Diatom_S", &Diatom_S_i, 0, 1, 1);
	//addTracerToArray(&trnamelist, index++, "MicroPB_N", &MicroPB_N_i, 0, 1, 1);
	addTracerToArray(&trnamelist, index++, "MicroPB_S", &MicroPB_S_i, 0, 1, 1);
//	addTracerToArray(&trnamelist, index++, "PicoPhytopl_N", &FunctGroupArray[PSguild_id].totNTracers[0], 0, 1, 1);
//	addTracerToArray(&trnamelist, index++, "DinoFlag_N", &FunctGroupArray[DFguild_id].totNTracers[0], 0, 1, 1);
//	addTracerToArray(&trnamelist, index++, "Gelat_Zoo_N", &FunctGroupArray[ZGguild_id].totNTracers[0], 0, 2, 1);
//	addTracerToArray(&trnamelist, index++, "Carniv_Zoo_N", &FunctGroupArray[ZLguild_id].totNTracers[0], 0, 2, 1);
//	addTracerToArray(&trnamelist, index++, "Zoo_N", &FunctGroupArray[ZMguild_id].totNTracers[0], 0, 1, 1);
//	addTracerToArray(&trnamelist, index++, "MicroZoo_N", &FunctGroupArray[ZSguild_id].totNTracers[0], 0, 1, 1);
//	addTracerToArray(&trnamelist, index++, "Cephalopod_N1", &FunctGroupArray[CEPguild_id].totNTracers[0], 0, 2, 1);
//	addTracerToArray(&trnamelist, index++, "Cephalopod_N2", &FunctGroupArray[CEPguild_id].totNTracers[1], 0, 2, 1);
//	addTracerToArray(&trnamelist, index++, "Prawn_N1", &FunctGroupArray[PWNguild_id].totNTracers[0], 0, 2, 1);
//	addTracerToArray(&trnamelist, index++, "Prawn_N2", &FunctGroupArray[PWNguild_id].totNTracers[1], 0, 2, 1);
//	addTracerToArray(&trnamelist, index++, "Pelag_Bact_N", &FunctGroupArray[PBguild_id].totNTracers[0], 0, 1, 1);
//	addTracerToArray(&trnamelist, index++, "Sed_Bact_N", &FunctGroupArray[BBguild_id].totNTracers[0], 0, 1, 1);
//	addTracerToArray(&trnamelist, index++, "Deposit_Feeder_N", &FunctGroupArray[BDguild_id].totNTracers[0], 0, 2, 1);
//	addTracerToArray(&trnamelist, index++, "Meiobenth_N", &FunctGroupArray[BOguild_id].totNTracers[0], 0, 1, 1);
//	addTracerToArray(&trnamelist, index++, "Benthic_Carniv_N", &FunctGroupArray[BCguild_id].totNTracers[0], 0, 2, 1);

//	for(fgIndex = 0; fgIndex < bm->K_num_tot_sp; fgIndex++){
//		if(strcmp(FunctGroupArray[fgIndex].name, "")!=0){
//			// add the totNTracers
//			if(FunctGroupArray[fgIndex].isVertebrate == TRUE){
//				sprintf(str, "%s_N", FunctGroupArray[fgIndex].name);
//
//				addTracerToArray(&trnamelist, 
//					index++, 
//					str, 
//					&FunctGroupArray[fgIndex].totNTracers[0],
//					0,
//					FunctGroupArray[guild].diagTol,
//					0
//					);
//			}
//		}
//	}
//    
    
  
    
	for(fgIndex = 0; fgIndex < bm->K_num_tot_sp; fgIndex++){
		if(strcmp(FunctGroupArray[fgIndex].name, "")!=0){
			// add the totNTracers
			if(FunctGroupArray[fgIndex].isVertebrate == TRUE){

				for(cohort = 0; cohort < FunctGroupArray[fgIndex].numCohorts; cohort++){

					sprintf(str, "%s%d_StructN", FunctGroupArray[fgIndex].name, cohort+1);

					addTracerToArray(&trnamelist, 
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

					addTracerToArray(&trnamelist, 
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

					addTracerToArray(&trnamelist, 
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

	// add physical and nutrient tracers
	for(fgIndex = 0; fgIndex < bm->K_num_physiochem; fgIndex++){
		if(strcmp(PhysioChemArray[fgIndex].name, "")!=0){
			sprintf(str, "%s", PhysioChemArray[fgIndex].name);
			addTracerToArray(&trnamelist, index++, str, PhysioChemArray[fgIndex].totTracers, PhysioChemArray[fgIndex].diagFlux, PhysioChemArray[fgIndex].diagTol, PhysioChemArray[fgIndex].diagBiol);
		}
	}
//
//	
//	addTracerToArray(&trnamelist, index++, "NH3", &NH3_i, 0, 1, 0);
//	addTracerToArray(&trnamelist, index++, "NO3", &NO3_i, 0, 1, 0);
//	addTracerToArray(&trnamelist, index++, "DON", &DON_i, 0, 1, 0);
//	addTracerToArray(&trnamelist, index++, "MicroNut", &MicroNut_i, 0, 1, 1);
//	//addTracerToArray(&trnamelist, index++, "Ref_Det_N", &FunctGroupArray[DRguild_id].totNTracers[0], 0, 1, 0);
//	//addTracerToArray(&trnamelist, index++, "Lab_Det_N", &FunctGroupArray[DLguild_id].totNTracers[0], 0, 1, 0);
////	addTracerToArray(&trnamelist, index++, "Carrion_N", &FunctGroupArray[DCguild_id].totNTracers[0], 0, 3, 0);
//	addTracerToArray(&trnamelist, index++, "Oxygen", &Oxygen_i, 0, 0, 0);
//	addTracerToArray(&trnamelist, index++, "Si",  &Si_i, 0, 1, 0);
//	addTracerToArray(&trnamelist, index++, "Det_Si",   &Det_Si_i, 0, 1, 0);
//	addTracerToArray(&trnamelist, index++, "Light", &Light_i, 0, 0, 0);
//	addTracerToArray(&trnamelist, index++, "Temp", &Temp_i, 0, 0, 0);
//	addTracerToArray(&trnamelist, index++, "Denitrifiction",    &Denitrification_i, 1, 0, 0);
//	addTracerToArray(&trnamelist, index++, "Nitrification",    &Nitrification_i, 1, 0, 0);
//	addTracerToArray(&trnamelist, index++, "Chl_a",    &Chl_a_i, 1, 0, 0);
//
//	addTracerToArray(&trnamelist, index++, "Stress", &Stress_i, 1, 0, 0);
//	addTracerToArray(&trnamelist, index++, "DiagNGain", &DiagNGain_i, 1, 0, 0);
//	addTracerToArray(&trnamelist, index++, "DiagNLoss", &DiagNLoss_i, 1, 0, 0);
//	addTracerToArray(&trnamelist, index++, "DiagNFlux", &DiagNFlux_i, 1, 0, 0);

	addTracerToArray(&trnamelist, index++,NULL, NULL, 0, 0, 0);
	
}
void buildfstatnamelist(MSEBoxModel *bm)
{
	
}

/**
 * \brief Build the EPI tracer array based on the values loaded from the functional group input file.
 * 
 * 
 */

/*
 * 
Namelist  epinamelist[] = {
    {"Macroalgae_N", &Macroalgae_N_i, 0, 1, 1},
    {"Seagrass_N", &Seagrass_N_i, 0, 1, 1},
    {"Filter_Shallow_N", &Filter_Shallow_N_i, 0, 1, 1},
    {"Filter_Deep_N", &Filter_Deep_N_i, 0, 1, 1},
    {"Filter_Other_N", &Filter_Other_N_i, 0, 1, 1},
    {"Macrobenth_Shallow_N", &Macrobenth_Shallow_N_i, 0, 2, 1},
    {"Macrobenth_Deep_N", &Macrobenth_Deep_N_i, 0, 2, 1},
    {"Megazoobenthos_N", &Megazoobenthos_N_i, 0, 2, 1},
    {"Benthic_grazer_N", &Benthic_grazer_N_i, 0, 2, 1},
    {"Macroalgae_Cover", &Macroalgae_Cover_i, 1, 0, 0},
    {"Seagrass_Cover", &Seagrass_Cover_i, 1, 0, 0},
    {"MicroPB_Cover", &MicroPB_Cover_i, 1, 0, 0},
    {"Filter_Shallow_Cover", &Filter_Shallow_Cover_i, 1, 0, 0},
    {"Filter_Deep_Cover", &Filter_Deep_Cover_i, 1, 0, 0},
    {"Filter_Other_Cover", &Filter_Other_Cover_i, 1, 0, 0},
    {
    */
void buildEPInameList(MSEBoxModel *bm)
{
    char str[100];
    int size= 1;
    int fgIndex;    
    int index = 0;
    
    for(fgIndex = 0; fgIndex < bm->K_num_tot_sp; fgIndex++){
        if(strcmp(FunctGroupArray[fgIndex].name, "")!=0){
            // add the totNTracers
            if(FunctGroupArray[fgIndex].habitatCoeffs[EPIFAUNA] > 0){
                size += 1;
                
                if(FunctGroupArray[fgIndex].isCover == TRUE)
                    size += 1;
            }
        }
    }
    epinamelist = (Namelist  *)malloc(size * sizeof(Namelist));
    
    for(fgIndex = 0; fgIndex < bm->K_num_tot_sp; fgIndex++){
        if(strcmp(FunctGroupArray[fgIndex].name, "")!=0){
            // add the totNTracers
            if(FunctGroupArray[fgIndex].habitatCoeffs[EPIFAUNA] > 0){
                

                if(fgIndex != MBguild_id){
                    sprintf(str, "%s_N", FunctGroupArray[fgIndex].diagName);
                
                    addTracerToArray(&epinamelist, 
                        index++, 
                        str,
                        &FunctGroupArray[fgIndex].totNTracers[0],
                        0,
                        FunctGroupArray[fgIndex].diagTol,
                        1
                        );
                }
            }
                    
                
                if(FunctGroupArray[fgIndex].isCover == TRUE){
                    sprintf(str, "%s_Cover", FunctGroupArray[fgIndex].diagName);
                    
                    addTracerToArray(&epinamelist, 
                        index++, 
                        str,
                        &FunctGroupArray[fgIndex].CoverTracer,
                        1,
                        0,
                        0
                        );
                    
                
            }
        }
    }
    
                
    addTracerToArray(&epinamelist, index++,NULL, NULL, 0, 0, 0);
    
}

void addToDInfo
(
    MSEBoxModel *bm, 
    int index, 
    char *name, 
    char *longName, 
    char *units, 
    int sumType, 
    int dtype,
    int *tracerIndex, 
    int flux, 
    int tol, 
    int bio
)
{
    strcpy(bm->dinfo[index].name, name);
    strcpy(bm->dinfo[index].long_name, longName);
    bm->dinfo[index].sumtype = sumType;
    bm->dinfo[index].dtype = dtype;
    strcpy(bm->dinfo[index].units, units);
    bm->dinfo[index].flagid = 1;     
    *tracerIndex = index;
    DiagFluxflag[index] = flux;
    DiagTolflag[index] = tol;
    DiagBioflag[index] = bio;                       
}


/**
 *	\brief Allocate memory for the diagnostic arrays.
 *
 *
 */
void allocateDiagArrays(MSEBoxModel *bm)
{
    
    int b, i;  
    int fgIndex;
    int size = 9; // Invertebrates.
    int totalNumberDiagVars;
    
    
    for(fgIndex = 0; fgIndex < bm->K_num_tot_sp; fgIndex++){
        if(strcmp(FunctGroupArray[fgIndex].diagName, "")!=0){
            // add the totNTracers
            if(FunctGroupArray[fgIndex].isVertebrate )  {
                size += (FunctGroupArray[fgIndex].numCohorts * 2); /* Growth + Eat */
                size += 1; /* Spawn Size */
            }
            else{               
                if(FunctGroupArray[fgIndex].isProducer)
                    size += 1;
                if(FunctGroupArray[fgIndex].isGrazer)             
                    size += 1;
            }
        }
    }
    
    bm->ndiag = size;
    totalNumberDiagVars = bm->ndiag + bm->nfstat;
      
    DiagFluxflag = (int *)i_alloc1d(totalNumberDiagVars);
    DiagTolflag = (int *)i_alloc1d(totalNumberDiagVars);
    DiagBioflag = (int *)i_alloc1d(totalNumberDiagVars);
    
    /* Allocate memory for diagnostics */
    switch( sizeof(FPTYPE) ) {
    case sizeof(float):
        bm->diagnost = (FPTYPE **)f_alloc2d(bm->ndiag,bm->nbox);
        break;
    case sizeof(double):
        bm->diagnost = (FPTYPE **)d_alloc2d(bm->ndiag,bm->nbox);
        break;
    default:
        quit("setupMSEBoxModel: Unknown size for FPTYPE\n");
    }

    /* Set up pointers to data from each box */
    for(b=0; b<bm->nbox; b++) {
        bm->boxes[b].diagnost = bm->diagnost[b]; 
    }

    /* Initialise values */
    for(i=0; i<bm->ndiag; i++) {
        for(b=0; b<bm->nbox; b++) {
            bm->diagnost[b][i] = 0.0; 
        }
    }   
}

void buildDdiagnamelist(MSEBoxModel *bm)
{
	int fgIndex, cohort;
	//int index = 0;
    int diagIndex = 0;
	char name[100];
    char longName[100];
   
   
     /* Allocate space for diagnostic info */
    if( (bm->dinfo=(DiagInfo *)malloc(bm->ndiag*sizeof(DiagInfo))) == NULL )
        quit("readBMDiagInfo: Can't allocate memory for info\n");
        
    /*Clear tracer info */
    memset(bm->dinfo, 0, bm->ndiag*sizeof(DiagInfo));        

	for(fgIndex = 0; fgIndex < bm->K_num_tot_sp; fgIndex++){
		if(strcmp(FunctGroupArray[fgIndex].name, "")!=0){
			// add the production Tracers
			if(FunctGroupArray[fgIndex].isVertebrate == FALSE){
                if(FunctGroupArray[fgIndex].isProducer){
                    
                   
    				sprintf(name, "%sProdn", FunctGroupArray[fgIndex].diagName);                        
                    sprintf(longName, "%s production", FunctGroupArray[fgIndex].diagName);
                    
                    addToDInfo( bm, 
                                diagIndex++, 
                                name, 
                                longName, 
                                "mg N m-3 d-1", 
                                0, 
                                2,
                                &FunctGroupArray[fgIndex].prodnTracers[0],
                                0,
                                FunctGroupArray[fgIndex].diagTol == 2?2:0,
                                0
                                );
                                          
                }
			}
        }
    }
   
    for(fgIndex = 0; fgIndex < bm->K_num_tot_sp; fgIndex++){
        
        if(strcmp(FunctGroupArray[fgIndex].name, "")!=0){
            // add the totNTracers
            if(FunctGroupArray[fgIndex].isVertebrate == FALSE){
                if(FunctGroupArray[fgIndex].isGrazer){
                    
                    sprintf(name, "%sGrazing", FunctGroupArray[fgIndex].diagName);
                    sprintf(longName, "%s grazing", FunctGroupArray[fgIndex].diagName);
                  
                    addToDInfo( 
                                bm, 
                                diagIndex++, 
                                name, 
                                longName, 
                                "mg N m-3 d-1", 
                                0, 
                                2,
                                &FunctGroupArray[fgIndex].GrazingTracers[0],
                                0,
                                FunctGroupArray[fgIndex].diagTol == 2?2:0,
                                0
					);
                }
            }
        }
    }
    
    
    addToDInfo(bm, diagIndex++, "PercentDenitri", "PercentDenitrification", "percent", 0, 2, &PercentDenitri_i, 0, 0, 0  );       
    addToDInfo(bm, diagIndex++, "Nitrif_eff", "Nitrification efficiency", " ", 0, 2, &Nitrif_eff_i, 0, 0, 0 );        
    addToDInfo(bm, diagIndex++, "Denitrif_eff", "Denitrification efficiency", " ", 0, 2,  &Denitrif_eff_i, 0, 0, 0);        
    addToDInfo(bm, diagIndex++, "Recyc_N", "Recycled Nitrogen", "mg N m-3 d-1", 0, 2,  &Recyc_N_i, 0, 0, 0);      
    addToDInfo(bm, diagIndex++, "Don_Prod", "Recycled Don Production", "mg N m-3 d-1", 0, 2,   &Don_Prod_i, 0, 0, 0);      
   
   
    for(fgIndex = 0; fgIndex < bm->K_num_tot_sp; fgIndex++){
        if(strcmp(FunctGroupArray[fgIndex].name, "")!=0){
            // add the totNTracers
            if(FunctGroupArray[fgIndex].isVertebrate == TRUE){
				for(cohort = 0; cohort < FunctGroupArray[fgIndex].numCohorts; cohort++){

                    sprintf(name, "%s%d_Growth", FunctGroupArray[fgIndex].diagName, cohort+1);                    
                    sprintf(longName, "Growth of age class %d %s",cohort+1, FunctGroupArray[fgIndex].diagName);     
                    addToDInfo( 
                                bm,
                                diagIndex++,
                                name, 
                                longName, 
                                "mg N d-1", 
                                0, 
                                2,
                                &FunctGroupArray[fgIndex].GrowthTracers[cohort],
                                0,
                                FunctGroupArray[fgIndex].diagTol,
                                0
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

                    sprintf(name, "%s%d_Eat", FunctGroupArray[fgIndex].diagName, cohort+1);                    
                    sprintf(longName, "Consumption of age class %d %s",cohort+1 , FunctGroupArray[fgIndex].diagName);
                    addToDInfo( 
                        bm, 
                        diagIndex++, 
                        name, 
                        longName, 
                        "mg N d-1", 
                        0, 
                        2,
                        &FunctGroupArray[fgIndex].EatTracers[cohort],
                        0,
                        FunctGroupArray[fgIndex].diagTol,
                        0                        
                       );            
                    
                }
                
                /* Add the Spawn Size */
                sprintf(name, "%s_SpwnSze", FunctGroupArray[fgIndex].diagName);
                sprintf(longName, "%s average size spawning",FunctGroupArray[fgIndex].diagName); 
                addToDInfo(bm, diagIndex++, name, longName, "mg N", 0, 2,
                        &FunctGroupArray[fgIndex].SpawnSizeTracer,
                        0,
                        FunctGroupArray[fgIndex].diagTol,
                        0);        
            }
        }
    }
    
   
    addToDInfo(bm, diagIndex++, "PelDem_ratio", "Pelagic vs Demersal fish biomass", " ", 0, 2, &PelDem_ratio_i, 0, 2, 0);   
    addToDInfo(bm, diagIndex++, "PiscPlank_ratio", "Piscivorous vs planktivorous pelagic fish biomass", " ", 0, 2, &PiscPlank_ratio_i, 0, 2, 0);       
    addToDInfo(bm, diagIndex++, "InfEpi_ratio", "Infauna vs Epifauna biomass", " ", 0, 2, &InfEpi_ratio_i, 0, 2, 0);      
    addToDInfo(bm, diagIndex++, "DivCount", "Diversity index", " ", 0, 2, &DivCount_i, 0, 2, 0);        
}
