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

/**
 *
 * This needs additional error checking.
 */
int readCLAMLinkParams(MSEBoxModel *bm, char *fileName) {

    xmlNodePtr IndicatorListNode;
    xmlDocPtr inputDoc;
    xmlNodePtr indicatorNode, node;
    xmlNodeSetPtr indicatorList;
    int indicatorID = 0;
    char *tracerName;
    int tracerID;
    inputDoc = xmlReadFile(fileName, NULL, 0);

    if (inputDoc == NULL) {
        quit("failed to read the CLAM link input files '%s'\n", fileName);
    }
    /* Read in each of the indicators */

    IndicatorListNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, inputDoc->children, "IndicatorList");
    if (IndicatorListNode == NULL)
        quit("IndicatorList: IndicatorList attribute group not found.\n");

    /* Read in each of the children of this node */
    if (IndicatorListNode->children == NULL) {
        /* We are not watching any indicators so we will never call the CLAM. - This must be an error ! */
        quit("readCLAMLinkParams: No indicators found to watch- the CLAM will never be called\n");
    }

    indicatorList = getAtlantisXMLNodeList(ATLANTIS_ATTRIBUTE, IndicatorListNode, "Indicator");

    if (indicatorList && indicatorList->nodeNr > 0) {
        if (bm->debug == clam_debug)
            printf("DEBUG: Reading in %d CLAM indicators.\n", indicatorList->nodeNr);

        bm->atCLAMLinkModule->numIndicators = indicatorList->nodeNr;
        bm->atCLAMLinkModule->indicators = malloc(sizeof(atCLAMIndicator) * bm->atCLAMLinkModule->numIndicators);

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

            indicatorNode = indicatorList->nodeTab[indicatorID];

            node = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, indicatorNode, "TracerName");

            if (node == NULL)
                quit("readCLAMLinkParams: Error parsing the IndicatorList nodes. One of the nodes does not have a TracerName node\n");
            tracerName = getAtlantisNodeValueString(ATLANTIS_ATTRIBUTE, node);

            /* Find the tracer ID in the tinfo list */
            tracerID = getTracerID(bm, tracerName);

            bm->atCLAMLinkModule->indicators[indicatorID].tracerID = tracerID;

            /* get the min and max values */
            node = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, indicatorNode, "minValue");
            if (node == NULL)
                quit("readCLAMLinkParams: Error parsing the IndicatorList nodes. One of the nodes does not have a minValue node\n");

            bm->atCLAMLinkModule->indicators[indicatorID].minValue = getAtlantisNodeValueDouble(ATLANTIS_ATTRIBUTE, node);

            node = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, indicatorNode, "maxValue");
            if (node == NULL)
                quit("readCLAMLinkParams: Error parsing the IndicatorList nodes. One of the nodes does not have a maxValue node\n");

            bm->atCLAMLinkModule->indicators[indicatorID].maxValue = getAtlantisNodeValueDouble(ATLANTIS_ATTRIBUTE, node);

        }
    }
    return TRUE;
}

