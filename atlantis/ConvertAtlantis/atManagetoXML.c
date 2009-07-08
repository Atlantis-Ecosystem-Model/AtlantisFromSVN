/**

 \file
 \brief This file contains functions to convert the manage prm file to the manage.XML file. Only the management paremeters will be pulled
	 into the new XML file.



	There are a number of different types of input data:

		1. Flags for each fishery - these are stored in bm->FISHERYprms
		2. Flags for species - these are stored in the FunctGroupArray speciesParams arrays.
		3. Flags for species in each fishery - these are stored in bm->SP_FISHERYprms.

 Changes:


 */
/*  Open library routines */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdarg.h>
#include <math.h>
#include <ctype.h>
#include <malloc.h>
#include <assert.h>
#include <netcdf.h>
#include <sjwlib.h>
#include <atlantisboxmodel.h>
#include <atlantisutil.h>
#include <atHarvestLib.h>
#include "convertXML.h"
#include <libxml/xmlmemory.h>
#include <libxml/parser.h>
#include <libxml/xpath.h>

static regmatch_t pmatch[32];

extern int readXMLArray(xmlDocPtr doc, char *xpath, int doQuit, FPTYPE **values, int size, int entry_type);


/**
 *	\brief Create the XML structure to hold the vertebrate seasonal distribution data.
 */
void InitFisherySeasonalDistXML(MSEBoxModel *bm, xmlNodePtr parent) {

	xmlNodePtr fisheryNode;
	int fisheryIndex;
	int season;
	char str[100];

	/* Create a node for each fishery*/
	for(fisheryIndex = 0; fisheryIndex < bm->K_num_fisheries; fisheryIndex++){
		fisheryNode = createAtlantisXMLNode(ATLANTIS_FISHERY_ATTRIBUTE, parent, FisheryArray[fisheryIndex].fisheryCode, "", "", "");

		for (season = 1; season <= 4; season++) {
			sprintf(str, "season%d", season);
			createAtlantisXMLNode(ATLANTIS_TEMPORAL_ATTRIBUTE, fisheryNode, str, "", "", "");

		}
	}
}

/**
 *	\brief Create the XML structure to hold the bi-monthly TAC values.
 */
void InitBiMonthlyTACXML(MSEBoxModel *bm, xmlNodePtr parent) {

	xmlNodePtr speciesNode;
	int speciesIndex;
	int region;
	char str[100];

	/* Create a node for each impacted functional group */
	for(speciesIndex = 0; speciesIndex < bm->K_num_tot_sp; speciesIndex++){
		if(FunctGroupArray[speciesIndex].isImpacted == TRUE){
			speciesNode = createAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[speciesIndex].groupCode, "", "", "");
			for(region = 1; region < totalreg_id + 1; region++){
				sprintf(str, "region%d", region);
				createAtlantisXMLNode(ATLANTIS_ATTRIBUTE, speciesNode, str, "", "", "");
			}
		}
	}
}
void BiMonthlyXML(MSEBoxModel *bm, xmlNodePtr parent, char *str, char *valueStr) {

	char groupStr[MAX_GROUPCODE_LENGTH];
	char *indexStr;
	int index;
	int speciesIndex;
	xmlNodePtr speciesNode;
	char regionStr[100];

	indexStr = str + strlen("BiTAC_Reg");
	strcpy(groupStr, strstr(indexStr, "_") + 1);
	*(strstr(indexStr, "_")) = '\0';

	index = atoi(indexStr);

	/* get the fisheryIndex */
	speciesIndex = getFunctionalGroupIndex(bm, groupStr);

	if (index < 0)
		quit("FBoMonthlyXML - Failed to get the index value %s\n", indexStr);

	speciesNode = getOrCreateAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[speciesIndex].groupCode);
	sprintf(regionStr, "region%d", index);
	setAtlantisXMLNodeValue(ATLANTIS_ATTRIBUTE, speciesNode, regionStr, valueStr);
}


void RegionalTACXML(MSEBoxModel *bm, xmlNodePtr parent, char *str, char *valueStr) {

	char *groupStr;
	int speciesIndex;

	groupStr = str + strlen("RegTAC_");
	/* get the fisheryIndex */
	speciesIndex = getFunctionalGroupIndex(bm, groupStr);
	setAtlantisXMLNodeValue(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[speciesIndex].groupCode, valueStr);
}



void FisheriesVerticalEffortDistXML(MSEBoxModel *bm, xmlNodePtr parent, char *str, char *valueStr) {

	FisheriesNodeXML(bm, parent, str, valueStr,"Effort_vdistrib");
}
void FisheriesEffortChangePulseXML(MSEBoxModel *bm, xmlNodePtr parent, char *str, char *valueStr) {

	FisheriesNodeXML(bm, parent, str, valueStr,"flagpulse");
}


