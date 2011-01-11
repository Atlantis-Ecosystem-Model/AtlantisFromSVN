/**

 \file
 \brief This file contains functions to convert the harvest prm file to the implemention.XML file. Only the management implementation parameters will be pulled
 into the new XML file.

 Changes:

 08-04-2010 Bec Gorton
 Removed the CON input array as we can just use the isConsumer flag in the functional group input file.

 22-06-2010 Bec Gorton
 Merged trunk changes 1698 into bec_dev.

 30-09-2010 Bec Gorton
 Updated the Discard_Fate xml. The original order in the input file is DL, DC, DR. I want this to be more flexible.


 */
/*  Open library routines */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdarg.h>
#include <math.h>
#include <ctype.h>
#include <assert.h>
#include <netcdf.h>
#include <sjwlib.h>
#include <atlantisboxmodel.h>
#include <atUtilLib.h>
//#include <atAssessLib.h>
#include "convertXML.h"
#include <libxml/xmlmemory.h>
#include <libxml/parser.h>
#include <libxml/xpath.h>

char *habitatStrings[] =
	{ "WC", "SED" };


void createVertCEPSpeciesParam(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *str, char *valueStr) {

	//char newValueStr[STRLEN];	/* the value string once it has been padded with 0 values for the non impacted groups */
	int speciesIndex;
	char *varstr;
	char seps[] = " ";

	/* Pad the valueStr*/
	//padImpactedSpeciesValues(bm, valueStr, newValueStr);

	/* Now find the node for each group and use the appropriate value in the list */
	for (speciesIndex = 0; speciesIndex < bm->K_num_tot_sp; speciesIndex++) {

		if (FunctGroupArray[speciesIndex].isVertebrate || FunctGroupArray[speciesIndex].invert_type == CEP) {
			if (speciesIndex == 0)
				varstr = strtok(valueStr, seps);
			else
				varstr = strtok(NULL, seps);

			/* get the species node */
			Util_XML_Set_Node_Value(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[speciesIndex].groupCode, varstr);
		} else {
			Util_XML_Set_Node_Value(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[speciesIndex].groupCode, "0.0");
		}

	}
}

void createLiveInvertSpeciesParam(MSEBoxModel *bm,  xmlNodePtr parent, char *str, char *valueStr) {

	//char newValueStr[STRLEN];	/* the value string once it has been padded with 0 values for the non impacted groups */
	int speciesIndex;
	char *varstr;
	char seps[] = " ";
	int first = TRUE;

	/* Pad the valueStr*/
	//padImpactedSpeciesValues(bm, valueStr, newValueStr);

	/* Now find the node for each group and use the appropriate value in the list */
	for (speciesIndex = 0; speciesIndex < bm->K_num_tot_sp; speciesIndex++) {
		if (FunctGroupArray[speciesIndex].isVertebrate == FALSE && FunctGroupArray[speciesIndex].isDetritus == FALSE) {
			if (first == TRUE)
				varstr = strtok(valueStr, seps);
			else
				varstr = strtok(NULL, seps);

			first = FALSE;
			/* get the species node */
			Util_XML_Set_Node_Value(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[speciesIndex].groupCode, varstr);
		} else {
			Util_XML_Set_Node_Value(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[speciesIndex].groupCode, "0.0");
		}

	}
}

void createLiveInvertsSpeciesParam(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *str, char *valueStr) {
	int speciesIndex;
	char *varstr;
	char seps[] = " ";
	int first = TRUE;
	int index = 0;
	char *groups[] =
		{ "PL", "DF", "PS", "ZS", "ZM", "ZL", "ZG", "CEP", "PWN", "PB", "BB", "BO", "BD", "BC", "BFS", "BFF", "BFD", "BG", "BMS", "BML", "BMD", "MA", "SG",
				"MB" };

	/* Now find the node for each group and use the appropriate value in the list */
	for (speciesIndex = 0; speciesIndex < bm->K_num_tot_sp; speciesIndex++) {

		if (FunctGroupArray[speciesIndex].isVertebrate == FALSE && FunctGroupArray[speciesIndex].isDetritus == FALSE) {
			if (first == TRUE)
				varstr = strtok(valueStr, seps);
			else
				varstr = strtok(NULL, seps);

			first = FALSE;

			/* get the species node */
			Util_XML_Set_Node_Value(ATLANTIS_GROUP_ATTRIBUTE, parent, groups[index], varstr);
			index++;
		}
	}
}

