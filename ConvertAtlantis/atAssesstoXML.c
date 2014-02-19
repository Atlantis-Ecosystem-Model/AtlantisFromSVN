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
#include "convertXML.h"

char *habitatStrings[] =
	{ "WC", "SED" };




void createVertebrateSpeciesParam(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *str, char *valueStr) {

	int speciesIndex;
	char *varstr;
	char seps[] = " ";

	/* Now find the node for each group and use the appropriate value in the list */
	for (speciesIndex = 0; speciesIndex < bm->K_num_tot_sp; speciesIndex++) {


		if (speciesIndex == 0)
			varstr = strtok(valueStr, seps);
		else
			varstr = strtok(NULL, seps);

		if (varstr == NULL) {
			quit("ERROR: Parameter %s is not the required length in file %s. A value is required for each group.\n", str, fileName);
		}

		if (FunctGroupArray[speciesIndex].isVertebrate == TRUE) {
			/* get the species node */
			Util_XML_Set_Node_Value(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[speciesIndex].groupCode, varstr);
		}
	}
}


void createVertCEPSpeciesParam(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *str, char *valueStr) {
	int speciesIndex;
	char *varstr;
	char seps[] = " ";

	/* Now find the node for each group and use the appropriate value in the list */
	for (speciesIndex = 0; speciesIndex < bm->K_num_tot_sp; speciesIndex++) {

		if (speciesIndex == 0)
			varstr = strtok(valueStr, seps);
		else
			varstr = strtok(NULL, seps);

		if(varstr == NULL){
			quit("createVertCEPSpeciesParam: Cannot find a value for %s in attribute %s\n", FunctGroupArray[speciesIndex].groupCode, str);
		}

		if (FunctGroupArray[speciesIndex].isVertebrate || FunctGroupArray[speciesIndex].groupType == CEP) {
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

	/* Now find the node for each group and use the appropriate value in the list */
	for (speciesIndex = 0; speciesIndex < bm->K_num_tot_sp; speciesIndex++) {

		if (speciesIndex == 0)
			varstr = strtok(valueStr, seps);
		else
			varstr = strtok(NULL, seps);

		if(varstr == NULL){
			quit("Parse Assessment File: Cannot find a value for %s in the %s array in file %s.\n", FunctGroupArray[speciesIndex].groupCode,
					str, fileName);
		}

		if (FunctGroupArray[speciesIndex].isVertebrate == FALSE && FunctGroupArray[speciesIndex].isDetritus == FALSE) {
			/* get the species node */
			Util_XML_Set_Node_Value(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[speciesIndex].groupCode, varstr);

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
	char *varstr, *ptr;
	char seps[] = " ";
	xmlNodePtr attributeGroupNode;

	/* get the functional group name */
	char tempStr[STRLEN];

	strcpy(tempStr, str);
	ptr = tempStr + strlen("Discard_Fate_");

	speciesIndex = Util_Get_FG_Index(bm, ptr);
	if(speciesIndex == -1){
		quit("Species string %s not recognised in file %s parameter %s\n", ptr, fileName, str);
	}

	attributeGroupNode = Util_XML_Get_Node(ATLANTIS_GROUP_ATTRIBUTE, parent, ptr);
	if (attributeGroupNode == NULL)
		quit("createDiscardFateSpeciesParam -%s attribute group not found.\n", ptr);

	for (stage = 0; stage <= SED; stage++) {
		if (stage == 0)
			varstr = strtok(valueStr, seps);
		else
			varstr = strtok(NULL, seps);

		Util_XML_Set_Node_Value(ATLANTIS_ATTRIBUTE, attributeGroupNode, habitatStrings[stage], varstr);

	}
}

void AssessFlagXML(MSEBoxModel *bm, FILE *fp, char *fileName, xmlDocPtr doc, xmlNodePtr rootnode) {

	xmlNodePtr groupingNode, node, lookupNode;
	groupingNode = Util_XML_Create_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Assess_Run_Params", "Run parameters", "", "");

	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "tassessstart", "Assesment start day", "d", XML_TYPE_FLOAT, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "tassessinc", "Basic assessment increment - Collect data every x days", "d", XML_TYPE_FLOAT, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "teatassessinc", "Collect diet information every x number of timesteps", "d", XML_TYPE_FLOAT, "1");

	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "tClassicalAssessStart", "Time that classical assessment model starts", "d", XML_TYPE_FLOAT, "1");

	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "flaggen", "Whether to generate random numbers (1) or read them in (0)", "", XML_TYPE_BOOLEAN,"1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "flagpatchy", "Whether want patchy temporal sampling (1) or monitoring at a regular frequency (0)", "", XML_TYPE_BOOLEAN,"1");
	Util_XML_Parse_Create_Node(
			fp, fileName,
			groupingNode,
			"flagcont",
			"Whether want to have within year continuous sampling (1) or vertebrate surveys only annual (0) even if physical properties collected more frequently",
			"", XML_TYPE_BOOLEAN,"1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "flagareacorrect",
			"hether to average sampling totals over space and time (1) or just number of sampling trips in the year (0) ", "", XML_TYPE_BOOLEAN,"1");

	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "minfreq", "Minimum frequency of sampling", "d", XML_TYPE_FLOAT, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "maxfreq", "Maximum frequency of sampling", "d", XML_TYPE_FLOAT, "1");

	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "flagecosysassess", "Whether assessing ecosystem as well as specific species", "", XML_TYPE_BOOLEAN,"1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "flagobsdata", "Whether using on board observers to collect catch information (for size distributions of catch etc)", "",
			XML_TYPE_BOOLEAN, "1");

	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "nfzones", "Number of fishing zones", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "nsbox_i", "MNumber of sampling boxes (intensive sampling - or only sampling if only one design used)", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "nsbox_o", "Number of sampling boxes (less intensive sampling)", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "crit_depth", "Depth defining inshore-offshore split", "m", XML_TYPE_FLOAT, "1");

	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "K_num_tot_assess",
			"Total number of biological groups in the assessment model (juveniles and adults handled separately for vertebrates)", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "K_num_live", "Total number of living groups in the model (flora and fauna)", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "K_num_eweinvert", "Total number of invertebrate groups considered in the network calculations", "", XML_TYPE_INTEGER, "1");
	//Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "K_num_charis", "Total number of charismatic groups in the model (birds and mammals)", "", XML_TYPE_INTEGER, "1");

	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "K_num_sampleage", "Total number of separate age classes sampled per group by the sampling model", "", XML_TYPE_INTEGER, "1");
	//Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "K_num_prod", "Total number of invertebrates production info is collected for (including flora)", "", XML_TYPE_INTEGER, "1");
	//Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "K_num_eat", "Total number of invertebrates consumption info is collected for (including flora)", "", XML_TYPE_INTEGER, "1");
	//Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "K_num_invfished", "Total number of invertebrate groups impacted by fishing (including flora)", "", XML_TYPE_INTEGER, "1");

	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "maxage", "Maximum number of age classes tracked per group in the sampling model's agelengthkey", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "K_num_stomaches", "Maximum number of stomaches sampled", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "K_num_size", "Maximum number of size classes tracked per group in the sampling model's agelengthkey", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "K_num_pelbin", "Number of bins used in the pelagic biomass size spectra analysis", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "K_num_sedbin", "Number of bins used in the benthic biomass size spectra analysis", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "K_num_abcbin", "Number of bins used in the abundance-biomass curve analysis", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "K_num_trophbin", "Number of bins used in the trophic spectra curve analysis", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "maxTL", "Maxium number of trophic levels considered in Lindeman network analysis", "", XML_TYPE_INTEGER, "1");

	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "samplediet", "Flag indicating whether sampled diets are output: 0 = no, 1 = yes", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "ageout", "Flag indicating whether sampled age structures are output: 0 = no, 1 = yes", "", XML_TYPE_INTEGER, "1");

	Util_XML_Create_Node_Next_Line(fp, fileName, groupingNode, "zones", "Zone each box belongs to", "", XML_TYPE_INTEGER);
	Util_XML_Create_Node_Next_Line(fp, fileName, groupingNode, "sites_intense", "Identity of each of the intensive sampling boxes (or only set if using one design only)", "",
			XML_TYPE_INTEGER);
	Util_XML_Create_Node_Next_Line(fp, fileName, groupingNode, "sites_other", "Identity of the other sites", "", XML_TYPE_INTEGER);

	node = Util_XML_Create_Node_Next_Line(fp, fileName, groupingNode, "InOffshore", "Zone each box belongs to (1=inshore, 0 = offshore)", "", XML_TYPE_INTEGER);
	lookupNode = Util_XML_Create_Lookup_Node(node);
	Util_XML_Create_Lookup_Value_Node(lookupNode, "0", "Offshore");
	Util_XML_Create_Lookup_Value_Node(lookupNode, "1", "Inshore");

	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "phys_samplingsize", "Number of times the physical properties are sampled in the assessment module.", "", XML_TYPE_INTEGER, "1");
}

