/**
 *
 *
 *
 *
 *
 *  Changes:
 *
 *  31-03-2009 Bec Gorton
 *
 *  Added the doesNodeExist function to replace calls made to getNodeValue that were just used to check if a node
 *  with the given xpath exists in the dom. doesNodeExist will return true is the given xpath exits in the dom. getNodeValue
 *  was leaking memory so this was changed to no longer return a pointer to a string - instead a destination string is passed
 *  to the function as a parameter. This means the call to execute_xpath_expression can be cleaned up by calling xmlXPathFreeObject to
 *  free up any memory allocated.
 *
 *  28-04-2009 Bec Gorton
 *  Moved the readXMLArray function into this file from the atecology code. This is a useful generic function that could be used
 *  by other modules to load xml data.
 *
 *  02-05-209 Bec Gorton
 *  Added the more generic XMl functions.
 *
 *  11-05-2009 Bec Gorton
 *  Added the setAtlantisXMLNodeValueReplace function and got rid of the append function.
 *
 *  07-07-2009 Bec Gorton
 *  Changed the AtlantisXMLObjectNAMES to include information about the fishery nodes.
 *  Also cleanup some of the generic XML functions - these were dying if the length of the comment got too long so i have allowed extra space.
 *  I have moved the code that concats the comment and the units into  addCommentNode only - this was happening all over the place.
 *
 *  09-07-2009 Bec Gorton
 *  Added the AtlantisXMLAttributeTypeStrings array to store information about the possible attribute types.
 *
 *  14-07-2009 Bec Gorton
 *  Fixed the addCommentNode code to not concat the comment and unit string into a single string.
 *
 *  28-10-2009 Bec Gorton
 *  Changed the AtlantisXMLObjectNAMES values and fixed memory issues highlighted by valgrind.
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
#include <libxml/xpathInternals.h>
#include <libxml/xpath.h>
#include <atXMLUtil.h>
#include <atlantisutil.h>

char *writeIntoArray(char *paramName, FPTYPE *valueArray, int size);
FPTYPE *parseIntoArray(char *paramName, char *valueStr, int size, int entry_type);
char *replaceStringEntry(char *valueStr, char *replaceStr, int size, int replaceIndex);

//char AtlantisXMLObjectNAMES[8][3][100] = {
//      {"AttributeGroup", "AttributeGroupName", "" },
//      {"Attribute", "AttributeName", "AttributeValue" },
//      {"GroupAttribute", "GroupName", "AttributeValue" },
//      {"AgeClassAttribute", "AgeClassName", "AttributeValue" },
//      {"TemporalAttribute", "AttributeName", "AttributeValue" },
//      {"CohortAttribute", "CohortName", "AttributeValue" },
//      {"FisheryArribute", "FisheyName", "AttributeValue" },
//      {"FisheyGroupAttribute", "GroupName", "AttributeValue"}
//};



char AtlantisXMLObjectNAMES[9][3][100] = {
        {"AttributeGroup", "AttributeGroupName", "" },
        {"AttributeSubGroup", "AttributeGroupName", "" },
        {"Attribute", "AttributeName", "AttributeValue" },
        {"GroupValue", "GroupName", "AttributeValue" },
        {"AgeClassValue", "AgeClassName", "AttributeValue" },
        {"TemporalValue", "AttributeName", "AttributeValue" },
        {"CohortValue", "CohortName", "AttributeValue" },
        {"FisheryValue", "FisheyName", "AttributeValue" },
        {"FisheyGroupValue", "GroupName", "AttributeValue"}
};

//typedef enum {
//    FLOAT = 0,
//    INTEGER = 1,
//    BOOLEAN = 2,
//    FLOATARRAY = 3,
//    INTEGERARRAY = 4
//} AtlantisXMLATTRIBUTETYPES;


char AtlantisXMLAttributeTypeStrings[8][100] = {
        {"Float" },
        {"Integer" },
        {"Boolean" },
        {"FloatArray" },
        {"IntegerArray" },
        {"Lookup"},
        {"BooleanArray"},
        {"LookupArray"}
};


/* Comment out if attributes should be added as attributes not elements */
//#define ELEMENT_ATTRIBUTE

