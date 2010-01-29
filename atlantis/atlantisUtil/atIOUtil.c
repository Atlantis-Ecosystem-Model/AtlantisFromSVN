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
					Also moved all the the function that are IO related into here from atlantisUtil.c.

					14-07-2009 Bec Gorton
					Fixed a bug in at_buildArrayStruct that was generating a warning.

					28-10-2009 Bec Gorton
					Removed the readXMLArrayChecked function.


					17-09-2009 Bec Gorton
					Fixed a bug in the readkeyprm_iarray_checked function that was not checking the array size correctly.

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
#include <sjwlib.h>
#include <atlantisboxmodel.h>
#include <atTracer.h>
#include <atlantisutil.h>
#include "atManageLib.h"
#include "atecologylib.h"
#include "atHarvestLib.h"
#include <regex.h>
#include <hash.h>
#include <regExUtil.h>
#include <atXMLUtil.h>
#include <atHashUtil.h>


int checkArray(FPTYPE **p, int sized, int entry_type, char *key);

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
    sprintf(arrayStrings[*index].paramString, "%s", paramString);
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

				if(valueStr == NULL){
					fprintf(stderr, "ERROR: Reading in the parameters (%s). You must specify the number of values to be read in. Atlantis was trying to read in %s\n", paramStructArray[i].tag, varStr);
					fprintf(stderr, "Parameters format must be \n parameter_name N\n Then a line containing N values.\n");
					quit("");
				}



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
FPTYPE  readXMLValue(int type, int localecotest, int isRequired, xmlNodePtr parent, int entry_type, char *valueName)
{
   // char *valueStr;
    FPTYPE value;
	//xmlXPathObjectPtr node;
	xmlNodePtr attributeNode;

	attributeNode = getAtlantisXMLNode(type, parent, valueName);

	if(attributeNode == NULL){
		if(isRequired == TRUE)
			quit("Error: Cannot find ecological parameter %s.\n", valueName);
		return 0.0;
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
	return value;
}

FPTYPE  readXMLValueDivided(int localecotest, int isRequired, xmlNodePtr parent, int entry_type, char *valueName, FPTYPE divider)
{
    FPTYPE value;
	//xmlXPathObjectPtr node;
	xmlNodePtr attributeNode;

	attributeNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, valueName);

	if(attributeNode == NULL){
		if(isRequired == TRUE)
			quit("Error: Cannot find ecological parameter %s.\n", valueName);
		return 0.0;
	}


	/* Sucessfully found parameter - convert to FPTYPE, check and return.*/
	value = getAtlantisNodeValueDouble(ATLANTIS_ATTRIBUTE, attributeNode) / divider;

	if(verbose > 1)
		printf("value = %e\n",value);

	valueCheck(valueName, value, entry_type);
	if (localecotest > 2)
		printf("Ecosystem parameter: %s = %e\n", valueName, value);

	//free(valueStr);
	//xmlXPathFreeObject(attributeNode);
	return value;
}


// Will allocate memory for the array as well.
int readArray(FPTYPE **values, int size, char *valueStr, FILE *fp, int entry_type, char *key) {
	int i;
	FPTYPE val, lastval;
	int index = 0;
	int statedSize;

	lastval = 0;

	*values = (FPTYPE *) malloc(size * sizeof(FPTYPE));

	statedSize = atoi(valueStr);
	// Check that the file states the correct length array.
	if (statedSize < 0) {
		printf("statedSize = %d\n", statedSize);
		printf("readArray: Parameter array size format bad\n");
		quit("");
		return -1;
	}

	// Read in value until size is reached.
	for (i = 0; i < size; ++i) {
		if (fscanf(fp, "%lf", &val) != 1) {
			if (i == 0) {
				printf("readArray: Can't read any array values for %s\n", key);
				return -1;
			} else {
				// not enough values - fill remainder with last value */
				printf("readArray: Filling to end of array %s with last value, %e\n", key, lastval);
				for (; i < size; ++i)
					(*values)[i] = lastval;
				break;
			}
		} else {
			// A single value was located, so populate the array */
			(*values)[i] = val;
			lastval = val;
		}
	}

	// Check the data is of the correct type.
	if (checkArray(values, size, entry_type, key))
		return index;

	return -1;
}

int compileRegExpression(regex_t *regBuffer, char *str) {
	int returnValue;
	regBuffer->re_nsub = 1;
	returnValue = regcomp(regBuffer, str, REG_EXTENDED);

	if (returnValue != 0) {
		printf("error compiling regular expression");
		return -1;
	}
	return 0;
}