void FisheriesEffortDistributionXML(MSEBoxModel *bm, xmlNodePtr parent, char *str, char *valueStr) {

	char *fisheryStr;
	int index;
	int fisheryIndex;
	xmlNodePtr fisheryNode;
	char stockStr[100];

	fisheryStr = str + strlen("Effort_hdistrib");

	index = atoi(fisheryStr + strlen(fisheryStr) - 1);

	/* get the fisheryIndex */
	*(fisheryStr + strlen(fisheryStr) - 1) = '\0';
	fisheryIndex = getFisheryIndex(bm, fisheryStr);

	if (index < 0)
		quit("FisheriesEffortDistributionXML - Failed to get the index value %s\n", fisheryStr);

	fisheryNode = getOrCreateAtlantisXMLNode(ATLANTIS_FISHERY_ATTRIBUTE, parent, FisheryArray[fisheryIndex].fisheryCode);
	sprintf(stockStr, "season%d", index);
	setAtlantisXMLNodeValue(ATLANTIS_TEMPORAL_ATTRIBUTE, fisheryNode, stockStr, valueStr);
}



/**
 *	\brief Create the XML structure to hold the vertebrate seasonal distribution data.
 */
void InitPortChangeXML(MSEBoxModel *bm, xmlNodePtr parent) {

	int index;
	char str[100];


	/* create a node for each port */
	for(index = 1; index < bm->K_num_ports + 1; index++){
		sprintf(str, "port%d", index);
		createAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, str, "", "", "");
	}
}


void PortChangeXML(MSEBoxModel *bm, xmlNodePtr parent, char *str, char *valueStr) {

	char *indexStr;
	int index;
	char portStr[100];

	/* Get the pointer to the last instance of '_' */
	while (strchr(str, '_') != NULL) {
		str = strchr(str, '_');
		str++;
	}
	indexStr = str + strlen("Port");
	index = atoi(indexStr);

	sprintf(portStr, "port%d", index);
	setAtlantisXMLNodeValue(ATLANTIS_ATTRIBUTE, parent, portStr, valueStr);
}




void ManamentFlagTimeXML(MSEBoxModel *bm, FILE *fp, xmlDocPtr doc, xmlNodePtr rootnode) {

	xmlNodePtr groupingNode;
	groupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, rootnode, "Managment_Flags", "Management Flags", "", "");

	createNode(fp, groupingNode, "flagfinfish", "1=finfish fisheries active, 0=off", "");
	createNode(fp, groupingNode, "flagincidmort", "1=fisheries cause incidental mortality (take bycatch), 0=off ", "");

	createNode(fp, groupingNode, "flaghighgrading","1=high grading, 0=no high grading", "");
	createNode(fp, groupingNode, "flagmarketdiscard", "1=market-based discarding, 0=not on","");

	createNode(fp, groupingNode, "flagendangered", "1=endangered group status effect effort allocation, 0=off", "");
	createNode(fp, groupingNode, "flagmpa", " 0=no mpa for any group, 1=mpas for at least one group", "");
	createNode(fp, groupingNode, "flaginfringe", "0=no infringement, 1=infringement of mpas", "");
	createNode(fp, groupingNode, "flagdisplace", "1=effort displacement due to low CPUE or MPA present, 0=off", "");
	createNode(fp, groupingNode, "flagbuffereffort", "1=effort buffering on for dynamic fleet model, 0 = off", "");
	createNode(fp, groupingNode, "flagchangeeffort", "1=fishing pressure changes with time, 0=remains constant", "");
	createNode(fp, groupingNode, "flagchangediscrd", "1=discarding practices change with time, 0=remain constant", "");
	createNode(fp, groupingNode, "flagchangesel", "1=selectivity changes with time, 0=remains constant", "");
	createNode(fp, groupingNode, "flagchangeF", "1=F mortality rate forcing changes, 0=F not used or remains constant", "");
	createNode(fp, groupingNode, "flagchangeq", "1=catchability changes with time, 0=remains constant", "");
	createNode(fp, groupingNode, "flagchangep", "1=fisheries spatial coverage changes with time, 0=remains constant", "");
	createNode(fp, groupingNode, "flagchangeswept", "1=fisheries gear swept area changes with time, 0=remains constant", "");
	createNode(fp, groupingNode, "flagchangecap", "1=effort cap on and changes through time, 0=off or remain constant", "");
	createNode(fp, groupingNode, "flagnewport", "1=new fishing ports may open, 0=only use inital ports", "");
	createNode(fp, groupingNode, "flagchangepop", "1=human population size changes, 0=remains constant", "");
	createNode(fp, groupingNode, "flagreinitpop", "0=virgin biomass calc day 0, 1=calc on user specified day", "");
	createNode(fp, groupingNode, "pseudo_assess", "1=use pseudo assessment not assessment library code", "");

	createNode(fp, groupingNode, "flagTACincludeDiscard", "Flag indicating whether or not TAC includes discards or just landed catch (1=yes, 0=no)", "");
	createNode(fp, groupingNode, "flagTradeTACvsMPA", "Flag indicating whether or not trade off spatial closures for TAC reductions (i.e. no/less reduction as close area instead)", "");
	createNode(fp, groupingNode, "flagdyn_coupdate", "Flag indicating whether fixed ratio of catches for companion species given in co_sp_catch is used throughout the run (0) or whether it is updated dynamically (1)", "");


	createHarvestParamXML(bm, fp, groupingNode, flagmanage_id, "AdaptionManagementOption", "_flagmanage$", "Flags indicating form of adaptive management used. \n0=none, \n1=simple adaptive management which responds to the size of the target groups for this fishery. If a population has fallen to critical % of virgin stock size reduce overall effort (done gradually over a specified time period rather than as a sudden drop). If stock size is still too low after a set period its reduced again. \n2=standard TACs in place. \n3=basket TAC, \n4=regional TAC (only for multiple stock groups so far), \n5=companion TAC \n6=companion TACs and basket quotas, \n7=basket and regional quotas, \n8=companion, regional and basket TACs \n9=companion, regional and basket TACs and basket groups can transition to individual TAC ", "");
	createHarvestParamXML(bm, fp, groupingNode, flagTACpartipcate_id, "TACParticipationFlag", "^flagTACparticipate_", "Flags indicating whether fishery participates in common pool TAC", "");
	createHarvestParamXML(bm, fp, groupingNode, flagcap_id, "EffortCapFlag", "_flagcap$", "Flags indicating whether effort caps are used. 0=none, 1=yes.", "");

	createHarvestParamXML(bm, fp, groupingNode, flagseasonal_id, "SeasonalFlag", "_flagseasonal$", "Flag indicating whether the fishery is seasonal. 0=no seasonal closures, 1=fishery has seasonal closures.", "");

	createHarvestParamXML(bm, fp, groupingNode, flagmpa_id, "FisherySpatialManagementOption", "_flagmpa$", "Flag indicating whether the fishery has spatial management. 0=no spatial management, \n1=fixed mpas,\n2=rotating (or changing) mpas, \n3=area closures when stock low (using fixed mpas), \n4=area closures when endangered groups depleted (using fixed mpas), \n5=area closures when stock low and/or when endangered groups depleted (using fixed mpas), \n6=area closures when stock low (using changing mpa locations), \n7=area closures when endangered groups depleted (using changing mpa locations), \n8=area closures when stock low and/or when endangered groups depleted (using changing mpa locations)", "");

}

