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
 *	to teh function as a parameter. This means the call to execute_xpath_expression can be cleaned up by calling xmlXPathFreeObject to
 *	free up any memory allocated.
 *
 */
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
int
register_namespaces(xmlXPathContextPtr xpathCtx, const xmlChar* nsList) {
    xmlChar* nsListDup;
    xmlChar* prefix;
    xmlChar* href;
    xmlChar* next;

    assert(xpathCtx);
    assert(nsList);

    nsListDup = xmlStrdup(nsList);
    if(nsListDup == NULL) {
	fprintf(stderr, "Error: unable to strdup namespaces list\n");
	return(-1);
    }

    next = nsListDup;
    while(next != NULL) {
		/* skip spaces */
		while((*next) == ' ') next++;
		if((*next) == '\0') break;

		/* find prefix */
		prefix = next;
		next = (xmlChar*)xmlStrchr(next, '=');
		if(next == NULL) {
		    fprintf(stderr,"Error: invalid namespaces list format\n");
		    xmlFree(nsListDup);
		    return(-1);
		}
		*(next++) = '\0';

		/* find href */
		href = next;
		next = (xmlChar*)xmlStrchr(next, ' ');
		if(next != NULL) {
		    *(next++) = '\0';
		}

		/* do register namespace */
		if(xmlXPathRegisterNs(xpathCtx, prefix, href) != 0) {
		    fprintf(stderr,"Error: unable to register NS with prefix=\"%s\" and href=\"%s\"\n", prefix, href);
		    xmlFree(nsListDup);
		    return(-1);
		}
    }

    xmlFree(nsListDup);
    return(0);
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
xmlXPathObjectPtr
execute_xpath_expression(xmlDocPtr doc, const xmlChar* xpathExpr, const xmlChar* nsList) {
    xmlXPathContextPtr xpathCtx;
    xmlXPathObjectPtr xpathObj;

    assert(xpathExpr);

    /* Create xpath evaluation context */
    xpathCtx = xmlXPathNewContext(doc);
    if(xpathCtx == NULL) {
        fprintf(stderr,"Error: unable to create new XPath context\n");
        xmlFreeDoc(doc);
        return(NULL);
    }

    /* Register namespaces from list (if any) */
    if((nsList != NULL) && (register_namespaces(xpathCtx, nsList) < 0)) {
        fprintf(stderr,"Error: failed to register namespaces list \"%s\"\n", nsList);
        xmlXPathFreeContext(xpathCtx);
        //xmlFreeDoc(doc);
        return(NULL);
    }

    /* Evaluate xpath expression */
    xpathObj = xmlXPathEvalExpression(xpathExpr, xpathCtx);
    if(xpathObj == NULL) {
        fprintf(stderr,"Error: unable to evaluate xpath expression \"%s\"\n", xpathExpr);
        xmlXPathFreeContext(xpathCtx);
        //xmlFreeDoc(doc);
        return(NULL);
    }


    /* Cleanup */
   // xmlXPathFreeObject(xpathObj);
    xmlXPathFreeContext(xpathCtx);
//    xmlFreeDoc(doc);

    return xpathObj;
}

//TODO: Implement
char *getRecommendedValue(char *line){

	return "";
}

/**
 * \brief Create a new node appended to the cur node.
 *
 * This function will search through the original input file
 * and create a replacement node in the XML document.
 *
 */
void createNode(FILE *infile, xmlNodePtr cur, char *valueName, char *comment, char *units)
{
	double	value = 0;
    char	ch,  buf[200], seps[] = " ,\t\n";
    char	*varstr, *valuestr;
    int		buflen = 200;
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
		if ( (
				ch != '#') && (ch != ' ') &&
				(ch != '\n')&& (ch != '\t')
			)
		{
			/* it's a parameter line */
			varstr = strtok( buf, seps);

			if (strcmp(varstr, valueName) == 0) {

				valuestr = strtok( NULL, seps);

				if(valuestr == NULL)
					quit("\ncreateNode: %s parameter not found. Please ensure the format for this parameter is: \n%s value \n", valueName, valueName);
				if(strlen(valuestr) == 0){
					quit("\ncreateNode: %s parameter not found. Please ensure the format for this parameter is: \n%s value \n", valueName, valueName);
				}

				value = (double) atof(valuestr);

				/* Create the new node */
				commentNode = xmlNewComment(commentString);
				xmlAddChild(cur, commentNode);
				newnode = xmlNewTextChild(cur, NULL, valueName, valuestr);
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


void createNodeValueNextLine(FILE *infile, xmlNodePtr cur, char *valueName, char *comment, char *units)
{
    char	ch,  buf[200], seps[] = " ,\t\n";
    char	*varstr, *valuestr;
    int		buflen = 200;
	xmlNodePtr newnode, commentNode;
	char commentString[2000];

	strcpy(commentString, comment);
	strcat(commentString, ". Units = ");
	strcat(commentString, units);

   /* Loop for all lines */
    fseek(infile, 0L, 0);
    while (fgets(buf, buflen, infile) != NULL) {
		ch = buf[0];
		if ( (
				ch != '#') && (ch != ' ') &&
				(ch != '\n')&& (ch != '\t')
			)
		{
			/* it's a parameter line */
			varstr = strtok( buf, seps);

			if (strcmp(varstr, valueName) == 0) {

				valuestr = strtok( NULL, seps);

				if(valuestr == NULL)
					quit("\n%s parameter not found. Please ensure the format for this parameter is: \n%s value \n", valueName, valueName);
				if(strlen(valuestr) == 0){
					quit("\n%s parameter not found. Please ensure the format for this parameter is: \n%s value \n", valueName, valueName);
				}

				// Get the next line.
				fgets ( buf, buflen, infile );

				/* Create the new node */
				//newnode = xmlNewNode( NULL, valueName);
				//xmlAddChild(cur, newnode);
				/* Create the new node */
				commentNode = xmlNewComment(commentString);
				xmlAddChild(cur, commentNode);

				newnode = xmlNewTextChild(cur, NULL, valueName, buf);
			//	xmlSetProp(newnode, "comment", comment);
				return;

			}
		}
	}
    quit("createNode: Could not find %s\n", valueName);
}

int doesNodeExist(xmlDocPtr doc, char *xpath){
	xmlXPathObjectPtr node;
	int returnValue = 0;

	node = execute_xpath_expression(doc, xpath, NULL);

	if(node->nodesetval->nodeNr > 0)
		returnValue = 1;

	xmlXPathFreeObject(node);
	return returnValue;
}

xmlNodePtr getNode(xmlDocPtr doc, char *xpath){
	xmlXPathObjectPtr node;
	xmlNodePtr childNode = NULL;

	node = execute_xpath_expression(doc, xpath, NULL);

	if(node->nodesetval->nodeNr > 0)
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
xmlNodePtr createGroupingNode(xmlNodePtr cur, char *valueName, char *comment)
{
	xmlNodePtr newnode, commentNode;
	char commentString[200];

	strcpy(commentString, comment);
	strcat(commentString, ".");

	/* Create the new node */
	commentNode = xmlNewComment(commentString);
	xmlAddChild(cur, commentNode);

	newnode = xmlNewChild(cur, NULL, valueName, "");
	return newnode;
}


