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
	FLOAT = 0, INTEGER = 1, BOOLEAN = 2, FLOATARRAY = 3, INTEGERARRAY = 4, LOOKUP = 5, BOOLEANARRAY = 6, LOOKUPARRAY = 7, STRING = 8
} AtlantisXMLATTRIBUTETYPES;

typedef enum {
	SP_TURNED_ON = 0,
	SP_ALL = 1,
	SP_VERTS = 2,
	SP_NOT_DET = 3,
	SP_SED_BACT = 4,
	SP_AGE_STRUCTURED = 5,
	SP_PREDATOR = 6,
	SP_INVERT_PREDATORS = 7,
	SP_Q10 = 8,
	SP_BIOTURB = 9,
	SP_INF = 10,
	SP_KN = 11,
	SP_PP = 12,
	SP_MICROALGAE = 13,
	SP_MACROPHYTE = 14,
	SP_OXYGEN = 15,
	SP_SED_EP_FF = 16,
	SP_BASAL = 17,
	SP_HORIZONATAL_MOVE = 18,
	SP_MOVEMENT = 19,
	SP_FISHED = 20,
	SP_IMPACTED = 21,
	SP_MORT = 22,
	SP_TIME = 23,
	SP_TIME_AGE = 24,
	SP_MORT_NOT_PP = 25,
	SP_NOT_PP = 26,/* All groups except primary producers and detritus */
	SP_POP_LIM = 27,	/* infauna and filter feeders */
	SP_AGE_DIET = 28,
	SP_VERTS_HOME_RANGE = 29
} AtlantisSPECIESPARAMTYPES;

typedef struct {
	char tag[100]; // The tag to insert
	int paramID;
	char regEx[500];
	int checkType;
	FPTYPE divider;
	AtlantisSPECIESPARAMTYPES paramType;
} SpeciesParamStruct;

#define NUM_ATLANTIS_NODE_TYPES 9
extern char AtlantisXMLObjectNAMES[NUM_ATLANTIS_NODE_TYPES][3][100];
extern char AtlantisXMLAttributeTypeStrings[9][100];
extern SpeciesParamStruct speciesParamStructArray[tot_prms];
extern SpeciesParamStruct cohortSpeciesParamStructArray[cohortDepParams];


/* Functions that are used to load information about fisheries */

#endif /*ATXMLUTIL_H_*/