void ManagementSenarioFlagsXML(MSEBoxModel *bm, FILE *fp, xmlDocPtr doc, xmlNodePtr rootnode) {

	xmlNodePtr groupingNode;
	groupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, rootnode, "ScenarioFlags", "Scenario specification flags", "", "");


	//createHarvestParamXML(bm, fp, groupingNode, flagchangeEFF_id, "CoverageChange", "_changeSEL$", "", "");
	createHarvestParamXML(bm, fp, groupingNode, flagchangeEFF_id, "EffortChange", "_changeEFF$", "Flag indicating whether the effort of a specific fishery changes through time. 0=no, 0=yes If any of these are set flagchangeeffort to 0 then set to 0 too", "");
	createHarvestParamXML(bm, fp, groupingNode, flagchangeseason_id, "SeasonLengthChange", "_changeseason$", "Flag indicating whether the length of the fishing season changes for a specific fishery changes through time. 0=no, 1=yes", "");

	createHarvestParamXML(bm, fp, groupingNode, TACchange_id, "TACChange", "_TACchange$", "Flag indicating whether the TACs for a fishery change through time. 0=no, 1=yes", "");

}

void ManagementEffortXML(MSEBoxModel *bm, FILE *fp, xmlDocPtr doc, xmlNodePtr rootnode) {

	xmlNodePtr groupingNode, childGroupingNode;
	groupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, rootnode, "Effort", "Effort model parameters", "", "");


	parseFile(
		bm,
		fp,
		groupingNode,
		"PerscribedEffort",
		"^mEff_",
		"Perscribed effort, per quarter",
		"d-1",
		createFisheryXMLNodes,
		FisheryLastXMLFunction);

	createHarvestParamXML(bm, fp, groupingNode, mEff_max_id, "MaximumEffortlevel", "_mEff_max$", "Maximum level of effort for dynamic effort model", "d-1");
	createHarvestParamXML(bm, fp, groupingNode, mEff_a_id, "EffortCoefficient", "_mEff_a$", "Coefficient in dynamic effort model", "");
	createHarvestParamXML(bm, fp, groupingNode, mEff_offset_id, "EffortOffset", "_mEff_offset$", "Offset in dynamic effort model (this value is taken away from the value calculated value so that can have zero effort in poor production boxes)", "");
	createHarvestParamXML(bm, fp, groupingNode, mEff_testfish_id, "ExploratortEffort", "_mEff_testfish$", "Exploratory fishing effort in dynamic effort model", "");

	createHarvestParamXML(bm, fp, groupingNode, mEff_thresh_id, "EffortThreshold", "_mEff_thresh$", "Threshold CPUE for effort displacement (below this and fishery will try and displace effort to best stocked neighbouring cells)", "mg N m-3 d-1");
	createHarvestParamXML(bm, fp, groupingNode, mEff_thresh_top_id, "EffortTopThreshold", "_mEff_thresh_top$", "CPUE threshold", "");
	createHarvestParamXML(bm, fp, groupingNode, mEff_shift_id, "EffortShift", "_mEff_shift$", "Effort decrease will be (1-mEff_prop) and increase will be (1+mEff_prop)", "");



	createHarvestParamXML(bm, fp, groupingNode, mFCscale_id, "DistanceScaler", "_mFCscale$", "Distance scalar for each fishery (this scales impact of travel on effort allocation)", "");

	createHarvestParamXML(bm, fp, groupingNode, EffortLevel_id, "EffortCoefficient", "_Effort$", "Effort per day for each fishery (so this is effort in total days per day fished by the fishery)", "");


	parseFile(
		bm,
		fp,
		groupingNode,
		"PrescribedEffortDistribution",
		"^Effort_hdistrib",
		"Prescribed effort distributions (total effort per box per in each quarter)",
		"",
		InitFisherySeasonalDistXML,
		FisheriesEffortDistributionXML);


	parseFile(
		bm,
		fp,
		groupingNode,
		"VerticalEffortDistribution",
		"^Effort_vdistrib",
		" Vertical effort distributions (proportion of effort for the box applied in each water column layer)",
		"",
		createFisheryXMLNodes,
		FisheriesVerticalEffortDistXML);


	childGroupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, rootnode, "EPUE_Thresholds", "CPUE thresholds - CPUEs above or below this tonnes/days-at-sea for a target species will cause an effort shift", "", "");


	createHarvestParamXML(bm, fp, childGroupingNode, CPUE_effort_thresh_id, "CPUEThresh", "CPUEthresh$", "Proportional size of that shift is given by the scalar below", "");

	createNode(fp, groupingNode, "explore_thresh_effort", "Proportion of effort above which exploratory fishing will occur in nearby cells", "");

	createHarvestParamXML(bm, fp, childGroupingNode, CPUE_effort_scale_id, "CPUEscale", "CPUEscale$", "Incremental proportional change in CPUE if pass CPUE threshold (i.e. 1+prop on way up and 1-prop on way down)", "");
	createHarvestParamXML(bm, fp, groupingNode, cap_id, "EffortCaps", "_cap$", "Effort caps - size in total days at sea allowed for the entire fleet for the year. Only need be > 0  if flagcap set = 1", "");


}
void PortIndexXML(MSEBoxModel *bm, FILE *fp, xmlDocPtr doc, xmlNodePtr rootnode) {

	xmlNodePtr groupingNode, childGroupingNode;
	groupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, rootnode, "Port_Information", "Port Information", "", "");


	parseFile(
		bm,
		fp,
		groupingNode,
		"FisheryPort",
		"^ports_.*[A-Z]{2,}",
		"Vectors indicating which ports each fishery can operate from initially (other ports may be activated using the flagnewport option in the switch and flag section at the top of the file). \n1 = from the port, 0 = not active from the port. \nThe list of ports are listed at the top of the parameter file - there must be as many entries as there are ports (K_num_ports)",
		"",
		createFisheryXMLNodes,
		FisheryLastXMLFunction);


	childGroupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, rootnode, "Location_And_Timing", "Port location and timing parameters - there must be as many entries as there are ports (K_num_ports).", "", "");
	createNodeValueNextLine(fp, childGroupingNode, "ports_x", "x coordinate (in metres as in model space)", "");
	createNodeValueNextLine(fp, childGroupingNode, "ports_y", "y coordinate (in metres as in model space)", "");
	createNodeValueNextLine(fp, childGroupingNode, "ports_start", "time port first used (days from model start time)", "");
	createNodeValueNextLine(fp, childGroupingNode, "ports_end", "time port last used (days from model start time)", "");
	createNodeValueNextLine(fp, childGroupingNode, "ports_pop", "population of each port (numbers as of 2001)", "");
	createNodeValueNextLine(fp, childGroupingNode, "ports_markets", "which market is feed by each port (for economic model)", "");
	createNode(fp, childGroupingNode, "k_proprecfish", "The proportion of the population who fish recreationally", "");



}