/**
 * register_namespaces:
 * @xpathCtx:       the pointer to an XPath context.
 * @nsList:     the list of known namespaces in
 *          "<prefix1>=<href1> <prefix2>=href2> ..." format.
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
        if (xmlXPathRegisterNs(xpathCtx,(unsigned char *)prefix, (unsigned char *)href) != 0) {
            fprintf(stderr, "Error: unable to register NS with prefix=\"%s\" and href=\"%s\"\n", prefix, href);
            xmlFree(nsListDup);
            return (-1);
        }
    }

    xmlFree(nsListDup);
    return (0);
}

/**
 * execute_xpath_expression:
 * @filename:       the input XML filename.
 * @xpathExpr:      the xpath expression for evaluation.
 * @nsList:     the optional list of known namespaces in
 *          "<prefix1>=<href1> <prefix2>=href2> ..." format.
 *
 * Parses input XML file, evaluates XPath expression and prints results.
 *
 * Returns 0 on success and a negative value otherwise.
 */
xmlXPathObjectPtr execute_xpath_expression(xmlDocPtr doc, const xmlChar* xpathExpr, const xmlChar* nsList) {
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
        fprintf(stderr, "Error: failed to register namespaces list \"%s\"\n", nsList);
        xmlXPathFreeContext(xpathCtx);
        return (NULL);
    }

    /* Evaluate xpath expression */
    xpathObj = xmlXPathEvalExpression(xpathExpr, xpathCtx);
    if (xpathObj == NULL) {
        fprintf(stderr, "Error: unable to evaluate xpath expression \"%s\"\n", xpathExpr);
        xmlXPathFreeContext(xpathCtx);
        return (NULL);
    }

    /* Cleanup */
    xmlXPathFreeContext(xpathCtx);

    return xpathObj;
}

void printNode(xmlNodePtr node) {

    xmlBufferPtr buff = xmlBufferCreate();
    xmlNodeDump(buff, node->doc, node->doc->children, 1, 1);

    printf("buff = %s\n", (char *) buff->content);
    xmlBufferFree(buff);

}

/**
 * \Add a property to the given node.
 *
 * This will either be done using an attribute or creating a new text child node.
 */

void addNodeProperty(xmlNodePtr attributeNode, char *attributeName, char *attributeValue) {

#ifdef ELEMENT_ATTRIBUTE
    xmlNewTextChild(attributeNode, NULL, (unsigned char *)attributeName, (unsigned char *)attributeValue);
#else
    xmlNewProp(attributeNode, (unsigned char *) attributeName, (unsigned char *) attributeValue);
#endif

}

void addCommentNode(xmlNodePtr rootNode, char *comment, char *units) {
    //xmlNodePtr commentNode;
    //char commentString[20000];

    if(comment != NULL){
        if(strlen(comment) > 2000){
            quit("Comment is too long length = %d\n", strlen(comment));
        }
        if(strlen(comment) > 0){
            addNodeProperty(rootNode, "AttributeDescription", comment);
        }
    }
//  strcpy(commentString, comment);
//  if(strlen(units) > 0){
//      strcat(commentString, ". Units = ");
//      strcat(commentString, units);
//  }
    //if(strlen(commentString) > 0){
        //commentNode = xmlNewComment((unsigned char *) commentString);
        //xmlAddChild(rootNode, commentNode);
    //}
    if(strlen(units) > 0){
        addNodeProperty(rootNode, "AttributeUnits", units);
    }

//  if(strlen(comment) > 0){
//      addNodeProperty(rootNode, "AttributeDescription", comment);
//  }
}


/**
 * \Add a property to the given node.
 *
 * This will either be done using an attribute or creating a new text child node.
 */

