/**
	\file
	\brief Functions to load parameters from the biology input XML file.
	\ingroup atecology

	File:			atbiologyXMLParamIO.c

    Purpose:        Functions to load parameters from the biology input XML file.

    Revisions:



 	Revision History:

 	20-01-2009 Bec Gorton

 	Added the DIET_check array to this structure instead of it being a global. The array has also been
 	resized to store habitat level information as well. The array is not logged to a seperate output
 	file called DietCheck. The initialisation and writing to the file is handled by code in the atbiolmessage.c
 	file.

  	05-03-2009 Bec Gorton
	 Added the following variables to the atEcologyStructure:
  	int pelagicBactIndex;
 	int sedBactIndex;
 	int LabDetIndex;
 	int RefDetIndex;
 	int CarrionIndex;

  	These are used to directly reference these functional groups.



	 23-03-2009 Bec Gorton
	  Moved the following arrays into the ecologyModule structure:

  	FPTYPE	***DebugInfo;	/// Array to store debug variable term values
 	FPTYPE **DebugFluxInfo; /// Array to store debug flux values

 	Thses are not used anywhere but the ecology module.

	17-09-2009 Bec Gorton
    Added the arrays to store the mortality and detritus flux from the EwE model.

 */
#ifndef ATECOLOGYMODULE_H_
#define ATECOLOGYMODULE_H_

//#include <atlantisMem.h>

typedef struct
{
	FPTYPE *localSed;
    FPTYPE *localTracer;
    FPTYPE *localDiag;
    FPTYPE *localFish;
	FPTYPE *localEpi;
    FPTYPE *tracerFlux;
	FPTYPE *sedFlux;
    FPTYPE *diagFlux;
    FPTYPE *fishFlux;
	FPTYPE *epiFlux;

    //FPTYPE **GrazeLive;
	//FPTYPE *FDM;
	FPTYPE *FDGDL;
	FPTYPE **deadGlobal;
	FPTYPE *KO2LIM;
	FPTYPE *KO2;

    FPTYPE PB_DL;
    FPTYPE PB_DR;
	FPTYPE BB_DL;
	FPTYPE BB_DR;
    FPTYPE DIN;
	FPTYPE DINs;
	/*
	 * The biomass output files.
	 */
	FILE *vbiomfp;
	FILE *vbiomRfp;
	FILE *SSBfp;
	FILE *yoyfp;

	/* The mortality array output file*/
	FILE *mortfp;
	/* The mortality per predator array file*/
	FILE *mortppfp;

	/* The diet check output file */
	FILE *dietCheckfp;
	int ***DIET_check;

	FPTYPE ***preyamt;
	FPTYPE ****spPreyAvail;

	int pelagicBactIndex;
	int sedBactIndex;
	int LabDetIndex;
	int RefDetIndex;
	int CarrionIndex;

	FPTYPE	***DebugInfo;	/**< Array to store debug variable term values */
	FPTYPE  ***DebugFluxInfo; /**< Array to store debug flux values */

    /* Nitrification values */
    FPTYPE Remin;
    FPTYPE Nitrification;
    FPTYPE DONremin;
    FPTYPE Denitrification;


    FPTYPE sDLscale, sDRscale, sDCscale;
    FPTYPE DLscale, DRscale, DCscale;

	/*
	 * The additional mortality values that are used when atlantis links to other models such as EwE
	 */
	double ****linkageWCMortality;
	double ****linkageSEDMortality;
	double ***linkageEPIMortality;

	/* The additional detritus flux values that are used to change the atlantis detritus biomass values
	 * when Atlantis links with other models such as EwE
	 */

	double ***linkageWCDetritusFlux;
	double ***linkageSEDDetritusFlux;



} atEcologyStructure;

//void saveEcologyModule(EcologyModule *em, FILE *outputFile);
void output1DArrayDouble(FILE *outputFile, FPTYPE *array, char *name);
void output2DArrayDouble(FILE *outputFile, FPTYPE **array, char *name);
void output3DArrayDouble(FILE *outputFile, FPTYPE ***array, char *name);


#endif /*ATECOLOGYMODULE_H_*/