/**
 *	\brief This function will return the species id that matches the given speciesStr.
 */

int getSpeciesIndex(MSEBoxModel *bm, char *speciesName) {
	int index;

	for (index = 0; index < bm->K_num_tot_sp; index++) {
		if (strcmp(bm->spNAME[index], speciesName) == 0) {
			return index;
		}
	}
	return -1;
}

/**
 *	\brief This function will return the species id that matches the given speciesStr.
 */

int getFunctionalGroupIndex(MSEBoxModel *bm, char *speciesName) {
	int index;

	for (index = 0; index < bm->K_num_tot_sp; index++) {
		//printf("%s vs %s\n", FunctGroupArray[index].groupCode, speciesName);
		if (strcmp(FunctGroupArray[index].groupCode, speciesName) == 0) {
			return index;
		}
	}
	return -1;
}

int valueCheck(char *paramString, FPTYPE value, int checkType) {
	FPTYPE base, diff;

	switch (checkType) {
	case no_checking:
		/* No check necessary */
		break;
	case binary_check:
		/* flag value so either 1 or 0 */
		if (value != 0.0 && value != 1.0)
			quit("Error: flag %s must be either 1 or 0\n", paramString);
		break;
	case proportion_check:
		/* value must be between 0 and 1 */
		if (value < 0.0 && value > 1.0)
			quit("Error: flag %s must be between 0 and 1 (currently %e)\n", paramString, value);
		break;
	case integer_check:
		/* value must be integer */
		base = floor(value);
		diff = fabs(base - value);
		if (diff > 0)
			quit("Error: value of %s must be an integer (currently %e)\n", paramString, value);
		break;
	default:
		quit(
				"Error: invalid entry_value must be set to 0, 1, 2, or 4, but current set to %d for %s (3 would indicate a sum which is of no use for single value entries)\n",
				value, paramString);
		break;
	}
	return 0;
}

/** Skip forward from the current file position to
 * the next line beginning with key, positioned at the character
 * immediately after the key.
 *
 * @param fp pointer to stdio FILE structure.
 * @param key keyname to locate in file.
 * @return non-zero if successful.
 */
int skipToKeyEndNoRewind(FILE *fp, char *key) {
	int i;
	int len = (int) strlen(key);
	long fpos;
	char *s;
	char buf[MAXLINELEN];

	do {
		fpos = ftell(fp);
		s = fgets(buf, MAXLINELEN, fp);

		// If we have got to the end of the file return no find.
		if (s == NULL)
			return 0;

		/* Truncate the string at the first space after the key length.
		 */
		for (i = len; s && i < ((int) strlen(buf)); ++i)
			if (isspace(buf[i])) {
				buf[i] = '\000';
				break;
			}
	} while (s && strcmp(key, buf) != 0);

	if (s == NULL) {
		quit("skipToKeyEnd: key %s not found\n", key);
		return (0);
	}

	/* seek to character after key */
	if (fseek(fp, fpos + len, 0) < 0)
		return (0);

	return (1);
}



void outputTracerData(MSEBoxModel *bm, FILE *logfp) {
	int b, k, i;

	for (i = 0; i < bm->ntracer; i++) {
		/* Move water column data to model storage */
		for (b = 0; b < bm->nbox; b++) {
			for (k = 0; k < bm->wcnz; k++) {
				printf("bm->wctr[%d][%d][%d] = %.14f\n", b, k, i, bm->wctr[b][k][i]);
			}
		}
	}
}

/**
 *	This function will generate output as requested by Rob Gamble.
 *
 *for(guild = 0; guild < bm->K_num_tot_sp; guild++){
 */