/* Create the TAC xml ndoes */
void TACXML(MSEBoxModel *bm, FILE *fp, xmlDocPtr doc, xmlNodePtr rootnode) {

	xmlNodePtr groupingNode, childGroupingNode;
	groupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, rootnode, "TAC_Parameters", "Total Allowable Catch Parameters", "", "");


	childGroupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, rootnode, "Reference_Points", "Reference points and trend lengths for use in dynamic TAC setting", "", "");

	createNode(fp, childGroupingNode, "targ_refA", "Target reference point - tier1", "");
	createNode(fp, childGroupingNode, "targ_refB", "Target reference point - tier2", "");
	createNode(fp, childGroupingNode, "targ_refC", "Target reference point - tier3", "");
	createNode(fp, childGroupingNode, "targ_refD", "Target reference point - tier4", "");
	createNode(fp, childGroupingNode, "lim_ref", "Limit reference point", "");

	createNode(fp, childGroupingNode, "forage_refA", "Forage target reference point - tier1", "");
	createNode(fp, childGroupingNode, "forage_refB", "Forage target reference point - tier2", "");
	createNode(fp, childGroupingNode, "forage_refC", "Forage target reference point - tier3", "");
	createNode(fp, childGroupingNode, "forage_refD", "Forage target reference point - tier4", "");
	createNode(fp, childGroupingNode, "forage_lim_ref", "Forage limit reference point", "");


	createNodeValueNextLine(fp, childGroupingNode, "whichref", "Flag to indicate which set of reference points to use. Enter a 1 to use targ_ref reference points or 0 to use forage reference points", "");


	createNode(fp, childGroupingNode, "TAC_multiyr", "Years of trend before change TAC", "");
	createNode(fp, childGroupingNode, "critCPUE", "Threshold CPUE before TAC changes", "");
	createNode(fp, childGroupingNode, "TACbound", "Maximum possible TAC increase through run (relative to starting TACs)", "");
	createNode(fp, childGroupingNode, "prop_incTAC", "Allowable proportional jump in TAC (scalar so if 20% jump put 1.2)", "");
	createNode(fp, childGroupingNode, "prop_decTAC", "Allowable proportional drop in TAC (scalar so if 10% drop put 0.9)", "");
	createNode(fp, childGroupingNode, "RBCalpha", "Coefficient for RBC calculations", "");
	createNode(fp, childGroupingNode, "TAC_crit_change", "Magnitude of TAC shift before actually implemented (t) - so don;t get caught up shifting it 10kg", "");

	createNodeValueNextLine(fp, childGroupingNode, "estBo", "Virgin biomasses for use with pseudo assessment (typically dynamically calculated in model instead)", "");

	createHarvestGroupParamXML(bm, fp, groupingNode, tier_id, "GroupHarvestStrategyTier", "^tier", "Harvest strategy tier for RBC setting (only >0 if dynamically setting TACs). \n0 = whinging harvest strategy, 1-4 = tier 1-4, tier 5 = ecological indicator based", "");

	createHarvestFisheryGroupParamXML(bm, fp, groupingNode, trip_lim_id, "TripLimits", "^TripLimits_", "Trip Limit parameters - not necessarily associated with a TAC, this is a limit on total catch (in kg) of the group for that fishery per seven day period (if there are shorter trips in reality, \nsum over these trips to get 7 days duration and use the sum as the limit here).	\nIndividual trip limits (in tonnes) per fishery per group", "");
	createHarvestFisheryGroupParamXML(bm, fp, groupingNode, TAC_id, "TotalAllowableCatch", "^TAC_[A-Z]", "Total allowable catch (TAC in tonnes) per fishery per group", "");

	parseFile(
		bm,
		fp,
		groupingNode,
		"BiMonthlyTAC",
		"^BiTAC_Reg",
		"Bimonthly trip limts (like in the US) - if you want to use these (currently only with Dan Holland economic model) then to enter them, fill in TAC above for entire year and then enter the proportion in each bimonthly period in the vectors below.\nYou must do one set for each management region (currently allows for 3 management regions)",
		"",
		InitBiMonthlyTACXML,
		BiMonthlyXML);


	createHarvestParamXML(bm, fp, groupingNode, landallTAC_sp_id, "LandCatch", "_landallTAC_sp$", "Whether the fishery must land all catch of quota groups regardless of quota remaining (i.e. no discards allowed if over quota).", "");
	createHarvestParamXML(bm, fp, groupingNode, max_num_sp_id, "MacNumGroups", "_max_num_sp$", "Maximum number of groups for which the fishery can exceed its TAC before being closed", "");


	createHarvestGroupParamXML(bm, fp, groupingNode, regionalSP_id, "^RegionalQuotaFlag", "^regionalSP", "True if the group is part of the regional quoa member", "");

	createNode(fp, groupingNode, "manage_reg", "Whether TACs use stock based regional TAC (0) or management area regional TAC (1)", "");


	parseFile(
		bm,
		fp,
		groupingNode,
		"RegionalTAC",
		"^RegTAC_",
		"Proportional distribution of overall TACs across management regions - this read in is currently only used by the Dan Holland model (the standard regional management model has the management zones mapped to the reproductive stocks of the individual groups and so calculates the distribution directly rather than using this read-in value",
		"",
		createFishedSpeciesXMLNodes,
		RegionalTACXML);

	createHarvestGroupParamXML(bm, fp, groupingNode, basketSP_id, "BasketQuotaFlag", "^basketSP", "Basket quotas flag", "");
	createHarvestGroupParamXML(bm, fp, groupingNode, basket_size_id, "BasketSize", "^basket_size", "Number of each groups in the quota", "");

	parseFile(
		bm,
		fp,
		groupingNode,
		"BasketTAC",
		"^basketTAC_",
		"Basket quota membership (entries should be the guild id numbers (see top of file for values) for each species in the basket other than the basket_TACFxx group (i.e. in basketTAC_FPS do not put the code for FPS, only the species other than FPS in the basket with FPS). For an entry of 'no other species' (i.e. single species quota) put in a single entry with value 45 (which maps to 'Not_fished_id inside the code)",
		"",
		createFishedSpeciesXMLNodes,
		SpeciesLastXMLFunction);

	parseFile(
		bm,
		fp,
		groupingNode,
		"CompanionSpecies",
		"^co_sp_[A-Z]",
		"Identity of companions in companion TAC - for all entries must have as many entries as for max_co_sp. \nIf there are not enough (or any) companions then for all extra entries enter companion as 45 (Not_fished_id). For those WITH companions entries to the ID numbers of the companion then enter 45 to fill up the rest of the array. \nFor example if max_co_sp = 2 and the companions for FXX were FPS and FVV \nco_sp_FXX    2\n2 4",
		"",
		createFishedSpeciesXMLNodes,
		SpeciesLastXMLFunction);


	createHarvestGroupParamXML(bm, fp, groupingNode, coType_id, "CompanionTACType", "^coType_", "Type of companion TAC (0 = weakest link dictates quota, 1 = strongest link dictates quota)", "");

	createHarvestFisheryGroupParamXML(bm, fp, groupingNode, co_sp_catch_id, "CompanionSpeciesRatio", "^co_sp_catch_", "Vectors indicating ratio of catch of companion group identified above with each group in each fishery","");
	createHarvestFisheryGroupParamXML(bm, fp, groupingNode, co_sp_catch2_id, "SecondCompanionSpeciesRatio", "^co_sp_catch2_", "Vectors indicating ratio of catch of second companion group identified above with each group in each fishery","");
	createHarvestFisheryGroupParamXML(bm, fp, groupingNode, prop_spawn_close_id, "ProportionSpawningClosed", "^prop_spawn_close_", "Proportion of spawning grounds closed when trading off vs TAC reduction of the group for that fishery per seven day period (if there are shorter trips in reality, sum over these trips to get 7 days duration and use the sum as the limit here). Individual trip limits (in tonnes) per fishery per group.", "");

	createNodeValueNextLine(fp, childGroupingNode, "SP_Concern", "Identification of groups of concern - those groups regarded as threatened. If the stock of these groups falls too low then fisheries may be closed. A 1=threatened, 0=ignore", "");

}