void ErrorStructureXML(MSEBoxModel *bm, FILE *fp, char *fileName, xmlDocPtr doc, xmlNodePtr rootnode) {

	xmlNodePtr groupingNode;
	groupingNode = Util_XML_Create_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Error_Structure", "Flags for setting the error structure used", "", "");

	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "flagphys", "Flag for setting error structure used for physical and processes: 0 = uniform, 1 = normal, 2 = lognormal", "",
			XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "flaginvpbiom",
			"Flag for setting error structure used for pelagic invertebrate biomass: 0 = uniform, 1 = normal, 2 = lognormal", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "flagepibiom",
			"Flag for setting error structure used for benthic epifauna invertebrate biomass: 0 = uniform, 1 = normal, 2 = lognormal", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "flaginfbiom",
			"Flag for setting error structure used for benthic infauna invertebrate biomass: 0 = uniform, 1 = normal, 2 = lognormal", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "flagdetbiom", "Flag for setting error structure used for detritus: 0 = uniform, 1 = normal, 2 = lognormal", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "flagfishbiom", "Flag for setting error structure used for detritus: 0 = uniform, 1 = normal, 2 = lognormal", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "flagverts", "Flag for setting error structure used for vertebrate info: 0 = uniform, 1 = normal, 2 = lognormal", "", XML_TYPE_INTEGER,
			"1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "flagprod", "Flag for setting error structure used for production: 0 = uniform, 1 = normal, 2 = lognormal", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "flageat", "Flag for setting error structure used for consumption: 0 = uniform, 1 = normal, 2 = lognormal", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "flagcatch", "Flag for setting error structure used for catch: 0 = uniform, 1 = normal, 2 = lognormal", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "flageffort", "Flag for setting error structure used for effort: 0 = uniform, 1 = normal,2 = lognormal", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "flagdiscrd", "Flag for setting error structure used for discard: 0 = uniform, 1 = normal, 2 = lognormal", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "flagcount", "Flag for setting error structure used for bird counts: 0 = uniform, 1 = normal, 2 = lognormal", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "flagcurve",
			"Flag for setting error structure used for selectivity curve estimate: 0 = uniform, 1 = normal, 2 = lognormal, 4 = know correct curve", "",
			XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "flagprms", "Flag for setting error structure used for selectivity curve parameters: 0 = uniform, 1 = normal, 2 = lognormal",
			"", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "flagage", "Flag for setting error structure used for aging: 0 = uniform, 1 = normal, 2 = lognormal", "", XML_TYPE_INTEGER, "1");
}

