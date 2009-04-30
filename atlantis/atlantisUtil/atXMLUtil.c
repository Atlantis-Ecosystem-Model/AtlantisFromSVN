/**
 *
 *
 *
 *
 *
 *	Changes:
 *
 *	31-03-2009 Bec Gorton
 *
 *	Added the doesNodeExist function to replace calls made to getNodeValue that were just used to check if a node
 *	with the given xpath exists in the dom. doesNodeExist will return true is the given xpath exits in the dom. getNodeValue
 *	was leaking memory so this was changed to no longer return a pointer to a string - instead a destination string is passed
 *	to the function as a parameter. This means the call to execute_xpath_expression can be cleaned up by calling xmlXPathFreeObject to
 *	free up any memory allocated.
 *
 *	28-04-2009 Bec Gorton
 *	Moved the readXMLArray function into this file from the atecology code. This is a useful generic function that could be used
 *	by other modules to load xml data.
 *
 */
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

/* Comment out if attributes should be added as attributes not elements */
//#define ELEMENT_ATTRIBUTE

/**
 * register_namespaces:
 * @xpathCtx:		the pointer to an XPath context.
 * @nsList:		the list of known namespaces in
 *			"<prefix1>=<href1> <prefix2>=href2> ..." format.
 *
 * Registers namespaces from @nsList in @xpathCtx.
 *
 * Returns 0 on success and a negative value otherwise.
 */
int register_namespaces(xmlXPathContextPtr xpathCtx, const xmlChar* nsList) {
	xmlChar* nsListDup;
	xmlChar* prefix;
	xmlChar* href;
	xmlChar* next;

	assert(xpathCtx);
	assert(nsList);

	nsListDup = xmlStrdup(nsList);
	if (nsListDup == NULL) {
		fprintf(stderr, "Error: unable to strdup namespaces list\n");
		return (-1);
	}

	next = nsListDup;
	while (next != NULL) {
		/* skip spaces */
		while ((*next) == ' ')
			next++;
		if ((*next) == '\0')
			break;

		/* find prefix */
		prefix = next;
		next = (xmlChar*) xmlStrchr(next, '=');
		if (next == NULL) {
			fprintf(stderr, "Error: invalid namespaces list format\n");
			xmlFree(nsListDup);
			return (-1);
		}
		*(next++) = '\0';

		/* find href */
		href = next;
		next = (xmlChar*) xmlStrchr(next, ' ');
		if (next != NULL) {
			*(next++) = '\0';
		}

		/* do register namespace */
		if (xmlXPathRegisterNs(xpathCtx, prefix, href) != 0) {
			fprintf(
					stderr,
					"Error: unable to register NS with prefix=\"%s\" and href=\"%s\"\n",
					prefix, href);
			xmlFree(nsListDup);
			return (-1);
		}
	}

	xmlFree(nsListDup);
	return (0);
}

/**
 * execute_xpath_expression:
 * @filename:		the input XML filename.
 * @xpathExpr:		the xpath expression for evaluation.
 * @nsList:		the optional list of known namespaces in
 *			"<prefix1>=<href1> <prefix2>=href2> ..." format.
 *
 * Parses input XML file, evaluates XPath expression and prints results.
 *
 * Returns 0 on success and a negative value otherwise.
 */
