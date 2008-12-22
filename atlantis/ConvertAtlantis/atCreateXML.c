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
        return(-1);
    }

    /* Register namespaces from list (if any) */
    if((nsList != NULL) && (register_namespaces(xpathCtx, nsList) < 0)) {
        fprintf(stderr,"Error: failed to register namespaces list \"%s\"\n", nsList);
        xmlXPathFreeContext(xpathCtx);
        //xmlFreeDoc(doc);
        return(-1);
    }

    /* Evaluate xpath expression */
    xpathObj = xmlXPathEvalExpression(xpathExpr, xpathCtx);
    if(xpathObj == NULL) {
        fprintf(stderr,"Error: unable to evaluate xpath expression \"%s\"\n", xpathExpr);
        xmlXPathFreeContext(xpathCtx);
        //xmlFreeDoc(doc);
        return(-1);
    }


    /* Cleanup */
   // xmlXPathFreeObject(xpathObj);
    xmlXPathFreeContext(xpathCtx);
//    xmlFreeDoc(doc);

    return xpathObj;
}



void createNode(FILE *infile, xmlNodePtr cur, char *valueName, char *comment)
{
	double	value = 0;
    char	ch,  buf[200], seps[] = " ,\t\n";
    char	*varstr, *valuestr;
    int		buflen = 200;
	xmlNodePtr newnode;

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

				value = (double) atof(valuestr);

				/* Create the new node */
				//newnode = xmlNewNode( NULL, valueName);
				//xmlAddChild(cur, newnode);

				newnode = xmlNewTextChild(cur, NULL, valueName, valuestr);
				xmlSetProp(newnode, "comment", comment);

			}
		}
	}
}

void setNodeValue(xmlDocPtr doc, char *xpath, char *valueStr, int doQuit)
{
	xmlXPathObjectPtr node;

	node = execute_xpath_expression(doc, xpath, NULL);

	/* If the parent node is not NULL we can just create the new node and add to the parent */
//	if(node == NULL || node->nodesetval->nodeNr  == 0 )
//		quit("%s node not found in XML\n", xpath);

	if(node->nodesetval->nodeNr > 0)
		xmlNodeSetContent(node->nodesetval->nodeTab[0], valueStr);
}


char *getNodeValue(xmlNodePtr parent, char *xpath){

	xmlXPathObjectPtr node;
	xmlDocPtr doc = parent->doc;
	char *value;
	
	printf("xpath = %s\n", xpath);

	node = execute_xpath_expression(doc, xpath, NULL);

	if(node->nodesetval->nodeNr > 0)
		return xmlNodeGetContent(node->nodesetval->nodeTab[0]);
	quit("ERROR: %s not found\n", xpath);
}