void createTableOutput(MSEBoxModel *bm){

	char robsFileName[50];
	FILE *fp;
	int guild, prey;

	sprintf(robsFileName, "TableOutput4.csv");

	if ((fp = fopen(robsFileName, "w")) == NULL){
	  quit("Cannot open %s output file. \n", robsFileName);
	}

	fprintf(fp, "Code, Group, Species, C, g, ML(Linear Mortality), Mquad (Quadratic Mortality)\n");
	for(guild = 0; guild < bm->K_num_tot_sp; guild++){
		if(FunctGroupArray[guild].isVertebrate == FALSE && strlen(FunctGroupArray[guild].name) > 0){
			fprintf(fp, "%s, %s, , %e, %e, %e, %e\n", FunctGroupArray[guild].groupCode,
					FunctGroupArray[guild].fullName, FunctGroupArray[guild].processProps[0].C_T15,
					FunctGroupArray[guild].processProps[0].mum,
					FunctGroupArray[guild].cohortSpeciesParams[0][mL_T15_id],
					FunctGroupArray[guild].cohortSpeciesParams[0][mQ_T15_id]
					);
		}
	}
	fclose(fp);


	sprintf(robsFileName, "TableOutput3.csv");

	if ((fp = fopen(robsFileName, "w")) == NULL){
	  quit("Cannot open %s output file. \n", robsFileName);
	}

	fprintf(fp, "Code, Group, Linf, K, Mortality, Age mature(years), Initial biomass (mt), a, b, Steepness, Bev-Holt alpha, Bev-Holt beta, Max age, Adult Mlin (linear mortality), Juvenile Mlin (Linear mortality), Adult Mquad (Quadratic mortality), Juv Mquad (Quadratic mortality)\n");
	for(guild = 0; guild < bm->K_num_tot_sp; guild++){
		if(FunctGroupArray[guild].isVertebrate == TRUE){
			fprintf(fp, "%s, %s, %d, %d, %e, %f, %e, %f, %f, %d, %e, %e, %f, %g, %g, %g, %g\n",
					FunctGroupArray[guild].fullName,
					FunctGroupArray[guild].groupCode,
					0,//linf
					0,// K
					0.0,//mortality
					(int)FunctGroupArray[guild].speciesParams[age_mat_id] * FunctGroupArray[guild].speciesParams[AgeClassSize_id],//age mature
					0.0, //initial biomass
					FunctGroupArray[guild].speciesParams[li_a_id], //a
					FunctGroupArray[guild].speciesParams[li_b_id],// b
					0,//steepness
					FunctGroupArray[guild].speciesParams[BHalpha_id],
					FunctGroupArray[guild].speciesParams[BHbeta_id],
					FunctGroupArray[guild].speciesParams[AgeClassSize_id] * FunctGroupArray[guild].numCohorts,//maxAge
					FunctGroupArray[guild].cohortSpeciesParams[adult_id][mL_T15_id] * 86400,
					FunctGroupArray[guild].cohortSpeciesParams[juv_id][mL_T15_id] * 86400,
					FunctGroupArray[guild].cohortSpeciesParams[adult_id][mQ_T15_id] * 86400,
					FunctGroupArray[guild].cohortSpeciesParams[juv_id][mQ_T15_id] * 86400
					);

		}
	}
	fclose(fp);



	sprintf(robsFileName, "TableOutputB1.csv");

	if ((fp = fopen(robsFileName, "w")) == NULL){
	  quit("Cannot open %s output file. \n", robsFileName);
	}

	fprintf(fp, "Stages, Code, Group");
	for(guild = 0; guild < bm->K_num_tot_sp; guild++){
		if(FunctGroupArray[guild].isVertebrate == TRUE || FunctGroupArray[guild].isPrey == TRUE){
			fprintf(fp, ",%s", FunctGroupArray[guild].groupCode);
		}
	}
	fprintf(fp, "\n");

	for(guild = 0; guild < bm->K_num_tot_sp; guild++){
		if(FunctGroupArray[guild].isVertebrate == TRUE){

			fprintf(fp, "j-->j, %s, %s", FunctGroupArray[guild].groupCode, FunctGroupArray[guild].fullName);
			for(prey = 0; prey < bm->K_num_tot_sp; prey++){
				if(FunctGroupArray[prey].isVertebrate == TRUE || FunctGroupArray[prey].isPrey == TRUE){
					fprintf(fp, ",%e", bm->pSPVERTeat[guild][prey][juv_id][juv_id]);
				}
			}
			fprintf(fp, "\n");

			fprintf(fp, "a-->j, %s, %s", FunctGroupArray[guild].groupCode, FunctGroupArray[guild].fullName);
			for(prey = 0; prey < bm->K_num_tot_sp; prey++){
				if(FunctGroupArray[prey].isVertebrate == TRUE || FunctGroupArray[prey].isPrey == TRUE){
					fprintf(fp, ",%e", bm->pSPVERTeat[guild][prey][adult_id][juv_id]);
				}
			}
			fprintf(fp, "\n");


			fprintf(fp, "j-->a, %s, %s", FunctGroupArray[guild].groupCode, FunctGroupArray[guild].fullName);
			for(prey = 0; prey < bm->K_num_tot_sp; prey++){
				if(FunctGroupArray[prey].isVertebrate == TRUE || FunctGroupArray[prey].isPrey == TRUE){
					fprintf(fp, ",%e", bm->pSPVERTeat[guild][prey][juv_id][adult_id]);
				}
			}
			fprintf(fp, "\n");

			fprintf(fp, "a-->a, %s, %s", FunctGroupArray[guild].groupCode, FunctGroupArray[guild].fullName);
			for(prey = 0; prey < bm->K_num_tot_sp; prey++){
				if(FunctGroupArray[prey].isVertebrate == TRUE || FunctGroupArray[prey].isPrey == TRUE){
					fprintf(fp, ",%e", bm->pSPVERTeat[guild][prey][adult_id][adult_id]);
				}
			}
			fprintf(fp, "\n");

		}
	}
	fclose(fp);
}