/**
 *	\brief Create the XML structure to hold the vertebrate seasonal distribution data.
 */
void InitDiscardEffortXML(MSEBoxModel *bm, xmlNodePtr parent) {

	int guild, stage;
	xmlNodePtr newNode;

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isDetritus == TRUE) {
			newNode = Util_XML_Create_Node(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[guild].groupCode, "", "", "");
			for (stage = 0; stage <= SED; stage++) {
				Util_XML_Create_Node(ATLANTIS_ATTRIBUTE, newNode, habitatStrings[stage], "", "", "");
			}
		}
	}
}

void createDiscardFateSpeciesParam(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *str, char *valueStr) {
	int speciesIndex, stage;
	char *varstr;
	char seps[] = " ";
	int first = TRUE;
	int index = 0;
	char *groups[] =
		{ "DL", "DC", "DR" };
	xmlNodePtr attributeGroupNode;

	for (stage = 0; stage <= SED; stage++) {

		index = 0;
		/* Now find the node for each group and use the appropriate value in the list */
		for (speciesIndex = 0; speciesIndex < bm->K_num_tot_sp; speciesIndex++) {

			if (FunctGroupArray[speciesIndex].isDetritus == TRUE) {

				attributeGroupNode = Util_XML_Get_Node(ATLANTIS_GROUP_ATTRIBUTE, parent, groups[index]);
				if (attributeGroupNode == NULL)
					quit("createDiscardFateSpeciesParam -%s attribute group not found.\n", groups[index]);

				if (first == TRUE)
					varstr = strtok(valueStr, seps);
				else
					varstr = strtok(NULL, seps);

				first = FALSE;

				/* get the species node */
				Util_XML_Set_Node_Value(ATLANTIS_ATTRIBUTE, attributeGroupNode, habitatStrings[stage], varstr);
				index++;
			}
		}
	}
}

void AssessFlagXML(MSEBoxModel *bm, FILE *fp, char *fileName, xmlDocPtr doc, xmlNodePtr rootnode) {

	xmlNodePtr groupingNode, node, lookupNode;
	groupingNode = Util_XML_Create_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Assess_Run_Params", "Run parameters", "", "");

	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "tassessstart", "Assesment start day", "d", FLOAT, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "tassessinc", "Basic assessment increment - Collect data every x days", "d", FLOAT, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "teatassessinc", "Collect diet information every x number of timesteps", "d", FLOAT, "1");

	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "tClassicalAssessStart", "Time that classical assessment model starts", "d", FLOAT, "1");

	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "flaggen", "Whether to generate random numbers (1) or read them in (0)", "", BOOLEAN, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "flagpatchy", "Whether want patchy temporal sampling (1) or monitoring at a regular frequency (0)", "", BOOLEAN, "1");
	Util_XML_Parse_Create_Node(
			fp, fileName,
			groupingNode,
			"flagcont",
			"Whether want to have within year continuous sampling (1) or vertebrate surveys only annual (0) even if physical properties collected more frequently",
			"", BOOLEAN, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "flagareacorrect",
			"hether to average sampling totals over space and time (1) or just number of sampling trips in the year (0) ", "", BOOLEAN, "1");

	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "minfreq", "Minimum frequency of sampling", "d", FLOAT, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "maxfreq", "Maximum frequency of sampling", "d", FLOAT, "1");

	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "flagecosysassess", "Whether assessing ecosystem as well as specific species", "", BOOLEAN, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "flagobsdata", "Whether using on board observers to collect catch information (for size distributions of catch etc)", "",
			BOOLEAN, "1");

	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "nfzones", "Number of fishing zones", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "nsbox_i", "MNumber of sampling boxes (intensive sampling - or only sampling if only one design used)", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "nsbox_o", "Number of sampling boxes (less intensive sampling)", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "crit_depth", "Depth defining inshore-offshore split", "m", FLOAT, "1");

	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "K_num_tot_assess",
			"Total number of biological groups in the assessment model (juveniles and adults handled separately for vertebrates)", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "K_num_live", "Total number of living groups in the model (flora and fauna)", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "K_num_eweinvert", "Total number of invertebrate groups considered in the network calculations", "", INTEGER, "1");
	//Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "K_num_charis", "Total number of charismatic groups in the model (birds and mammals)", "", INTEGER, "1");

	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "K_num_sampleage", "Total number of separate age classes sampled per group by the sampling model", "", INTEGER, "1");
	//Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "K_num_prod", "Total number of invertebrates production info is collected for (including flora)", "", INTEGER, "1");
	//Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "K_num_eat", "Total number of invertebrates consumption info is collected for (including flora)", "", INTEGER, "1");
	//Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "K_num_invfished", "Total number of invertebrate groups impacted by fishing (including flora)", "", INTEGER, "1");

	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "maxage", "Maximum number of age classes tracked per group in the sampling model's agelengthkey", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "K_num_stomaches", "Maximum number of stomaches sampled", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "K_num_size", "Maximum number of size classes tracked per group in the sampling model's agelengthkey", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "K_num_pelbin", "Number of bins used in the pelagic biomass size spectra analysis", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "K_num_sedbin", "Number of bins used in the benthic biomass size spectra analysis", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "K_num_abcbin", "Number of bins used in the abundance-biomass curve analysis", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "K_num_trophbin", "Number of bins used in the trophic spectra curve analysis", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "maxTL", "Maxium number of trophic levels considered in Lindeman network analysis", "", INTEGER, "1");

	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "samplediet", "Flag indicating whether sampled diets are output: 0 = no, 1 = yes", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "ageout", "Flag indicating whether sampled age structures are output: 0 = no, 1 = yes", "", INTEGER, "1");

	Util_XML_Create_Node_Next_Line(fp, fileName, groupingNode, "zones", "Zone each box belongs to", "", INTEGER);
	Util_XML_Create_Node_Next_Line(fp, fileName, groupingNode, "sites_intense", "Identity of each of the intensive sampling boxes (or only set if using one design only)", "",
			INTEGER);
	Util_XML_Create_Node_Next_Line(fp, fileName, groupingNode, "sites_other", "Identity of the other sites", "", INTEGER);

	node = Util_XML_Create_Node_Next_Line(fp, fileName, groupingNode, "InOffshore", "Zone each box belongs to (1=inshore, 0 = offshore)", "", INTEGER);
	lookupNode = Util_XML_Create_Lookup_Node(node);
	Util_XML_Create_Lookup_Value_Node(lookupNode, "0", "Offshore");
	Util_XML_Create_Lookup_Value_Node(lookupNode, "1", "Inshore");

	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "phys_samplingsize", "Number of times the physical properties are sampled in the assessment module.", "", INTEGER, "1");
}

