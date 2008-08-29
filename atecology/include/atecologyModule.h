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
    
    double **GrazeLive; 

	//double *FDM;
	double *FDGDL;
	double **deadGlobal;
	double *KO2LIM;
	double *KO2;

    double PB_DL;
    double PB_DR;
	double BB_DL;
	double BB_DR;
    double DIN;
	double DINs;
    
} EcologyModule;


EcologyModule *em;

void saveEcologyModule(EcologyModule *em, FILE *outputFile);
void output1DArrayDouble(FILE *outputFile, double *array, char *name);
void output2DArrayDouble(FILE *outputFile, double **array, char *name);
void output3DArrayDouble(FILE *outputFile, double ***array, char *name);

#endif /*ATECOLOGYMODULE_H_*/


