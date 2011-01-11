/**
 *  Revisions:
 *
 *  07-07-2009 Bec Gorton
 *  Added the fishery node types to the AtlantisXMLObjectType enum definition.
 *
 *
 *  09-07-2009 Bec Gorton
 *  Added the AtlantisXMLATTRIBUTETYPES enum to define the possible attribute types.
 *
 *  29-01-2010 Bec Gorton
 *  Moved the SpeciesParamStruct into this header file.
 *
 */

#ifndef ATXMLUTIL_H_
#define ATXMLUTIL_H_

#include <libxml/xmlmemory.h>
#include <libxml/parser.h>
#include <libxml/xpath.h>

typedef enum {
	ATLANTIS_ATTRIBUTE_GROUP,
	ATLANTIS_ATTRIBUTE_SUB_GROUP,
	ATLANTIS_ATTRIBUTE,
	ATLANTIS_GROUP_ATTRIBUTE,
	ATLANTIS_AGE_CLASS_ATTRIBUTE,
	ATLANTIS_TEMPORAL_ATTRIBUTE,
	ATLANTIS_COHORT_ATTRIBUTE,
	ATLANTIS_FISHERY_ATTRIBUTE,
	ATLANTIS_FISHERY_GROUP_ATTRIBUTE
} AtlantisXMLObjectType;

typedef enum {
	ATTRIBUTE_TYPE = 0, ATTRIBUTE_NAME = 1, ATTRIBUTE_VALUE = 2
} AtlantisXMLATTRIBUTES;

typedef enum {
	FLOAT = 0, INTEGER = 1, BOOLEAN = 2, FLOATARRAY = 3, INTEGERARRAY = 4, LOOKUP = 5, BOOLEANARRAY = 6, LOOKUPARRAY = 7
} AtlantisXMLATTRIBUTETYPES;

typedef enum {
	SP_TURNED_ON = 0,
	SP_ALL = 1,
	SP_VERTS = 2,
	SP_NOT_DET = 3,
	SP_SED_BACT = 4,
	SP_AGE_STRUCTURED = 5,
	SP_PREDATOR = 6,
	SP_CONSUMER = 7,
	SP_INVERT_PREDATORS = 8,
	SP_Q10 = 9,
	SP_BIOTURB = 10,
	SP_INF = 11,
	SP_KN = 12,
	SP_PP = 13,
	SP_MICROALGAE = 14,
	SP_MACROPHYTE = 15,
	SP_OXYGEN = 16,
	SP_SED_EP_FF = 17,
	SP_BASAL = 18,
	SP_HORIZONATAL_MOVE = 19,
	SP_MOVEMENT = 20,
	SP_FISHED = 21,
	SP_IMPACTED = 22,
	SP_MORT = 23,
	SP_TIME = 24,
	SP_TIME_AGE = 25,
	SP_MORT_NOT_PP = 26,
	SP_NOT_PP = 27/* All groups except primary producers and detritus */
} AtlantisSPECIESPARAMTYPES;

typedef struct {
	char tag[100]; // The tag to insert
	int paramID;
	char regEx[500];
	int checkType;
	double divider;
	AtlantisSPECIESPARAMTYPES paramType;
} SpeciesParamStruct;

extern char AtlantisXMLObjectNAMES[9][3][100];
extern char AtlantisXMLAttributeTypeStrings[8][100];
extern SpeciesParamStruct speciesParamStructArray[tot_prms];
extern SpeciesParamStruct cohortSpeciesParamStructArray[cohortDepParams];

/* General purpose functions */
xmlNodePtr createNode(FILE *infile, char *fileName, xmlNodePtr cur, char *valueName, char *comment, char *units, int type, char *recommendedValue);
xmlNodePtr createNodeValueNextLine(FILE *infile, char *fileName, xmlNodePtr cur, char *valueName, char *comment, char *units, int type);

xmlXPathObjectPtr execute_xpath_expression(xmlDocPtr doc, const xmlChar* xpathExpr, const xmlChar* nsList);

void setNodeValue(xmlDocPtr doc, char *xpath, char *valueStr);
int doesNodeExist(xmlDocPtr doc, char *xpath);
xmlNodePtr getNode(xmlDocPtr doc, char *xpath);

int checkArray(FPTYPE **p, int sized, int entry_type, char *key);
int readXMLArray(xmlDocPtr doc, char *xpath, int doQuit, FPTYPE **values, int size, int entry_type);
int readAtlantisXMLIntArrayChecked(int type, char *fileName, xmlNodePtr parent, int entry_type, char *key, int **p, int size);
int readAtlantisXMLArrayChecked(int type, char *fileName, xmlNodePtr parent, int entry_type, char *key, double **p, int size);
int readXMLArrayInt(xmlDocPtr doc, char *xpath, int doQuit, int **values, int size, int entry_type);

char *getNodeProperty(xmlNodePtr attributeNode, char *attributeName);
void setNodeProperty(xmlNodePtr attributeNode, char *attributeName, char *attributeValue);
void addNodeProperty(xmlNodePtr attributeNode, char *attributeName, char *attributeValue);

xmlNodePtr createAtlantisLookupXMLNode(xmlNodePtr parent);
xmlNodePtr createAtlantisLookupValueXML(xmlNodePtr parent, char *value, char *description);

xmlNodePtr createAtlantisXMLNode(int type, xmlNodePtr parent, char *attributeName, char *commentString, char *units, char *value);
xmlNodePtr getAtlantisXMLNode(int type, xmlNodePtr parent, char *attributeName);
xmlXPathObjectPtr getAtlantisXMLNodeList(int type, xmlNodePtr parent, char *attributeName);
xmlNodePtr getOrCreateAtlantisXMLNode(int type, xmlNodePtr parent, char *attributeName);
void setAtlantisXMLNodeValue(int type, xmlNodePtr parent, char *attributeName, char *value);
void setAtlantisXMLNodeValueReplace(int type, xmlNodePtr parent, char *attributeName, char *value, int size, int replaceIndex);

FPTYPE getAtlantisNodeValueDouble(int type, xmlNodePtr node);
int getAtlantisNodeValueInt(int type, xmlNodePtr node);
char *getAtlantisNodeValueString(int type, xmlNodePtr node);
int readXMLStringValue(char *fileName, int type, int isRequired, xmlNodePtr parent, char *valueName, char *returnValue);
int readXMLValueDouble(char *fileName,int type, int localecotest, int isRequired, xmlNodePtr parent, int entry_type, char *valueName, double *returnValue);
int readXMLValueInteger(char *fileName, int type, int localecotest, int isRequired, xmlNodePtr parent, int entry_type, char *valueName, int *returnValue);

FPTYPE readXMLValue(char *fileName, int type,  int localecotest, int isRequired, xmlNodePtr doc, int entry_type, char *valueName);

void readSpeciesParamValues(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, int paramID);
int getSpeciesParamIndex(SpeciesParamStruct array[], int size, int paramID);
double getSpeciesNodeValue(xmlNodePtr parent, int paramID, int guild, SpeciesParamStruct *paramStruct);

/* Functions that are used to load information about fisheries */

#endif /*ATXMLUTIL_H_*/
