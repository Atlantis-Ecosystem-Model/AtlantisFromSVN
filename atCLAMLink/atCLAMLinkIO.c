/*
 * atCLAMLinkIO.c
 *
 *  Created on: 23/11/2009
 *      Author: bec
 *
 *
 *
 *    This file contains functions to read in the XML file for the CLAM linkage module.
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
#include <atCLAMLink.h>
#include <atCLAMLinkPrivate.h>

int readCLAMLinkParams(MSEBoxModel *bm, char *fileName);

/*
 * For each of the indicators of interest
 */
void setupIndicatorImpactNumbers(MSEBoxModel *bm){

    int i;
    char    seps[] = ",";
    char    *valuestr;
    int count = 0;
    int maxCount = 0;

    /* Parse in the number of possible output states */
    for(i = 0; i < numOutputOptions; i++){

        count = 0;
        printf("CLAMOutputOptions[i].OutputStates = %s\n", CLAMOutputOptions[i].OutputStates);
        if(strlen(CLAMOutputOptions[i].OutputStates) > 0){
            valuestr = strtok(CLAMOutputOptions[i].OutputStates, seps);
            count++;
            while((valuestr = strtok(NULL, seps)) != NULL){
                count++;
            }
            CLAMOutputOptions[i].numStates = count;
        }else{
            CLAMOutputOptions[i].numStates = 0;
        }
        maxCount = max(maxCount, count);
    }
    bm->atCLAMLinkModule->maxNumOutputStates = maxCount;
}


int initCLAMLink(MSEBoxModel *bm){

    allocateCLAMLinkModule(bm);

    readCLAMLinkParams(bm, bm->CLAMLinkageprmIfname);

    /* Create the CLAM ini file */
    //createCLAMiniFile(bm);

    /*Link the indicators with the output values from the CLAM - also work out the number of possible output levels*/
    setupIndicatorImpactNumbers(bm);

    /* Allocate memory for the impact array */
    bm->atCLAMLinkModule->impact = AllocInit2DArrayDouble(bm->atCLAMLinkModule->maxNumOutputStates, bm->atCLAMLinkModule->numIndicators, 0.0);

    return TRUE;
}
int getCLAMScenarioID(char *name){
    int i;

    for(i = 0; i < numScenarioOptions; i++){
        if(strcmp(name, CLAMScenarioOptions[i].scenarioOptionName) == 0)
            return i;
    }
    return -1;
}

int getCLAMIndicatorID(MSEBoxModel *bm, char *name){
    int i;

    for(i = 0; i < bm->atCLAMLinkModule->numIndicators; i++){
        if(strcmp(name, bm->atCLAMLinkModule->indicators[i].CLAMOutputName) == 0)
            return i;
    }
    return -1;
}

