/*
 * atHashUtil.h
 *
 *  Created on: 28/01/2010
 *      Author: bec
 */

#ifndef ATHASHUTIL_H_
#define ATHASHUTIL_H_


/*********************************************************************\\**
\struct

\brief This structure is used to parse the input bgm files.

The input files are converted to contain start and end tags around each parameter group.

When the input files are parsed each of the tags in the given array of TagParamStruct structures is
searched for. The function pointed to by checkSetupFP is called before any of the data within the
tag is parsed. This function will insert each of the required parameter token into the hash table.
The fp function is called for each parameter token between the start and end tag. The flag is set
in the hash table for this paramter token to indicate that this token was sucessfully found.
Once all the parameter tokens are parsed the hash table is check to make sure that
each required parameter token was found for this parameter group.

 *	The structure used to parse input gilrd.
 *	These structures have two purposes:
 *
 *		1. File coversion.
 *
 *		The file conversion process parses the specified input file and searches
 *		for lines that match any of the
 *
 *
 */
typedef struct {
    char        tag[50];        // The tag to insert
    void		(*fp)(MSEBoxModel *bm, char *str, char *valueStr, FILE *fp);		// Function pointer
    hash *		(*checkSetupFP)(MSEBoxModel *bm);		// Function pointer
} TagParamStruct;

void at_addTag(TagParamStruct *paramStructArray, int *index, char *tag, void (*fp)(MSEBoxModel *bm, char *str, char *valueStr, FILE *fp),hash *(*checkSetupFP)(MSEBoxModel *bm)) ;

hash *at_initHashTable(int *index, int size, HashArrayStruct **arrayStrings);
void at_addToHash(HashArrayStruct *arrayStrings, int size, int index, hash *hash_fp, char *str);
void at_addToHash_new(HashArrayStruct *arrayStrings, int size, hash *hash_fp, char *str);
void at_buildArrayStruct(HashArrayStruct *arrayStrings, int *index, char *paramString);
void at_checkHashTable(HashArrayStruct *arrayStrings, int size, char *str);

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
);


#endif /* ATHASHUTIL_H_ */