xmlXPathObjectPtr execute_xpath_expression(xmlDocPtr doc,
		const xmlChar* xpathExpr, const xmlChar* nsList) {
	xmlXPathContextPtr xpathCtx;
	xmlXPathObjectPtr xpathObj;

	assert(xpathExpr);

	/* Create xpath evaluation context */
	xpathCtx = xmlXPathNewContext(doc);
	if (xpathCtx == NULL) {
		fprintf(stderr, "Error: unable to create new XPath context\n");
		xmlFreeDoc(doc);
		return (NULL);
	}

	/* Register namespaces from list (if any) */
	if ((nsList != NULL) && (register_namespaces(xpathCtx, nsList) < 0)) {
		fprintf(stderr, "Error: failed to register namespaces list \"%s\"\n",
				nsList);
		xmlXPathFreeContext(xpathCtx);
		//xmlFreeDoc(doc);
		return (NULL);
	}

	/* Evaluate xpath expression */
	xpathObj = xmlXPathEvalExpression(xpathExpr, xpathCtx);
	if (xpathObj == NULL) {
		fprintf(stderr, "Error: unable to evaluate xpath expression \"%s\"\n",
				xpathExpr);
		xmlXPathFreeContext(xpathCtx);
		//xmlFreeDoc(doc);
		return (NULL);
	}

	/* Cleanup */
	// xmlXPathFreeObject(xpathObj);
	xmlXPathFreeContext(xpathCtx);
	//    xmlFreeDoc(doc);

	return xpathObj;
}

void addCommentNode(xmlNodePtr rootNode, char *comment, char *units)
{
	xmlNodePtr commentNode;
	char commentString[2000];

	strcpy(commentString, comment);
	strcat(commentString, ". Units = ");
	strcat(commentString, units);
	commentNode = xmlNewComment((unsigned char *) commentString);
	xmlAddChild(rootNode, commentNode);

}

/**
 * \Add a property to the given node.
 *
 * This will either be done using an attribute or creating a new text child node.
 */

void addNodeProperty(xmlNodePtr attributeNode, char *attributeName, char *attributeValue){

#ifdef ELEMENT_ATTRIBUTE
	xmlNewTextChild(attributeNode, NULL, (unsigned char *)attributeName, (unsigned char *)attributeValue);
#else
	xmlNewProp(attributeNode, (unsigned char *)attributeName, (unsigned char *)attributeValue);
#endif

}

/**
 * \Add a property to the given node.
 *
 * This will either be done using an attribute or creating a new text child node.
 */

void setNodeProperty(xmlNodePtr attributeNode, char *attributeName, char *attributeValue){

#ifdef ELEMENT_ATTRIBUTE
	xmlXPathObjectPtr attributeValueNode;
	char xpath[1000];
	char *currentPath = (char *)xmlGetNodePath(attributeNode);
	sprintf(xpath, "%s/%s", currentPath, (unsigned char *) attributeName);
	printf("in setNodeProperty %s\n", xpath);
	free(currentPath);

	/* Need to see if the given attributeNode has a child called attributeName - if so then set its value */
	attributeValueNode = execute_xpath_expression(attributeNode->doc, (unsigned char *)xpath, NULL);
	if(attributeValueNode->nodesetval->nodeNr > 0)
		xmlSetProp(attributeValueNode->nodesetval->nodeTab[0], (unsigned char *)attributeName, (unsigned char *)attributeValue);
	else
		xmlNewTextChild(attributeNode, NULL, (unsigned char *)attributeName, (unsigned char *)attributeValue);

	xmlXPathFreeObject(attributeNode);
#else
	xmlSetProp(attributeNode, (unsigned char *)attributeName, (unsigned char *)attributeValue);
#endif

}

/**
 * \Add a property to the given node.
 *
 * This will either be done using an attribute or creating a new text child node.
 */

char *getNodeProperty(xmlNodePtr attributeNode, char *attributeName){

#ifdef ELEMENT_ATTRIBUTE
	xmlXPathObjectPtr attributeValueNode;
	char xpath[1000];
	char *currentPath = (char *)xmlGetNodePath(attributeNode);
	char *returnValue;
	sprintf(xpath, "%s/%s", currentPath, (unsigned char *) attributeName);
	free(currentPath);

	/* Need to see if the given attributeNode has a child called attributeName - if so then set its value */
	attributeValueNode = execute_xpath_expression(attributeNode->doc, (unsigned char *)xpath, NULL);
	if(attributeValueNode->nodesetval->nodeNr > 0)
		returnValue = (char *)xmlGetProp(attributeValueNode->nodesetval->nodeTab[0], (unsigned char *)attributeName);
	else
		returnValue = "";

	xmlXPathFreeObject(attributeNode);
	return returnValue;
#else
	return (char *)xmlGetProp(attributeNode, (unsigned char *)attributeName);
#endif

}


