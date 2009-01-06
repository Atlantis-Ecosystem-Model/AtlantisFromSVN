#include <libxml/xmlmemory.h>
#include <libxml/parser.h>
#include <libxml/xpath.h>

void convertBiolToXML(MSEBoxModel *bm, char *fileName, char *outputFileName);

/* General purpose functions */
void createNode(FILE *infile, xmlNodePtr cur, char *valueName, char *comment);

xmlXPathObjectPtr
execute_xpath_expression(xmlDocPtr doc, const xmlChar* xpathExpr, const xmlChar* nsList);

void setNodeValue(xmlDocPtr doc, char *xpath, char *valueStr);
char *getNodeValue(xmlDocPtr doc, char *xpath);


int readXMLArray(FPTYPE **values, int size, char *valueStr, int entry_type);
