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
xmlNodePtr createGroupingNode(xmlNodePtr cur, char *valueName, char *comment);

#endif /*ATXMLUTIL_H_*/
