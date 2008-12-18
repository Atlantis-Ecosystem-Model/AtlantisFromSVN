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
	FILE *SSBfp;
	FILE *yoyfp;


	/* The mortality array output file*/
	FILE *mortfp;
	/* The mortality per predator array file*/
	FILE *mortppfp;



} atEcologyStructure;


//EcologyModule *em;


void output1DArrayDouble(FILE *outputFile, double *array, char *name);
void output2DArrayDouble(FILE *outputFile, double **array, char *name);
void output3DArrayDouble(FILE *outputFile, double ***array, char *name);


#endif /*ATECOLOGYMODULE_H_*/


