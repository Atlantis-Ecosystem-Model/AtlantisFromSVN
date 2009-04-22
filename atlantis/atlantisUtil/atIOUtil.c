/*******************************************************************//**
\file
\brief Utility functions to assist with input file IO.
\brief \ingroup atUtil

    File:			atIOUtil.c

    Purpose:        Utility functions to assist with input file IO.


    Revisions:      20/05/2008 Bec Gorton

					Changed the buflen from 500 to 1200 to allow for Issacs input file to be read.


					22-04-2009 Bec Gorton
					Added the readXMLValue function to read in XML values from the new XML input file.
*********************************************************************/

/*  Open library routines */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <ctype.h>
#include <malloc.h>
#include <sjwlib.h>
#include <netcdf.h>
#include <atmanage.h>

/**
 *	/brief Set the index'th value in the paramStructArray with the given values.
 *
 *	@param paramStructArray A pointer to the TagParamStruct array that is being populated.
 *	@param index A pointer to the current index in the TagParamStruct array. The vlalue pointed
 *	to by this pointer will be incremented by this function.

 *
 */
void at_addTag(
    TagParamStruct *paramStructArray,
    int *index,
    char *tag,
    void (*fp)(MSEBoxModel *bm, char *str, char *valueStr, FILE *fp),
    hash *(*checkSetupFP)(MSEBoxModel *bm)) {
    strcpy(paramStructArray[*index].tag, tag);
    paramStructArray[*index].fp = fp;
    paramStructArray[*index].checkSetupFP = checkSetupFP;
    (*index)++;
}
/**
 *
 *
 *
 *	@param index A pointer to the index that will be used to insert elements into the arrayStrings array.
 *	@param size
 *	@param
 *
 */
hash *at_initHashTable(int *index, int size, HashArrayStruct **arrayStrings) {
    hash *hash_fp;

    *index = 0;
    (*arrayStrings) = (HashArrayStruct *)malloc(sizeof(HashArrayStruct)*size);
    hash_fp = hash_new(size);

    return hash_fp;
}

void at_addToHash(HashArrayStruct *arrayStrings, int size, int index, hash *hash_fp, char *str) {
    int i;

    if (index != size)
        quit("at_AddToHash %s  - index (%d) != size (%d)", str, index, size);

    for (i = 0; i < size; i++) {
        hash_add(hash_fp, arrayStrings[i].paramString, i);
        //printf("arrayStrings[%d].paramString = %s\n", i, arrayStrings[i].paramString);
    }
}

void at_buildArrayStruct(HashArrayStruct *arrayStrings, int *index, char *paramString) {
    sprintf(arrayStrings[*index].paramString, paramString);
    arrayStrings[*index].isLoaded = FALSE;
    (*index)++;
}

void at_checkHashTable(HashArrayStruct *arrayStrings, int size, char *str) {
    int i;
    for (i = 0; i < size; i++)
        if (arrayStrings[i].isLoaded == FALSE)
            quit("%s failed to read in %s\n", str, arrayStrings[i].paramString);
}