void BiasedSampleXML(MSEBoxModel *bm, FILE *fp, char *fileName, xmlDocPtr doc, xmlNodePtr rootnode) {

	xmlNodePtr groupingNode;
	groupingNode = Util_XML_Create_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Biased_Sample", "Biased sample mean as percentage of true mean", "", "");

	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgsalt", "For salinity", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgphys", "For physical properties (light, oxygen)", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgnuts", "For nutrients", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgprocs", "For processes (denitrification, nitrification) and chlorophyll a", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgphytl", "For large phytoplankton", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgphyts", "For small phytoplankton", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgzoops", "For small zooplankton", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgzoopl", "For large zooplankton", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgcep", "For cephalopods", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgpbact", "For pelagic bacteria", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgsbact", "For sediment bacteria", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avginfs", "For small infauna (meiobenthos)", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avginfl", "For large infauna (deposit feeders and infaunal carnivores)", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgepif1", "For epifauna type 1 (filter feeders and grazers)", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgepif2", "For epifauna type 2 (macrozoobenthos)", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgppben", "For benthic primary producers", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgrdet", "For refractory detritus", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgldet", "For labile detritus", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgfish", "For fish and other vertebrate biomass", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgpelpp", "For pelagic primary production", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgzoopp", "For zooplankton production", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgcepp", "For cephalopod production", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgpbactp", "For pelagic bacterial production", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgsbactp", "For sediment bacterial production", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avginfsp", "For small infauna (meiobenthos) production", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avginflp", "For large infauna (deposit feeders and infaunal carnivores) production", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgepi1p", "For epifauna type 1(filter feeder) production", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgepi2p", "For epifauna type 2 (grazers and macrozoobenthos) production", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgbenpp", "For benthic primary production", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgzoopeat", "For zooplankton consumption", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgcepeat", "For cephalopod consumption", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgpbacteat", "For pelagic bacterial consumption", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgsbacteat", "For sediment bacterial consumption", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avginfseat", "For small infauna (meiobenthos) consumption", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avginfleat", "For large infauna (deposit feeders and infaunal carnivores) consumption", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgepi1eat", "For epifauna type 1 (filter feeder) consumption", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgepi2eat", "For epifauna type 2 (grazers and macrozoobenthos) consumption", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgweight", "For vertebrate weights", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgprodn", "For vertebrate production", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgeat", "For vertebrate consumption", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgdiscrd", "For vertebrate discard rates", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgcatch", "For vertebrate total catch", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgeffort", "For vertebrate total effort", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgtdiscrd", "For vertebrate total discards", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgcount", "For counts", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgcobs", "For numbers observed in the catch", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgcurve", "For selectivity curve used", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgprms", "For parameters of selectivity curves", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_avgage", "For aging", "", XML_TYPE_INTEGER, "1");
}