int getCLAMOutputID(char *name){
    int i;

    for(i = 0; i < numOutputOptions; i++){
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
int readCLAMLinkParams(MSEBoxModel *bm, char *fileName) {

    char str[200];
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
        quit("readCLAMLinkParams: SetupGroupNode attribute group not found.\n");

    readXMLStringValue(ATLANTIS_ATTRIBUTE, TRUE, SetupGroupNode, "outputFolderName", bm->atCLAMLinkModule->outputFolderPath);
    readXMLStringValue(ATLANTIS_ATTRIBUTE, TRUE, SetupGroupNode, "outputFileName", bm->atCLAMLinkModule->outputFileName);
    readXMLStringValue(ATLANTIS_ATTRIBUTE, TRUE, SetupGroupNode, "inputFileName", bm->atCLAMLinkModule->inputFileName);
    readXMLStringValue(ATLANTIS_ATTRIBUTE, TRUE, SetupGroupNode, "iniFileName", bm->atCLAMLinkModule->iniFileName);
    readXMLStringValue(ATLANTIS_ATTRIBUTE, TRUE, SetupGroupNode, "startedFileName", bm->atCLAMLinkModule->startedFileName);
    readXMLStringValue(ATLANTIS_ATTRIBUTE, TRUE, SetupGroupNode, "errorFileName", bm->atCLAMLinkModule->errorFileName);
    readXMLStringValue(ATLANTIS_ATTRIBUTE, TRUE, SetupGroupNode, "finishedFileName", bm->atCLAMLinkModule->finishedFileName);

    readXMLStringValue(ATLANTIS_ATTRIBUTE, TRUE, SetupGroupNode, "pathToICMSBuilder", bm->atCLAMLinkModule->pathToICMSBuilder);
    readXMLStringValue(ATLANTIS_ATTRIBUTE, TRUE, SetupGroupNode, "ICMSProject", bm->atCLAMLinkModule->ICMSProject);
    readXMLStringValue(ATLANTIS_ATTRIBUTE, TRUE, SetupGroupNode, "ICMSDLL", bm->atCLAMLinkModule->ICMSDLL);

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

        bm->atCLAMLinkModule->numIndicators = indicatorList->nodesetval->nodeNr;
        bm->atCLAMLinkModule->indicators = malloc(sizeof(atCLAMIndicator) * bm->atCLAMLinkModule->numIndicators);
        bm->atCLAMLinkModule->indicatorScenarioLink = AllocInit2DArrayInt( numScenarioOptions, bm->atCLAMLinkModule->numIndicators, 0);

        printf("bm->atCLAMLinkModule->numIndicators  %d\n", bm->atCLAMLinkModule->numIndicators);

        /* Process each node in turn.  Note that because order doesn't
         * matter in the mapping array, we can just re-use
         * groupMapping index to index into the mapping array as well
         * as the xpath results array.  We also initialise ingroup,
         * which is the number of groups that are imported, based on
         * the configured mapping /destinations/, which is more robust
         * than the user configuring it. */
        for (indicatorID = 0; indicatorID < bm->atCLAMLinkModule->numIndicators; indicatorID++) {

            bm->atCLAMLinkModule->indicators[indicatorID].tracerID = 0;

            indicatorNode = indicatorList->nodesetval->nodeTab[indicatorID];

            node = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, indicatorNode, "TracerName");

            if (node == NULL)
                quit("readCLAMLinkParams: Error parsing the IndicatorList nodes. One of the nodes does not have a TracerName node\n");
            tracerName = getAtlantisNodeValueString(ATLANTIS_ATTRIBUTE, node);

            /* Find the tracer ID in the tinfo list */
            tracerID = getTracerID(bm, tracerName);
            if(tracerID == -1)
                quit("readCLAMLinkParams: Could not match the tracer %s with any known tracers in this model\n", tracerName);

            bm->atCLAMLinkModule->indicators[indicatorID].tracerID = tracerID;

            /* get the min and max values */
            readXMLStringValue(ATLANTIS_ATTRIBUTE, TRUE, indicatorNode, "CLAMOutputName", bm->atCLAMLinkModule->indicators[indicatorID].CLAMOutputName);

            readXMLValueDouble(ATLANTIS_ATTRIBUTE, 0, TRUE, indicatorNode, integer_check, "MinValue", &bm->atCLAMLinkModule->indicators[indicatorID].minValue);
            readXMLValueDouble(ATLANTIS_ATTRIBUTE, 0, TRUE, indicatorNode, integer_check, "MaxValue", &bm->atCLAMLinkModule->indicators[indicatorID].maxValue);
            readXMLValueInteger(ATLANTIS_ATTRIBUTE, 0, TRUE, indicatorNode, integer_check, "IndicatorLocation", &bm->atCLAMLinkModule->indicators[indicatorID].indicatorLocation);

            /* Link this CLAMoutputName to the values in the CLAMOutputOptions values */
            bm->atCLAMLinkModule->indicators[indicatorID].CLAMOutputIndex = getCLAMOutputID(bm->atCLAMLinkModule->indicators[indicatorID].CLAMOutputName);

            scenarioList = getAtlantisXMLNodeList(ATLANTIS_ATTRIBUTE_SUB_GROUP, indicatorNode, "ScenarioLinks");

            bm->atCLAMLinkModule->indicators[indicatorID].numScenarioLinks = scenarioList->nodesetval->nodeNr;

            if(bm->debug == clam_debug){
                printf("Indicator %s is linked to %d CLAM scenarios\n", tracerName, bm->atCLAMLinkModule->indicators[indicatorID].numScenarioLinks);
            }
            for (linkID = 0; linkID < bm->atCLAMLinkModule->indicators[indicatorID].numScenarioLinks; linkID++) {

               linkNode = scenarioList->nodesetval->nodeTab[linkID];

               node = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, linkNode, "CLAMScenario");

               if (node == NULL)
                   quit("readCLAMLinkParams: Error parsing the ScenarioLinks nodes. One of the nodes does not have a ScenarioName node\n");
               scenarioName = getAtlantisNodeValueString(ATLANTIS_ATTRIBUTE, node);

               /* find the sceanrio index */
               scenarioID = getCLAMScenarioID(scenarioName );
               if(scenarioID == -1)
                   quit("readCLAMLinkParams: Could not match the CLAM scenario %s with any known scenarios in this model\n", scenarioID);

            }
        }
    }

    //strcpy(linkData->commandLinesStr, "C:\\ICMS\\Builder\\ICMSBuilder.exe \"C:\\ICMS\\Builder\\Projects\\empty.icm\" autoPluginCLAM.dll");
    sprintf(bm->atCLAMLinkModule->commandLinesStr, "%s \"%s\" %s",bm->atCLAMLinkModule->pathToICMSBuilder,  bm->atCLAMLinkModule->ICMSProject, bm->atCLAMLinkModule->ICMSDLL);

    printf("bm->atCLAMLinkModule->->commandLinesStr = %s\n", bm->atCLAMLinkModule->commandLinesStr);
    bm->atCLAMLinkModule->processWaitTime = 1000 * 60* 2;
    bm->atCLAMLinkModule->startedWaitTime = 1000 * 60 *2;

    /* Clear the output folder before the CLAM model is called */
//    sprintf(str, "del /Q %s\\*.*", bm->atCLAMLinkModule->outputFolderPath);
//    printf("str = %s\n", str);
//    system(str);

    xmlXPathFreeObject(indicatorList);
    return TRUE;
}