void ErrorStructureXML(MSEBoxModel *bm, FILE *fp, char *fileName, xmlDocPtr doc, xmlNodePtr rootnode) {

	xmlNodePtr groupingNode;
	groupingNode = Util_XML_Create_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Error_Structure", "Flags for setting the error structure used", "", "");

	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "flagphys", "Flag for setting error structure used for physical and processes: 0 = uniform, 1 = normal, 2 = lognormal", "",
			INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "flaginvpbiom",
			"Flag for setting error structure used for pelagic invertebrate biomass: 0 = uniform, 1 = normal, 2 = lognormal", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "flagepibiom",
			"Flag for setting error structure used for benthic epifauna invertebrate biomass: 0 = uniform, 1 = normal, 2 = lognormal", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "flaginfbiom",
			"Flag for setting error structure used for benthic infauna invertebrate biomass: 0 = uniform, 1 = normal, 2 = lognormal", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "flagdetbiom", "Flag for setting error structure used for detritus: 0 = uniform, 1 = normal, 2 = lognormal", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "flagfishbiom", "Flag for setting error structure used for detritus: 0 = uniform, 1 = normal, 2 = lognormal", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "flagverts", "Flag for setting error structure used for vertebrate info: 0 = uniform, 1 = normal, 2 = lognormal", "", INTEGER,
			"1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "flagprod", "Flag for setting error structure used for production: 0 = uniform, 1 = normal, 2 = lognormal", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "flageat", "Flag for setting error structure used for consumption: 0 = uniform, 1 = normal, 2 = lognormal", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "flagcatch", "Flag for setting error structure used for catch: 0 = uniform, 1 = normal, 2 = lognormal", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "flageffort", "Flag for setting error structure used for effort: 0 = uniform, 1 = normal,2 = lognormal", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "flagdiscrd", "Flag for setting error structure used for discard: 0 = uniform, 1 = normal, 2 = lognormal", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "flagcount", "Flag for setting error structure used for bird counts: 0 = uniform, 1 = normal, 2 = lognormal", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "flagcurve",
			"Flag for setting error structure used for selectivity curve estimate: 0 = uniform, 1 = normal, 2 = lognormal, 4 = know correct curve", "",
			INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "flagprms", "Flag for setting error structure used for selectivity curve parameters: 0 = uniform, 1 = normal, 2 = lognormal",
			"", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "flagage", "Flag for setting error structure used for aging: 0 = uniform, 1 = normal, 2 = lognormal", "", INTEGER, "1");
}