/* Create the Seasonal Fishery xml ndoes */
void SeaonalFisheryXML(MSEBoxModel *bm, FILE *fp, xmlDocPtr doc, xmlNodePtr rootnode) {

	xmlNodePtr groupingNode, childGroupingNode;
	groupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, rootnode, "Seasonal_Fishery_Parameters", "Seasonal fishery parameters ", "", "");
	createNode(fp, childGroupingNode, "RegSeason", "Whether seasonal closures in effect for that management region (must be as many entries as there are management regions (minimum = 1). \nIf want seasonal closure used in all regions enter 1 for all regions e.g.", "");

	createHarvestParamXML(bm, fp, childGroupingNode, seasonopen_id, "SeasonOpenDay", "_seasonopen$", "Day of the year season opens (note: start of the year is day 0 NOT day 1)", "");
	createHarvestParamXML(bm, fp, childGroupingNode, seasonclose_id, "SeasonCloseDay", "_seasonclose$", "Day of the year season closes (note: end of the year is day 364 NOT day 365)", "");
}


/* Create the Seasonal Fishery xml ndoes */
void RuleBasedFisheryManagementXML(MSEBoxModel *bm, FILE *fp, xmlDocPtr doc, xmlNodePtr rootnode) {

	xmlNodePtr groupingNode;
	groupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, rootnode, "Rule_Based_Fishery_Management", "Rule based fishery management. Population thresholds when populations fall below threshold values ", "", "");


	createHarvestFisheryGroupParamXML(bm, fp, groupingNode, FC_thresh_id, "ProportionEffortRestricted", "^FC_thresh_", "Proportion of the population when effort restricted in each fishery.", "");
	createHarvestFisheryGroupParamXML(bm, fp, groupingNode, FC_high_thresh_id, "FCHighThreshold", "^FC_high_thresh_", "Population reference points (proportion of the population) when TAC restriction due to population size completely lifted and original TAC levels are reinstituted", "");

	createNode(fp, groupingNode, "reinit_pop_day",  "Day virgin stocks calculated (reference point for stock declines). Normally first timestep of run, but can be set later if populations equilibrate at levels substantially different to initial conditions", "");

}



