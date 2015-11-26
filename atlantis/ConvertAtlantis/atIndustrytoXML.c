/*
 * atIndustryXML.c
 *
 *  Created on: 21/11/2015
 *      Author: Beth Fulton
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
#include <atEconomic.h>
#include "convertXML.h"

/*
void economicFlagParamsXML(MSEBoxModel *bm, FILE *fp, char *fileName, xmlDocPtr doc, xmlNodePtr rootnode) {
    
    xmlNodePtr groupingNode, childGroupingNode;
    groupingNode = Util_XML_Create_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Economic_Flags", "", "", "");
    
    /* General economic fleet dynamics flags *
    Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "MultiPlanEffort", "Whether use base (Fulton) economic model (1) or Dan Holland model (0)", "", XML_TYPE_BOOLEAN,"1");
    Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "econweekly", "Whether use weekly step as finest step in economic model (1) or based on trip length (0)", "", XML_TYPE_BOOLEAN,"1");
    Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "quota_trading", "Whether allow quota trading (1) or not (0)", "", XML_TYPE_BOOLEAN,"1");
    
    Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "fish_withoutQ", "Whether fishing allowed without quota in hand (1) or not (0)", "", XML_TYPE_BOOLEAN,"0");
    Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "stochastic_effort", "Whether stochastic (1) or deterministic (0) effort allocation routines used with economic drivers", "",
                               XML_TYPE_BOOLEAN, "0");
    Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "flagallmonths",
                               "Whether readjust effort for all months (1) or only current month (0) when responding to size of actual catches", "", XML_TYPE_BOOLEAN,"0");
    Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "flagswitch", "Whether allowed to switch fleets at will (1) or not (0)", "", XML_TYPE_BOOLEAN,"0");
    Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "flagslowsell", "Whether a boat must leave everytime decomission trigger tripped (0) or not (1) if a marginal case", "",
                               XML_TYPE_BOOLEAN, "1");
    Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "flagsupp_allowed", "Allows flexible gear use (1) or not (0)", "", XML_TYPE_BOOLEAN,"0");
    Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "flagnewboat", "Allows new boats to enter subfleets", "", XML_TYPE_BOOLEAN,"1");
    Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "sp_by_sp", "Which quota trading model is used: 0 = packages, 1=species-by-species", "", XML_TYPE_BOOLEAN,"0");
    Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "flagLease", "Which lease price model to use: 0=Rich Little, 1=Newell", "", XML_TYPE_BOOLEAN,"0");
    Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "yr_horizon", "Time horizon of which long term depreciation etc considered over", "", XML_TYPE_INTEGER, "10");
    Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "interest_rate", "Interest rate", "", XML_TYPE_FLOAT, "5.5");
    
    Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "hist_only", "Whether use historic effort distribution (1) or dynamic based on economics (0)", "", XML_TYPE_BOOLEAN,"1");
    Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "hist_only_timeout",
                               "Day of run with hist_only is set back to 0 (so more dynamic effort allocation used) - currently assumed to be around end/start of calendar year",
                               "", XML_TYPE_FLOAT, "1824");
    Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "rescale_post_burnin", "Whether to rescale effort, catch, quota after the end of the burn-in period (1) or not (0) - so can do rapid depletion experiment", "", XML_TYPE_BOOLEAN,"0");
    Util_XML_Get_Value_Integer(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "rescale_post_burnin", &bm->rescale_post_burnin);
    
    Util_XML_Parse_Create_Node(
                               fp, fileName,
                               groupingNode,
                               "immed_cost_only",
                               "Use only variable (immediate) costs in effort allocation calculations (1) or use all costs (including fixed and capital costs) when determining effort levels (0)",
                               "", XML_TYPE_BOOLEAN,"0");
    Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "EconLimDemand", "Whether to limit trading based on potential effort levels vs days left in month (1) or not (0)", "",
                               XML_TYPE_BOOLEAN, "0");
    Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "month_scalar", "Scalar to indicate number of days per month to apply when calculating max_month_effort", "", XML_TYPE_FLOAT, "40.0");
    Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "minValue", "Minimum price per kg of fish", "", XML_TYPE_FLOAT, "0.01");
    
    Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "DVstart",
                               "Day of run when management using deemed values starts, Use a very large value if deemed values shouldn't be used.", "", XML_TYPE_INTEGER, "800000000");
    Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "TaxStart", "Day of run when management using taxes starts", "", XML_TYPE_INTEGER, "366666666660");
    Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "UseVPUE", "Flag to indicate whether using CPUE (0) or VPUE (1) to dictate effort distributions", "", XML_TYPE_BOOLEAN,"0");
    
    Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "prop_leave", "Proportion of the fleet that can leave in any one month", "", XML_TYPE_FLOAT, "0.02");
    Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "prop_switch", "Proportion of the fleet that can switch gears in any one month", "", XML_TYPE_FLOAT, "0.1");
    Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "prop_supp", "Proportion of the fleet that can flexibility supplement gears in any one month", "", XML_TYPE_FLOAT, "0.0");
    Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "prop_boatbound", "Lower bound on proportion of large fleets that remain through length of simulated period", "", XML_TYPE_FLOAT, "0.3");
    
    Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "UseConstPrice", "Whether use base (Fulton) economic model (1) or Dan Holland model (0)", "", XML_TYPE_BOOLEAN,"0");
    Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "UseMinValue", "Set price coefficients to zero in Newell model for species that have no landed price", "", XML_TYPE_FLOAT, "0");
    Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "OrigEconCalc", "Whether to use the original economic driver calculation (1) or use one that is total price - total cost ",
                               "", XML_TYPE_BOOLEAN,"0");
    Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "UseEconQuotaDefine", "", "", XML_TYPE_BOOLEAN,"1");
    
    Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "UseEconQuotaDefine", "Use the TAC as sety in harvest.prm (0) as in QuotaAlloc in this file (1)", "", XML_TYPE_BOOLEAN,"0");
    Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "flaglbs", "catch and cpue is in lbs (1=yes, 0=no)", "", XML_TYPE_BOOLEAN,"0");
    
    
    if(bm->rescale_post_burnin) {
        printf("Attempting to write xml for rescaling\n");
        
        childGroupingNode = Util_XML_Create_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Rescaling", "Rescaling for hsitrocial depletion experiments", "", "");
        
        Util_XML_Create_Node_Next_Line(fp, fileName, childGroupingNode, "ReScale_Eff", "Rescaling of effort for depletion experiement", "", XML_TYPE_FLOAT);
        Util_XML_Create_Node_Next_Line(fp, fileName, childGroupingNode, "ReScale_Cat", "Rescaling of catch for depletion experiement", "", XML_TYPE_FLOAT);
        
        printf("Done write\n");
    }
    
    
}
 
 void ByCatch_Incentives_XML(MSEBoxModel *bm, FILE *fp, char *fileName, xmlDocPtr doc, xmlNodePtr rootnode) {
 
	xmlNodePtr groupingNode;
	groupingNode = Util_XML_Create_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Bycatch_Incentives", "Bycatch incentives flags", "", "");
 
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "UsingEffortIncentive",
 "Whether using effort-based incentives (0=no, 1=yes) - i.e. using ITE and effort penalties if fish in certain places etc", "", XML_TYPE_BOOLEAN,"0");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "BycatchCountDiscards", " Whether bycatch counted in discards (0=no, 1-yes)", "", XML_TYPE_BOOLEAN,"0");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "TemporalBycatchAvoid",
 "Whether taking temporal exposure to bycatch species (and discards) into account when scheduling effort (0=no, 1=yes)", "", XML_TYPE_BOOLEAN,"0");
	Util_XML_Parse_Create_Node(fp, fileName, groupingNode, "SpatialBycatchAvoid",
 "Whether using non-penalty/non-cap incentives to steer fleets away from areas where they discard the most (0=no, 1=yes)", "", XML_TYPE_BOOLEAN,"0");
 }
*/