xmlNodePtr createAttributeGroup(xmlNodePtr parent, char *attributeName, char *commentString) {
	xmlNodePtr attributeNode;

	addCommentNode(parent, commentString, "");
	attributeNode = xmlNewChild(parent, NULL, (unsigned char *)"AttributeGroup", (unsigned char *)"");
	addNodeProperty(attributeNode,  "AttributeGroupName", attributeName);

	return attributeNode;
}

/**
 *
 *
 *
 *
 */
xmlNodePtr createAttribute(xmlNodePtr parent, char *attributeName, char *commentString, char *units, char *value) {

	xmlNodePtr attributeNode;

	addCommentNode(parent, commentString, units);
	attributeNode = xmlNewChild(parent, NULL, (unsigned char *)"Attribute", (unsigned char *)"");
	addNodeProperty(attributeNode,  "AttributeName", attributeName);
	printf("attributeName = %s\n", attributeName);

	addNodeProperty(attributeNode, "AttributeValue", value);

	return attributeNode;
}

xmlNodePtr getAttributeFromXPath(xmlDocPtr doc, char *xpath){

	xmlXPathObjectPtr attributeNode;
	char *returnValue;
	/**
	 * See if the node already exists.
	 */
	attributeNode = execute_xpath_expression(doc, (unsigned char *)xpath, NULL);

	if (attributeNode->nodesetval->nodeNr > 0) {
		returnValue = attributeNode->nodesetval->nodeTab[0];
	} else {
		returnValue = NULL;
	}

	xmlXPathFreeObject(attributeNode);
	return returnValue;
}


xmlNodePtr getAttribute(xmlNodePtr parent, char *attributeName){

	xmlXPathObjectPtr attributeNode;
	char xpath[1000];
	char *currentPath = (char *)xmlGetNodePath(parent);
	char *returnValue;

	sprintf(xpath, "%s/Attribute[AttributeName = %s]", currentPath, (unsigned char *) attributeName);
	printf("xpath = %s\n",xpath);
	free(currentPath);

	/**
	 * See if the node already exists.
	 */
	attributeNode = execute_xpath_expression(parent->doc, (unsigned char *)xpath, NULL);

	if (attributeNode->nodesetval->nodeNr > 0) {
		returnValue = attributeNode->nodesetval->nodeTab[0];
	} else {
		returnValue = NULL;
	}
	xmlXPathFreeObject(attributeNode);
	return returnValue;
}

/**
 *
 *
 *
 *
 */
void setAttributeValue(xmlNodePtr parent, char *attributeName, char *value) {

	xmlXPathObjectPtr attributeNode;
	char xpath[1000];
	char *currentPath = (char *)xmlGetNodePath(parent);

	sprintf(xpath, "%s/Attribute[AttributeName = %s]", currentPath, (unsigned char *) attributeName);
	free(currentPath);

	setAttributeValueFromXPath(parent->doc, xpath,  value);
}

/**
 *
 *
 *
 *
 */
void setAttributeValueFromXPath(xmlDocPtr doc, char *xpath, char *value) {

	xmlXPathObjectPtr attributeNode;

	attributeNode = execute_xpath_expression(doc, (unsigned char *)xpath, NULL);
	if(attributeNode->nodesetval->nodeNr > 0){
		setNodeProperty(attributeNode->nodesetval->nodeTab[0], "AttributeValue", value);
	}
	xmlXPathFreeObject(attributeNode);
}