/* This should perhaps be in the HarvestManagement input file */
void RestricturedXML(MSEBoxModel *bm, FILE *fp, xmlDocPtr doc, xmlNodePtr rootnode) {

	xmlNodePtr groupingNode, childGroupingNode;
	groupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, rootnode, "Effort_Reduction", "Effort reduction parameters", "", "");

	createHarvestParamXML(bm, fp, groupingNode, FC_restrict_id, "RestrictedEffortProportion", "_FC_restrict$", "The following restrictions are applied once target or non-threatened stocks full to threshold levels defined by FC_thresh", "");
	createHarvestParamXML(bm, fp, groupingNode, FC_period_id, "RestrictionPeriod", "_FC_period$", "Period of time over which effort reduction occurs", "d");
	createHarvestParamXML(bm, fp, groupingNode, FC_period2_id, "RestrictedCheckDelay", "_FC_period2$", "Period of time before check if need further effort reduction", "d");

	childGroupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, rootnode, "Endangered_Restrictions", "The following restrictions are applied when threatened stocks full to threshold levels defined by FC_thresh", "", "");
	createHarvestParamXML(bm, fp, childGroupingNode, FC_restrict_endangered_id, "EndangeredRestrictedEffortProportion", "_FC_restrict_endangered$", "Proportion of effort allowed once restrictions begin", "");
	createHarvestParamXML(bm, fp, childGroupingNode, FC_endanger_period_id, "EndangeredRestrictionPeriod", "_FC_endanger_period$", "Period of time over which effort reduction occurs", "d");
}

