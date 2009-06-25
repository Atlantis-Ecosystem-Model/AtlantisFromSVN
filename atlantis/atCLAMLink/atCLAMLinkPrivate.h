/**
 *	The data structure stores values that are read in from the input file.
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

	double processWaitTime;	/* the number of ms we will wait for the CLAM process to finish before we terminate it */
	double startedWaitTime;	/* the number of ms we will wait for the CLAM process to create the started file */

} atCLAMAtlantisLinkStructure;

/**
 *	These are in effect the radio buttons in the scenario tab of the CLAM GUI.
 *	These will change depending on the CLAM implementation. If we are going to use another CLAM model
 *	then we would want these to be read in from an input file.
 */
typedef struct{
	char scenarioOptionName[200];
	int maxOptionValue;
	int optionSelected;
} CLAMScenarioOptionStructure;

#define numScenarioOptions 13

CLAMScenarioOptionStructure CLAMScenarioOptions[] = {
	{"Sea Level Rise", 4, 1},
	{"Climate Change", 5, 1},
	{"New Urban Development", 5, 1},
	{"Agricultural Land Management", 7, 1},
	{"Foreshore Management", 6, 1},
	{"Public Education", 3, 1},
	{"Stormwater Management", 3, 1},
	{"Commercial Fishing Activities", 4, 1},
	{"Dredging", 3, 1},
	{"Aquaculture", 6, 1},
	{"STP Upgrade", 6, 1},
	{"National Park Management", 6, 1},
	{"Flood Mitigation Works", 7, 1}
};

/** 
 *	These are the output options for CLAM.
 *	These will change depending on the CLAM implementation. If we are going to use another CLAM model
 *	then we would want these to be read in from an input file.
 */
typedef struct{
	char outputOptionName[200];
	int optionSelected;
} CLAMOutputOptionStructure;

#define numOutputOptions 38

CLAMOutputOptionStructure CLAMOutputOptions[numOutputOptions] = {
	{"Lake Total Nitrogen",1},
	{"Lake Water Levels",1},
	{"Lake Total Phosphorous",1},
	{"Lake Total Suspended Solids",1},
	{"Lake Salinity",1},
	{"Lake Pathogens",1},
	{"Lake Temperature",1},
	{"Change in Seagrass Area",1},
	{"Change in Saltmarsh Area",1},
	{"Change in Mangrove Area",1},
	{"Change in Terrestrial Habitat Area",1},
	{"Erosion",1},
	{"Change in Agricultural Land Area",1},
	{"Social Amenity",1},
	{"ASS runoff",1},
	{"Fish & Prawn Catch",1},
	{"Sedimentation",1},
	{"Lake pH",1},
	{"Total Seagrass Area",1},
	{"Total Saltmarsh Area",1},
	{"Total Mangrove Area",1},
	{"Total Terrestrial Habitat Area",1},
	{"Agricultural Productivity",1},
	{"Social Value",1},
	{"Lake Algae",1},
	{"Total Agricultural Land Area",1},
	{"Change in Foreshore Vegetation Area",1},
	{"Total Foreshore Vegetation Area",1},
	{"Lake Dissolved Oxygen",1},
	{"Long Term Fish & Prawn Stocks",1},
	{"Bird Habitat Value",1},
	{"Lake Pesticides",1},
	{"Drain Flushing",1},
	{"Introduction of Pest Aquatic Species",1},
	{"Aquaculture Economy",1},
	{"Local Economy",1},
	{"Commercial Fishing Economy",1},
	{"Aboriginal Values",1}
};
