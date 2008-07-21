#ifndef ATECOLOGYMODULE_H_
#define ATECOLOGYMODULE_H_



typedef struct
{
    double *localTracer;
    double *localDiag;
    double *localFish;
    double *TracerFlux;
    double *DiagFlux;
    double *FishFlux;   
    
    double **GrazeLive; 
    
} EcologyModule;


EcologyModule *em;

#endif /*ATECOLOGYMODULE_H_*/
