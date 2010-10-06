/*
 * atCLAMLinkIO.c
 *
 *  Created on: 23/11/2009
 *      Author: bec
 *
 *
 *
 *    This file contains functions to read in the XML file for the CLAM linkage module.
 *
 *
 *    Changes:
 *
 *    11-03-2010 Bec Gorton
 *    Added the idealValue for each indicator.
 *
 *    24-03-2010 Bec Gorton
 *    Added code to read in indicator weighting.
 *
 *    06-08-2010 Bec Gorton
 *    Added support for read in a strategy lockout period.
 */

/*
 <CLAMLink>
 <AttributeGroup name = "IndicatorList">
 <Attribute name = "Indicator">
 <attribute name = "tracerName" value = "temperature">
 <attribute name = "minvalue" value = "10">
 <attribute name = "maxvalue" value = "15">
 </Attribute>
 </AttributeGroup>
 </CLAMLink>


 */
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <math.h>
#include <ctype.h>
#include <time.h>
#include <string.h>
#include <sjwlib.h>
#include <atlantisboxmodel.h>

#include <libxml/xmlmemory.h>
#include <libxml/parser.h>
#include <libxml/xpathInternals.h>
#include <libxml/xpath.h>
#include <atXMLUtil.h>
#include <hash.h>
#include <regex.h>
#include <regExUtil.h>
#include <atlantisutil.h>
#include <atCLAMLinkPrivate.h>
#include <atCLAMLink.h>

/**
 * \brief Get the scenario ID from the scenario name.
 */
int Get_CLAM_ScenarioID(char *name) {
	int i;

	printf("numScenarioOptions = %d\n", numScenarioOptions);
	for (i = 0; i < numScenarioOptions; i++) {
		if (strcmp(name, CLAMScenarioOptions[i].scenarioOptionName) == 0)
			return i;
	}
	return -1;
}
/**
 * \brief Get the index of the CLAM indicator with the given name.
 */
int Get_CLAM_IndicatorID(MSEBoxModel *bm, char *name) {
	int i;

	printf("name = %s\n", name);
	for (i = 0; i < numIndicators; i++) {
		printf("indicators[i].CLAMOutputName= %s\n", indicators[i].CLAMOutputName);
		if (strcmp(name, indicators[i].CLAMOutputName) == 0)
			return i;
	}
	return -1;
}

/**
 * \brief Get the index of the CLAM output indicator with the given name.
 */
int Get_CLAM_OutputID(char *name) {
	int i;

	for (i = 0; i < numClamIndicators; i++) {
		if (strcmp(name, CLAMOutputOptions[i].outputOptionName) == 0)
			return i;
	}
	return -1;
}

int Get_Lever_Type(char *name) {
	if (strcmp(name, "PSSChange") == 0)
		return PSS_CHANGE;
	if (strcmp(name, "QChange") == 0)
		return Q_CHANGE;
	if (strcmp(name, "HabitatChange") == 0)
		return HABITAT_CHANGE;
	if (strcmp(name, "LinearMortChange") == 0)
		return LINEAR_MORT_CHANGE;

	quit("Lever name '%s' not recognised\n");
	return -1;
}

/**
 * \bried Get the index of the given scenario name.
 *
 * Used to check that the user is specifying a valid name in the input file.
 *
 */
int Get_Scenario_Index(char *name) {
	int i;

	for (i = 0; i < MAXSCENARIOS; i++) {
		if (strcmp(name, CLAMScenarios[i].scenarioName) == 0)
			return i;
	}
	return -1;
}

