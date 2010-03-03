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


#endif /*ATECOLOGYMODULE_H_*/


