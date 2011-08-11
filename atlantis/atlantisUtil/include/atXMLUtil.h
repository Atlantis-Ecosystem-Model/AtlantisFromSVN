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

#include <libxml/xpathInternals.h>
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
	XML_TYPE_FLOAT = 0, XML_TYPE_INTEGER = 1, XML_TYPE_BOOLEAN = 2, XML_TYPE_FLOATARRAY = 3, XML_TYPE_INTEGERARRAY = 4, XML_TYPE_LOOKUP = 5, BOOLEANARRAY = 6, XML_TYPE_LOOKUPARRAY = 7, XML_TYPE_STRING = 8
} AtlantisXMLATTRIBUTETYPES;

typedef enum {
	SP_TURNED_ON = 0,
	SP_ALL = 1,
	SP_VERTS = 2,
	SP_REMIN_CONTRIB = 3,
	SP_NOT_DET = 4,
	SP_SED_BACT = 5,
	SP_AGE_STRUCTURED = 6,
	SP_PREDATOR = 7,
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
	SP_NOT_PP = 27,/* All groups except primary producers and detritus */
	SP_POP_LIM = 28,	/* infauna and filter feeders */
	SP_AGE_DIET = 29,
	SP_VERTS_HOME_RANGE = 30
} AtlantisSPECIESPARAMTYPES;

typedef struct {
	char tag[100]; // The tag to insert
	int paramID;
	char regEx[500];
	int checkType;
	double divider;
	AtlantisSPECIESPARAMTYPES paramType;
} SpeciesParamStruct;

#define NUM_ATLANTIS_NODE_TYPES 9
extern char AtlantisXMLObjectNAMES[NUM_ATLANTIS_NODE_TYPES][3][100];
extern char AtlantisXMLAttributeTypeStrings[9][100];

/**
 * XML util functions
 */
double Util_XML_Read_Value(char *fileName, int type, int localecotest, int isRequired, xmlNodePtr doc, int entry_type, char *valueName);
int Util_XML_Get_Value_Time(char *fileName, int type, int localecotest, int isRequired, xmlNodePtr parent, int entry_type, char *valueName, double *val);

/* General purpose functions */
xmlNodePtr Util_XML_Parse_Create_Node(FILE *infile, char *fileName, xmlNodePtr cur, char *valueName, char *comment, char *units, int type,
		char *recommendedValue);
xmlNodePtr Util_XML_Create_Node_Next_Line(FILE *infile, char *fileName, xmlNodePtr cur, char *valueName, char *comment, char *units, int type);

int Util_XML_Read_Array_Integer(int type, char *fileName, xmlNodePtr parent, int entry_type, char *key, int **p, int size);
int Util_XML_Read_Array_Double(int type, char *fileName, char *errorPath, xmlNodePtr parent, int entry_type, char *key, double **p, int size);

void Util_XML_Set_Node_Property(xmlNodePtr attributeNode, char *attributeName, char *attributeValue);
void Util_XML_Add_Node_Property(xmlNodePtr attributeNode, char *attributeName, char *attributeValue);

xmlNodePtr Util_XML_Create_Lookup_Node(xmlNodePtr parent);
xmlNodePtr Util_XML_Create_Lookup_Value_Node(xmlNodePtr parent, char *value, char *description);

xmlNodePtr Util_XML_Create_Node(int type, xmlNodePtr parent, char *attributeName, char *commentString, char *units, char *value);
xmlNodePtr Util_XML_Get_Node(int type, xmlNodePtr parent, char *attributeName);
xmlXPathObjectPtr Util_XML_Get_Node_List(int type, xmlNodePtr parent, char *attributeName);
xmlNodePtr Util_XML_Get_Or_Create_Node(int type, xmlNodePtr parent, char *attributeName);
void Util_XML_Set_Node_Value(int type, xmlNodePtr parent, char *attributeName, char *value);
void Util_XML_Replace_Node_Value(int type, xmlNodePtr parent, char *attributeName, char *value, int size, int replaceIndex);

double Util_XML_Get_Node_Value_Double(int type, xmlNodePtr node);
int Util_XML_Get_Node_Value_Int(char *fileName, int type, xmlNodePtr node);
char *Util_XML_Get_Node_Value_String(int type, xmlNodePtr node);

int Util_XML_Get_Value_String(char *fileName, int type, int isRequired, xmlNodePtr parent, char *valueName, char *returnValue);
int Util_XML_Get_Value_Double(char *fileName, int type, int localecotest, int isRequired, xmlNodePtr parent, int entry_type, char *valueName,
		double *returnValue);
int
		Util_XML_Get_Value_Integer(char *fileName, int type, int localecotest, int isRequired, xmlNodePtr parent, int entry_type, char *valueName,
				int *returnValue);

char *Util_Get_Node_Name(xmlNodePtr node);

//void Util_XML_Read_Species_Param(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, int paramID);
//int Util_XML_Get_Param_Index(SpeciesParamStruct array[], int size, int paramID);
//
//double Util_XML_Get_Species_Node_Value(xmlNodePtr parent, int paramID, int guild, SpeciesParamStruct *paramStruct);

//extern SpeciesParamStruct speciesParamStructArray[tot_prms];
//extern SpeciesParamStruct cohortSpeciesParamStructArray[cohortDepParams];


/* Functions that are used to load information about fisheries */

#endif /*ATXMLUTIL_H_*/
