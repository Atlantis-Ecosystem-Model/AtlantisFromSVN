/**
 *
 * \brief The Ecology Module.
 *
 *
 * This is used to store eoclogy arrays and file pointers.
 *
 *
 *  Changes:
 *
 *      17-09-2009 Bec Gorton
 *      Added the arrays to store the mortality and detritus flux from the EwE model.
 *
 *
 *
 */

#ifndef ATECOLOGYMODULE_H_
#define ATECOLOGYMODULE_H_

typedef struct
{
	double *localSed;
    double *localTracer;
    double *localDiag;
    double *localFish;
	double *localEpi;
    double *tracerFlux;
	double *sedFlux;
    double *diagFlux;
    double *fishFlux;
	double *epiFlux;


	//double *FDM;
	//double *FDGDL;
	double **deadGlobal;
	double *KO2LIM;
	double *KO2;

    double PB_DL;
    double PB_DR;
	double BB_DL;
	double BB_DR;
    double DIN;
	double DINs;


	/*
	 * The biomass output files.
	 */
	FILE *vbiomfp;
	FILE *vbiomRfp;
	FILE *vbiomSfp;
	FILE *vbiomAgefp;

	FILE *avgTcorrfp;

	FILE *SSBfp;
	FILE *yoyfp;

	/* The mortality array output file*/
	FILE *mortfp;
	FILE *specificmortfp;
	FILE *specificpredmortfp;

	/* The mortality per predator array file*/
	FILE *mortppfp;

	FILE *migrationfp;
	FILE *sizeDataFP;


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


//EcologyModule *em;


void output1DArrayDouble(FILE *outputFile, double *array, char *name);
void output2DArrayDouble(FILE *outputFile, double **array, char *name);
void output3DArrayDouble(FILE *outputFile, double ***array, char *name);


#endif /*ATECOLOGYMODULE_H_*/


