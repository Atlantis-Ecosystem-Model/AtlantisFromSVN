/*******************************************************************//**
\file
\brief  Definitions of utility XML functions.



	Revisions:

	28-10-2009 Bec Gorton
	Added code to convert the assessment input file into XML.

*********************************************************************/
#include <libxml/xmlmemory.h>
#include <libxml/parser.h>
#include <libxml/xpath.h>

#include <regex.h>
#include <hash.h>
#include <regExUtil.h>
#include <atXMLUtil.h>

int at_compileRegExpression(regex_t *regBuffer, char *str);

void convertBiolToXML(MSEBoxModel *bm, char *fileName, char *outputFileName);
void convertHarvestToXML(MSEBoxModel *bm, char *fileName, char *outputFileName);
void convertManagementToXML(MSEBoxModel *bm, char *fileName, char *outputFileName);
void convertAssessToXML(MSEBoxModel *bm, char *fileName, char *outputFileName);
void convertImplementationToXML(MSEBoxModel *bm, char *fileName, char *outputFileName);
void Convert_Economic_To_XML(MSEBoxModel *bm, char *fileName, char *outputFileName);

xmlXPathObjectPtr execute_xpath_expression(xmlDocPtr doc, const xmlChar* xpathExpr, const xmlChar* nsList);
void setNodeValue(xmlDocPtr doc, char *xpath, char *valueStr);
int getNodeValue(xmlDocPtr doc, char *xpath, int doQuit, char *value);

int readXMLArray(xmlDocPtr doc, char *xpath, int doQuit, FPTYPE **values, int size, int entry_type);
void addCommentNode(xmlNodePtr rootNode, char *comment, char *units);

/* Useful functions in the atBiolConvert code that are used by the other files */
xmlNodePtr parseFileSingleLine(MSEBoxModel *bm, FILE *inputFP, xmlNodePtr parent, char *tag, char *regEx, char *comment, char *units, int type,
		char *recommendedValue,  int required, void(*initFP)(MSEBoxModel *bm, xmlNodePtr parent), void(*fp)(MSEBoxModel *bm, xmlNodePtr parent, char *str, char *valueStr));

xmlNodePtr parseFile(MSEBoxModel *bm, FILE *inputFP, xmlNodePtr cur, char *tag, char *regEx, char *comment, char *units, int type, int length, int required, void(*initFP)(
		MSEBoxModel *bm, xmlNodePtr parent), void(*fp)(MSEBoxModel *bm, xmlNodePtr parent, char *str, char *valueStr));

void InitInvertSpeciesXML(MSEBoxModel *bm, xmlNodePtr parent);
void InitAgeStructuredSpeciesXML(MSEBoxModel *bm, xmlNodePtr parent);
void InitAdJuvSpeciesXML(MSEBoxModel *bm, xmlNodePtr parent);
void InitVertSpeciesZeroValuesXML(MSEBoxModel *bm, xmlNodePtr parent);

extern char *cohortStrings[];
void SpeciesLastXMLFunction(MSEBoxModel *bm, xmlNodePtr parent, char *str, char *valueStr);

void InitSpeciesZeroValuesXML(MSEBoxModel *bm, xmlNodePtr parent);

/* useful functions in the harvest file */
void SpeciesNodeXML(MSEBoxModel *bm, xmlNodePtr parent, char *str, char *valueStr, char *paramStr);
void createFishedSpeciesXMLNodes(MSEBoxModel *bm, xmlNodePtr parent);
void createImpactedSpeciesXMLNodes(MSEBoxModel *bm, xmlNodePtr parent);

void FisheryLastXMLFunction(MSEBoxModel *bm, xmlNodePtr parent, char *str, char *valueStr);
void FisheriesNodeXML(MSEBoxModel *bm, xmlNodePtr parent, char *str, char *valueStr, char *paramStr);
void createFisheryXMLNodes(MSEBoxModel *bm, xmlNodePtr parent);
xmlNodePtr createHarvestGroupParamXML(MSEBoxModel *bm, FILE *inputFP, xmlNodePtr parent, int paramID, char *tag, char *regEx, char *comment, char *units,
		int type, char *recommendedValue);
xmlNodePtr createHarvestFisheryGroupParamXML(MSEBoxModel *bm, FILE *inputFP, xmlNodePtr parent, int paramID, char *tag, char *regEx, char *comment,
		char *units, int type);
void createFishedGroupsChangeXML(MSEBoxModel *bm, FILE *fp, xmlDocPtr doc, xmlNodePtr parent, char *paramName, char *comment);
void padImpactedSpeciesValues(MSEBoxModel *bm, char *valueStr, char *newValueStr);
void padFishedSpeciesValues(MSEBoxModel *bm, char *valueStr, char *newValueStr);
void padVertebrateSpeciesValues(MSEBoxModel *bm, char *valueStr, char *newValueStr);

void createImpactedSpeciesParam(MSEBoxModel *bm, xmlNodePtr parent, char *str, char *valueStr);
void createFishedSpeciesParam(MSEBoxModel *bm, xmlNodePtr parent, char *str, char *valueStr);
void createVertebrateSpeciesParam(MSEBoxModel *bm, xmlNodePtr parent, char *str, char *valueStr);
void createFisheriesParam(MSEBoxModel *bm, xmlNodePtr parent, char *str, char *valueStr);

void padVertebrateSpeciesNode(MSEBoxModel *bm, FILE *infile, xmlNodePtr cur, char *valueName, char *comment, char *units, int type);
void createFisheryChangeXML(MSEBoxModel *bm, FILE *fp, xmlDocPtr doc, xmlNodePtr parent, char *paramName, char *comment, char *multParam);

xmlNodePtr createHarvestParamXML(MSEBoxModel *bm, FILE *inputFP, xmlNodePtr parent, int paramID, char *tag, char *regEx, char *comment, char *units, int type,
		char *recommendedValue);
