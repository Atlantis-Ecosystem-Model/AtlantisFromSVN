/*******************************************************************//**
 \file
 \brief  Definitions of utility XML functions.



 Revisions:

 28-10-2009 Bec Gorton
 Added code to convert the assessment input file into XML.

 15-11-2010 Bec Gorton
 Removed the references to the hash table code.

 *********************************************************************/
#include <libxml/xmlmemory.h>
#include <libxml/parser.h>
#include <libxml/xpath.h>

#include <regex.h>
#include <atXMLUtil.h>

#define elementsof(x)	(sizeof(x)/sizeof(x[0]))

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

/**
 * These define the type of error checking done when parameters are read in.
 */
typedef enum {
	GENERAL_VERT_MOVEMENT = 0
} AtlantisGeneralParamTypes;

/* Useful functions in the atBiolConvert code that are used by the other files */
xmlNodePtr parseFileSingleLine(MSEBoxModel *bm, FILE *inputFP, char *fileName, xmlNodePtr parent, char *tag, char *regEx, char *comment, char *units, int type,
		char *recommendedValue, int required, void(*initFP)(MSEBoxModel *bm,  xmlNodePtr parent), void(*fp)(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *str,
				char *valueStr));

xmlNodePtr parseFile(MSEBoxModel *bm, FILE *inputFP,char *fileName,  xmlNodePtr cur, char *tag, char *regEx, char *comment, char *units, int type, int length, int required,
		void(*initFP)(MSEBoxModel *bm, xmlNodePtr parent), void(*fp)(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *str, char *valueStr));

void InitAgeStructuredSpeciesXML(MSEBoxModel *bm, xmlNodePtr parent);
void InitVertSpeciesZeroValuesXML(MSEBoxModel *bm,  xmlNodePtr parent);

extern char *cohortStrings[];
void SpeciesLastXMLFunction(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *str, char *valueStr);

void InitSpeciesZeroValuesXML(MSEBoxModel *bm, xmlNodePtr parent);

/* useful functions in the harvest file */
void SpeciesNodeXML(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *str, char *valueStr, char *paramStr);
void createFishedSpeciesXMLNodes(MSEBoxModel *bm, xmlNodePtr parent);
void createImpactedSpeciesXMLNodes(MSEBoxModel *bm,  xmlNodePtr parent);

void FisheryLastXMLFunction(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *str, char *valueStr);
void FisheriesNodeXML(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *str, char *valueStr, char *paramStr);
void createFisheryXMLNodes(MSEBoxModel *bm, xmlNodePtr parent);
xmlNodePtr createHarvestGroupParamXML(MSEBoxModel *bm, FILE *inputFP, xmlNodePtr parent, int paramID, char *tag, char *regEx, char *comment, char *units,
		int type, char *recommendedValue);
xmlNodePtr createHarvestFisheryGroupParamXML(MSEBoxModel *bm, FILE *inputFP, char *fileName, xmlNodePtr parent, int paramID, char *comment,
		char *units, int type);
void createFishedGroupsChangeXML(MSEBoxModel *bm, FILE *fp, char *fileName, xmlDocPtr doc, xmlNodePtr parent, char *paramName, char *comment);
void padImpactedSpeciesValues(MSEBoxModel *bm, char *valueStr, char *newValueStr);
void padFishedSpeciesValues(MSEBoxModel *bm, char *valueStr, char *newValueStr);

void createImpactedSpeciesParam(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *str, char *valueStr);
void createFishedSpeciesParam(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *str, char *valueStr);
void createVertebrateSpeciesParam(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *str, char *valueStr);
void createFisheriesParam(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *str, char *valueStr);

void createFisheryChangeXML(MSEBoxModel *bm, FILE *fp, char *fileName, xmlDocPtr doc, xmlNodePtr parent, char *paramName, char *comment, char *multParam);

xmlNodePtr createHarvestParamXML(MSEBoxModel *bm, FILE *inputFP, char *fileName, xmlNodePtr parent, int paramID, char *comment, char *units, int type,
		char *recommendedValue);