/**
 * \brief Routine to error check size of array as its read in
 *
 *	entry_type indicates what parameter assertion checks have to be made
 *	0 = none
 *	1 = values are 1 or 0 only (as is a flag)
 *	2 = values are [0,1]
 *	3 = values are [0,1] and sum of values is 1.0
 */
//int readXMLArrayChecked(xmlDocPtr doc, int entry_type, char *key, double **p, int *size, int verifsize)
//{
//	char xpath[100];
//
//	sprintf(xpath, "/AtlantisBiology/%s", key);
//
//	// Read the data into a temp array.
//	readXMLArray(doc, xpath, TRUE, p, *size, entry_type);
//
//	return TRUE;
//}


/**
 * \brief This routine makes one last call to textfiles before shutdown
 */
void Textfile_Dump(MSEBoxModel *bm, FILE *llogfp)
{
	if(do_biology)
		TotalAbundance(bm, bm->dt, -2, llogfp);
	if (do_manage && bm->flag_fisheries_on) {
		Harvest_Report_Fisheries_Stats(bm, llogfp);
		Harvest_Report_Annual_Stats(bm, llogfp);

		if (bm->flagecon_on) {
			Output_Econ_Indx(bm);
			Output_EffortSchedule(bm);
			Output_Econ_Meas(bm);
			Output_Port_Meas(bm);
			Output_Trades(bm);
		}
	}

	return;
}

/**
 * \brief Routine to error check size of array as its read in
 *
 *	entry_type indicates what parameter assertion checks have to be made
 *	0 = none
 *	1 = values are 1 or 0 only (as is a flag)
 *	2 = values are [0,1]
 *	3 = values are [0,1] and sum of values is 1.0
 */
int readkeyprm_darray_checked(FILE *fp, int entry_type, char *key, double **p, int *size, int verifsize)
{
	int i = 0, sized = 0;
	FPTYPE sum = 0, base = 0, diff = 0;
	int ans = 1;

	ans = readkeyprm_darray(fp, key, p, size);
	sized = *size;

	if (verifsize > 0 && sized != verifsize) {
		quit("Array %s is wrong size (expecting %d and got %d as defined size from param file)\n", key, verifsize, sized);
		ans = 0;
	} else if ((sized != 1) && (verifsize > -2) && (verifsize < 1)) {
		fprintf(stderr, "\n");
		warn("No verification of size possible for %s\n", key);
	}

	if (!ans)
		quit("\n");

	switch (entry_type) {
	case no_checking:
		/* No checks needed */
		break;
	case binary_check:
		/* Flag values only (i.e. either 1 or 0 only) */
		for (i = 0; i < sized; i++) {
			if ((*p)[i] != 0.0 && (*p)[i] != 1.0)
				quit("Entries in %s are supposed to be flag values (i.e. either 1 or 0), but %d entry is %e\n", key, i, (*p)[i]);
		}
		break;
	case proportion_check:
		/* Values are between 0 and 1 */
		for (i = 0; i < sized; i++) {
			if ((*p)[i] < 0.0 || (*p)[i] > 1.0)
				quit("Entries in %s are supposed to be proportions (i.e. between 0 and 1), but %d entry is %e\n", key, i, (*p)[i]);
		}
		break;
	case probability_check:
		/* Values are between 0 and 1, and sum is 1.0 */
		if (verbose > 2)
			printf("Checking %s\n", key);
		sum = 0.0;
		for (i = 0; i < sized; i++) {
			if ((*p)[i] < 0.0 && (*p)[i] > 1.0)
				quit("Entries in %s are supposed to be proportions (i.e. between 0 and 1), but %d entry is %e\n", key, i, (*p)[i]);
			else {
				sum += (*p)[i];
				if (verbose > 2)
					printf("%e (sum %e)\n", (*p)[i], sum);
			}
		}
		diff = fabs(sum - 1.0);
		if (diff > buffer_rounding)
			quit("Entries in %s are supposed to sum to 1.0, but current sum is %e (diff %e)\n", key, sum, diff);
		break;
	case integer_check:
		/* Check that integer values are integer */
		for (i = 0; i < sized; i++) {
			base = floor((*p)[i]);
			diff = fabs((*p)[i] - base);
			if (diff > 0)
				quit("Entries in %s are supposed to be integer values, but %d entry is %e\n", key, i, (*p)[i]);
		}
		break;
	default:
		quit("Check id for array check must be 0, 1, 2 or 3. You have set %d, so recode\n", entry_type);
		break;
	}

	return ans;
}




