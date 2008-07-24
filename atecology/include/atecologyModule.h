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
    
} EcologyModule;


EcologyModule *em;

#endif /*ATECOLOGYMODULE_H_*/