void ErrorVarianceXML(MSEBoxModel *bm, FILE *fp, char *fileName, xmlDocPtr doc, xmlNodePtr rootnode) {

	xmlNodePtr groupingNode;
	groupingNode = Util_XML_Create_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Error_Variance", "Error variance (as percentage of mean)", "", "");

	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varsalt", "For salinity", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varphys", "For physical properties (light, oxygen)", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varnuts", "For nutrients", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varprocs", "For processes (denitrification, nitrification) and chlorophyll a", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varphytl", "For large phytoplankton", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varphyts", "For small phytoplankton", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varzoops", "For small zooplankton", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varzoopl", "For large zooplankton", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varcep", "For cephalopods", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varpbact", "For pelagic bacteria", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varsbact", "For sediment bacteria", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varinfs", "For small infauna (meiobenthos)", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varinfl", "For large infauna (deposit feeders and infaunal carnivores)", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varepif1", "For epifauna type 1 (filter feeders and grazers)", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varepif2", "For epifauna type 2 (macrozoobenthos)", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varppben", "For benthic primary producers", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varrdet", "For refractory detritus", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varldet", "For labile detritus", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varfish", "For fish and other vertebrate biomass", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varpelpp", "For pelagic primary production", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varzoopp", "For zooplankton production", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varcepp", "For cephalopod production", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varpbactp", "For pelagic bacterial production", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varsbactp", "For sediment bacterial production", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varinfsp", "For small infauna (meiobenthos) production", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varinflp", "For large infauna (deposit feeders and infaunal carnivores) production", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varepi1p", "For epifauna type 1 (filter feeder) production", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varepi2p", "For epifauna type 2 (grazers and macrozoobenthos) production", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varbenpp", "For benthic primary production", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varzoopeat", "For zooplankton consumption", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varcepeat", "For cephalopod consumption", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varpbacteat", "For pelagic bacterial consumption", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varsbacteat", "For sediment bacterial consumption", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varinfseat", "For small infauna (meiobenthos) consumption", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varinfleat", "For large infauna (deposit feeders and infaunal carnivores) consumption", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varepi1eat", "For epifauna type 1 (filter feeder) consumption", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varepi2eat", "For epifauna type 2 (grazers and macrozoobenthos) consumption", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varweight", "For vertebrate weights", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varprodn", "For vertebrate production", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_vareat", "For vertebrate consumption", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_vardiscrd", "For vertebrate discards", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varcatch", "For vertebrate total catch", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_vareffort", "For vertebrate total effort", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_vartdiscrd", "For vertebrate total discards", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varcount", "For counts", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varcobs", "For numbers observed in the catch", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varcurve", "For selectivity curve used", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varprms", "For parameters of selectivity curves", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "k_varage", "For aging", "", XML_TYPE_INTEGER, "1");
}

void VertParamsXML(MSEBoxModel *bm, FILE *fp, char *fileName, xmlDocPtr doc, xmlNodePtr rootnode) {

	xmlNodePtr groupingNode;
	groupingNode = Util_XML_Create_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Size_Parameters", "", "", "");

	Parse_File(bm, fp, fileName, groupingNode, "SampleSize", "samplesize", "Sample sizes for catch sub-samplings", "", XML_TYPE_INTEGER, bm->K_num_tot_sp, TRUE,
			Init_Vert_Species_Zero_ValuesXML, createVertebrateSpeciesParam);
	Parse_File(bm, fp, fileName, groupingNode, "Allometic_Coefficient", "li_a", "Coefficient of allometic length-weight relation", "", XML_TYPE_FLOAT, bm->K_num_tot_sp, TRUE,
			Init_Vert_Species_Zero_ValuesXML, createVertebrateSpeciesParam);
	Parse_File(bm, fp, fileName, groupingNode, "Allometic_Exponent", "li_b$", "Exponent in allometic length-weight relation", "", XML_TYPE_FLOAT, bm->K_num_tot_sp, TRUE,
			Init_Vert_Species_Zero_ValuesXML, createVertebrateSpeciesParam);

	Parse_File(bm, fp, fileName, groupingNode, "Allometic_Bin_Size", "li_bin", "Size (cm) of the size (length) bins", "cm", XML_TYPE_FLOAT, bm->K_num_tot_sp, TRUE,
			Init_Vert_Species_Zero_ValuesXML, createVertebrateSpeciesParam);

	Parse_File(bm, fp, fileName, groupingNode, "Allometic_Bin_Start", "li_start", "Size (cm) of smallest size bin", "cm", XML_TYPE_FLOAT, bm->K_num_tot_sp, TRUE,
			Init_Vert_Species_Zero_ValuesXML, createVertebrateSpeciesParam);

	Parse_File(bm, fp, fileName, groupingNode, "Max_Length", "li_max", "Maximum length of each harvested group (cm) - vertebrates and invertebrates", "cm", XML_TYPE_FLOAT,  bm->K_num_tot_sp,
			TRUE, Create_Impacted_Species_XMLNodes, createImpactedSpeciesParam);
}