void setNodeProperty(xmlNodePtr attributeNode, char *attributeName, char *attributeValue) {

#ifdef ELEMENT_ATTRIBUTE
    xmlXPathObjectPtr attributeValueNode;
    char xpath[1000];
    char *currentPath = (char *)xmlGetNodePath(attributeNode);
    sprintf(xpath, "%s/%s", currentPath, (unsigned char *) attributeName);
    free(currentPath);

    /* Need to see if the given attributeNode has a child called attributeName - if so then set its value */
    attributeValueNode = execute_xpath_expression(attributeNode->doc, (unsigned char *)xpath, NULL);
    if(attributeValueNode->nodesetval->nodeNr > 0)
    xmlSetProp(attributeValueNode->nodesetval->nodeTab[0], (unsigned char *)attributeName, (unsigned char *)attributeValue);
    else
    xmlNewTextChild(attributeNode, NULL, (unsigned char *)attributeName, (unsigned char *)attributeValue);

    xmlXPathFreeObject(attributeNode);
#else
    xmlSetProp(attributeNode, (unsigned char *) attributeName, (unsigned char *) attributeValue);
#endif

}

/**
 * \Add a property to the given node.
 *
 * This will either be done using an attribute or creating a new text child node.
 */

char *getNodeProperty(xmlNodePtr attributeNode, char *attributeName) {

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
    return (char *) xmlGetProp(attributeNode, (unsigned char *) attributeName);
#endif

}

/**
 * \brief Build the path string for the given node.
 *
 * The value will be stored in the given xpath string. It is assumed that the xpath string is already allocated and does
 * not do any checking to see that this is the case.
 *
 *
 */
void buildNodeXPath(xmlNodePtr parent, char *xpath, char *nodeName, char *attributeName, char *attributeValue) {

    char *currentPath = (char *) xmlGetNodePath(parent);

#ifdef ELEMENT_ATTRIBUTE
    sprintf(xpath, "%s/%s[%s='%s']", currentPath, (unsigned char *)nodeName, (unsigned char *)attributeName, (unsigned char *) attributeValue);
#else
    sprintf(xpath, "%s/%s[@%s='%s']", currentPath, (unsigned char *) nodeName, (unsigned char *) attributeName, (unsigned char *) attributeValue);
#endif
    free(currentPath);
}

/**
 * \brief Create and return a new atlantis Attribute node of the given type.
 *
 *
 *
 */
xmlNodePtr createAtlantisLookupXMLNode(xmlNodePtr parent) {
    xmlNodePtr attributeNode;

    //addCommentNode(parent, commentString, units);
    attributeNode = xmlNewChild(parent, NULL, (unsigned char *) "Lookup", (unsigned char *) "");
    //addNodeProperty(attributeNode, AtlantisXMLObjectNAMES[type][ATTRIBUTE_NAME], attributeName);

    return attributeNode;
}

/**
 * \brief Create and return a new atlantis Attribute node of the given type.
 *
 *
 *
 */
xmlNodePtr createAtlantisLookupValueXML(xmlNodePtr parent, char *value, char *description) {
    xmlNodePtr lookupNode;

    //addCommentNode(parent, commentString, units);
    lookupNode = xmlNewChild(parent, NULL, (unsigned char *) "LookupValue", (unsigned char *) "");
    addNodeProperty(lookupNode, "LookupValue", value);
    addNodeProperty(lookupNode, "LookupDescription", description);

    return lookupNode;
}

/**
 * \brief Create and return a new atlantis Attribute node of the given type.
 *
 *
 *
 */
xmlNodePtr createAtlantisXMLNode(int type, xmlNodePtr parent, char *attributeName, char *commentString, char *units, char *value) {
    xmlNodePtr attributeNode;

    //addCommentNode(parent, commentString, units);
    attributeNode = xmlNewChild(parent, NULL, (unsigned char *) AtlantisXMLObjectNAMES[type][ATTRIBUTE_TYPE], (unsigned char *) "");
    addNodeProperty(attributeNode, AtlantisXMLObjectNAMES[type][ATTRIBUTE_NAME], attributeName);
    addCommentNode(attributeNode, commentString, units);

    if (strlen(value) > 0) {
        //printf("set prop %s = %s\n", attributeName, value);
        addNodeProperty(attributeNode, AtlantisXMLObjectNAMES[type][ATTRIBUTE_VALUE], value);
    }

    return attributeNode;
}


/*
 * brief Find the xml node in the given document with the given xpath.
 * The xpath is assumed to be relative to the given parent.
 *
 * Will currently return NULL if the node is not found.
 * This function should be changed to return a result TRUE or FALSE
 * and return the pointer to the node as an output parameter.
 *
 *
 *  This function results in a memory issue that will have to be cleaned up.
 */
