
CLAMScenarioOptionStructure CLAMScenarioOptions[numScenarioOptions] = {
    {"Sea Level Rise", 4, 1, FALSE,
    {}
    },
    {"Climate Change", 5, 1, FALSE},
    {"New Urban Development", 5, 1, FALSE},
    {"Agricultural Land Management", 7, 1, FALSE},
    {"Foreshore Management", 6, 1, FALSE},
    {"Public Education", 3, 1, FALSE},
    {"Stormwater Management", 3, 1, FALSE},
    {"Commercial Fishing Activities", 4, 1, FALSE},
    {"Dredging", 3, 1, FALSE},
    {"Aquaculture", 6, 1, FALSE},
    {"STP Upgrade", 6, 1, FALSE},
    {"National Park Management", 6, 1, FALSE},
    {"Flood Mitigation Works", 7, 1, FALSE}
};

CLAMOutputOptionStructure CLAMOutputOptions[numClamIndicators] = {
    {"Lake Total Nitrogen", 1, {-0.5, -0.2, 0, 0.33}, STANDARD_DEV, 4},
    {"Lake Total Suspended Solids",1, {-0.5, -0.2, 0, 0.33}, STANDARD_DEV, 4},
    {"Lake Salinity",1, {-0.33, 0, 0.33}, STANDARD_DEV, 3},
    {"Lake Pathogens",1, {-0.5, -0.2, 0, 0.33}, STANDARD_DEV, 4},
    {"Lake Temperature",1, {-0.33, 0, 0.2, 0.5}, STANDARD_DEV, 4},
    {"Fish & Prawn Catch",1, {-0.5, -0.35, 0, 0.25, 0.5}, PERCENT, 5}, /* Need to check these values */
    //{"Sedimentation",1, ""},
    {"Lake pH",1, {-0.33, 0, 0.33}, STANDARD_DEV, 3},
    {"Lake Dissolved Oxygen",1, {-0.33, 0, 0.33}, STANDARD_DEV, 3},
};

//CLAMOutputOptionStructure CLAMOutputOptions[numClamIndicators] = {
//    {"Lake Total Nitrogen", 1, {-1/2, -1/5, 0, 1/3}, STANDARD_DEV, 4},
//    {"Lake Total Suspended Solids",1, {-1/2, -1/5, 0, 1/3}, STANDARD_DEV, 4},
//    {"Lake Salinity",1, {1/3, 0, 1/3}, STANDARD_DEV, 3},
//    {"Lake Pathogens",1, {1/2, 1/5, 0, 1/3}, STANDARD_DEV, 4},
//    {"Lake Temperature",1, {-1/3, 0, 1/5, 1/2}, STANDARD_DEV, 4},
//    {"Fish & Prawn Catch",1, {-0.5, -0.35, 0, 0.25, 0.5}, PERCENT, 5}, /* Need to check these values */
//    //{"Sedimentation",1, ""},
//    {"Lake pH",1, {-1/3, 0, 1/3}, STANDARD_DEV, 3},
//    {"Lake Dissolved Oxygen",1, {-1/3, 0, 1/3}, STANDARD_DEV, 3},
//};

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

double *indicatorWeightings;  /* Weight for each of the indicators against each management objective */
double **impact; /* The impact value assigned to each outcome of the CLAM strategy */

int numIndicators;
atCLAMIndicator *indicators;
int indicatorCalculationFlag; /* If 1 then we are using an integration through the water column, else we are using a single layer value*/
int numIndicatorScenarioLinks;
double  ****outcomeValueArray;    /* Store the outcomes for each scenario */
double *scenarioOutcome;
int maxNumOutputStates;

/* Calculate results on the returned probabilities from the CLAM */
double ***expectedValue;
double ***variance;
double ***distance;

/* The euclidian distance values */
double **euclidDistance;

/* The 'best' outcome */
int bestScenarioIndex;
int bestStrategyIndex;
