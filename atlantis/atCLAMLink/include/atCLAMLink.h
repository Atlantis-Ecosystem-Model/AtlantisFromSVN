//
//CLAMScenarioOptionStructure CLAMScenarioOptions[numScenarioOptions] = {
//    {"Sea Level Rise", 4, 1, FALSE,
//    {"No Change ",
//	"Prediction for 2030 horizon",
//	"Prediction for 2050 horizon",
//	"Prediction for 2100 horizon",
//	"",
//	"",
//	""
//	}
//    },
//    {"Climate Change", 5, 1, FALSE,
//	{"No change to current conditions.",
//	"Increased storm severity",
//	"Increased Lagoon water temperature and salinity",
//	"Increase in storm severity, water temperature and salinity.",
//	"Reduction in annual rainfall by 25%.",
//	"",
//	""}
//	},
//    {"New Urban Development", 5, 1, FALSE,
//	{"No development",
//	"Construction of West Yamba DCP Area without sediment and ASS controls for site runoff.",
//	"Construction of West Yamba DCP Area using best practice ASS and sediment controls for site runoff.",
//	"Development for 2000 persons at West Yamba (Carrs Drive) using conventional stormwater management methods.",
//	"Development for 2000 persons at West Yamba (Carrs Drive) using best practise WSUD and ESD principles.",
//	"",
//	""}
//	},
//    {"Agricultural Land Management", 7, 1, FALSE,
//	{"No change ",
//	"Stock exclusion from land adjacent to water ways and sensitive areas",
//	"Planting of 30 m wide foreshore buffers and fencing.",
//	"Management of existing wetlands draining agricultural areas",
//	"Pest and weed removal in foreshore vegetation combined with stock exclusion (as above).",
//	"Best practice application of fertilisers and pesticides",
//	"All of the above."}},
//    {"Foreshore Management", 6, 1, FALSE,
//	{"No change ",
//	"Stock exclusion from land adjacent to water ways and sensitive areas",
//	"Planting / rehabilitation of 30 m wide foreshore buffers",
//	"Pest & weed removal in existing vegetation buffers",
//	"Fencing of vegetation adjacent to public boat ramps",
//	"All of the above.",
//	""
//	}},
//    {"Public Education", 3, 1, FALSE,
//	{"No change (ie no public education)",
//	"Brochure to residential areas about how Lagoon system works, human impacts, and the changes community can make, such as best practise fertiliser usage, acid sulphate soils risks, domestic animal control, on-site septic management and stormwater control. ",
//	"Increased educational signage at boat ramps and recreational areas around lake.",
//	"",
//	"",
//	"",
//	""}
//	},
//    {"Stormwater Management", 3, 1, FALSE,
//	{"No change",
//	"Upgrade of all existing stormwater outlets",
//	"Construction of artificial wetlands between residential  development (particularly Gulmarrad & Brooms Head Road areas) and agricultural drains.",
//	"",
//	"",
//	"",
//	""
//	}},
//    {"Commercial Fishing Activities", 4, 1, FALSE,
//	{"No change.",
//	"Increase in minimum size of prawns permitted to be caught.",
//	"Banning of all commercial prawn trawling.",
//	"Increase in prawn trawling by 50% on current levels (at 2006)",
//	"",
//	"",
//	""
//	}},
//	{"Dredging", 3, 1, FALSE,
//	{"No change.",
//	"Dredging of Palmers Channel and entrance into the Lagoon an extra 0.5 m deep.",
//	"Ongoing sedimentation of the entrance to Palmers Channel, further reducing access to the Lagoon",
//	"",
//	"",
//	"",
//	""
//	}},
//	{"Aquaculture", 6, 1, FALSE,
//	{"No Change",
//	"Increase in land area of farms by 300 ha and increase in water quality discharge standards.",
//	"Increase in water quality discharge standards on current farms.",
//	"Increase in land area of farms by 300 ha",
//	"Increase in land area of farms by 300 ha, increase in  water quality discharge standards and tourism incentives",
//	"Cessation of operation of 55 ha of land based farms (sealed from Lagoon system)",
//	""
//	}},
//    {"STP Upgrade", 6, 1, FALSE,
//	{"No change ",
//	"Increase capacity of current STP and improvement in water treatment (and no irrigation with recycled water).",
//	"Addition of 100 on-site sewage systems (in Gulmarrad - Brooms Head road area)",
//	"Increase in population pressure to 16 000 ep on the future upgraded STP (and no irrigation with recycled water).",
//	"Option 2 plus irrigation of West Yamba and sporting field lands with treated effluent ",
//	"Option 2 plus increase area of golf course irrigated with treated effluent from 12 to 18 holes.",
//	""}},
//	{"National Park Management", 6, 1, FALSE,
//	{"No change",
//	"Pest and weed removal.",
//	"Buy back of wetland areas, for example, on Micalo Island.",
//	"Best practice bushfire management",
//	"Construction of defined walking tracks.",
//	"All of the above.",
//	""}},
//	{"Flood Mitigation Works", 7, 1, FALSE,
//	{"No change",
//	"Directly armouring the south west levee bank of Taloumbi Ring Drain with rocks.",
//	"Armouring the south west levee bank of Taloumbi Ring Drain with angled rock �groynes� at ~ 5 m distance.",
//	"Replacement of all non-tidal floodgates with tidally opening floodgates.",
//	"Relocating the south west section of Taloumbi Ring Drain inland (ie in line with the current south-eastern portion). ",
//	"Removing the levee between the Taloumbi Ring Drain and Palmers Channel.",
//	"Relocating the levee between Taloumbi Ring Drain and Palmers Channel adjacent to Radial Drain No 1."
//}}
//};