void Convert_Industry_To_XML(MSEBoxModel *bm, char *fileName, char *outputFileName) {
    xmlDocPtr doc;
    xmlNodePtr rootnode, attributeGroupNode;
    FILE *fp;
    
    /* Init libxml */
    xmlInitParser();
    LIBXML_TEST_VERSION
    
    if ((fp = Open_Input_File(bm->inputFolder,fileName, "rt")) == NULL) {
        quit("Cannot open industry input file %s%s\n", bm->inputFolder, fileName);
    }
    
    doc = xmlNewDoc((unsigned char *) "1.0");
    if (doc == NULL) {
        fprintf(stderr, "Document not created successfully. \n");
        return;
    }
    
    rootnode = xmlNewDocNode(doc, NULL, (const xmlChar*) "AtlantisIndustry", NULL);
    xmlDocSetRootElement(doc, rootnode);
    
    IndustryFlagParamsXML(bm, fp, fileName, doc, rootnode);
    HumanPrm_XML(bm, fp, fileName, doc, rootnode);
    TerrestrialPrm_XML(bm, fp, fileName, doc, rootnode);
    SuitabilitiesPrm_XML(bm, fp, fileName, doc, rootnode);
    ShippingPrm_XML(bm, fp, fileName, doc, rootnode);
    SettlementPrm_XML(bm, fp, fileName, doc, rootnode);
    
    attributeGroupNode = Util_XML_Get_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode->doc->children, "Industry_Flags");
    if (attributeGroupNode == NULL)
        quit("Industry_Flags attribute group not found in input file %s.\n", fileName);
    
    /* Save to the output file */
    xmlSaveFormatFileDestFolder(bm->destFolder, outputFileName, doc, 1);
    xmlFreeDoc(doc);
    fclose(fp);
    
    /* Shutdown libxml */
    xmlCleanupParser();
    return;
}