xmlNodePtr createGroupAttribute(xmlNodePtr parent, int groupCode, char *value) {
	xmlNodePtr attributeNode;

	attributeNode = xmlNewChild(parent, NULL, (unsigned char *)"GroupAttribute", (unsigned char *)"");
	addNodeProperty(attributeNode,  "GroupName", FunctGroupArray[groupCode].groupCode);

	addNodeProperty(attributeNode, "GroupValue", value);
	return attributeNode;
}

void setGroupAttribute(xmlNodePtr parent, int groupCode, char *value) {
	xmlXPathObjectPtr attributeNode;
	char xpath[1000];
	char *currentPath = (char *)xmlGetNodePath(parent);

	sprintf(xpath, "%s/GroupAttribute[GroupName=%s]", currentPath, (unsigned char *) FunctGroupArray[groupCode].groupCode);
	printf("setGroupAttribute - xpath = %s\n",xpath);
	free(currentPath);

	attributeNode = execute_xpath_expression(parent->doc, (unsigned char *)xpath, NULL);
	if(attributeNode->nodesetval->nodeNr > 0){
			setNodeProperty(attributeNode->nodesetval->nodeTab[0], "GroupValue", value);
	}else{
		createGroupAttribute(parent, groupCode, value);
	}
	xmlXPathFreeObject(attributeNode);
}

xmlNodePtr getGroupAttribute(xmlNodePtr parent, int groupCode) {
	xmlXPathObjectPtr attributeNode;
	char xpath[1000];
	xmlNodePtr returnValue;
	char *currentPath = (char *)xmlGetNodePath(parent);

	sprintf(xpath, "%s/GroupAttribute[GroupName=%s]", currentPath, (unsigned char *) FunctGroupArray[groupCode].groupCode);
	printf("setGroupAttribute - xpath = %s\n",xpath);
	free(currentPath);

	attributeNode = execute_xpath_expression(parent->doc, (unsigned char *)xpath, NULL);
	if(attributeNode->nodesetval->nodeNr > 0){
		returnValue =  attributeNode->nodesetval->nodeTab[0];
	}else{
		returnValue = NULL;
	}
	xmlXPathFreeObject(attributeNode);
	return returnValue;
}



void setGroupAttributeAppend(xmlNodePtr parent, int groupCode, char *value, int append) {
	xmlXPathObjectPtr attributeNode;
	char xpath[1000];
	char *currentPath = (char *)xmlGetNodePath(parent);
	char *currentValue;
	char newNodeValue[200];

	sprintf(xpath, "%s/GroupAttribute[GroupName=%s]", currentPath, (unsigned char *) FunctGroupArray[groupCode].groupCode);
	printf("setGroupAttribute - xpath = %s\n",xpath);
	free(currentPath);

	attributeNode = execute_xpath_expression(parent->doc, (unsigned char *)xpath, NULL);
	if(attributeNode->nodesetval->nodeNr > 0){
			currentValue = getNodeProperty(attributeNode->nodesetval->nodeTab[0], "GroupValue");
			if(append == TRUE)
				sprintf(newNodeValue, "%s %s", value, currentValue);
			else
				sprintf(newNodeValue, "%s %s", currentValue, value);

			setNodeProperty(attributeNode->nodesetval->nodeTab[0], "GroupValue", newNodeValue);
	}else{
		createGroupAttribute(parent, groupCode, value);
	}
	xmlXPathFreeObject(attributeNode);
}


xmlNodePtr createAgeClassAttribute(xmlNodePtr parent, char *attributeName, char *value) {
	xmlNodePtr attributeNode;

	attributeNode = xmlNewChild(parent, NULL, (unsigned char *)"AgeClassAttribute", (unsigned char *)"");
	addNodeProperty(attributeNode,  "AgeClassName", attributeName);

	addNodeProperty(attributeNode, "AttributeValue", value);
	return attributeNode;
}



