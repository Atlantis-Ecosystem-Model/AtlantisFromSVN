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
    ATTRIBUTE_TYPE = 0,
    ATTRIBUTE_NAME = 1,
    ATTRIBUTE_VALUE = 2
} AtlantisXMLATTRIBUTES;



typedef enum {
    FLOAT = 0,
    INTEGER = 1,
    BOOLEAN = 2,
    FLOATARRAY = 3,
    INTEGERARRAY = 4,
    LOOKUP = 5,
    BOOLEANARRAY = 6,
    LOOKUPARRAY = 7
} AtlantisXMLATTRIBUTETYPES;


typedef struct
{
    char        tag[100];        // The tag to insert
    int         paramID;
    int			checkType;
    double		divider;
}  SpeciesParamStruct;


extern char AtlantisXMLObjectNAMES[9][3][100];
extern char AtlantisXMLAttributeTypeStrings[8][100];
extern SpeciesParamStruct speciesParamStructArray[tot_prms];

/* General purpose functions */
xmlNodePtr createNode(FILE *infile, xmlNodePtr cur, char *valueName, char *comment, char *units, int type, char *recommendedValue);
xmlNodePtr createNodeValueNextLine(FILE *infile, xmlNodePtr cur, char *valueName, char *comment, char *units, int type);

xmlXPathObjectPtr
execute_xpath_expression(xmlDocPtr doc, const xmlChar* xpathExpr, const xmlChar* nsList);

void setNodeValue(xmlDocPtr doc, char *xpath, char *valueStr);
int doesNodeExist(xmlDocPtr doc, char *xpath);
xmlNodePtr getNode(xmlDocPtr doc, char *xpath);

int checkArray(FPTYPE **p, int sized, int entry_type, char *key);
int readXMLArray(xmlDocPtr doc, char *xpath, int doQuit, FPTYPE **values, int size, int entry_type);
int readAtlantisXMLArrayChecked(int type, xmlNodePtr parent, int entry_type, char *key, double **p, int size);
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
int  readXMLStringValue(int type, int isRequired, xmlNodePtr parent, char *valueName, char *returnValue);
int  readXMLValueDouble(int type, int localecotest, int isRequired, xmlNodePtr parent, int entry_type, char *valueName, double *returnValue);
int  readXMLValueInteger(int type, int localecotest, int isRequired, xmlNodePtr parent, int entry_type, char *valueName, int *returnValue);

FPTYPE  readXMLValue(int type, int localecotest, int isRequired, xmlNodePtr doc, int entry_type, char *valueName);
void 	readSpeciesParamValues(MSEBoxModel *bm, xmlNodePtr parent, int paramID);
int getSpeciesParamIndex(SpeciesParamStruct array[], int size, int paramID);
double getSpeciesNodeValue(xmlNodePtr parent, int paramID, int guild, SpeciesParamStruct *paramStruct);
#endif /*ATXMLUTIL_H_*/