/* Changes in effort */
void EffortChangedXML(MSEBoxModel *bm, FILE *fp, xmlDocPtr doc, xmlNodePtr rootnode) {

	xmlNodePtr groupingNode, childGroupingNode;
	groupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, rootnode, "Effort_Changes", "Scenario specification - changing fisheries and management conditions", "", "");

	createHarvestParamXML(bm, fp, groupingNode, EFF_num_changes_id, "NumEffortChanges", "_num_changes$", "number of changes in effort", "");

	parseFile(
		bm,
		fp,
		groupingNode,
		"StartChangeDay",
		"^EffortChange_start_",
		"Arrays to indicate when each change in fishing begins (days from run start). There must be as many entries in this array as there are number of changes in effort for that fishery.",
		"",
		createFisheryXMLNodes,
		FisheryLastXMLFunction);

	parseFile(
		bm,
		fp,
		groupingNode,
		"StartChangePeriod",
		"^EffortChange_period_",
		"Arrays to indicate time period over which change in fishing occurs (days). There must be as many entries in this array as there are number of changes in effort for that fishery.",
		"d",
		createFisheryXMLNodes,
		FisheryLastXMLFunction);

	parseFile(
		bm,
		fp,
		groupingNode,
		"EffortChangeProportion",
		"^Effort_mult_",
		"Arrays to indicate proportional change in effort (relative to base mEff entered above) for each change in effort. There must be as many entries in this array as there are number of changes in effort for that fishery.",
		"",
		createFisheryXMLNodes,
		FisheryLastXMLFunction);

	parseFile(
		bm,
		fp,
		groupingNode,
		"EffortChangePulseFlag",
		"^flagpulse",
		"Arrays to indicate whether each change in fishing is a simple pulse or not.1=return to original levels of fishing on FP, 0=remain changed",
		 "",
		createFisheryXMLNodes,
		FisheriesEffortChangePulseXML);

	childGroupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, rootnode, "Effort_CAP", "Effort CAP paremeters", "", "");

	createHarvestParamXML(bm, fp, childGroupingNode, CAP_num_changes_id, "ChangesEffortCap", "_cap_changes$", "Change in effort cap through time", "");

	parseFile(
		bm,
		fp,
		groupingNode,
		"CATChangeStart",
		"^CAPchange_start_",
		"Arrays to indicate when each change in effort cap begins (days from run start). There must be as many entries in this array as there are number of changes in effort cap for that fishery.",
		"",
		createFisheryXMLNodes,
		FisheryLastXMLFunction);

	parseFile(
		bm,		fp,		groupingNode,
		"CATChangePeriod",
		"^CAPchange_period_",
		"Arrays to indicate time period over which change in effort cap occurs (days). There must be as many entries in this array as there are number of changes in fisheries coverage for that fishery.",
		"d",
		createFisheryXMLNodes,		FisheryLastXMLFunction);

	parseFile(
		bm,		fp,		groupingNode,
		"CATChangeMult",
		"^CAPchange_mult_",
		"Arrays to indicate proportional change in effort cap. There must be as many entries in this array as there are number of changes in fisheries coverage for that fishery.",
		"d",
		createFisheryXMLNodes,		FisheryLastXMLFunction);

}