void assessFishingSelectivityXML(MSEBoxModel *bm, FILE *fp, char *fileName, xmlDocPtr doc, xmlNodePtr rootnode) {

	xmlNodePtr groupingNode, node, lookupNode;
	groupingNode = Util_XML_Create_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Fishing_Selectivity", "Fishing selectivity information for each fishery", "",
			"");

	Parse_File(bm, fp, fileName, groupingNode, "Population_Half_Length", "q_lsm", "Length half the population is selected", "", XML_TYPE_FLOAT, bm->K_num_fisheries, TRUE, Create_Fishery_XMLNodes,
			createFisheriesParam);

	Parse_File(bm, fp, fileName, groupingNode, "Selectivity_Spread", "q_sigma", "Spread of the selectivity curve", "", XML_TYPE_FLOAT, bm->K_num_fisheries, TRUE, Create_Fishery_XMLNodes,
			createFisheriesParam);

	node = Parse_File(bm, fp, fileName, groupingNode, "Selectivity_Option", "selcurve", "flag for selectivity curve", "", XML_TYPE_FLOAT, bm->K_num_fisheries, TRUE, Create_Fishery_XMLNodes,
			createFisheriesParam);

	lookupNode = Util_XML_Create_Lookup_Node(node);
	Util_XML_Create_Lookup_Value_Node(lookupNode, "0", "Use constant selectivity");
	Util_XML_Create_Lookup_Value_Node(lookupNode, "1", "use logistic selectivity");
	Util_XML_Create_Lookup_Value_Node(lookupNode, "2", "use normal selectivity");
	Util_XML_Create_Lookup_Value_Node(lookupNode, "3", "use lognormal selectivity");
	Util_XML_Create_Lookup_Value_Node(lookupNode, "4", "use gamma selectivity");

	Create_Harvest_Fishery_Group_ParamXML(bm, fp, fileName, groupingNode, avail_id,
			"Availabilty (acessibility of stock) of fish, per fishery", "", XML_TYPE_FLOAT);

}

void detritusXML(MSEBoxModel *bm, FILE *fp, char *fileName, xmlDocPtr doc, xmlNodePtr rootnode) {

	xmlNodePtr groupingNode;
	groupingNode = Util_XML_Create_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Detritus_Input", "Detritus inputs to each zone", "", "");

	Util_XML_Create_Node_Next_Line(fp, fileName, groupingNode, "input_DLwc", "Water column DL input into each zone.", "", XML_TYPE_FLOAT);
	Util_XML_Create_Node_Next_Line(fp, fileName, groupingNode, "input_DRwc", "Water colume DR input into each zone.", "", XML_TYPE_FLOAT);
	Util_XML_Create_Node_Next_Line(fp, fileName, groupingNode, "input_DLsed", "Sediment DL input into each zone.", "", XML_TYPE_FLOAT);
	Util_XML_Create_Node_Next_Line(fp, fileName, groupingNode, "input_DRsed", "Sediment DR input into each zone.", "", XML_TYPE_FLOAT);

	Parse_File(bm, fp, fileName, groupingNode, "Discard_Fate", "Discard_Fate", "Proportion of discards flowing to each of the detritus pools", "", XML_TYPE_FLOAT, -1, TRUE,
			InitDiscardEffortXML, createDiscardFateSpeciesParam);

	Parse_File(bm, fp, fileName, groupingNode, "R_max", "R_max", "PBR (Potential Biological Removals) parameter for each vertebrate and cephalopods", "", XML_TYPE_FLOAT,
			bm->K_num_tot_sp, TRUE, Init_Species_Zero_ValuesXML, createVertCEPSpeciesParam);

	Parse_File(bm, fp, fileName, groupingNode, "avg_inv_size", "avg_inv_size", "Average invertebrate length (mm). Zero values for vertebrates.", "mm", XML_TYPE_FLOAT,
			bm->K_num_tot_sp, TRUE, Init_Species_Zero_ValuesXML, createLiveInvertsSpeciesParam);
}