int Get_Strategy_Index(int scenarioIndex, char *name) {
	int i;

	for (i = 0; i < maxStrategyOptions; i++) {
		if (strcmp(name, CLAMScenarios[scenarioIndex].strategyNames[i]) == 0)
			return i;
	}
	return -1;
}
static int Read_Lever_List(MSEBoxModel *bm, int scenarioID, xmlNodePtr strategyNode, int strategyID) {

	xmlNodePtr LeverListNode;
	xmlNodePtr leverNode;
	xmlXPathObjectPtr leverList;
	int numLevers, leverID;
	char cohortStr[50];

	/* Strategy Levers */
	LeverListNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, strategyNode, "LeverList");
	if (LeverListNode == NULL)
		quit("Read_CLAM_Link_Params: LeverList attribute group not found.\n");

	leverList = getAtlantisXMLNodeList(ATLANTIS_ATTRIBUTE_SUB_GROUP, LeverListNode, "Lever");

	if (leverList && leverList->nodesetval->nodeNr > 0) {
		numLevers = leverList->nodesetval->nodeNr;

		printf("numLevers = %d\n", numLevers);
		CLAMScenarioOptions[scenarioID].strategies[strategyID].numLevers = numLevers;

		/* read in the information about each scenario */
		for (leverID = 0; leverID < numLevers; leverID++) {

			leverNode = leverList->nodesetval->nodeTab[leverID];

			readXMLStringValue(ATLANTIS_ATTRIBUTE, TRUE, leverNode, "LeverName",
					CLAMScenarioOptions[scenarioID].strategies[strategyID].strategyLevers[leverID].leverName);
			CLAMScenarioOptions[scenarioID].strategies[strategyID].strategyLevers[leverID].leverType = (CLAMLevers) Get_Lever_Type(
					CLAMScenarioOptions[scenarioID].strategies[strategyID].strategyLevers[leverID].leverName);

			printf("lever.leverType  = %d\n", CLAMScenarioOptions[scenarioID].strategies[strategyID].strategyLevers[leverID].leverType);

			/* read in the attributes that are common to all lever types*/
			readXMLValueDouble(ATLANTIS_ATTRIBUTE, 0, TRUE, leverNode, no_checking, "Start",
					&CLAMScenarioOptions[scenarioID].strategies[strategyID].strategyLevers[leverID].start);
			readXMLValueDouble(ATLANTIS_ATTRIBUTE, 0, TRUE, leverNode, no_checking, "Period",
					&CLAMScenarioOptions[scenarioID].strategies[strategyID].strategyLevers[leverID].period);
			readXMLValueDouble(ATLANTIS_ATTRIBUTE, 0, TRUE, leverNode, no_checking, "Mult",
					&CLAMScenarioOptions[scenarioID].strategies[strategyID].strategyLevers[leverID].mult);

			/* Now read in the attributes that are unique to the lever type */
			switch (CLAMScenarioOptions[scenarioID].strategies[strategyID].strategyLevers[leverID].leverType) {
			case PSS_CHANGE:
				readXMLStringValue(ATLANTIS_ATTRIBUTE, TRUE, leverNode, "TargetName",
						CLAMScenarioOptions[scenarioID].strategies[strategyID].strategyLevers[leverID].targetName);

				readXMLValueInteger(ATLANTIS_ATTRIBUTE, 0, TRUE, leverNode, integer_check, "Location",
						&CLAMScenarioOptions[scenarioID].strategies[strategyID].strategyLevers[leverID].location);
				break;
			case HABITAT_CHANGE:
				readXMLStringValue(ATLANTIS_ATTRIBUTE, TRUE, leverNode, "TargetName",
						CLAMScenarioOptions[scenarioID].strategies[strategyID].strategyLevers[leverID].targetName);

				/* Read in the box information */
				readXMLValueInteger(ATLANTIS_ATTRIBUTE, 0, TRUE, leverNode, integer_check, "Location",
						&CLAMScenarioOptions[scenarioID].strategies[strategyID].strategyLevers[leverID].location);
				break;
			case LINEAR_MORT_CHANGE:

				/* Read in the box information */
				readXMLValueInteger(ATLANTIS_ATTRIBUTE, 0, TRUE, leverNode, integer_check, "Location",
						&CLAMScenarioOptions[scenarioID].strategies[strategyID].strategyLevers[leverID].location);

				readXMLStringValue(ATLANTIS_ATTRIBUTE, TRUE, leverNode, "TargetName",
						CLAMScenarioOptions[scenarioID].strategies[strategyID].strategyLevers[leverID].targetName);

				/* Now set the groupCode value */
				CLAMScenarioOptions[scenarioID].strategies[strategyID].strategyLevers[leverID].groupCode = getFunctionalGroupIndex(bm,
						CLAMScenarioOptions[scenarioID].strategies[strategyID].strategyLevers[leverID].targetName);

				if (CLAMScenarioOptions[scenarioID].strategies[strategyID].strategyLevers[leverID].groupCode == -1)
					quit("Read_Lever_List - Reading in the CLAM-Atlantis input file. SpeciesName '%s' is not recognised\n",
							CLAMScenarioOptions[scenarioID].strategies[strategyID].strategyLevers[leverID].targetName);
				/* Read in the cohort information */
				readXMLStringValue(ATLANTIS_ATTRIBUTE, TRUE, leverNode, "Cohort", cohortStr);
				if (strcmp(cohortStr, "Adult") == 0)
					CLAMScenarioOptions[scenarioID].strategies[strategyID].strategyLevers[leverID].cohort = adult_id;
				else if (strcmp(cohortStr, "Juv") == 0)
					CLAMScenarioOptions[scenarioID].strategies[strategyID].strategyLevers[leverID].cohort = juv_id;
				else
					quit("Read_Lever_List - Cohort string %s is not recognised. Should be either 'Adult' or 'Juv'\n", cohortStr);

				break;
			case Q_CHANGE:
				readXMLStringValue(ATLANTIS_ATTRIBUTE, TRUE, leverNode, "TargetName",
						CLAMScenarioOptions[scenarioID].strategies[strategyID].strategyLevers[leverID].targetName);

				/* Now set the groupCode value */
				CLAMScenarioOptions[scenarioID].strategies[strategyID].strategyLevers[leverID].groupCode = getSpeciesIndex(bm,
						CLAMScenarioOptions[scenarioID].strategies[strategyID].strategyLevers[leverID].targetName);

				break;
			}
		}
	}
	xmlXPathFreeObject(leverList);
	return TRUE;
}
/**
 *  /brief Initialise the CLAM and Atlantis linking module.
 *
 *  This function sets the paths and allocates any memory required.
 *  All of these values are hard coded for now but eventually the would be read in from an input file.
 *
 *  This needs additional error checking.
 */
