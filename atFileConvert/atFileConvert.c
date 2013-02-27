/**************************************************************************//**
\brief File conversion utility functions.
\ingroup atFileConvert

    Revisions: 	21/05/2008 Bec Gorton
    		Moved the declaration of pmatch into this file from atFileConvert.h

			18/07/2008 Bec Gorton

			Changed the file parsing code to spit out the biology data in a format that
			Mike fuller can parse into ths geodatabase. Intially all we want to parse out
			is the name of the parameters and the comments. These will be spat into a csv format
			file. To do this the fileConvert code is changed to store the file position of the
			start of the comments. This means that when a new parameter group is found we can go back to
			the comments assoicated with the parameter group and these can to spat to the csv file.

**************************************************************************/

/*  Open library routines */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <ctype.h>
#include <sjwlib.h>
#include <netcdf.h>
#include <hash.h>
#include <regex.h>
#include "atFileConvert.h"

char atConvertTag[] = "ATLANTIS_CONVERT_V1";
static regmatch_t pmatch[32];
static int checkForDuplicate(FILE *fp, char *key);

#define LINE_LENGTH 1024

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
char *trimCommentChars(char *str)
{
	char *ptr;

	ptr = str;

	while(*ptr == '#')
		ptr++;

	while (*ptr == ' ')
		ptr++;

	/* Get rid of the \n on the end as well*/
	if(*(ptr + strlen(ptr) -1 ) == '\n')
		*(ptr + strlen(ptr) -1) = '\0';

	return ptr;
}

void writeDatabaseOutput(FILE *inputFP, FILE *databaseOutput, long commentFilePosition, char *parameter)
{
	int		buflen = 500;
	char	buf[500];
	char	*ptr;

	long currentFilePosition;

	currentFilePosition = ftell(inputFP);

	/* Get rid of the "FLAG" bit of the parameter- this is not very robust. */
	ptr = parameter + strlen("FLAG_");

	/* Output The parameter to the output file*/
	fprintf(databaseOutput, "%s,\"", ptr);

	/* Move the file to the start of the comments */
	if(fseek(inputFP, commentFilePosition, SEEK_SET) != 0){
		perror("fseek");
		quit("Error using fseek in writeDatabaseOutput\n");
	}

	while(1){
		fgets ( buf, buflen, inputFP );
		if(ftell(inputFP) >= currentFilePosition)
			break;
		if(buf[0] != '#')
			continue;

		ptr = trimCommentChars(buf);
		fprintf(databaseOutput, "%s", ptr);
	}

	fprintf(databaseOutput, "\"\n");
	fflush ( databaseOutput);
	/* Just in case */
	fseek(inputFP, currentFilePosition, SEEK_SET);

}

void at_FCconvertInput ( char *fileName, FILE *inputFP, FILE *outputFP , FileConvertRegExStruct *convertRegEx, int numConvertRegEx, FILE *databaseOutput)
{
    int		buflen = LINE_LENGTH, i, currentRegEx = -1;
    char	ch,  buf[LINE_LENGTH], tempBuf[LINE_LENGTH], seps[] = " ,\t\n";
    char	*varStr;
	long	commentFilePosition;
	long	currentFilePosition;
	long filePosition;

    /* Loop for all lines */
    fseek ( inputFP, 0L, 0 );
	currentFilePosition = 0;

    fprintf ( outputFP, "%s\n", atConvertTag );

    while ( fgets ( buf, buflen, inputFP ) != NULL )
    {
        strcpy ( tempBuf, buf );
        ch = tempBuf[0];

		if(ch == '#'){
			commentFilePosition = currentFilePosition;
			continue;
		}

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

			/* Check to see if there is a duplicate */
			/* Store the current file pointer */
			filePosition = ftell(inputFP);
			/* Check we don't have any duplicate entries */
			set_keyprm_errfn(quiet);
			if(checkForDuplicate(inputFP,varStr) > 0){
				quit("Duplicate key found %s in file %s\n", varStr, fileName);
				abort();
			}
			fseek(inputFP, filePosition, SEEK_SET);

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
						/* Write out the comments associated with this tag to the database output file */
						if(databaseOutput != NULL)
							writeDatabaseOutput(inputFP, databaseOutput, commentFilePosition, convertRegEx[i].tag);

						break;
					}
				}
			}
		}

		// print line to the output file.
		fprintf ( outputFP, "%s", buf );
		fflush ( outputFP);
		currentFilePosition = ftell(inputFP);

    }

	// At the end of the file.
	if ( currentRegEx ){
		// Write out the end tag.
		fprintf ( outputFP, "TAG_END\n" );
		currentRegEx = -1;
	}
}




/** Skip forward from the current file position to
  * the next line beginning with key, positioned at the character
  * immediately after the key.
  *
  * @param fp pointer to stdio FILE structure.
  * @param key keyname to locate in file.
  * @return non-zero if successful.
  */
int checkForDuplicate(FILE *fp, char *key)
{
    int i;
    int len = (int)strlen(key);
    long fpos;
    char *s;
    char buf[MAXLINELEN];

    do {
		fpos = ftell(fp);
		s = fgets(buf,MAXLINELEN,fp);

		// If we have got to the end of the file return no find.
		if( s==NULL)
			return 0;

		/* Truncate the string at the first space after the key length.
		*/
		for (i=len; s && i<((int)strlen(buf)); ++i)
			if (isspace(buf[i])) {
				buf[i]='\000';
				break;
		}
	}
    while( s && strcmp(key,buf) != 0 );


    /* seek to character after key */
    if( fseek(fp,fpos+len,0) < 0 )
		return(0);

    return(1);
}