xmlXPathObjectPtr getAtlantisXMLNodeList(int type, xmlNodePtr parent, char *attributeName) {
    char xpath[1000];
    xmlXPathObjectPtr attributeNode;
    /**
     * See if the node already exists.
     */
    buildNodeXPath(parent, &xpath[0], AtlantisXMLObjectNAMES[type][ATTRIBUTE_TYPE], AtlantisXMLObjectNAMES[type][ATTRIBUTE_NAME], attributeName);

    if (verbose > 0)
        printf("getAtlantisXMLNodeList: xpath = %s\n", xpath);

    attributeNode = execute_xpath_expression(parent->doc, (unsigned char *) xpath, NULL);

    return attributeNode;
}

/*
 * brief Find the xml node in the given document with the given xpath.
 * The xpath is assumed to be relative to the given parent.
 *
 * Will currently return NULL if the node is not found.
 * This function should be changed to return a result TRUE or FALSE
 * and return the pointer to the node as an output parameter.
 *
 */
xmlNodePtr getAtlantisXMLNode(int type, xmlNodePtr parent, char *attributeName) {

    xmlNodePtr returnValue = NULL;
    xmlXPathObjectPtr attributeNode = getAtlantisXMLNodeList(type, parent, attributeName);

    if(attributeNode == NULL)
        returnValue =  NULL;
    if(attributeNode->nodesetval->nodeNr > 0)
        returnValue = attributeNode->nodesetval->nodeTab[0];

    xmlXPathFreeObject(attributeNode);

    return returnValue;
}



xmlNodePtr getOrCreateAtlantisXMLNode(int type, xmlNodePtr parent, char *attributeName) {

    xmlNodePtr returnValue;

    returnValue = getAtlantisXMLNode(type, parent, attributeName);
    if (returnValue == NULL)
        returnValue = createAtlantisXMLNode(type, parent, attributeName, "", "", "");
    return returnValue;

}

/**
 *
 *
 *
 *
 */
void setAtlantisXMLNodeValue(int type, xmlNodePtr parent, char *attributeName, char *value) {

    xmlXPathObjectPtr attributeNode;
    char xpath[1000];

    buildNodeXPath(parent, &xpath[0], AtlantisXMLObjectNAMES[type][ATTRIBUTE_TYPE], AtlantisXMLObjectNAMES[type][ATTRIBUTE_NAME], attributeName);
    attributeNode = execute_xpath_expression(parent->doc, (unsigned char *) xpath, NULL);
    if (attributeNode->nodesetval->nodeNr > 0) {
        setNodeProperty(attributeNode->nodesetval->nodeTab[0], AtlantisXMLObjectNAMES[type][ATTRIBUTE_VALUE], value);
    } else {
        /* Create the node */
        createAtlantisXMLNode(type, parent, attributeName, "", "", value);
    }
    xmlXPathFreeObject(attributeNode);
}

void setAtlantisXMLNodeValueReplace(int type, xmlNodePtr parent, char *attributeName, char *value, int size, int replaceIndex) {
    xmlXPathObjectPtr attributeNode;
    char xpath[1000];
    char *currentValue;
    char *newNodeValue;
    int i;

    buildNodeXPath(parent, &xpath[0], AtlantisXMLObjectNAMES[type][ATTRIBUTE_TYPE], AtlantisXMLObjectNAMES[type][ATTRIBUTE_NAME], attributeName);

    attributeNode = execute_xpath_expression(parent->doc, (unsigned char *) xpath, NULL);
    if (attributeNode->nodesetval->nodeNr > 0) {
        currentValue = getNodeProperty(attributeNode->nodesetval->nodeTab[0], AtlantisXMLObjectNAMES[type][ATTRIBUTE_VALUE]);
        printf("currentValue  = %s\n",currentValue);
        newNodeValue = replaceStringEntry(currentValue, value, size, replaceIndex);
        setNodeProperty(attributeNode->nodesetval->nodeTab[0], AtlantisXMLObjectNAMES[type][ATTRIBUTE_VALUE], newNodeValue);

        free(currentValue);
        free(newNodeValue);

    }else{
        printf("creating a new node value = %s\n", value);
        currentValue = (char *)malloc(sizeof(char) * size * 10);
        strcpy(currentValue, "0.0");
        for(i = 1; i < size; i++)
            strcat(currentValue, " 0.0");

        newNodeValue = replaceStringEntry(currentValue, value, size, replaceIndex);
        printf("newNodeValue = %s\n",newNodeValue);
        createAtlantisXMLNode(type, parent, attributeName, "", "", newNodeValue);

        free(currentValue);
        free(newNodeValue);

    }

    xmlXPathFreeObject(attributeNode);
}

