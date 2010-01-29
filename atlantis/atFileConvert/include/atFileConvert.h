/**
 * \defgroup atFileConvert atFileConvert
 *
 * The input file conversion module of Atlantis
 *
 *
 */

/**
 *	\brief The header file for the file conversion functions.
 *
 *
 *
 *
 */
#include <regex.h>
#include <hash.h>
#include <regExUtil.h>
#include <atXMLUtil.h>
#include <atHashUtil.h>

#define elementsof(x)	(sizeof(x)/sizeof(x[0]))

/* File conversion functions */
typedef struct
{
    char        tag[50];    	// The tag to insert
	char		regExString[500];		// The regular expression string.
	regex_t     regBuffer;    // regular expression
} FileConvertRegExStruct;

extern char atConvertTag[];

void at_FCconvertInput ( FILE *inputFP, FILE *outputFP , FileConvertRegExStruct *convertRegEx, int numConvertRegEx, FILE *databaseOutput);
void at_FCaddConvertTag(FileConvertRegExStruct *paramStructArray, int *index, char *tag, char *regEx) ;

int convertEcologyFile ( char *inputFileName, char *outputFileName );
int econ_convertFile ( char *inputFileName, char *outputFileName );
int manage_convertFile ( char *inputFileName, char *outputFileName );