/**
 * \brief Routine to error check size of array as its read in
 *
 *	entry_type indicates what parameter assertion checks have to be made
 *	0 = none
 *	1 = values are 1 or 0 only (as is a flag)
 *	2 = values are [0,1]
 *	3 = values are [0,1] and sum of values is 1.0
 */
int readkeyprm_iarray_checked(FILE *fp, int entry_type, char *key, int **p, int *size, int verifsize)
{
	int i = 0, sized = 0;
	int ans = 1;

	ans = readkeyprm_iarray(fp, key, p, size);
	sized = *size;

	if( sized != verifsize ){
		quit("Array %s is wrong size (expecting %d and got %d as defined size from param file)\n", key, verifsize, sized);
		ans = 0;
	}
	else if ((sized != 1) && (verifsize > -2) && (verifsize < 1)){
		fprintf(stderr,"\n");
		warn("No verification of size possible for %s. Expected size is %d but an array of size %d was found.\n", key, verifsize, sized);
	}

	if(!ans)
		quit("\n");

	switch(entry_type){
	case no_checking:
		/* No checks needed */
		break;
	case binary_check:
		/* Flag values only (i.e. either 1 or 0 only) */
		for(i=0; i<sized; i++){
			if((*p)[i] != 0 && (*p)[i] != 1)
				quit("Entries in %s are supposed to be flag values (i.e. either 1 or 0), but %d entry is %d\n", key, i, (*p)[i]);
		}
		break;
	case proportion_check:
	case probability_check:
	case integer_check:
		/* Do nothing */
		break;
	default:
		quit("Check id for array check must be 0, 1, 2 or 3. You have set %d, so recode\n", entry_type);
		break;
	}

	return ans;
}


int checkArray(FPTYPE **p, int sized, int entry_type, char *key) {
	int returnValue = TRUE;
	int i;
	FPTYPE sum, diff, base;

	switch (entry_type) {
	case no_checking:
		/* No checks needed */
		break;
	case binary_check:
		/* Flag values only (i.e. either 1 or 0 only) */
		for (i = 0; i < sized; i++) {
			if ((*p)[i] != 0.0 && (*p)[i] != 1.0)
				quit("Entries in %s are supposed to be flag values (i.e. either 1 or 0), but %d entry is %e\n", key, i, (*p)[i]);
		}
		break;
	case proportion_check:
		/* Values are between 0 and 1 */
		for (i = 0; i < sized; i++) {
			if ((*p)[i] < 0.0 || (*p)[i] > 1.0)
				quit("Entries in %s are supposed to be proportions (i.e. between 0 and 1), but %d entry is %e\n", key, i, (*p)[i]);
		}
		break;
	case probability_check:
		/* Values are between 0 and 1, and sum is 1.0 */
		if (verbose > 2)
			printf("Checking %s\n", key);
		sum = 0.0;
		for (i = 0; i < sized; i++) {
			if ((*p)[i] < 0.0 && (*p)[i] > 1.0)
				quit("Entries in %s are supposed to be proportions (i.e. between 0 and 1), but %d entry is %e\n", key, i, (*p)[i]);
			else {
				sum += (*p)[i];
				if (verbose > 2)
					printf("%e (sum %e)\n", (*p)[i], sum);
			}
		}
		diff = fabs(sum - 1.0);
		if (diff > buffer_rounding)
			quit("Entries in %s are supposed to sum to 1.0, but current sum is %e (diff %e)\n", key, sum, diff);
		break;
	case integer_check:
		/* Check that integer values are integer */
		for (i = 0; i < sized; i++) {
			base = floor((*p)[i]);
			diff = fabs((*p)[i] - base);
			if (diff > 0)
				quit("Entries in %s are supposed to be integer values, but %d entry is %e\n", key, i, (*p)[i]);
		}
		break;
	default:
		quit("Check id for array check must be 0, 1, 2 or 3. You have set %d, so recode\n", entry_type);
		break;
	}

	return returnValue;
}