CLAMScenarioNames
CLAMScenarios[MAXSCENARIOS] = {
				{ "Sea Level Rise", { "No Change ", "Prediction for 2030 horizon", "Prediction for 2050 horizon", "Prediction for 2100 horizon", "", "", "" } },
				{ "Climate Change", { "No change to current conditions.", "Increased storm severity",
						"Increased Lagoon water temperature and salinity", "Increase in storm severity, water temperature and salinity.",
						"Reduction in annual rainfall by 25%.", "", "" } },
				{ "New Urban Development", { "No development",
						"Construction of West Yamba DCP Area without sediment and ASS controls for site runoff.",
						"Construction of West Yamba DCP Area using best practice ASS and sediment controls for site runoff.",
						"Development for 2000 persons at West Yamba (Carrs Drive) using conventional stormwater management methods.",
						"Development for 2000 persons at West Yamba (Carrs Drive) using best practise WSUD and ESD principles.", "", "" } },
				{ "Agricultural Land Management", { "No change ", "Stock exclusion from land adjacent to water ways and sensitive areas",
						"Planting of 30 m wide foreshore buffers and fencing.", "Management of existing wetlands draining agricultural areas",
						"Pest and weed removal in foreshore vegetation combined with stock exclusion (as above).",
						"Best practice application of fertilisers and pesticides", "All of the above." } },
				{ "Foreshore Management",  { "No change ", "Stock exclusion from land adjacent to water ways and sensitive areas",
						"Planting / rehabilitation of 30 m wide foreshore buffers", "Pest & weed removal in existing vegetation buffers",
						"Fencing of vegetation adjacent to public boat ramps", "All of the above.", "" } },
				{
						"Public Education",
						{
								"No change (ie no public education)",
								"Brochure to residential areas about how Lagoon system works, human impacts, and the changes community can make, such as best practise fertiliser usage, acid sulphate soils risks, domestic animal control, on-site septic management and stormwater control. ",
								"Increased educational signage at boat ramps and recreational areas around lake.", "", "", "", "" } },
				{
						"Stormwater Management",
						{
								"No change",
								"Upgrade of all existing stormwater outlets",
								"Construction of artificial wetlands between residential  development (particularly Gulmarrad & Brooms Head Road areas) and agricultural drains.",
								"", "", "", "" } },
				{ "Commercial Fishing Activities", { "No change.",
						"Increase in minimum size of prawns permitted to be caught.", "Banning of all commercial prawn trawling.",
						"Increase in prawn trawling by 50% on current levels (at 2006)", "", "", "" } },
				{ "Dredging", { "No change.",
						"Dredging of Palmers Channel and entrance into the Lagoon an extra 0.5 m deep.",
						"Ongoing sedimentation of the entrance to Palmers Channel, further reducing access to the Lagoon", "", "", "", "" } },

				{ "Aquaculture",
						{ "No Change", "Increase in land area of farms by 300 ha and increase in water quality discharge standards.",
								"Increase in water quality discharge standards on current farms.", "Increase in land area of farms by 300 ha",
								"Increase in land area of farms by 300 ha, increase in  water quality discharge standards and tourism incentives",
								"Cessation of operation of 55 ha of land based farms (sealed from Lagoon system)", "" } },
				{ "STP Upgrade",  {
						"No change ", "Increase capacity of current STP and improvement in water treatment (and no irrigation with recycled water).",
						"Addition of 100 on-site sewage systems (in Gulmarrad - Brooms Head road area)",
						"Increase in population pressure to 16 000 ep on the future upgraded STP (and no irrigation with recycled water).",
						"Option 2 plus irrigation of West Yamba and sporting field lands with treated effluent ",
						"Option 2 plus increase area of golf course irrigated with treated effluent from 12 to 18 holes.", "" } },
				{"National Park Management",
						{ "No change", "Pest and weed removal.",
								"Buy back of wetland areas, for example, on Micalo Island.", "Best practice bushfire management",
								"Construction of defined walking tracks.", "All of the above.", "" } },
				{ "Flood Mitigation Works",
						{ "No change",
						"Directly armouring the south west levee bank of Taloumbi Ring Drain with rocks.",
						"Armouring the south west levee bank of Taloumbi Ring Drain with angled rock 'groynes' at ~ 5 m distance.",
						"Replacement of all non-tidal floodgates with tidally opening floodgates.",
						"Relocating the south west section of Taloumbi Ring Drain inland (ie in line with the current south-eastern portion). ",
						"Removing the levee between the Taloumbi Ring Drain and Palmers Channel.",
						"Relocating the levee between Taloumbi Ring Drain and Palmers Channel adjacent to Radial Drain No 1." } } };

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
	{ "Lake Algae", 1, { -0.05, 0, 0.05 }, PERCENT, 3}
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
double CLAMStartDay;
double CLAMFreq;
CLAMMANAGERTYPE CLAMManagerType;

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
int numScenarioOptions;
int considerAllIndicators;
CLAMScenarioOptionStructure *CLAMScenarioOptions;