/**
 * changes in management over time
 *
 */

void ManagementChangeXML(MSEBoxModel *bm, FILE *fp, xmlDocPtr doc, xmlNodePtr rootnode) {

	xmlNodePtr groupingNode, childGroupingNode;
	groupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, rootnode, "Management_Changes", "Scenario specification - changes in management conditions over time.", "", "");


	EffortChangedXML(bm, fp, doc, groupingNode);

	childGroupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, groupingNode, "Population_Changes", "Human population size changes (results in changes weight of recreation fishing pressure)", "", "");

	createNode(fp, childGroupingNode, "ports_popchange", "Does population of port change (1=yes, 0=no)", "");
	createNode(fp, childGroupingNode, "ports_popnumchange", "number of changes in population for each port (1 is default as = minimum array size)", "");

	parseFile(
		bm,
		fp,
		childGroupingNode,
		"PortPopulationChangeStart",
		"^PortPopChange_start_",
		"Start time of any changes in population size for each port. This must have the same number of entries as given by ports_pop",
		"",
		InitPortChangeXML,
		PortChangeXML);

	parseFile(
			bm,			fp,			childGroupingNode,
			"PortPopulationChangePeriod",
			"^PortPopChange_period_",
			"Arrays to indicate time period over which change in port population occurs (days). This must have the same number of entries as given by ports_pop",
			"d",
			InitPortChangeXML,			PortChangeXML);

	parseFile(
			bm,			fp,			childGroupingNode,
			"PortPopulationChangeMult",
			"^PortPopChange_mult_",
			"Start time of any changes in population size for each port. This must have the same number of entries as given by ports_pop",
			"",
			InitPortChangeXML,			PortChangeXML);

}


/**
 * Management performance indicators.
 *
 */

void ManagementPerformanceIndicatorsXML(MSEBoxModel *bm, FILE *fp, xmlDocPtr doc, xmlNodePtr rootnode) {

	xmlNodePtr groupingNode;
	groupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, rootnode, "Management_Performance_Indicators", "Management performance indicators.", "", "");


	createNode(fp, groupingNode, "enforce_coefft", "Coefficient for  management enforcement performance measure", "");
	createNode(fp, groupingNode, "habcoefft", "Coefficient for habitat impacts performance measure", "");
	createNode(fp, groupingNode, "tepcoefft", "Coefficient for interactions with TEP groups performance measure", "");
	createNode(fp, groupingNode, "sharkcoefft", "Coefficient for interactions with shark groups performance measure", "");

}

void convertManagementToXML(MSEBoxModel *bm, char *fileName, char *outputFileName) {
	xmlDocPtr doc;
	xmlNodePtr rootnode;
	FILE *fp;

	/* Init libxml */
	xmlInitParser();
	LIBXML_TEST_VERSION

	if ((fp = fopen(fileName, "rt")) == NULL) {
		quit("Cannot open harvest input file. \n");
	}

	doc = xmlNewDoc("1.0");

	if (doc == NULL) {
		fprintf(stderr, "Document not created successfully. \n");
		return;
	}

	rootnode = xmlNewDocNode(doc, NULL, (const xmlChar*) "AtlantisManagement", NULL);
	xmlDocSetRootElement(doc, rootnode);

	ManamentFlagTimeXML(bm, fp, doc, rootnode);
	ManagementSenarioFlagsXML(bm, fp, doc, rootnode);
	ManagementEffortXML(bm, fp, doc, rootnode);
	PortIndexXML(bm, fp, doc, rootnode);
	TACXML(bm, fp, doc, rootnode);
	SeaonalFisheryXML(bm, fp, doc, rootnode);
	RuleBasedFisheryManagementXML(bm, fp, doc, rootnode);
	RestricturedXML(bm, fp, doc, rootnode);
	EffortChangedXML(bm, fp, doc, rootnode);
	ManagementPerformanceIndicatorsXML(bm, fp, doc, rootnode);

	/* Save to the output file */
	xmlSaveFile(outputFileName, doc);
	xmlFreeDoc(doc);
	fclose(fp);

	/* Shutdown libxml */
	xmlCleanupParser();
	quit("");

	return;
}