void BiasedSampleXML(MSEBoxModel *bm, FILE *fp, char *fileName, xmlDocPtr doc, xmlNodePtr rootnode) {

	xmlNodePtr groupingNode;
	groupingNode = Util_XML_Create_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Biased_Sample", "Biased sample mean as percentage of true mean", "", "");

	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgsalt", "For salinity", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgphys", "For physical properties (light, oxygen)", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgnuts", "For nutrients", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgprocs", "For processes (denitrification, nitrification) and chlorophyll a", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgphytl", "For large phytoplankton", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgphyts", "For small phytoplankton", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgzoops", "For small zooplankton", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgzoopl", "For large zooplankton", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgcep", "For cephalopods", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgpbact", "For pelagic bacteria", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgsbact", "For sediment bacteria", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avginfs", "For small infauna (meiobenthos)", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avginfl", "For large infauna (deposit feeders and infaunal carnivores)", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgepif1", "For epifauna type 1 (filter feeders and grazers)", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgepif2", "For epifauna type 2 (macrozoobenthos)", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgppben", "For benthic primary producers", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgrdet", "For refractory detritus", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgldet", "For labile detritus", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgfish", "For fish and other vertebrate biomass", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgpelpp", "For pelagic primary production", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgzoopp", "For zooplankton production", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgcepp", "For cephalopod production", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgpbactp", "For pelagic bacterial production", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgsbactp", "For sediment bacterial production", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avginfsp", "For small infauna (meiobenthos) production", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avginflp", "For large infauna (deposit feeders and infaunal carnivores) production", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgepi1p", "For epifauna type 1(filter feeder) production", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgepi2p", "For epifauna type 2 (grazers and macrozoobenthos) production", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgbenpp", "For benthic primary production", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgzoopeat", "For zooplankton consumption", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgcepeat", "For cephalopod consumption", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgpbacteat", "For pelagic bacterial consumption", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgsbacteat", "For sediment bacterial consumption", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avginfseat", "For small infauna (meiobenthos) consumption", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avginfleat", "For large infauna (deposit feeders and infaunal carnivores) consumption", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgepi1eat", "For epifauna type 1 (filter feeder) consumption", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgepi2eat", "For epifauna type 2 (grazers and macrozoobenthos) consumption", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgweight", "For vertebrate weights", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgprodn", "For vertebrate production", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgeat", "For vertebrate consumption", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgdiscrd", "For vertebrate discard rates", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgcatch", "For vertebrate total catch", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgeffort", "For vertebrate total effort", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgtdiscrd", "For vertebrate total discards", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgcount", "For counts", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgcobs", "For numbers observed in the catch", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgcurve", "For selectivity curve used", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgprms", "For parameters of selectivity curves", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgage", "For aging", "", INTEGER, "1");
}