void TierAssessmentXML(MSEBoxModel *bm, FILE *fp, char *fileName, xmlDocPtr doc, xmlNodePtr rootnode) {
	xmlNodePtr groupingNode, childGroupingNode;

	if (bm->useRBCTiers == FALSE)
		return;

	groupingNode = Util_XML_Create_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Tier_Assessment", "Tier Assessment Parameters", "", "");

	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "UseSS", "Flag indicating whether using SS for Tier 1 (1) or if using perfect info + error (0)", "",
			XML_TYPE_BOOLEAN, "0");

	childGroupingNode = Util_XML_Create_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "Seeds", "Seeds", "", "");

	Util_XML_Parse_Create_Node(fp, fileName, childGroupingNode, "Iseedz",
			"Seed for operating model selectivity. Set to 0 if want new random no stream for each run", "", XML_TYPE_FLOAT, "0");
	Util_XML_Parse_Create_Node(fp, fileName, childGroupingNode, "Iseedx", "Seed for sigmaRs", "", XML_TYPE_FLOAT, "0");
	Util_XML_Parse_Create_Node(fp, fileName, childGroupingNode, "Iseedy", "Seed for fake Tier 1", "", XML_TYPE_FLOAT, "0");

	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "CPUEmult", "CPUE change multiplier", "", XML_TYPE_FLOAT, "0");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "num_avg_year", "Number of years over which to average prop of catch", "", XML_TYPE_FLOAT, "0");

	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "Tier1_cv", "Tier 1 CV", "", XML_TYPE_FLOAT, "0");

	// Tier 3 rule parameters
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "tier3RuleA", "tier3RuleA", "", XML_TYPE_FLOAT, "0");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "tier3RuleB", "tier3RuleB", "", XML_TYPE_FLOAT, "0");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "tier3RuleC", "tier3RuleC", "", XML_TYPE_FLOAT, "0");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "tier3RuleD", "tier3RuleD", "", XML_TYPE_FLOAT, "0");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "tier3RuleE", "tier3RuleE", "", XML_TYPE_FLOAT, "0");

	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "RBC_TACchange_min", "RBC_TACchange_min", "", XML_TYPE_FLOAT, "0");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "Use_TAC_mult", "Use_TAC_mult", "", XML_TYPE_BOOLEAN, "0");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "Num_Sexes", "Number of sexes in the model.", "", XML_TYPE_BOOLEAN, "0");

	Parse_File(bm, fp, fileName, groupingNode, "DiscardCV", "^discard_cv_", "Discard cv by fleet", "", XML_TYPE_FLOATARRAY, bm->K_num_fisheries, TRUE,
			Init_Species_Zero_ValuesXML, Species_Last_XMLFunction);

	childGroupingNode = Util_XML_Create_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, groupingNode, "CPUE", "CPUE", "", "");
	Parse_File(bm, fp, fileName, childGroupingNode, "CPUECV", "^cpue_cv_", "CPUE cv by fleet", "", XML_TYPE_FLOATARRAY, bm->K_num_fisheries, TRUE,
			Init_Species_Zero_ValuesXML, Species_Last_XMLFunction);

	Parse_File(bm, fp, fileName, childGroupingNode, "CPUEqmu", "^cpue_qmu_", "CPUE average catchability by fleet", "", XML_TYPE_FLOATARRAY, bm->K_num_fisheries,
			TRUE, Init_Species_Zero_ValuesXML, Species_Last_XMLFunction);

	Parse_File(bm, fp, fileName, childGroupingNode, "CPUEpow", "^cpue_pow_", "CPUE power catchability by fleet", "", XML_TYPE_FLOATARRAY, bm->K_num_fisheries,
			TRUE, Init_Species_Zero_ValuesXML, Species_Last_XMLFunction);

	Parse_File(bm, fp, fileName, childGroupingNode, "CPUEvar", "^cpue_var_", "CPUE variance catchability by fleet", "", XML_TYPE_FLOATARRAY,
			bm->K_num_fisheries, TRUE, Init_Species_Zero_ValuesXML, Species_Last_XMLFunction);

	Parse_File(bm, fp, fileName, childGroupingNode, "CPUEcorr", "^cpue_corr_", "CPUE correlation catchability by fleet", "", XML_TYPE_FLOATARRAY,
			bm->K_num_fisheries, TRUE, Init_Species_Zero_ValuesXML, Species_Last_XMLFunction);

	Parse_File(bm, fp, fileName, groupingNode, "Aging_Error", "^aging_error_", "Aging error", "", XML_TYPE_FLOATARRAY, bm->maxage, TRUE,
			Init_Species_Zero_ValuesXML, Species_Last_XMLFunction);

	Create_RBC_Species_ParamXML(bm, fileName, fp, groupingNode, MG_offset_id,
			"Harvest strategy tier for RBC setting (only >0 if dynamically setting TACs). \n0 = whinging harvest strategy, 1-4 = tier 1-4, tier 5 = ecological indicator based",
			"", XML_TYPE_INTEGER, "0");

	/*
	// assessment specifications
	//NumCPUE_id,       // number of generated CPUEs
	//NumLenF_id,       // number of generated length compositions
	//NumAgeF_id,       // number of generated age compositions
	//SB0_weighted_id,  // pre-fishery spawning biomass weighted by catch in regions
	DiscType_id,        // type of discards 1 = biomass, 2 = fraction

	//MaxH_id,            // maximum exploitation rate
	//Tier1_cv_id,        // CV to use on true depletion if not using SS
	Growthage_L1_id,    // growth age for L1 for SS control file
	Growthage_L2_id,    // growth age for L2 for SS control file
	MinCatch_id,        // catch if RBC = 0
	TACinitial_id,      // TAC in final historic year
	Tier4_Cmaxmult_id,  // proportion CPUEmax is above CPUEtarg

	// reference levels for new Tier 4 rule
	CPUElim_id,
	Cmax_id,
	CPUEtarg_id,
	CPUEav_id,

	CPUEfleet_id,    // fleet used for CPUE in Tier 4 rule

	Avlen_id,           // avlen calculated for Tier 5 avlen method
	BcurrSP_id,         // Bcurr calculated by SP model
	PropAvlen_id,       // proportion of catch > reference length for avlen method
	Maturity_Inflect_id,   //  maturity inflection for SS control file
	Maturity_Slope_id,     //  maturity slope for SS control file
	Tier_id,         // tier specification
	Tier3_Fcalc_id,  // type of tier3 F calc 1 = catch-curve, 2=ASPM , 3 = true F
	Tier3_mult_id,   // catch multiplier in tier 3 rule
	Tier3_rule_id,   // version of Tier 3 rule to use : 1=original , 2=Neil's
	Tier3_time_id,   // time period for calc Ccurr : 1=4 years, 2=no ages selected
	Tier3_maxage_id, // maximum age for Tier 3
	T1_steep_phase_id,  // = n if want T1 to estimate steepness in phase n, else -n
	Tier3_M_id,         // M input for tier 3
	Tier3_S25_id,       // length at 25% selectivity by fleet - input for tier 3
	Tier3_S50_id,       // length at 50% selectivity by fleet - input for tier 3
	Tier3_S95_id,       // length at 95% selectivity by fleet - calculated from S25 and S50
	Tier3_F_id,         // starting estimate of F for tier 3
	Tier3_h_id,         // steepness input for Tier 3
	Tier3_a_id,         // a of length-wt relationship, input for Tier 3
	Tier3_b_id,         // b of length-wt relationship, input for Tier 3
	Tier3_matlen_id,    // knife-edge length at maturity, input for Tier 3
	Tier3_maxF_id,      // max F to use in Fref calcs (2 for flathead, 4 for whiting)
	Tier4_type_id,      // 1= original Tier 4, 2= new Tier 4
	Tier4_avtime_id,    // time period for calc Ccurr : 1 = 4 years, 2 = same as years for CPUE target
	Tier4_CPUEyrmin_id, // year in which to start averaging CPUE target
	Tier4_CPUEyrmax_id, // no years over which to calc CPUE target
	Tier4_m_id,         // average CPUE over last m years
	Tier4_alpha_id,     // alpha value for use in Tier 4 calculations
	Tier5_length_id,    // ref. length of full selection  for avlen method
	Tier5_S50_id,       // length of knife-edge sel (50% sel) for avlen method
	Tier5_cv_id,        // cv of length-at-age used in Avlen assessment
	//Tier5_type_id,      // 1= Surplus production, 2= av length - replaced by tiertype
	Tier5_flt_id,       // which fleet's CPUE to use in SP model
	Tier5_reg_id,       // which region's CPUE to use in SP model
	Tier5_p_id,         // asymmetry parameter for surplus production model
	Nfint_id,           // no of Fs to do YPR
	PostRule_id,        // use post-assessment rule 1 or 2 or not
	MinCyr_id, MaxCyr_id, // years over which to calculate catch average
	Ncage_id,           // actual number of years catch-at-age in CCsel (used to pass info to EquilF_Funk)

	//Init_S50_id,      // global used to pass information to minimisation routine in Tier 3 calculations
	CPUEmult_id,        // CPUE change multiplier in post-assess rule - TODO make sure used
	MaxChange_id,       // maximum change of TAC allowed from post-assess rule - TODO make sure used
	F20_id,             // F20 calculated for Tier 3 rule
	F40_id,             // F40 calculated for Tier 3 rule
	F48_id,             // F48 calculated for Tier 3 rule
	//F20_phd_id,
	//F40_phd_id,
	//F48_phd_id,

	// evaluation
	assess_sigma_id,

	// estimated values at each assessment
	RBCest_id,
	RBC_old_id,
	EstB0_id,
	EstBcurr_id,
	EstDepletion_id,

	// TAC after various rules applied
	TACest_id,
	TAC_old_id,
	TACdisc_id,
	TACpost_id,

	//  for tier 4 log file
	est_discard_rate_id,
	Cmult_id,
	CCcur_id,
	Fcurr_id,
	True_F_id,
	True_F48_id,
	MaxConvergCrit_id,  // maximum convergence criterion
	SigmaTAC_id,        // over-dispersion in TAC allocation
	AssessFail_id,      // flag if assessment fails
	Hsteep_id,	     // recruitment steepness
	Agesel_Pattern_id,  // age selectivity pattern (for SS control file)
	AgeSel25_id,     // age at 25%  selectivity
	AgeSel50_id,     // age at 50%  selectivity
	AgeSel95_id,     // age at 95 % selectivity
	AssessFreq_id,   // perform an assessment every AssessFreq years
	CCsel_years_id,  // number of years of catch-at-age data to use in CCsel method
	MG_offset_id,    // mortality-growth parameter offset option
	RecDevBack_id,   // number of years back from current for estimating rec devs (age of recruit)
	Regime_shift_assess_id,   // =1 if want to use regime shift in tier 1 assess, else 0

	// size parameters
	Nsex_samp_id,   // =1 if want to combine sexes in age and length samples
	MaxAge_id,		// maximum age
	Nypast_id,		// number of historic years
	Nyfuture_id,    // number of future years
	Nyears_id,      // total number of years
	MaxYr_id,       // last year (history + future projection)
	Nlen_id,        // number of length bins
	Lbin_id,        // size of length bin (cm)

	// SS3 Biological parameters
	LAdirect_id,    // flag showing whether length at age input directly (1) or not (0)
	SLAdirect_id,   // flag showing if std dev of length at age input directly (1) or not (0)
	WAdirect_id,     // flag showing if weight at age input directly (1) or not (0)

	// recruitment parameters
	RecDevStdev_id,    // std dev of historic rec devs
	SigmaR1_id,        // std dev recruitment 1 in past
	SigmaR2_id,        // std dev recruitment 2
	SigmaR_future_id,  // sigmaR for future rec
	PSigmaR1_id,       // probability of normal recruitment
	Regime_year_id,    // start year for regime shift
	RecDevMinYr_id,    // first year of rec devs
	RecDevMaxYr_id,    // last year of rec devs
	RecDevFlag_id,      // flag indicating whether historic rec devs read in (1) or not (0)
	*/


}

