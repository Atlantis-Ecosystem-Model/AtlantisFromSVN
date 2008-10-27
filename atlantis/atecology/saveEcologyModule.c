#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <malloc.h>
#include <sjwlib.h>
#include "attime.h"
#include "atbiology.h"
#include "atecologyModule.h"


void output1DArrayDouble(FILE *outputFile, FPTYPE *array, char *name)
{
    int i;
    fprintf(outputFile, "%s", name);
    
    printf("sizeof(array) = %d\n", sizeof(array));
    
    for(i = 0; i < sizeof(array)/sizeof(FPTYPE); i++)   
    {
        fprintf(outputFile, "%.15f", array[i]);
    }
}

void output2DArrayDouble(FILE *outputFile, FPTYPE **array, char *name)
{
    int i, j;
    fprintf(outputFile, "%s", name);
    
    printf("sizeof(array) = %d\n", sizeof(array));
    
    for(i = 0; i < sizeof(array)/sizeof(FPTYPE); i++)   
        for(j = 0; j < sizeof(array[i])/sizeof(FPTYPE); j++)
            fprintf(outputFile, "%.15f", array[i][j]);
}

void output3DArrayDouble(FILE *outputFile, FPTYPE ***array, char *name)
{
    int i, j, k;
    fprintf(outputFile, "%s", name);
    
    printf("sizeof(array) = %d\n", sizeof(array));
    
    for(i = 0; i < sizeof(array)/sizeof(FPTYPE); i++)   
        for(j = 0; j < sizeof(array[i])/sizeof(FPTYPE); j++)
            for(k = 0; k < sizeof(array[i][j])/sizeof(FPTYPE); k++)
                fprintf(outputFile, "%.15f", array[i][j][k]);
}


void saveEcologyModule(EcologyModule *em, FILE *outputFile)
{
      
    output1DArrayDouble(outputFile, em->localSed, "localSed");    
   
    
}