FPTYPE getAtlantisNodeValueDouble(int type, xmlNodePtr node) {

    char *value = getNodeProperty(node, AtlantisXMLObjectNAMES[type][ATTRIBUTE_VALUE]);
    FPTYPE returnValue;

    returnValue = atof(value);

    free(value);
    return returnValue;

}
int getAtlantisNodeValueInt(int type, xmlNodePtr node) {

    char *value;
    int returnValue;

    if (node == NULL) {
        quit("getAtlantisNodeValueInt given node is null\n");
    }
    value = getNodeProperty(node, AtlantisXMLObjectNAMES[type][ATTRIBUTE_VALUE]);

    if (value == NULL) {
        printNode(node);
        printf("AtlantisXMLObjectNAMES[type][ATTRIBUTE_VALUE] = %s\n", AtlantisXMLObjectNAMES[type][ATTRIBUTE_VALUE]);
        quit("getAtlantisNodeValueInt %s not found\n", getNodeProperty(node, AtlantisXMLObjectNAMES[type][ATTRIBUTE_NAME]));
    }
    if (strlen(value) == 0)
        quit("getAtlantisNodeValueInt %s not found\n", node->name);
    returnValue = atoi(value);

    free(value);
    return returnValue;

}



/**************************************************************************//**
 *  Parameter reading
 *  This routine reads a parameter value of ecological models and
 *  modelling process according to its name, by searching from
 *  the begining of the file.
 *
 *  Inputs: FILE  *infile:  handle of input file,
 *      char  *valueName: parameter name.
 *  Output: returned value of the parameter, or 0.0 if it's not found.
 *
 *****************************************************************************/
int  readXMLValueDouble(int type, int localecotest, int isRequired, xmlNodePtr parent, int entry_type, char *valueName, FPTYPE *returnValue)
{
   // char *valueStr;
    FPTYPE value;
    //xmlXPathObjectPtr node;
    xmlNodePtr attributeNode;

    attributeNode = getAtlantisXMLNode(type, parent, valueName);

    if(attributeNode == NULL){
        if(isRequired == TRUE)
            quit("Error: Cannot find ecological parameter %s.\n", valueName);
        *returnValue = 0.0;
        return FALSE;
    }

    /* Sucessfully found parameter - convert to FPTYPE, check and return.*/
    value = getAtlantisNodeValueDouble(ATLANTIS_ATTRIBUTE, attributeNode);

    if(verbose > 1)
        printf("value = %e\n",value);
    valueCheck(valueName, value, entry_type);
    if (localecotest > 2)
        printf("Ecosystem parameter: %s = %f\n", valueName, value);

    //free(valueStr);
    //xmlXPathFreeObject(node);
    *returnValue = value;
    return TRUE;
}


/**************************************************************************//**
 *  Parameter reading
 *  This routine reads a parameter value of ecological models and
 *  modelling process according to its name, by searching from
 *  the begining of the file.
 *
 *  Inputs: FILE  *infile:  handle of input file,
 *      char  *valueName: parameter name.
 *  Output: returned value of the parameter, or 0.0 if it's not found.
 *
 *****************************************************************************/
int  readXMLValueInteger(int type, int localecotest, int isRequired, xmlNodePtr parent, int entry_type, char *valueName, int *returnValue)
{
   // char *valueStr;
    int value;
    //xmlXPathObjectPtr node;
    xmlNodePtr attributeNode;

    attributeNode = getAtlantisXMLNode(type, parent, valueName);

    if(attributeNode == NULL){
        if(isRequired == TRUE)
            quit("Error: Cannot find ecological parameter %s.\n", valueName);
        *returnValue = 0.0;
        return FALSE;
    }

    /* Sucessfully found parameter - convert to FPTYPE, check and return.*/
    value = getAtlantisNodeValueInt(ATLANTIS_ATTRIBUTE, attributeNode);

    if(verbose > 1)
        printf("value = %d\n",value);
    valueCheck(valueName, value, entry_type);
    if (localecotest > 2)
        printf("Ecosystem parameter: %s = %d\n", valueName, value);

    //free(valueStr);
    //xmlXPathFreeObject(node);
    *returnValue = value;
    return TRUE;
}



