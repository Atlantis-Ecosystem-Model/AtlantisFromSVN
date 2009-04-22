#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <ctype.h>
#include <malloc.h>
#include <assert.h>
#include <libxml/xmlmemory.h>
#include <libxml/parser.h>
#include <libxml/xpath.h>


void addCommentNode(xmlNodePtr rootNode, char *comment, char *units)
{
	xmlNodePtr commentNode;
	char commentString[2000];

	strcpy(commentString, comment);
	strcat(commentString, ". Units = ");
	strcat(commentString, units);
	commentNode = xmlNewComment(commentString);
	xmlAddChild(rootNode, commentNode);

}
void setNodeValue(xmlDocPtr doc, char *xpath, char *valueStr)
{
	xmlXPathObjectPtr node;

	node = execute_xpath_expression(doc, xpath, NULL);

	if(node->nodesetval->nodeNr > 0)
		xmlNodeSetContent(node->nodesetval->nodeTab[0], valueStr);

	xmlXPathFreeObject(node);
}


int getNodeValue(xmlDocPtr doc, char *xpath, int doQuit, char *value)
{
	char *tempValue;
	xmlXPathObjectPtr node;
	printf("getNodeValue - xpath = %s\n", xpath);

	node = execute_xpath_expression(doc, xpath, NULL);

	/* If the parent node is not NULL we can just create the new node and add to the parent */
//	if(node == NULL || node->nodesetval->nodeNr  == 0 )
//		quit("%s node not found in XML\n", xpath);

	if(node->nodesetval->nodeNr > 0){
		/* This is just ugly but it shoudl work - i should just be able to set the pointer */
		tempValue = xmlNodeGetContent(node->nodesetval->nodeTab[0]);
		strcpy(value, tempValue);
		free(tempValue);
		xmlXPathFreeObject(node);
		return 1;
	}else{

		if(doQuit)
			quit("getNodeValue - xpath %s not found", xpath);

		xmlXPathFreeObject(node);
		return 0;
	}
}
