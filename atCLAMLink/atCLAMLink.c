/**************************************************************************//**
\file
\brief The code to interface with the CLAM model.
\ingroup atCLAMLink

    File:		atCLAMLink.c
	Created:	4/9/2008
	Author:		Bec Gorton,   CSIRO Marine Laboratories,  2009
	Purpose:	The code to link to the CLAM model.
    Note:

    Revisions:


    This page is not used but kept for info purposes.

*************/
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <math.h>
#include <ctype.h>
#include <time.h>
#include <string.h>
#include <sjwlib.h>
#include <atlantisboxmodel.h>
#include <hash.h>
#include <regex.h>
#include <regExUtil.h>
#include <atlantisutil.h>
#include <atlink.h>
#include "atCLAMLinkPrivate.h"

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

CLAMOutputOptionStructure CLAMOutputOptions[numOutputOptions] = {
    {"Lake Total Nitrogen",1, "-1/2sd, -1/5sd, 0, 1/3sd"},
    {"Lake Water Levels",1, "<0.1, 0.1-0.5, >0.5"},
    {"Lake Total Phosphorous",1, "-1.2sd, -1/5sd, 0, 1/3sd"},
    {"Lake Total Suspended Solids",1, "-1/2sd, -1/5sd, 0, 1/3sd"},
    {"Lake Salinity",1, "1/3sd, 0, 1/3sd"},
    {"Lake Pathogens",1, "1/2sd, 1/5sd, 0, 1/3sd"},
    {"Lake Temperature",1, "-1/3sd, 0, 1/5sd, 1/2sd"},
    {"Change in Seagrass Area",1, "decrease, no change, increase"},
    {"Change in Saltmarsh Area",1, "decrease, no change, small increase, large increase"},
    {"Change in Mangrove Area",1, "decrease, no change, small increase, large increase"},
    {"Change in Terrestrial Habitat Area",1, ""},
    {"Erosion",1, ""},
    {"Change in Agricultural Land Area",1, ""},
    {"Social Amenity",1, ""},
    {"ASS runoff",1, ""},
    {"Fish & Prawn Catch",1, ""},
    {"Sedimentation",1, ""},
    {"Lake pH",1, ""},
    {"Total Seagrass Area",1, ""},
    {"Total Saltmarsh Area",1, ""},
    {"Total Mangrove Area",1, ""},
    {"Total Terrestrial Habitat Area",1, ""},
    {"Agricultural Productivity",1, "decrease, no change, increase"},
    {"Social Value",1, ""},
    {"Lake Algae",1, ""},
    {"Total Agricultural Land Area",1, ""},
    {"Change in Foreshore Vegetation Area",1, "large decrease, small decrease, no change, small increase, large increase"},
    {"Total Foreshore Vegetation Area",1, ""},
    {"Lake Dissolved Oxygen",1, ""},
    {"Long Term Fish & Prawn Stocks",1, ""},
    {"Bird Habitat Value",1, ""},
    {"Lake Pesticides",1, ""},
    {"Drain Flushing",1, ""},
    {"Introduction of Pest Aquatic Species",1},
    {"Aquaculture Economy",1, ""},
    {"Local Economy",1, ""},
    {"Commercial Fishing Economy",1, ""},
    {"Aboriginal Values",1, "large decrease, small decrease, no change, small increase, large increase"}
};
