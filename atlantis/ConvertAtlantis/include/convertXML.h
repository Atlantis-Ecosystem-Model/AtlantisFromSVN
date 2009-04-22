#include <libxml/xmlmemory.h>
#include <libxml/parser.h>
#include <libxml/xpath.h>

void convertBiolToXML(MSEBoxModel *bm, char *fileName, char *outputFileName);

xmlXPathObjectPtr
execute_xpath_expression(xmlDocPtr doc, const xmlChar* xpathExpr, const xmlChar* nsList);

void setNodeValue(xmlDocPtr doc, char *xpath, char *valueStr);

int getNodeValue(xmlDocPtr doc, char *xpath, int doQuit, char *value);


int readXMLArray(xmlDocPtr doc, char *xpath, int doQuit, FPTYPE **values, int size, int entry_type);
xmlNodePtr createGroupingNode(xmlNodePtr cur, char *valueName, char *comment);
void addCommentNode(xmlNodePtr rootNode, char *comment, char *units);