void setAgeClassAttribute(xmlNodePtr parent, char *attributeName, char *value) {
	xmlXPathObjectPtr attributeNode;
	char xpath[1000];
	char *currentPath = (char *)xmlGetNodePath(parent);

	sprintf(xpath, "%s/AgeClassAttribute[AgeClassName=%s]", currentPath, (unsigned char *) attributeName);
	printf("setGroupAttribute - xpath = %s\n",xpath);
	free(currentPath);

	attributeNode = execute_xpath_expression(parent->doc, (unsigned char *)xpath, NULL);
	if(attributeNode->nodesetval->nodeNr > 0){
			setNodeProperty(attributeNode->nodesetval->nodeTab[0], "AttributeValue", value);
	}else{
		createAgeClassAttribute(parent, attributeName, value);
	}
	xmlXPathFreeObject(attributeNode);
}

xmlNodePtr getAgeClassAttribute(xmlNodePtr parent, char *attributeName) {
	xmlXPathObjectPtr attributeNode;
	char xpath[1000];
	xmlNodePtr returnValue;
	char *currentPath = (char *)xmlGetNodePath(parent);

	sprintf(xpath, "%s/AgeClassAttribute[AgeClassName=%s]", currentPath, (unsigned char *) attributeName);
	printf("getAgeClassAttribute - xpath = %s\n",xpath);
	free(currentPath);

	attributeNode = execute_xpath_expression(parent->doc, (unsigned char *)xpath, NULL);
	if(attributeNode->nodesetval->nodeNr > 0){
		returnValue =  attributeNode->nodesetval->nodeTab[0];
	}else{
		returnValue = NULL;
	}
	xmlXPathFreeObject(attributeNode);
	return returnValue;
}

xmlNodePtr createCohortAttribute(xmlNodePtr parent, char *attributeName, char *value) {
	xmlNodePtr attributeNode;

	attributeNode = xmlNewChild(parent, NULL, (unsigned char *)"CohortAttribute", (unsigned char *)"");
	addNodeProperty(attributeNode,  "CohortName", attributeName);

	addNodeProperty(attributeNode, "AttributeValue", value);
	return attributeNode;
}



xmlNodePtr createTemporalAttribute(xmlNodePtr parent, char *attributeName, char *value) {
	xmlNodePtr attributeNode;

	attributeNode = xmlNewChild(parent, NULL, (unsigned char *)"TemporalAttribute", (unsigned char *)"");
	addNodeProperty(attributeNode,  "AttributeName", attributeName);

	addNodeProperty(attributeNode, "AttributeValue", value);
	return attributeNode;
}


void setTemporalAttribute(xmlNodePtr parent, char *attributeName, char *value) {
	xmlXPathObjectPtr attributeNode;
	char xpath[1000];
	char *currentPath = (char *)xmlGetNodePath(parent);

	sprintf(xpath, "%s/TemporalAttribute[AgeClassName=%s]", currentPath, (unsigned char *) attributeName);
	printf("setTemporalAttribute - xpath = %s\n",xpath);
	free(currentPath);

	attributeNode = execute_xpath_expression(parent->doc, (unsigned char *)xpath, NULL);
	if(attributeNode->nodesetval->nodeNr > 0){
			setNodeProperty(attributeNode->nodesetval->nodeTab[0], "AttributeValue", value);
	}else{
		createTemporalAttribute(parent, attributeName, value);
	}
	xmlXPathFreeObject(attributeNode);
}


xmlNodePtr getTemporalAttribute(xmlNodePtr parent, char *attributeName) {
	xmlXPathObjectPtr attributeNode;
	char xpath[1000];
	xmlNodePtr returnValue;
	char *currentPath = (char *)xmlGetNodePath(parent);

	sprintf(xpath, "%s/TemporalAttribute[AgeClassName=%s]", currentPath, (unsigned char *) attributeName);
	printf("getTemporalAttribute - xpath = %s\n",xpath);
	free(currentPath);

	attributeNode = execute_xpath_expression(parent->doc, (unsigned char *)xpath, NULL);
	if(attributeNode->nodesetval->nodeNr > 0){
		returnValue =  attributeNode->nodesetval->nodeTab[0];
	}else{
		returnValue = NULL;
	}
	xmlXPathFreeObject(attributeNode);
	return returnValue;
}



