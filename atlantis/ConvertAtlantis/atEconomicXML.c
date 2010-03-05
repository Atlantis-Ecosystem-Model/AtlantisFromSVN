/*
 * atEconomicXML.c
 *
 *  Created on: 03/03/2010
 *      Author: bec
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
#include <atlantisutil.h>
//#include <atAssessLib.h>
#include "convertXML.h"
#include <libxml/xmlmemory.h>
#include <libxml/parser.h>
#include <libxml/xpath.h>

void createMarketXMLNodes(MSEBoxModel *bm, xmlNodePtr parent) {

	xmlNodePtr groupNode, groupingNode;
	int index;
	char str[200];

	groupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, "Market_Intercept", "", "", "");
	for (index = 0; index < bm->K_num_markets; index++) {
		sprintf(str, "Market_%d", index);
		groupNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE, groupingNode, str, "", "", "");
	}
	groupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, "Market_Trend", "", "", "");
	for (index = 0; index < bm->K_num_markets; index++) {
		sprintf(str, "Market_%d", index);
		groupNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE, groupingNode, str, "", "", "");
	}
	groupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, "Market_Autocoefft", "Overall market specific coefficient", "", "");
	for (index = 0; index < bm->K_num_markets; index++) {
		sprintf(str, "Market_%d", index);
		groupNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE, groupingNode, str, "", "", "");
	}
}

void MarketXML(MSEBoxModel *bm, xmlNodePtr parent, char *str, char *valueStr) {

	char newValueStr[5000]; /* the value string once it has been padded with 0 values for the non fished groups */
	int index;
	char paramStr[200];
	xmlNodePtr groupingNode;
	char *lastLetter;

	/* Pad the valueStr*/
	padFishedSpeciesValues(bm, valueStr, newValueStr);

	/* find the parent node */
	if (strcmp(str, "MARKET_intercept")) {
		groupingNode = getOrCreateAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, "Market_Intercept");
	} else if (strcmp(str, "MARKET_trend")) {
		groupingNode = getOrCreateAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, "Market_Trend");
	} else if (strcmp(str, "MARKET_autocoefft")) {
		groupingNode = getOrCreateAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, "Market_Autocoefft");
	} else {
		quit("MarketXML: Unrecognised option %s\n", str);
	}


	lastLetter = str + strlen(str) - 1;
	index = atoi(lastLetter) - 1;

	sprintf(paramStr, "Market_%d", index);

	setAtlantisXMLNodeValue(ATLANTIS_FISHERY_ATTRIBUTE, parent, paramStr, newValueStr);

}

void economicFlagParamsXML(MSEBoxModel *bm, FILE *fp, xmlDocPtr doc, xmlNodePtr rootnode) {

	xmlNodePtr groupingNode;
	groupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Economic_Parameters", "", "", "");

	/* General economic fleet dynamics flags */
	createNode(fp, groupingNode, "MultiPlanEffort", "Whether use base (Fulton) economic model (1) or Dan Holland model (0)", "", BOOLEAN, "1");
	createNode(fp, groupingNode, "UseConstPrice", "Whether use base (Fulton) economic model (1) or Dan Holland model (0)", "", BOOLEAN, "1");
	createNode(fp, groupingNode, "UseEconQuotaDefine", "Use the TAC as sety in harvest.prm (0) as in QuotaAlloc in this file (1)", "", BOOLEAN, "1");
	createNode(fp, groupingNode, "UseMinValue", "Set price coefficients to zero in Newell model for species that have no landed price", "", FLOAT, "1");

	createNode(fp, groupingNode, "econweekly", "Whether use weekly step as finest step in economic model (1) or based on trip length (0)", "", BOOLEAN, "1");
	createNode(fp, groupingNode, "quota_trading", "Whether allow quota trading (1) or not (0)", "", BOOLEAN, "1");

	createNode(fp, groupingNode, "fish_withoutQ", "Whether fishing allowed without quota in hand (1) or not (0)", "", BOOLEAN, "1");
	createNode(fp, groupingNode, "stochastic_effort", "Whether stochastic (1) or deterministic (0) effort allocation routines used with economic drivers", "",
			BOOLEAN, "1");

	createNode(fp, groupingNode, "flagallmonths",
			"Whether readjust effort for all months (1) or only current month (0) when responding to size of actual catches", "", BOOLEAN, "1");

	createNode(fp, groupingNode, "flagswitch", "Whether allowed to switch fleets at will (1) or not (0)", "", BOOLEAN, "1");
	createNode(fp, groupingNode, "flagslowsell", "Whether a boat must leave everytime decomission trigger tripped (0) or not (1) if a marginal case", "",
			BOOLEAN, "1");
	createNode(fp, groupingNode, "flagsupp_allowed", "Allows flexible gear use (1) or not (0)", "", BOOLEAN, "1");

	createNode(fp, groupingNode, "flagnewboat", "Allows new boats to enter subfleets", "", BOOLEAN, "1");
	createNode(fp, groupingNode, "sp_by_sp", "Which quota trading model is used: 0=species-by-species, 1=packages", "", BOOLEAN, "1");
	createNode(fp, groupingNode, "flagLease", "Which lease price model to use: 0=Rich Little, 1=Newell", "", BOOLEAN, "1");
	createNode(fp, groupingNode, "yr_horizon", "Time horizon of which long term depreciation etc considered over", "", INTEGER, "1");

	createNode(fp, groupingNode, "interest_rate", "Interest rate", "", FLOAT, "1");

	createNode(fp, groupingNode, "hist_only", "Whether use historic effort distribution (1) or dynamic based on economics (0)", "", BOOLEAN, "1");
	createNode(fp, groupingNode, "hist_only_timeout",
			"Day of run with hist_only is set back to 0 (so more dynamic effort allocation used) - currently assumed to be around end/start of calendar year",
			"", FLOAT, "1");

	createNode(fp, groupingNode, "prop_leave", "Proportion of the fleet that can leave in any one month", "", FLOAT, "1");
	createNode(fp, groupingNode, "prop_switch", "Proportion of the fleet that can switch gears in any one month", "", FLOAT, "1");
	createNode(fp, groupingNode, "prop_supp", "Proportion of the fleet that can flexibilty supplement gears in any one month", "", FLOAT, "1");
	createNode(fp, groupingNode, "prop_boatbound", "Lower bound on proportion of large fleets that remain through length of simulated period", "", FLOAT, "1");
}

