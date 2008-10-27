#ifndef ATECOLOGYMODULE_H_
#define ATECOLOGYMODULE_H_

#include <atlantisMem.h>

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
    
    FPTYPE **GrazeLive; 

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
    
} EcologyModule;


EcologyModule *em;

void saveEcologyModule(EcologyModule *em, FILE *outputFile);
void output1DArrayDouble(FILE *outputFile, FPTYPE *array, char *name);
void output2DArrayDouble(FILE *outputFile, FPTYPE **array, char *name);
void output3DArrayDouble(FILE *outputFile, FPTYPE ***array, char *name);

#endif /*ATECOLOGYMODULE_H_*/