void ErrorVarianceXML(MSEBoxModel *bm, FILE *fp, char *fileName, xmlDocPtr doc, xmlNodePtr rootnode) {

	xmlNodePtr groupingNode;
	groupingNode = Util_XML_Create_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Error_Variance", "Error variance (as percentage of mean)", "", "");

	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varsalt", "For salinity", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varphys", "For physical properties (light, oxygen)", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varnuts", "For nutrients", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varprocs", "For processes (denitrification, nitrification) and chlorophyll a", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varphytl", "For large phytoplankton", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varphyts", "For small phytoplankton", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varzoops", "For small zooplankton", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varzoopl", "For large zooplankton", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varcep", "For cephalopods", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varpbact", "For pelagic bacteria", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varsbact", "For sediment bacteria", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varinfs", "For small infauna (meiobenthos)", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varinfl", "For large infauna (deposit feeders and infaunal carnivores)", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varepif1", "For epifauna type 1 (filter feeders and grazers)", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varepif2", "For epifauna type 2 (macrozoobenthos)", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varppben", "For benthic primary producers", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varrdet", "For refractory detritus", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varldet", "For labile detritus", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varfish", "For fish and other vertebrate biomass", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varpelpp", "For pelagic primary production", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varzoopp", "For zooplankton production", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varcepp", "For cephalopod production", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varpbactp", "For pelagic bacterial production", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varsbactp", "For sediment bacterial production", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varinfsp", "For small infauna (meiobenthos) production", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varinflp", "For large infauna (deposit feeders and infaunal carnivores) production", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varepi1p", "For epifauna type 1 (filter feeder) production", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varepi2p", "For epifauna type 2 (grazers and macrozoobenthos) production", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varbenpp", "For benthic primary production", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varzoopeat", "For zooplankton consumption", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varcepeat", "For cephalopod consumption", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varpbacteat", "For pelagic bacterial consumption", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varsbacteat", "For sediment bacterial consumption", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varinfseat", "For small infauna (meiobenthos) consumption", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varinfleat", "For large infauna (deposit feeders and infaunal carnivores) consumption", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varepi1eat", "For epifauna type 1 (filter feeder) consumption", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varepi2eat", "For epifauna type 2 (grazers and macrozoobenthos) consumption", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varweight", "For vertebrate weights", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varprodn", "For vertebrate production", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_vareat", "For vertebrate consumption", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_vardiscrd", "For vertebrate discards", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varcatch", "For vertebrate total catch", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_vareffort", "For vertebrate total effort", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_vartdiscrd", "For vertebrate total discards", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varcount", "For counts", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varcobs", "For numbers observed in the catch", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varcurve", "For selectivity curve used", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varprms", "For parameters of selectivity curves", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varage", "For aging", "", INTEGER, "1");
}

void VertParamsXML(MSEBoxModel *bm, FILE *fp, char *fileName, xmlDocPtr doc, xmlNodePtr rootnode) {

	xmlNodePtr groupingNode;
	groupingNode = Util_XML_Create_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Size_Parameters", "", "", "");

	parseFile(bm, fp, fileName, groupingNode, "SampleSize", "samplesize", "Sample sizes for catch sub-samplings", "", INTEGER, bm->K_num_tot_sp, TRUE,
			InitVertSpeciesZeroValuesXML, createVertebrateSpeciesParam);
	parseFile(bm, fp, fileName, groupingNode, "Allometic_Coefficient", "li_a", "Coefficient of allometic length-weight relation", "", FLOAT, bm->K_num_tot_sp, TRUE,
			InitVertSpeciesZeroValuesXML, createVertebrateSpeciesParam);
	parseFile(bm, fp, fileName, groupingNode, "Allometic_Exponent", "li_b$", "Exponent in allometic length-weight relation", "", FLOAT, bm->K_num_tot_sp, TRUE,
			InitVertSpeciesZeroValuesXML, createVertebrateSpeciesParam);

	parseFile(bm, fp, fileName, groupingNode, "Allometic_Bin_Size", "li_bin", "Size (cm) of the size (length) bins", "cm", FLOAT, bm->K_num_tot_sp, TRUE,
			InitVertSpeciesZeroValuesXML, createVertebrateSpeciesParam);

	parseFile(bm, fp, fileName, groupingNode, "Allometic_Bin_Start", "li_start", "Size (cm) of smallest size bin", "cm", FLOAT, bm->K_num_tot_sp, TRUE,
			InitVertSpeciesZeroValuesXML, createVertebrateSpeciesParam);

	parseFile(bm, fp, fileName, groupingNode, "Max_Length", "li_max", "Maximum length of each harvested group (cm) - vertebrates and invertebrates", "cm", FLOAT, 1,
			TRUE, createImpactedSpeciesXMLNodes, createImpactedSpeciesParam);
}