/**************************************************************************//**
 *  Parameter reading
 *  This routine reads a parameter value of ecological models and
 *  modelling process according to its name, by searching from
 *  the begining of the file.
 *
 *  Inputs: FILE  *infile:  handle of input file,
 *      char  *valueName: parameter name.
 *  Output: returned value of the parameter, or 0.0 if it's not found.
 *
 *****************************************************************************/
int  readXMLStringValue(int type, int isRequired, xmlNodePtr parent, char *valueName, char *returnValue)
{
    char *value;
    xmlNodePtr attributeNode;

    attributeNode = getAtlantisXMLNode(type, parent, valueName);

    if(attributeNode == NULL){
        if(isRequired == TRUE)
            quit("Error: Cannot find ecological parameter %s.\n", valueName);
        return FALSE;
    }

    /* Sucessfully found parameter - convert to FPTYPE, check and return.*/
    value = getAtlantisNodeValueString(ATLANTIS_ATTRIBUTE, attributeNode);

    if(verbose > 1)
        printf("readXMLStringValue: Read in value %s for variable %s\n",value, valueName);

    if(value == NULL && isRequired == TRUE){
        quit("readXMLStringValue: NULL value found for node %s\n", valueName);
    }

    /* Copy the found string into the destination */
    strcpy(returnValue, value);

    free(value);
    //xmlXPathFreeObject(node);
    return TRUE;
}


/**
 * \brief Get the value string of the given node.
 * NOTE: the returned string must be freed by the caller.
 *
 *
 */
char *getAtlantisNodeValueString(int type, xmlNodePtr node) {

    char *value = getNodeProperty(node, AtlantisXMLObjectNAMES[type][ATTRIBUTE_VALUE]);
    return value;
}

/**
 * \brief Create a new node appended to the cur node.
 *
 * This function will search through the original input file
 * and create a replacement node in the XML document.
 *
 */
xmlNodePtr createNode(FILE *infile, xmlNodePtr cur, char *valueName, char *comment, char *units, int type, char *recommendedValue) {
    double value = 0;
    char ch, buf[200], seps[] = " ,\t\n";
    char *varstr, *valuestr;
    int buflen = 200;
    xmlNodePtr returnNode;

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
                    quit("\ncreateNode: %s parameter not found. Please ensure the format for this parameter is: \n%s value \n", valueName, valueName);
                if (strlen(valuestr) == 0) {
                    quit("\ncreateNode: %s parameter not found. Please ensure the format for this parameter is: \n%s value \n", valueName, valueName);
                }

                value = (double) atof(valuestr);
                //printf("valuestr = %s\n",valuestr);


                /* Create the new node */
                returnNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE, cur, valueName, comment, units, valuestr);
                //createAtlantisAttributeXMLNode(ATLANTIS_ATTRIBUTE, cur, valueName, comment, units, valuestr);


                addNodeProperty(returnNode, "AttributeType", AtlantisXMLAttributeTypeStrings[type]);
                addNodeProperty(returnNode, "AttributeRecommendedValue", recommendedValue);


                return returnNode;

            }
        }
    }
    quit("createNode: Could not find %s\n", valueName);
    return NULL;
}