/**
 * \brief Create a new node appended to the cur node.
 *
 * This function will search through the original input file
 * and create a replacement node in the XML document.
 *
 */
void createNode(FILE *infile, xmlNodePtr cur, char *valueName, char *comment,
		char *units) {
	double value = 0;
	char ch, buf[200], seps[] = " ,\t\n";
	char *varstr, *valuestr;
	int buflen = 200;
	xmlNodePtr newnode;
	xmlNodePtr commentNode;
	char commentString[200];

	strcpy(commentString, comment);
	strcat(commentString, ". Units = ");
	strcat(commentString, units);

	/* Loop for all lines */
	fseek(infile, 0L, 0);
	while (fgets(buf, buflen, infile) != NULL) {
		ch = buf[0];
		if ((ch != '#') && (ch != ' ') && (ch != '\n') && (ch != '\t')) {
			/* it's a parameter line */
			varstr = strtok(buf, seps);

			if (strcmp(varstr, valueName) == 0) {

				valuestr = strtok(NULL, seps);

				if (valuestr == NULL)
					quit(
							"\ncreateNode: %s parameter not found. Please ensure the format for this parameter is: \n%s value \n",
							valueName, valueName);
				if (strlen(valuestr) == 0) {
					quit(
							"\ncreateNode: %s parameter not found. Please ensure the format for this parameter is: \n%s value \n",
							valueName, valueName);
				}

				value = (double) atof(valuestr);

				/* Create the new node */

				createAttribute(cur, valueName, commentString, units, valuestr);
				//				commentNode = xmlNewComment(commentString);
				//				xmlAddChild(cur, commentNode);
			//	addCommentNode(cur, commentString, units);
			//	newnode = xmlNewTextChild(cur, NULL, valueName, valuestr);
				//xmlSetProp(newnode, "comment", comment);
				//xmlSetProp(newnode, "RecommendedValue", getRecommendedValue(buf));
				//if(strlen(units) > 0)
				//		xmlSetProp(newnode, "units", units);
				return;

			}
		}
	}
	quit("createNode: Could not find %s\n", valueName);
}

void createNodeValueNextLine(FILE *infile, xmlNodePtr cur, char *valueName,
		char *comment, char *units) {
	char ch, buf[200], seps[] = " ,\t\n";
	char *varstr, *valuestr;
	int buflen = 200;
	xmlNodePtr newnode, commentNode;
	char commentString[2000];

	strcpy(commentString, comment);
	strcat(commentString, ". Units = ");
	strcat(commentString, units);

	/* Loop for all lines */
	fseek(infile, 0L, 0);
	while (fgets(buf, buflen, infile) != NULL) {
		ch = buf[0];
		if ((ch != '#') && (ch != ' ') && (ch != '\n') && (ch != '\t')) {
			/* it's a parameter line */
			varstr = strtok(buf, seps);

			if (strcmp(varstr, valueName) == 0) {

				valuestr = strtok(NULL, seps);

				if (valuestr == NULL)
					quit(
							"\n%s parameter not found. Please ensure the format for this parameter is: \n%s value \n",
							valueName, valueName);
				if (strlen(valuestr) == 0) {
					quit(
							"\n%s parameter not found. Please ensure the format for this parameter is: \n%s value \n",
							valueName, valueName);
				}

				// Get the next line.
				fgets(buf, buflen, infile);

				/* Create the new node */
				createAttribute(cur, valueName, commentString, units, valuestr);

				//newnode = xmlNewNode( NULL, valueName);
				//xmlAddChild(cur, newnode);
				/* Create the new node */
				//addCommentNode(cur, commentString, units);
				//				commentNode = xmlNewComment(commentString);
				//				xmlAddChild(cur, commentNode);

				//newnode = xmlNewTextChild(cur, NULL, valueName, buf);
				//	xmlSetProp(newnode, "comment", comment);
				return;

			}
		}
	}
	quit("createNode: Could not find %s\n", valueName);
}