void assessFishingSelectivityXML(MSEBoxModel *bm, FILE *fp, char *fileName, xmlDocPtr doc, xmlNodePtr rootnode) {

	xmlNodePtr groupingNode, node, lookupNode;
	groupingNode = Util_XML_Create_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Fishing_Selectivity", "Fishing selectivity information for each fishery", "",
			"");

	parseFile(bm, fp, fileName, groupingNode, "Population_Half_Length", "q_lsm", "Length half the population is selected", "", FLOAT, 1, TRUE, createFisheryXMLNodes,
			createFisheriesParam);

	parseFile(bm, fp, fileName, groupingNode, "Selectivity_Spread", "q_sigma", "Spread of the selectivity curve", "", FLOAT, 1, TRUE, createFisheryXMLNodes,
			createFisheriesParam);

	node = parseFile(bm, fp, fileName, groupingNode, "Selectivity_Option", "selcurve", "flag for selectivity curve", "", FLOAT, 1, TRUE, createFisheryXMLNodes,
			createFisheriesParam);

	//	Util_XML_Create_Node_Next_Line(fp, fileName, groupingNode, "q_lsm", "", "", FLOAT);
	//	Util_XML_Create_Node_Next_Line(fp, fileName, groupingNode, "q_sigma", "", "", FLOAT);
	//	node = Util_XML_Create_Node_Next_Line(fp, fileName, groupingNode, "selcurve", "", "", FLOAT);
	lookupNode = Util_XML_Create_Lookup_Node(node);
	Util_XML_Create_Lookup_Value_Node(lookupNode, "0", "Use constant selectivity");
	Util_XML_Create_Lookup_Value_Node(lookupNode, "1", "use logistic selectivity");
	Util_XML_Create_Lookup_Value_Node(lookupNode, "2", "use normal selectivity");
	Util_XML_Create_Lookup_Value_Node(lookupNode, "3", "use lognormal selectivity");
	Util_XML_Create_Lookup_Value_Node(lookupNode, "4", "use gamma selectivity");

	createHarvestFisheryGroupParamXML(bm, fp, fileName, groupingNode, avail_id,
			"Availabilty (acessibility of stock) of fish, per fishery", "", FLOAT);

}

//void dietInformationXML(MSEBoxModel *bm, FILE *fp, char *fileName, xmlDocPtr doc, xmlNodePtr rootnode) {
//
//	xmlNodePtr groupingNode;
//	groupingNode = Util_XML_Create_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Diet_Information", "Information about a groups diet", "", "");
//
//
//	Util_XML_Create_Node_Next_Line(fp, fileName, groupingNode, "CONid", "Vector identifying each group as a consumer (1) or non-consumer (0)", "", BOOLEAN);
//}


void detritusXML(MSEBoxModel *bm, FILE *fp, char *fileName, xmlDocPtr doc, xmlNodePtr rootnode) {

	xmlNodePtr groupingNode;
	groupingNode = Util_XML_Create_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Detritus_Input", "Detritus inputs to each zone", "", "");

	Util_XML_Create_Node_Next_Line(fp, fileName, groupingNode, "input_DLwc", "Water column DL input into each zone.", "", FLOAT);
	Util_XML_Create_Node_Next_Line(fp, fileName, groupingNode, "input_DRwc", "Water colume DR input into each zone.", "", FLOAT);
	Util_XML_Create_Node_Next_Line(fp, fileName, groupingNode, "input_DLsed", "Sediment DL input into each zone.", "", FLOAT);
	Util_XML_Create_Node_Next_Line(fp, fileName, groupingNode, "input_DRsed", "Sediment DR input into each zone.", "", FLOAT);
	//	Util_XML_Create_Node_Next_Line(fp, fileName, groupingNode, "Discard_Fate", "Proportion of discards flowing to each of the detritus pools", "", FLOAT);

	parseFile(bm, fp, fileName, groupingNode, "Discard_Fate", "Discard_Fate", "Proportion of discards flowing to each of the detritus pools", "", FLOAT, -1, TRUE,
			InitDiscardEffortXML, createDiscardFateSpeciesParam);

	parseFile(bm, fp, fileName, groupingNode, "R_max", "R_max", "PBR (Potential Biological Removals) parameter for each vertebrate and cephalopods", "", FLOAT,
			bm->K_num_tot_sp, TRUE, InitSpeciesZeroValuesXML, createVertCEPSpeciesParam);

	parseFile(bm, fp, fileName, groupingNode, "avg_inv_size", "avg_inv_size", "Average invertebrate length (mm). Zero values for vertebrates.", "mm", FLOAT,
			bm->K_num_tot_sp, TRUE, InitSpeciesZeroValuesXML, createLiveInvertsSpeciesParam);
}