xmlNodePtr createNodeValueNextLine(FILE *infile, xmlNodePtr cur, char *valueName, char *comment, char *units, int type) {
    char ch, buf[2000], seps[] = " ,\t\n";
    char *varstr, *valuestr;
    int buflen = 2000;
    xmlNodePtr returnNode;
    char lengthStr[100];

    /* Loop for all lines */
    fseek(infile, 0L, 0);
    while (fgets(buf, buflen, infile) != NULL) {
        ch = buf[0];
        if ((ch != '#') && (ch != ' ') && (ch != '\n') && (ch != '\t')) {
            /* it's a parameter line */
            varstr = strtok(buf, seps);

            if (strcmp(varstr, valueName) == 0) {

                valuestr = strtok(NULL, seps);
                /* Copy the length string so we can use it later */
                strcpy(lengthStr, valuestr);


                if (valuestr == NULL)
                    quit("\n%s parameter not found. Please ensure the format for this parameter is: \n%s value \n", valueName, valueName);
                if (strlen(valuestr) == 0) {
                    quit("\n%s parameter not found. Please ensure the format for this parameter is: \n%s value \n", valueName, valueName);
                }

                // Get the next line.
                fgets(buf, buflen, infile);

                /* Create the new node */
                returnNode = createAtlantisXMLNode(ATLANTIS_ATTRIBUTE, cur, valueName, comment, units, buf);

                addNodeProperty(returnNode, "AttributeType", AtlantisXMLAttributeTypeStrings[type]);
                addNodeProperty(returnNode, "ArrayLength", lengthStr);
                //addNodeProperty(returnNode, "AttributeRecommendedValue", recommendedValue);

                return returnNode;

            }
        }
    }
    quit("createNode: Could not find %s\n", valueName);
    return NULL;
}

int doesNodeExist(xmlDocPtr doc, char *xpath) {
    xmlXPathObjectPtr node;
    int returnValue = 0;

    node = execute_xpath_expression(doc, (unsigned char *) xpath, NULL);

    if (node->nodesetval->nodeNr > 0)
        returnValue = 1;

    xmlXPathFreeObject(node);
    return returnValue;
}

xmlNodePtr getNode(xmlDocPtr doc, char *xpath) {
    xmlXPathObjectPtr node;
    xmlNodePtr childNode = NULL;

    node = execute_xpath_expression(doc, (unsigned char *) xpath, NULL);

    if (node->nodesetval->nodeNr > 0)
        childNode = node->nodesetval->nodeTab[0];

    printf("freeing the node\n");

    xmlXPathFreeObject(node);
    //  quit("");
    return childNode;
}
/**
 *
 * \brief  Allocates memory that must be freed by the called.
 *
 *
 *
 */
char *writeIntoArray(char *paramName, FPTYPE *valueArray, int size) {
    int index = 0;
    ;
    char *valueStr;

    /* Check that the array valueStr is long enough to hold the size number of values */
    valueStr = (char *) malloc(sizeof(char) * size * 10);
    sprintf(valueStr, "%e", valueArray[0]);
    for (index = 1; index < size; index++) {
        sprintf(valueStr, "%s %f", valueStr, valueArray[index]);
    }
    return valueStr;
}

char *replaceStringEntry(char *valueStr, char *replaceStr, int size, int replaceIndex) {
    char *varStr;
    char seps[] = " ";
    char *returnString = (char *) malloc(sizeof(char) * size * 10);

    int i;
    char tempStr[100];
    char dummyString[100] = "0.0";
    //returnString = "";
    printf("currentValue = %s\n", valueStr);
    printf("Replace string %d with %s\n", replaceIndex, replaceStr);
    printf("size = %d\n", size);
    //strcpy(returnString, "");

    // Read in value until size is reached.
    for (i = 0; i < size; ++i) {

        if (i == 0)
            // Get the first token in the line.
            varStr = strtok(valueStr, seps);
        else
            // Get the first token in the line.
            varStr = strtok(NULL, seps);

        if (varStr == NULL)
            varStr = dummyString;

        if (i == replaceIndex) {

            //returnString = strcat(returnString, " ");
            //returnString = strcat(returnString, replaceStr);
            if (i == 0)
                strcpy(tempStr, replaceStr);
            else
                sprintf(tempStr, "%s %s", returnString, replaceStr);
            printf("tempStr = %s\n", tempStr);
            strcpy(returnString, tempStr);
        } else {
            if (i == 0)
                strcpy(tempStr, varStr);
            else
                sprintf(tempStr, "%s %s", returnString, varStr);
            strcpy(returnString, tempStr);
            //returnString = strcat(returnString, varStr);
            //sprintf(returnString, "%s %s", returnString, varStr);
        }
        printf("returnString = %s\n", returnString);
    }
    return returnString;
}

