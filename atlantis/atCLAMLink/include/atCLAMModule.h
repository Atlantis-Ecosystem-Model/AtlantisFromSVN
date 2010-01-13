/*
 * atCLAMModule.h
 *
 *  Created on: 23/11/2009
 *      Author: bec
 */

#ifndef ATCLAMMODULE_H_
#define ATCLAMMODULE_H_



/*
 *  The information about each indicator we are watching.
 */
typedef struct{
    int tracerID;
    double minValue;
    double maxValue;
    int indicatorLocation;     /* This is a bitwise indicator. 1 is wc, 2 is SED and 4 is Epi */
    int CLAMOutputIndex;    /* This links the indicator to the values in the CLAMOutputOptions array */
    char CLAMOutputName[500];
    int numScenarioLinks;
    int *scenarioLinks;
    int runScenarios;

} atCLAMIndicator;
/**
 *  The data structure stores values that are read in from the input file.
 */
typedef struct {
    char outputFolderPath[200];
    char outputFileName[200];
    char inputFileName[200];
    char iniFileName[200];
    char startedFileName[200];
    char errorFileName[200];
    char finishedFileName[200];
    char commandLinesStr[1000];
    char pathToICMSBuilder[200];
    char ICMSProject[200];
    char ICMSDLL[200];

    double processWaitTime; /* the number of ms we will wait for the CLAM process to finish before we terminate it */
    double startedWaitTime; /* the number of ms we will wait for the CLAM process to create the started file */

    double **indicatorWeightings;  /* Weight for each of the indicators against each management objective */
    double ***probabilityOutcomes; /* The outcomes of the call to the CLAM model. */
    double **impact; /* The impact value assigned to each outcome of the CLAM strategy */

    int numIndicators;
    atCLAMIndicator *indicators;
    int indicatorCalculationFlag; /* If 1 then we are using an integration through the water column, else we are using a single layer value*/
    int numIndicatorScenarioLinks;
    int **indicatorScenarioLink; /* The array linking each of the indicators with the relevant scenarios in the CLAM model */
    double  *outcomeValueArray;
    int maxNumOutputStates;
} atCLAMAtlantisLinkStructure;

#endif /* ATCLAMMODULE_H_ */