void assessmentParamsXML(MSEBoxModel *bm, FILE *fp, char *fileName, xmlDocPtr doc, xmlNodePtr rootnode) {

	xmlNodePtr groupingNode, node, lookupNode;
	groupingNode = Util_XML_Create_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Assessment_Parameters", "", "", "");

	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "Assess_Tol", "Fractional convergence tolerance of minimisation", "", XML_TYPE_FLOAT, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "Assess_Btol", "Acceptable proportional buffer on convergence", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "Assess_Max_Int", "Maxiumum number of iterations of Amoeba ", "", XML_TYPE_INTEGER, "1");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "AssessNyr", "Length of longrun projections in Fref estimation", "", XML_TYPE_FLOAT, "1");

	node = Parse_File(bm, fp, fileName, groupingNode, "flag_assess", "flag_assess", "Assessment parameter set-up for fished group", "", XML_TYPE_LOOKUPARRAY, bm->K_num_tot_sp,
			TRUE, Create_Fished_Species_XMLNodes, createFishedSpeciesParam);

	lookupNode = Util_XML_Create_Lookup_Node(node);
	Util_XML_Create_Lookup_Value_Node(lookupNode, "0", "None");
	Util_XML_Create_Lookup_Value_Node(lookupNode, "1", "Schafer model");
	Util_XML_Create_Lookup_Value_Node(lookupNode, "2", "Adapt VPA");
	Util_XML_Create_Lookup_Value_Node(lookupNode, "3", "MSVPA");
	Util_XML_Create_Lookup_Value_Node(lookupNode, "4", "CAB");
	Util_XML_Create_Lookup_Value_Node(lookupNode, "5", "CAB mimic");
	Util_XML_Create_Lookup_Value_Node(lookupNode, "6", "qlinear regression");
	Util_XML_Create_Lookup_Value_Node(lookupNode, "7", "CPUE linear regression");

	Parse_File(bm, fp, fileName, groupingNode, "assess_bootstrap", "assess_bootstrap", "", "", XML_TYPE_INTEGER, bm->K_num_tot_sp, TRUE, Create_Fished_Species_XMLNodes,
			createFishedSpeciesParam);
	Parse_File(bm, fp, fileName, groupingNode, "assess_nat_mort", "assess_nat_mort", "", "", XML_TYPE_FLOAT, bm->K_num_tot_sp, TRUE, Create_Fished_Species_XMLNodes,
			createFishedSpeciesParam);
	Parse_File(bm, fp, fileName, groupingNode, "flag_prod_model", "flag_prod_model", "", "", XML_TYPE_INTEGER, bm->K_num_tot_sp, TRUE, Create_Fished_Species_XMLNodes,
			createFishedSpeciesParam);

	Parse_File(bm, fp, fileName, groupingNode, "top_pcnt", "top_pcnt", "", "", XML_TYPE_INTEGER, bm->K_num_tot_sp, TRUE, Create_Fished_Species_XMLNodes, createFishedSpeciesParam);
	Parse_File(bm, fp, fileName, groupingNode, "bot_pcnt", "bot_pcnt", "", "", XML_TYPE_INTEGER, bm->K_num_tot_sp, TRUE, Create_Fished_Species_XMLNodes, createFishedSpeciesParam);
	
	Parse_File(bm, fp, fileName, groupingNode, "assess_datastream", "assess_datastream", "", "", XML_TYPE_INTEGER, bm->K_num_tot_sp, TRUE, Create_Fished_Species_XMLNodes,
			createFishedSpeciesParam);
}

void Convert_Assess_To_XML(MSEBoxModel *bm, char *fileName, char *outputFileName) {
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

	TierAssessmentXML(bm, fp, fileName, doc, rootnode);

	/* Save to the output file */
	xmlSaveFormatFile(outputFileName, doc, 1);
	xmlFreeDoc(doc);
	fclose(fp);

	/* Shutdown libxml */
	xmlCleanupParser();

	return;
}