FPTYPE *parseIntoArray(char *paramName, char *valueStr, int size, int entry_type) {
    int i;
    FPTYPE *values = (FPTYPE *) malloc(size * sizeof(FPTYPE));
    char *varStr;
    char seps[] = " ";
    FPTYPE val;
    FPTYPE lastval = 0;

    //printf("valueStr  = %s\n", valueStr);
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
                quit("readXMLArray: Can't read any array values for %s\n", paramName);
            } else {
                // not enough values - fill remainder with last value */
                printf("readXMLArray: Filling to end of array %s with last value, %e\n", paramName, lastval);
                for (; i < size; ++i)
                    values[i] = lastval;
                break;
            }
        } else {
            val = atof(varStr);
            // A single value was located, so populate the array */
            values[i] = val;
            lastval = val;
        }
    }

    free(valueStr);
    // Check the data is of the correct type.
    if (checkArray(&values, size, entry_type, paramName))
        return values;

    return NULL;
}

/**
 * \brief Routine to error check size of array as its read in
 *
 *  entry_type indicates what parameter assertion checks have to be made
 *  0 = none
 *  1 = values are 1 or 0 only (as is a flag)
 *  2 = values are [0,1]
 *  3 = values are [0,1] and sum of values is 1.0
 */
int readAtlantisXMLArrayChecked(int type, xmlNodePtr parent, int entry_type, char *key, double **p, int size) {
    xmlNodePtr attributeNode;
    char *values;

    attributeNode = getAtlantisXMLNode(type, parent, key);
    if(attributeNode == NULL)
        quit("readAtlantisXMLArrayChecked - attribute node not found %s\n", key);
    values = getAtlantisNodeValueString(type, attributeNode);

    // Read the data into a temp array.
    *p = parseIntoArray(key, values, size, entry_type);
    return TRUE;
}

//
///**
// *  \brief Read in an array of size from the given XML document at location xpath.
// *
// *  Will allocate memory for the array as well. Caller is responsible for freeing this memory.
// *  If doQuit is TRUE then the function will quit if no data is found at the specified location.
// *  checkArray is called with the given entry_type to ensure the read in value is the correct type.
// *  Possible entry_type values are:
// *
// *
// */
//int readXMLArray(xmlDocPtr doc, char *xpath, int doQuit, FPTYPE **values, int size, int entry_type) {
//    int i;
//    FPTYPE val, lastval;
//    int index = 0;
//    char seps[] = " ";
//    char *varStr;
//    char *valueStr;
//
//    xmlXPathObjectPtr node;
//
//    node = execute_xpath_expression(doc, (unsigned char *) xpath, NULL);
//
//    if (node->nodesetval->nodeNr > 0) {
//        valueStr = (char *) xmlNodeGetContent(node->nodesetval->nodeTab[0]);
//    } else {
//        if (doQuit)
//            quit("ERROR: %s not found\n", xpath);
//    }
//
//    if (values == NULL)
//        quit("readXMLArray values is NULL");
//
//    lastval = 0;
//    *values = (FPTYPE *) malloc(size * sizeof(FPTYPE));
//
//    // Read in value until size is reached.
//    for (i = 0; i < size; ++i) {
//
//        if (i == 0)
//            // Get the first token in the line.
//            varStr = strtok(valueStr, seps);
//        else
//            // Get the first token in the line.
//            varStr = strtok(NULL, seps);
//
//        if (varStr == NULL) {
//            if (i == 0) {
//                quit("readXMLArray: Can't read any array values for %s\n", xpath);
//                return -1;
//            } else {
//                // not enough values - fill remainder with last value */
//                printf("readXMLArray: Filling to end of array %s with last value, %e\n", xpath, lastval);
//                for (; i < size; ++i)
//                    (*values)[i] = lastval;
//                break;
//            }
//        } else {
//            val = atof(varStr);
//            // A single value was located, so populate the array */
//            (*values)[i] = val;
//            lastval = val;
//        }
//    }
//
//    free(valueStr);
//    xmlXPathFreeObject(node);
//    // Check the data is of the correct type.
//    if (checkArray(values, size, entry_type, xpath))
//        return index;
//
//    return -1;
//}

