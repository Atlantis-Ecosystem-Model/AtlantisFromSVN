/****************************************************************************


    Revisions: 	21/05/2008 Bec Gorton
    		Moved the declaration of pmatch into this file from atFileConvert.h


**************************************************************************/

/*  Open library routines */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <ctype.h>
#include <malloc.h>
#include <sjwlib.h>
#include <netcdf.h>
#include "hash.h"
#include "regex.h"
#include "atFileConvert.h"

char atConvertTag[] = "ATLANTIS_CONVERT_V1";
static regmatch_t pmatch[32];

int at_compileRegExpression(regex_t *regBuffer, char *str)
{
	int returnValue;
	regBuffer->re_nsub = 1;
	returnValue = regcomp(regBuffer, str, REG_EXTENDED);

	if(returnValue != 0)
	{
		printf("error compiling regular expression");
		return -1;
	}
	return 0;
}

void at_FCaddConvertTag(FileConvertRegExStruct *paramStructArray, int *index, char *tag, char *regEx)
{
	strcpy(paramStructArray[*index].tag, tag);
	strcpy(paramStructArray[*index].regExString, regEx);
	at_compileRegExpression ( &paramStructArray[*index].regBuffer, regEx);
	(*index)++;
}

void at_FCconvertInput ( FILE *inputFP, FILE *outputFP , FileConvertRegExStruct *convertRegEx, int numConvertRegEx)
{
    int		buflen = 500, i, currentRegEx = -1;
    char	ch,  buf[500], tempBuf[500], seps[] = " ,\t\n";
    char	*varStr;

    /* Loop for all lines */
    fseek ( inputFP, 0L, 0 );

    fprintf ( outputFP, "%s\n", atConvertTag );

    while ( fgets ( buf, buflen, inputFP ) != NULL )
    {
        strcpy ( tempBuf, buf );

		//printf("buf = %s\n", buf);
		//quit("");

        ch = tempBuf[0];

		if(!isalpha(ch)){
			fprintf ( outputFP, "%s", buf );
			fflush ( outputFP);
			continue;
		}

		if ( (
					ch != '#' ) && ( ch != ' ' ) &&
				( ch != '\n' ) && ( ch != '\t' )
		){
			/* it's a parameter line */

			// Get the first token in the line.
			varStr = strtok ( tempBuf, seps );
			//printf("varStr = %s\n", varStr);
			//quit("");


			if ( currentRegEx != -1 ){
				// Check that this line stil matches the reg ex.
				if ( regexec ( & ( convertRegEx[currentRegEx].regBuffer ), varStr, elementsof ( pmatch ), pmatch, 0 ) != 0 ){
					// Write out the end tag.
					fprintf ( outputFP, "TAG_END\n" );
					currentRegEx = -1;
				}
			}


			if ( currentRegEx == -1 ){
				for ( i = 0 ;i < numConvertRegEx; i++ ){

					if ( regexec ( & ( convertRegEx[i].regBuffer ), varStr, elementsof ( pmatch ), pmatch, 0 ) == 0 ){
						// Write out the tag.
						fprintf ( outputFP, "%s\n", convertRegEx[i].tag );
						currentRegEx = i;

						break;
					}
				}
				//printf("currentRegEx = %d\n", currentRegEx);
				//quit("");
			}
		}

        // print line to the output file.
        fprintf ( outputFP, "%s", buf );
		fflush ( outputFP);
    }


	// At the end of the file.
	if ( currentRegEx ){
		// Write out the end tag.
		fprintf ( outputFP, "TAG_END\n" );
		currentRegEx = -1;
	}
}
