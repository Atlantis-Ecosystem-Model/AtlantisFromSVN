#ifndef ATXMLUTIL_H_
#define ATXMLUTIL_H_

#include <libxml/xmlmemory.h>
#include <libxml/parser.h>
#include <libxml/xpath.h>

/* General purpose functions */
void createNode(FILE *infile, xmlNodePtr cur, char *valueName, char *comment, char *units);
void createNodeValueNextLine(FILE *infile, xmlNodePtr cur, char *valueName, char *comment, char *units);

xmlXPathObjectPtr
execute_xpath_expression(xmlDocPtr doc, const xmlChar* xpathExpr, const xmlChar* nsList);

void setNodeValue(xmlDocPtr doc, char *xpath, char *valueStr);
int doesNodeExist(xmlDocPtr doc, char *xpath);
xmlNodePtr getNode(xmlDocPtr doc, char *xpath);

int checkArray(FPTYPE **p, int sized, int entry_type, char *key);
int readXMLArray(xmlDocPtr doc, char *xpath, int doQuit, FPTYPE **values, int size, int entry_type);


xmlNodePtr createAttributeGroup(xmlNodePtr parent, char *attributeName, char *commentString);
xmlNodePtr createAttribute(xmlNodePtr parent, char *attributeName, char *commentString, char *units, char *value);
void setAttributeValueFromXPath(xmlDocPtr doc, char *xpath, char *value);

xmlNodePtr getAttribute(xmlNodePtr parent, char *attributeName);
void setGroupAttributeAppend(xmlNodePtr parent, int groupCode, char *value, int append);
xmlNodePtr getAttributeFromXPath(xmlDocPtr doc, char *xpath);

xmlNodePtr createGroupAttribute(xmlNodePtr parent, int groupCode, char *value);
void setGroupAttribute(xmlNodePtr parent, int groupCode, char *value);
xmlNodePtr getGroupAttribute(xmlNodePtr parent, int groupCode);

xmlNodePtr createAgeClassAttribute(xmlNodePtr parent, char *attributeName, char *value);
void setAgeClassAttribute(xmlNodePtr parent, char *attributeName, char *value);
xmlNodePtr getAgeClassAttribute(xmlNodePtr parent, char *attributeName);

xmlNodePtr createTemporalAttribute(xmlNodePtr parent, char *attributeName, char *value);
void setTemporalAttribute(xmlNodePtr parent, char *attributeName, char *value);
xmlNodePtr getTemporalAttribute(xmlNodePtr parent, char *attributeName);

xmlNodePtr createCohortAttribute(xmlNodePtr parent, char *attributeName, char *value);

#endif /*ATXMLUTIL_H_*/