void ByCatch_Incentives_XML(MSEBoxModel *bm, FILE *fp, xmlDocPtr doc, xmlNodePtr rootnode) {

	xmlNodePtr groupingNode;
	groupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Bycatch_Incentives", "Bycatch incentives flags", "", "");

	createNode(fp, groupingNode, "UsingEffortIncentive",
			"Whether using effort-based incentives (0=no, 1=yes) - i.e. using ITE and effort penalties if fish in certain places etc", "", BOOLEAN, "1");
	createNode(fp, groupingNode, "BycatchCountDiscards", " Whether bycatch counted in discards (0=no, 1-yes)", "", BOOLEAN, "1");
	createNode(fp, groupingNode, "TemporalBycatchAvoid",
			"Whether taking temporal exposure to bycatch species (and discards) into account when scheduling effort (0=no, 1=yes)", "", BOOLEAN, "1");
	createNode(fp, groupingNode, "SpatialBycatchAvoid",
			"Whether using non-penalty/non-cap incentives to steer fleets away from areas where they discard the most (0=no, 1=yes)", "", BOOLEAN, "1");
}

void Market_Characteristics_XML(MSEBoxModel *bm, FILE *fp, xmlDocPtr doc, xmlNodePtr rootnode) {

	xmlNodePtr groupingNode;
	groupingNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, " Market_Characteristics", "Bycatch incentives flags", "", "");

	parseFile(
			bm,
			fp,
			groupingNode,
			"FisheryTargetSpecies",
			"^MARKET_",
			"The scalar needed vs base sale prices entered below to give individual market value intercepts of the autoregression sale price model for each fished species",
			"", FLOATARRAY, bm->K_num_tot_sp, TRUE, createMarketXMLNodes, MarketXML);
}

void Convert_Economic_To_XML(MSEBoxModel *bm, char *fileName, char *outputFileName) {
	xmlDocPtr doc;
	xmlNodePtr rootnode;
	FILE *fp;

	/* Init libxml */
	xmlInitParser();
	LIBXML_TEST_VERSION

	if ((fp = fopen(fileName, "rt")) == NULL) {
		quit("Cannot open economic input file. \n");
	}

	doc = xmlNewDoc((unsigned char *) "1.0");

	if (doc == NULL) {
		fprintf(stderr, "Document not created successfully. \n");
		return;
	}

	rootnode = xmlNewDocNode(doc, NULL, (const xmlChar*) "AtlantisEconomic", NULL);
	xmlDocSetRootElement(doc, rootnode);

	economicFlagParamsXML(bm, fp, doc, rootnode);
	ByCatch_Incentives_XML(bm, fp, doc, rootnode);
	Market_Characteristics_XML(bm, fp, doc, rootnode);

	/* Save to the output file */
	xmlSaveFile(outputFileName, doc);
	xmlFreeDoc(doc);
	fclose(fp);

	/* Shutdown libxml */
	xmlCleanupParser();
	return;
}
