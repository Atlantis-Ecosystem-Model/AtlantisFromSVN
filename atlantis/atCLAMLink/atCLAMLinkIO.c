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
int Get_CLAM_ScenarioID(char *name){
    int i;

    for(i = 0; i < numScenarioOptions; i++){
        if(strcmp(name, CLAMScenarioOptions[i].scenarioOptionName) == 0)
            return i;
    }
    return -1;
}
/**
 * \brief Get the index of the CLAM indicator with the given name.
 */
int Get_CLAM_IndicatorID(MSEBoxModel *bm, char *name){
    int i;

    for(i = 0; i < numIndicators; i++){
        if(strcmp(name, indicators[i].CLAMOutputName) == 0)
            return i;
    }
    return -1;
}

/**
 * \brief Get the index of the CLAM output indicator with the given name.
 */
int Get_CLAM_OutputID(char *name){
    int i;

    for(i = 0; i < numClamIndicators; i++){
        if(strcmp(name, CLAMOutputOptions[i].outputOptionName) == 0)
            return i;
    }
    return -1;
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

    xmlNodePtr IndicatorListNode, SetupGroupNode, indicatorNode, node, linkNode;
    xmlDocPtr inputDoc;
    int indicatorID = 0, linkID = 0, tracerID, scenarioID;
    char *tracerName, *scenarioName, *currentPath;
    xmlXPathObjectPtr indicatorList, scenarioList;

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

    /* Read in each of the indicators */
    IndicatorListNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, inputDoc->children, "IndicatorList");
    if (IndicatorListNode == NULL)
        quit("IndicatorList: IndicatorList attribute group not found.\n");

    currentPath = (char *) xmlGetNodePath(IndicatorListNode);
    printf("currentPath = %s\n", currentPath);

    indicatorList = getAtlantisXMLNodeList(ATLANTIS_ATTRIBUTE_SUB_GROUP, IndicatorListNode, "Indicator");

    printf("indicatorList->nodesetval->nodeNr = %d\n",indicatorList->nodesetval->nodeNr);
    if (indicatorList && indicatorList->nodesetval->nodeNr > 0) {
        if (bm->debug == clam_debug)
            printf("DEBUG: Reading in %d CLAM indicators.\n", indicatorList->nodesetval->nodeNr);

        numIndicators = indicatorList->nodesetval->nodeNr;
        indicators = malloc(sizeof(atCLAMIndicator) * numIndicators);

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
            if(tracerID == -1)
                quit("Read_CLAM_Link_Params: Could not match the tracer %s with any known tracers in this model\n", tracerName);

            indicators[indicatorID].tracerID = tracerID;

            /* get the min and max values */
            readXMLStringValue(ATLANTIS_ATTRIBUTE, TRUE, indicatorNode, "CLAMOutputName", indicators[indicatorID].CLAMOutputName);

            readXMLValueDouble(ATLANTIS_ATTRIBUTE, 0, TRUE, indicatorNode, no_checking, "MinValue", &indicators[indicatorID].minValue);
            readXMLValueDouble(ATLANTIS_ATTRIBUTE, 0, TRUE, indicatorNode, no_checking, "MaxValue", &indicators[indicatorID].maxValue);
            readXMLValueDouble(ATLANTIS_ATTRIBUTE, 0, TRUE, indicatorNode, no_checking, "IdealValue", &indicators[indicatorID].idealValue);
            readXMLValueInteger(ATLANTIS_ATTRIBUTE, 0, TRUE, indicatorNode, integer_check, "IndicatorLocation", &indicators[indicatorID].indicatorLocation);

            /* Link this CLAMoutputName to the values in the CLAMOutputOptions values */
            indicators[indicatorID].CLAMOutputIndex = Get_CLAM_OutputID(indicators[indicatorID].CLAMOutputName);
            fprintf(bm->logFile, "name = %s, index - %d\n", indicators[indicatorID].CLAMOutputName, indicators[indicatorID].CLAMOutputIndex);

            scenarioList = getAtlantisXMLNodeList(ATLANTIS_ATTRIBUTE_SUB_GROUP, indicatorNode, "ScenarioLinks");

            indicators[indicatorID].numScenarioLinks = scenarioList->nodesetval->nodeNr;

            if(bm->debug == clam_debug){
                printf("Indicator %s is linked to %d CLAM scenarios\n", tracerName, indicators[indicatorID].numScenarioLinks);
            }
            for (linkID = 0; linkID < indicators[indicatorID].numScenarioLinks; linkID++) {

               linkNode = scenarioList->nodesetval->nodeTab[linkID];

               node = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, linkNode, "CLAMScenario");

               if (node == NULL)
                   quit("Read_CLAM_Link_Params: Error parsing the ScenarioLinks nodes. One of the nodes does not have a ScenarioName node\n");
               scenarioName = getAtlantisNodeValueString(ATLANTIS_ATTRIBUTE, node);

               /* find the scenario index */
               scenarioID = Get_CLAM_ScenarioID(scenarioName );
               if(scenarioID == -1)
                   quit("Read_CLAM_Link_Params: Could not match the CLAM scenario %s with any known scenarios in this model\n", scenarioID);

               fprintf(bm->logFile, "scenarioName  = %s, scenarioID = %d\n", scenarioName, scenarioID);
               /* Store the index of the scenario for later use */
               indicators[indicatorID].scenarioLinks[linkID] = scenarioID;
            }
        }
    }

    //strcpy(linkData->commandLinesStr, "C:\\ICMS\\Builder\\ICMSBuilder.exe \"C:\\ICMS\\Builder\\Projects\\empty.icm\" autoPluginCLAM.dll");
    sprintf(commandLinesStr, "%s \"%s\" %s",pathToICMSBuilder,  ICMSProject, ICMSDLL);

    printf("->commandLinesStr = %s\n", commandLinesStr);
    processWaitTime = 1000 * 60* 2;
    startedWaitTime = 1000 * 60 *2;

    /* Clear the output folder before the CLAM model is called */
//    sprintf(str, "del /Q %s\\*.*", outputFolderPath);
//    printf("str = %s\n", str);
//    system(str);

    xmlXPathFreeObject(indicatorList);
    return TRUE;
}


