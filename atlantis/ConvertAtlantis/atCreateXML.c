#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <signal.h>
#include <math.h>
#include <ctype.h>
#include <time.h>
#include <string.h>
#include <sjwlib.h>
#include <netcdf.h>
#include <assert.h>
#include <atlantisboxmodel.h>
#include <libxml/xmlmemory.h>
#include <libxml/parser.h>
#include <libxml/xpath.h>
#include <atXMLUtil.h>
#include <atlantisutil.h>

void setNodeValue(xmlDocPtr doc, char *xpath, char *valueStr) {
	xmlXPathObjectPtr node;

	node = execute_xpath_expression(doc, (unsigned char *)xpath, NULL);

	if (node->nodesetval->nodeNr > 0)
		xmlNodeSetContent(node->nodesetval->nodeTab[0], (unsigned char *)valueStr);

	xmlXPathFreeObject(node);
}

int getNodeValue(xmlDocPtr doc, char *xpath, int doQuit, char *value) {
	char *tempValue;
	xmlXPathObjectPtr node;
	printf("getNodeValue - xpath = %s\n", xpath);

	node = execute_xpath_expression(doc, (unsigned char *)xpath, NULL);

	/* If the parent node is not NULL we can just create the new node and add to the parent */
	//	if(node == NULL || node->nodesetval->nodeNr  == 0 )
	//		quit("%s node not found in XML\n", xpath);

	if (node->nodesetval->nodeNr > 0) {
		/* This is just ugly but it shoudl work - i should just be able to set the pointer */
		tempValue = (char *)xmlNodeGetContent(node->nodesetval->nodeTab[0]);
		strcpy(value, tempValue);
		free(tempValue);
		xmlXPathFreeObject(node);
		return 1;
	} else {

		if (doQuit)
			quit("getNodeValue - xpath %s not found", xpath);

		xmlXPathFreeObject(node);
		return 0;
	}
}