/*************************************************************************//**

 This function is used to load data from the input files. See the call graph below
 to see the packages that call it.

 The basic idea with the input parameter loading is the following:

 Each input file is converted so that parameter groups are wrapped in a start and end tag.

 The start tags are stored in the TagParamStruct array passed to this function. For each
 structure in the array the start tag is found in the given file. The checkSetupFP function
 is called to insert the required parameter token into the hash table.
 For each parameter token within the start and end tag the fp function is called
 to store the data into the required array. The parameter token is also found in the
 created hash table and this value is flagged to indicate that it has been found.

 Once all of the parameter tokens within the start and end tag are parsed the hash table
 is checked to make sure that all the required tokens were found.

****************************************************************************/
void at_readParams
(
    MSEBoxModel *bm,
    FILE *inputFP,
    int startIndex,
    int endIndex,
    TagParamStruct *paramStructArray,
    HashArrayStruct **hashStringsArray,
    int *hashArraySize,
    char *errorStr
) {
    int	    buflen = 1200;
    char    buf[1200], seps[] = " ,\t\n";
    char    *varStr, *valueStr;
    int		i, index;
    char	ch;
    hash	*hash_pt;


    // Loop through the tags.
    for (i = startIndex; i < endIndex; i++) {
        printf("reading %s\n", paramStructArray[i].tag);

        // Set up the hash table.
        hash_pt = paramStructArray[i].checkSetupFP(bm);

        // Go to the start of the file.
        fseek(inputFP, 0L, 0);

        // Go to the tag in the file.
        while (skipToKeyEndNoRewind ( inputFP, paramStructArray[i].tag ) != 0) {

            // Now deal with each line.
            while ( fgets ( buf, buflen, inputFP ) != NULL ) {
                // If we are at the end of the group find the next start tag,
                if ( strstr ( buf, "TAG_END" ) != NULL )
                    break;

                // If this is a comment or empty line continue ignore.
                ch = buf[0];

                if ( (
                            ch == '#' ) || ( ch == ' ' ) ||
                        ( ch == '\n' ) || ( ch == '\t' ) || isdigit(ch) )
                    continue;

				//printf("buf = %s\n", buf);
                // Get the first token in the line.
                varStr = strtok ( buf, seps );

                // Get the next token.
                valueStr = strtok ( NULL, seps );

                // Call the function to load the data.
                paramStructArray[i].fp(bm, varStr, valueStr, inputFP);

                // flag that we have found this tag in the hash table.
                // Quit if the tag is not found in the hash table.
                index = hash_get(hash_pt, varStr);
                if (index != -1)
                    (*hashStringsArray)[index].isLoaded = TRUE;
                //else
                //	quit("%s at_readParams - not found in hash table - %s, tag is %s \n",errorStr, varStr, paramStructArray[i].tag);
            }
        }
        // Check that the all required tags have been found.
        if (hash_pt != NULL) {
            at_checkHashTable(*hashStringsArray, *hashArraySize, errorStr);

            // now free up the hash table memory. Important or there will be a nasty memory leak.
          //  free(hash_pt);
            hash_destroy(hash_pt);


            //Free up the HashArrayStruct structures.
            free(*hashStringsArray);
        }
    }
}


/**************************************************************************//**
 *	Parameter reading
 *	This routine reads a parameter value of ecological models and
 *	modelling process according to its name, by searching from
 *	the begining of the file.
 *
 *	Inputs: FILE  *infile:  handle of input file,
 *	    char  *valueName: parameter name.
 *	Output: returned value of the parameter, or 0.0 if it's not found.
 *
 *****************************************************************************/
FPTYPE  readXMLValue(int localecotest, int isRequired, xmlDocPtr doc, int entry_type, char *valueName)
{
    char *valueStr;
    FPTYPE value;
	char xpath[100];
	xmlXPathObjectPtr node;

	sprintf(xpath, "/AtlantisBiology/%s", valueName);

	if(verbose > 1)
		printf("readXMLValue: xpath = %s\n",xpath);
	node = execute_xpath_expression(doc, xpath, NULL);

	if(node->nodesetval->nodeNr > 0){
		valueStr = xmlNodeGetContent(node->nodesetval->nodeTab[0]);
		if(verbose > 1)
			printf("valueStr = %s\n",valueStr);
	}
	else{
		if(isRequired == TRUE)
			quit("Error: Cannot find ecological parameter %s.\n", valueName);

		printf("node not found\n");
		return 0.0;
	}

	/* Sucessfully found parameter - convert to FPTYPE, check and return.*/
	value = (FPTYPE) atof ( valueStr );
	if(verbose > 1)
		printf("value = %e\n",value);
	valueCheck(valueStr, value, entry_type);
	if (localecotest > 2)
		printf("Ecosystem parameter: %s = %s\n", valueName, valueStr);

	free(valueStr);
	xmlXPathFreeObject(node);
	return value;
}