int doesNodeExist(xmlDocPtr doc, char *xpath) {
	xmlXPathObjectPtr node;
	int returnValue = 0;

	node = execute_xpath_expression(doc, xpath, NULL);

	if (node->nodesetval->nodeNr > 0)
		returnValue = 1;

	xmlXPathFreeObject(node);
	return returnValue;
}

xmlNodePtr getNode(xmlDocPtr doc, char *xpath) {
	xmlXPathObjectPtr node;
	xmlNodePtr childNode = NULL;

	node = execute_xpath_expression(doc, xpath, NULL);

	if (node->nodesetval->nodeNr > 0)
		childNode = node->nodesetval->nodeTab[0];

	printf("freeing the node\n");

	xmlXPathFreeObject(node);
	//	quit("");
	return childNode;
}

/**
 * \brief Create a new node appended to the cur node.
 *
 * This function will search through the original input file
 * and create a replacement node in the XML document.
 *
 */
//xmlNodePtr createGroupingNode(xmlNodePtr cur, char *valueName, char *comment) {
//	xmlNodePtr newnode, commentNode;
//	char commentString[200];
//
//	strcpy(commentString, comment);
//	strcat(commentString, ".");
//
//	/* Create the new node */
//	addCommentNode(cur, comment, "");
//	//	commentNode = xmlNewComment(commentString);
//	//	xmlAddChild(cur, commentNode);
//
//	newnode = xmlNewChild(cur, NULL, valueName, "");
//	return newnode;
//}

/**
 *	\brief Read in an array of size from the given XML document at location xpath.
 *
 *	Will allocate memory for the array as well. Caller is responsible for freeing this memory.
 *	If doQuit is TRUE then the function will quit if no data is found at the specified location.
 *	checkArray is called with the given entry_type to ensure the read in value is the correct type.
 *	Possible entry_type values are:
 *
 *
 */
int readXMLArray(xmlDocPtr doc, char *xpath, int doQuit, FPTYPE **values,
		int size, int entry_type) {
	int i;
	FPTYPE val, lastval;
	int index = 0;
	char seps[] = " ";
	char *varStr;
	char *valueStr;

	xmlXPathObjectPtr node;
	char *value;

	node = execute_xpath_expression(doc, xpath, NULL);

	if (node->nodesetval->nodeNr > 0) {
		valueStr = xmlNodeGetContent(node->nodesetval->nodeTab[0]);
	} else {
		if (doQuit)
			quit("ERROR: %s not found\n", xpath);
	}

	if (values == NULL)
		quit("readXMLArray values is NULL");

	lastval = 0;
	*values = (FPTYPE *) malloc(size * sizeof(FPTYPE));

	// Read in value until size is reached.
	for (i = 0; i < size; ++i) {

		if (i == 0)
			// Get the first token in the line.
			varStr = strtok(valueStr, seps);
		else
			// Get the first token in the line.
			varStr = strtok(NULL, seps);

		if (varStr == NULL) {
			if (i == 0) {
				quit("readXMLArray: Can't read any array values for %s\n",
						xpath);
				return -1;
			} else {
				// not enough values - fill remainder with last value */
				printf(
						"readXMLArray: Filling to end of array %s with last value, %e\n",
						xpath, lastval);
				for (; i < size; ++i)
					(*values)[i] = lastval;
				break;
			}
		} else {
			val = atof(varStr);
			// A single value was located, so populate the array */
			(*values)[i] = val;
			lastval = val;
		}
	}

	free(valueStr);
	xmlXPathFreeObject(node);
	// Check the data is of the correct type.
	if (checkArray(values, size, entry_type, xpath))
		return index;

	return -1;
}

