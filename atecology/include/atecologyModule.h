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
    
} EcologyModule;


EcologyModule *em;

#endif /*ATECOLOGYMODULE_H_*/