int Read_CLAM_Link_Params(MSEBoxModel *bm, char *fileName) {

	xmlNodePtr IndicatorListNode, SetupGroupNode, indicatorNode, node, ScenarioListNode, scenarioNode;
	xmlNodePtr StrategyListNode, strategyNode;
	xmlDocPtr inputDoc;
	int indicatorID = 0, linkID = 0, tracerID, scenarioID;
	char *tracerName, *scenarioName;
	xmlXPathObjectPtr indicatorList, scenarioList, strategyList;
	xmlNodePtr indicatorScenarioList;
	int numDays, index;
	char strategyName[STRLEN];
	int numStrategyOptions;

	/* Force this for now - will want it to be an input param eventually */
	considerAllIndicators = TRUE;

	printf("Read_CLAM_Link_Params\n");

	inputDoc = xmlReadFile(fileName, NULL, 0);
	if (inputDoc == NULL) {
		quit("failed to read the CLAM link input files '%s'\n", fileName);
	}

	/* Read in the setup params */
	SetupGroupNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, inputDoc->children, "Setup");
	if (SetupGroupNode == NULL)
		quit("Read_CLAM_Link_Params: SetupGroupNode attribute group not found.\n");

	readXMLStringValue(ATLANTIS_ATTRIBUTE, TRUE, SetupGroupNode, "outputFolderName", outputFolderPath);
	readXMLStringValue(ATLANTIS_ATTRIBUTE, TRUE, SetupGroupNode, "outputFileName", outputFileName);
	readXMLStringValue(ATLANTIS_ATTRIBUTE, TRUE, SetupGroupNode, "inputFileName", inputFileName);
	readXMLStringValue(ATLANTIS_ATTRIBUTE, TRUE, SetupGroupNode, "iniFileName", iniFileName);
	readXMLStringValue(ATLANTIS_ATTRIBUTE, TRUE, SetupGroupNode, "startedFileName", startedFileName);
	readXMLStringValue(ATLANTIS_ATTRIBUTE, TRUE, SetupGroupNode, "errorFileName", errorFileName);
	readXMLStringValue(ATLANTIS_ATTRIBUTE, TRUE, SetupGroupNode, "finishedFileName", finishedFileName);

	readXMLStringValue(ATLANTIS_ATTRIBUTE, TRUE, SetupGroupNode, "pathToICMSBuilder", pathToICMSBuilder);
	readXMLStringValue(ATLANTIS_ATTRIBUTE, TRUE, SetupGroupNode, "ICMSProject", ICMSProject);
	readXMLStringValue(ATLANTIS_ATTRIBUTE, TRUE, SetupGroupNode, "ICMSDLL", ICMSDLL);

	readXMLValueDouble(ATLANTIS_ATTRIBUTE, 0, TRUE, SetupGroupNode, no_checking, "startDay", &CLAMStartDay);
	readXMLValueDouble(ATLANTIS_ATTRIBUTE, 0, TRUE, SetupGroupNode, no_checking, "freq", &CLAMFreq);
	readXMLValueInteger(ATLANTIS_ATTRIBUTE, 0, TRUE, SetupGroupNode, no_checking, "ManagerType", (int *) &CLAMManagerType);

	/* Read in the strategy information */

	/* Read in each of the scenarios */
	ScenarioListNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, inputDoc->children, "ScenarioList");
	if (ScenarioListNode == NULL)
		quit("Read_CLAM_Link_Params: ScenarioListNode attribute group not found.\n");

	scenarioList = getAtlantisXMLNodeList(ATLANTIS_ATTRIBUTE_SUB_GROUP, ScenarioListNode, "Scenario");

	if (scenarioList && scenarioList->nodesetval->nodeNr > 0) {
		if (bm->debug == clam_debug)
			printf("DEBUG: Reading in %d CLAM scenarios.\n", scenarioList->nodesetval->nodeNr);

		numScenarioOptions = scenarioList->nodesetval->nodeNr;
		CLAMScenarioOptions = malloc(sizeof(CLAMScenarioOptionStructure) * numScenarioOptions);

		printf("numScenarios  %d\n", numScenarioOptions);

		/* Scenarios */
		for (scenarioID = 0; scenarioID < numScenarioOptions; scenarioID++) {

			scenarioNode = scenarioList->nodesetval->nodeTab[scenarioID];

			readXMLStringValue(ATLANTIS_ATTRIBUTE, TRUE, scenarioNode, "ScenarioName", CLAMScenarioOptions[scenarioID].scenarioOptionName);

			/* Check that this scenario is recognised */
			CLAMScenarioOptions[scenarioID].clamScenarioIndex = Get_Scenario_Index(CLAMScenarioOptions[scenarioID].scenarioOptionName);

			if (CLAMScenarioOptions[scenarioID].clamScenarioIndex < 0) {
				quit("Read_CLAM_Link_Params: Scenario %s is not recognised\n", CLAMScenarioOptions[scenarioID].scenarioOptionName);
			}
			readXMLValueInteger(ATLANTIS_ATTRIBUTE, 0, TRUE, scenarioNode, integer_check, "maxOptionValue", &CLAMScenarioOptions[scenarioID].maxOptionValue);

			/* Read in each of the strategies associated with this scenario */
			StrategyListNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, scenarioNode, "StrategyList");
			if (StrategyListNode == NULL)
				quit("Read_CLAM_Link_Params: StrategyListNode attribute group not found.\n");

			strategyList = getAtlantisXMLNodeList(ATLANTIS_ATTRIBUTE_SUB_GROUP, StrategyListNode, "Strategy");

			if (strategyList && strategyList->nodesetval->nodeNr > 0) {
				numStrategyOptions = strategyList->nodesetval->nodeNr;

				/* Strategies */
				for (index = 0; index < numStrategyOptions; index++) {

					strategyNode = strategyList->nodesetval->nodeTab[index];

					readXMLStringValue(ATLANTIS_ATTRIBUTE, TRUE, strategyNode, "StrategyName", strategyName);

					CLAMScenarioOptions[scenarioID].strategies[index].CLAMStrategyID = Get_Strategy_Index(CLAMScenarioOptions[scenarioID].clamScenarioIndex, strategyName);

					/* Get the strategy index from the list */
					if (CLAMScenarioOptions[scenarioID].strategies[index].CLAMStrategyID < 0) {
						quit("Read_CLAM_Link_Params: Strategy %s is not recognised\n", strategyName);
					}

					strcpy(CLAMScenarioOptions[scenarioID].strategies[index].strategyName, strategyName);

					/* Read in the enable value */
					readXMLValueInteger(ATLANTIS_ATTRIBUTE, 0, TRUE, strategyNode, integer_check, "IsEnabled", &CLAMScenarioOptions[scenarioID].strategies[index].isEnabled);
					printf("CLAMScenarioOptions[scenarioID].strategies[index].isEnabled = %d\n", CLAMScenarioOptions[scenarioID].strategies[index].isEnabled);

					/* readin the lock out period - user will have specified in days but we want seconds */
					readXMLValueInteger(ATLANTIS_ATTRIBUTE, 0, TRUE, strategyNode, integer_check, "StrategyLockoutPeriod", &numDays);
					CLAMScenarioOptions[scenarioID].strategies[index].lockoutPeriod = numDays * 24 * 60 * 60;

					readXMLValueDouble(ATLANTIS_ATTRIBUTE, 0, TRUE, strategyNode, proportion_check, "StrategyCost",
							&CLAMScenarioOptions[scenarioID].strategies[index].strategyCost);

					printf("StrategyName = %s\n", CLAMScenarioOptions[scenarioID].strategies[index].strategyName);
					/* Strategy Levers */
					Read_Lever_List(bm, scenarioID, strategyNode, index);
				}
			}
		}
	}

	/* Read in each of the indicators */
	IndicatorListNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, inputDoc->children, "IndicatorList");
	if (IndicatorListNode == NULL)
		quit("IndicatorList: IndicatorList attribute group not found.\n");

	indicatorList = getAtlantisXMLNodeList(ATLANTIS_ATTRIBUTE_SUB_GROUP, IndicatorListNode, "Indicator");

	printf("indicatorList->nodesetval->nodeNr = %d\n", indicatorList->nodesetval->nodeNr);
	if (indicatorList && indicatorList->nodesetval->nodeNr > 0) {
		if (bm->debug == clam_debug)
			printf("DEBUG: Reading in %d CLAM indicators.\n", indicatorList->nodesetval->nodeNr);

		numIndicators = indicatorList->nodesetval->nodeNr;
		indicators = (atCLAMIndicator *) malloc(sizeof(atCLAMIndicator) * numIndicators);

		printf("numIndicators  %d\n", numIndicators);

		/* Process each node in turn.  Note that because order doesn't
		 * matter in the mapping array, we can just re-use
		 * groupMapping index to index into the mapping array as well
		 * as the xpath results array.  We also initialise ingroup,
		 * which is the number of groups that are imported, based on
		 * the configured mapping /destinations/, which is more robust
		 * than the user configuring it. */
		for (indicatorID = 0; indicatorID < numIndicators; indicatorID++) {

			indicators[indicatorID].tracerID = 0;

			indicatorNode = indicatorList->nodesetval->nodeTab[indicatorID];

			node = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, indicatorNode, "TracerName");

			if (node == NULL)
				quit("Read_CLAM_Link_Params: Error parsing the IndicatorList nodes. One of the nodes does not have a TracerName node\n");
			tracerName = getAtlantisNodeValueString(ATLANTIS_ATTRIBUTE, node);

			/* Find the tracer ID in the tinfo list */
			tracerID = getTracerID(bm, tracerName);
			if (tracerID == -1)
				quit("Read_CLAM_Link_Params: Could not match the tracer %s with any known tracers in this model\n", tracerName);

			indicators[indicatorID].tracerID = tracerID;
			free(tracerName);

			/* get the min and max values */
			readXMLStringValue(ATLANTIS_ATTRIBUTE, TRUE, indicatorNode, "CLAMOutputName", indicators[indicatorID].CLAMOutputName);

			readXMLValueDouble(ATLANTIS_ATTRIBUTE, 0, TRUE, indicatorNode, no_checking, "MinValue", &indicators[indicatorID].minValue);
			readXMLValueDouble(ATLANTIS_ATTRIBUTE, 0, TRUE, indicatorNode, no_checking, "MaxValue", &indicators[indicatorID].maxValue);
			readXMLValueDouble(ATLANTIS_ATTRIBUTE, 0, TRUE, indicatorNode, no_checking, "IdealValue", &indicators[indicatorID].idealValue);
			readXMLValueDouble(ATLANTIS_ATTRIBUTE, 0, TRUE, indicatorNode, no_checking, "IndicatorWeighting", &indicators[indicatorID].indicatorWeighting);

			/* Link this CLAMoutputName to the values in the CLAMOutputOptions values */
			indicators[indicatorID].CLAMOutputIndex = Get_CLAM_OutputID(indicators[indicatorID].CLAMOutputName);
			fprintf(bm->logFile, "name = %s, index - %d\n", indicators[indicatorID].CLAMOutputName, indicators[indicatorID].CLAMOutputIndex);

			indicatorScenarioList = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, indicatorNode, "ScenarioLinks");

			if (indicatorScenarioList == NULL) {
				quit("Read_CLAM_Link_Params: Cannot find the ScenarioLinks nodes.\n");
			}
			printf("indicatorScenarioList = %s", indicatorScenarioList->name);

			node = indicatorScenarioList->children;
			indicators[indicatorID].numScenarioLinks = 0;

			printf("node = %s\n", node->name);
			/* For each child */
			while (node != NULL) {

				/* Skip any text nodes */
				if (node->type == XML_TEXT_NODE || node->type == XML_COMMENT_NODE) {
					node = node->next;
					continue;
				}

				if (node == NULL)
					quit("Read_CLAM_Link_Params: Error parsing the ScenarioLinks nodes. One of the nodes does not have a ScenarioName node\n");
				scenarioName = getAtlantisNodeValueString(ATLANTIS_ATTRIBUTE, node);

				printf("scenarioName = %s\n", scenarioName);
				/* find the scenario index */
				scenarioID = Get_CLAM_ScenarioID(scenarioName);
				if (scenarioID == -1)
					quit("Read_CLAM_Link_Params: Could not match the CLAM scenario %s with any known scenarios in this model\n", scenarioName);

				/* Check that the scenario is in our list of ones we know how to implement in thsi run */
				fprintf(bm->logFile, "scenarioName  = %s, scenarioID = %d\n", scenarioName, scenarioID);

				/* Store the index of the scenario for later use */
				indicators[indicatorID].scenarioLinks[linkID] = scenarioID;
				node = node->next;
				indicators[indicatorID].numScenarioLinks++;
				free(scenarioName);
			}
		}
	}

	/* Build the command line string */
	sprintf(commandLinesStr, "%s \"%s\" %s", pathToICMSBuilder, ICMSProject, ICMSDLL);

	printf("commandLinesStr = %s\n", commandLinesStr);
	/* Set the wait times */
	processWaitTime = 1000 * 60 * 2;
	startedWaitTime = 1000 * 60 * 2;

	/* Clear the output folder before the CLAM model is called */
	//    sprintf(str, "del /Q %s\\*.*", outputFolderPath);
	//    printf("str = %s\n", str);
	//    system(str);

	xmlXPathFreeObject(indicatorList);
	xmlXPathFreeObject(scenarioList);
	xmlXPathFreeObject(strategyList);
	xmlFreeDoc(inputDoc);
	xmlCleanupParser();

	/* Work out the start day */
	bm->clamDay = CLAMStartDay;

	return TRUE;
}

