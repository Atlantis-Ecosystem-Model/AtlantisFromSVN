
#define numScenarioOptions 13   /* The number of scenarios */
#define MAXNUMOUTPUTSTATES 10   /* The max number of output states - we are assuming the max is 10 */
#define numClamIndicators 8     /* The number of output indicators */
#define maxStrategyOptions 7    /* The max number of stategies in any scenario */

/**
 *	These are in effect the radio buttons in the scenario tab of the CLAM GUI.
 *	These will change depending on the CLAM implementation. If we are going to use another CLAM model
 *	then we would want these to be read in from an input file.
 */
typedef struct{
	char strategyOptionName[200];
	/* same way of implementing the strategy - either some sort of enum linking it to an action in Atlantis
	 * or a function pointer.
	 */

} CLAMStategyOptionStructure;

/**
 *	These are in effect the radio buttons in the scenario tab of the CLAM GUI.
 *	These will change depending on the CLAM implementation. If we are going to use another CLAM model
 *	then we would want these to be read in from an input file.
 */
typedef struct{
	char scenarioOptionName[200];
	int maxOptionValue;
	int optionSelected;
	int doRun;
	CLAMStategyOptionStructure strategies[maxStrategyOptions];

} CLAMScenarioOptionStructure;

extern CLAMScenarioOptionStructure CLAMScenarioOptions[];




//CLAMScenarioOptionStructure CLAMScenarioOptions[] = {
//	{"Sea Level Rise", 4, 1},
//	{"Climate Change", 5, 1},
//	{"New Urban Development", 5, 1},
//	{"Agricultural Land Management", 7, 1},
//	{"Foreshore Management", 6, 1},
//	{"Public Education", 3, 1},
//	{"Stormwater Management", 3, 1},
//	{"Commercial Fishing Activities", 4, 1},
//	{"Dredging", 3, 1},
//	{"Aquaculture", 6, 1},
//	{"STP Upgrade", 6, 1},
//	{"National Park Management", 6, 1},
//	{"Flood Mitigation Works", 7, 1}
//};

typedef enum{
    STANDARD_DEV,
    PERCENT,
} CLAMOutputType;
/**
 *	These are the output indicators from the CLAM.
 *	These will change depending on the CLAM implementation. If we are going to use another CLAM model
 *	then we would want these to be read in from an input file.
 */
typedef struct{
	char   outputOptionName[200];
	int    optionSelected;
	FPTYPE   OutputStates[MAXNUMOUTPUTSTATES];
	CLAMOutputType  outputType;    /* Either standard dev or percent */
	int    numStates;
} CLAMOutputOptionStructure;


extern CLAMOutputOptionStructure CLAMOutputOptions[];

/*
 *  The information about each indicator we are watching within Atlantis.
 *  There should be a corresponding value in the CLAMOutputOptions array for each of these indicators
 */
typedef struct{
    int tracerID;
    double minValue;
    double maxValue;
    double idealValue;
    int indicatorLocation;     /* This is a bitwise indicator. 1 is wc, 2 is SED and 4 is Epi */
    int CLAMOutputIndex;    /* This links the indicator to the values in the CLAMOutputOptions array */
    char CLAMOutputName[500];
    int numScenarioLinks;
    int scenarioLinks[numScenarioOptions];
    int runScenarios;
    double targetChange;
    double currentValue;
    double indicatorWeighting;
    int indicatorWeightingType;

} atCLAMIndicator;

//
//CLAMOutputOptionStructure CLAMOutputOptions[numOutputOptions] = {
//	{"Lake Total Nitrogen",1},
//	{"Lake Water Levels",1},
//	{"Lake Total Phosphorous",1},
//	{"Lake Total Suspended Solids",1},
//	{"Lake Salinity",1},
//	{"Lake Pathogens",1},
//	{"Lake Temperature",1},
//	{"Change in Seagrass Area",1},
//	{"Change in Saltmarsh Area",1},
//	{"Change in Mangrove Area",1},
//	{"Change in Terrestrial Habitat Area",1},
//	{"Erosion",1},
//	{"Change in Agricultural Land Area",1},
//	{"Social Amenity",1},
//	{"ASS runoff",1},
//	{"Fish & Prawn Catch",1},
//	{"Sedimentation",1},
//	{"Lake pH",1},
//	{"Total Seagrass Area",1},
//	{"Total Saltmarsh Area",1},
//	{"Total Mangrove Area",1},
//	{"Total Terrestrial Habitat Area",1},
//	{"Agricultural Productivity",1},
//	{"Social Value",1},
//	{"Lake Algae",1},
//	{"Total Agricultural Land Area",1},
//	{"Change in Foreshore Vegetation Area",1},
//	{"Total Foreshore Vegetation Area",1},
//	{"Lake Dissolved Oxygen",1},
//	{"Long Term Fish & Prawn Stocks",1},
//	{"Bird Habitat Value",1},
//	{"Lake Pesticides",1},
//	{"Drain Flushing",1},
//	{"Introduction of Pest Aquatic Species",1},
//	{"Aquaculture Economy",1},
//	{"Local Economy",1},
//	{"Commercial Fishing Economy",1},
//	{"Aboriginal Values",1}
//};

extern char outputFolderPath[200];
extern char outputFileName[200];
extern char inputFileName[200];
extern char iniFileName[200];
extern char startedFileName[200];
extern char errorFileName[200];
extern char finishedFileName[200];
extern char commandLinesStr[1000];
extern char pathToICMSBuilder[200];
extern char ICMSProject[200];
extern char ICMSDLL[200];

extern double processWaitTime; /* the number of ms we will wait for the CLAM process to finish before we terminate it */
extern double startedWaitTime; /* the number of ms we will wait for the CLAM process to create the started file */

extern double *indicatorWeightings;  /* Weight for each of the indicators against each management objective */
extern double **impact; /* The impact value assigned to each outcome of the CLAM strategy */

extern int numIndicators;
extern atCLAMIndicator *indicators;
extern int indicatorCalculationFlag; /* If 1 then we are using an integration through the water column, else we are using a single layer value*/
extern int numIndicatorScenarioLinks;
extern double  ****outcomeValueArray;    /* Store the outcomes for each scenario */
extern double *scenarioOutcome;
extern int maxNumOutputStates;

/* Calculate results on the returned probabilities from the CLAM */
extern double ***expectedValue;
extern double ***variance;
extern double ***distance;

/* The euclidian distance values */
extern double **euclidDistance;

/* The 'best' outcome */
extern int bestScenarioIndex;
extern int bestStrategyIndex;

/* Function definitions */
void Allocate_CLAM_Arrays(MSEBoxModel *bm);
void Free_CLAM_Arrays(MSEBoxModel *bm);
int Get_CLAM_IndicatorID(MSEBoxModel *bm, char *name);
void Start_CLAM(MSEBoxModel *bm, char *inputFileName);
int Read_CLAM_Link_Params(MSEBoxModel *bm, char *fileName);
void Create_CLAM_Ini_File(MSEBoxModel *bm);
void Parse_CLAM_OutputFile(MSEBoxModel *bm, int scenarioIndex, int strategyIndex);