void assessmentParamsXML(MSEBoxModel *bm, FILE *fp, char *fileName, xmlDocPtr doc, xmlNodePtr rootnode) {

	xmlNodePtr groupingNode, node, lookupNode;
	groupingNode = Util_XML_Create_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Assessment_Parameters", "", "", "");

	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "Assess_Tol", "Fractional convergence tolerance of minimisation", "", FLOAT, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "Assess_Btol", "Acceptable proportional buffer on convergence", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "Assess_Max_Int", "Maxiumum number of iterations of Amoeba ", "", INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "AssessNyr", "Length of longrun projections in Fref estimation", "", FLOAT, "1");

	node = parseFile(bm, fp, fileName, groupingNode, "flag_assess", "flag_assess", "Assessment parameter set-up for fished group", "", LOOKUPARRAY, bm->K_num_tot_sp,
			TRUE, createFishedSpeciesXMLNodes, createFishedSpeciesParam);

	lookupNode = Util_XML_Create_Lookup_Node(node);
	Util_XML_Create_Lookup_Value_Node(lookupNode, "0", "None");
	Util_XML_Create_Lookup_Value_Node(lookupNode, "1", "Schafer model");
	Util_XML_Create_Lookup_Value_Node(lookupNode, "2", "Adapt VPA");
	Util_XML_Create_Lookup_Value_Node(lookupNode, "3", "MSVPA");
	Util_XML_Create_Lookup_Value_Node(lookupNode, "4", "CAB");
	Util_XML_Create_Lookup_Value_Node(lookupNode, "5", "CAB mimic");
	Util_XML_Create_Lookup_Value_Node(lookupNode, "6", "qlinear regression");
	Util_XML_Create_Lookup_Value_Node(lookupNode, "7", "CPUE linear regression");

	parseFile(bm, fp, fileName, groupingNode, "assess_bootstrap", "assess_bootstrap", "", "", INTEGER, bm->K_num_tot_sp, TRUE, createFishedSpeciesXMLNodes,
			createFishedSpeciesParam);
	parseFile(bm, fp, fileName, groupingNode, "assess_nat_mort", "assess_nat_mort", "", "", FLOAT, bm->K_num_tot_sp, TRUE, createFishedSpeciesXMLNodes,
			createFishedSpeciesParam);
	parseFile(bm, fp, fileName, groupingNode, "flag_prod_model", "flag_prod_model", "", "", INTEGER, bm->K_num_tot_sp, TRUE, createFishedSpeciesXMLNodes,
			createFishedSpeciesParam);

	parseFile(bm, fp, fileName, groupingNode, "top_pcnt", "top_pcnt", "", "", INTEGER, bm->K_num_tot_sp, TRUE, createFishedSpeciesXMLNodes, createFishedSpeciesParam);
	parseFile(bm, fp, fileName, groupingNode, "bot_pcnt", "bot_pcnt", "", "", INTEGER, bm->K_num_tot_sp, TRUE, createFishedSpeciesXMLNodes, createFishedSpeciesParam);
	parseFile(bm, fp, fileName, groupingNode, "assess_datastream", "assess_datastream", "", "", INTEGER, bm->K_num_tot_sp, TRUE, createFishedSpeciesXMLNodes,
			createFishedSpeciesParam);
}

void convertAssessToXML(MSEBoxModel *bm, char *fileName, char *outputFileName) {
	xmlDocPtr doc;
	xmlNodePtr rootnode;
	FILE *fp;

	/* Init libxml */
	xmlInitParser();
	LIBXML_TEST_VERSION

	if ((fp = fopen(fileName, "rt")) == NULL) {
		quit("Cannot open assess input file. \n");
	}

	doc = xmlNewDoc((unsigned char *) "1.0");

	if (doc == NULL) {
		fprintf(stderr, "Document not created successfully. \n");
		return;
	}

	rootnode = xmlNewDocNode(doc, NULL, (const xmlChar*) "AtlantisAssess", NULL);
	xmlDocSetRootElement(doc, rootnode);

	AssessFlagXML(bm, fp, fileName, doc, rootnode);
	ErrorStructureXML(bm, fp, fileName, doc, rootnode);
	BiasedSampleXML(bm, fp, fileName, doc, rootnode);
	ErrorVarianceXML(bm, fp, fileName, doc, rootnode);
	VertParamsXML(bm, fp, fileName, doc, rootnode);
	assessFishingSelectivityXML(bm, fp, fileName, doc, rootnode);
	//dietInformationXML(bm, fp, fileName, doc, rootnode);
	detritusXML(bm, fp, fileName, doc, rootnode);
	assessmentParamsXML(bm, fp, fileName, doc, rootnode);

	/* Save to the output file */
	xmlSaveFile(outputFileName, doc);
	xmlFreeDoc(doc);
	fclose(fp);

	/* Shutdown libxml */
	xmlCleanupParser();

	return;
}

