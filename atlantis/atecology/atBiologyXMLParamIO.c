/*******************************************************************//**
\file
\brief Functions to load parameters from the biology input file.
\ingroup atecology

    File:			atbiolParamIO.c

    Purpose:        Functions to load parameters from the biology input file.

    Revisions:

	20/05/2008 Bec Gorton

	Made sure each function prints its name if the species index is not found.
	Also deleted getMoveSpeciesFG() as its no longer needed.

	20-07-2008 Bec Gorton

	Split the MIGRATEIO flag into seperate tags so that these values are
	printed as seperate groups in the database output file that will be
	used to load the model data into the database.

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
#include <atecology.h>
#include "atbiology.h"
#include "atbiolParamIO.h"
#include "convertXML.h"
#include <libxml/xmlmemory.h>
#include <libxml/parser.h>
#include <libxml/xpath.h>

#ifdef _WIN32
#ifdef _DEBUG
#include <crtdbg.h>
#endif
#endif

char *dayStrings[] = {"day", "night"};
char *cohortString[] = {"juv", "adult"};

// Will allocate memory for the array as well.
int readXMLArray(FPTYPE **values, int size, char *valueStr, int entry_type) {
	int i;
	FPTYPE val, lastval;
	int index = 0;

	lastval = 0;

	*values = (FPTYPE *) malloc(size * sizeof(FPTYPE));
	printf("size = %d\n", size);

	// Read in value until size is reached.
	for (i = 0; i < size; ++i) {
		if (sscanf(valueStr, "%lf", &val) != 1) {
			if (i == 0) {
				printf("readkeyprm_darray: Can't read any array values for %s\n", valueStr);
				return -1;
			} else {
				// not enough values - fill remainder with last value */
				printf("readkeyprm_darray: Filling to end of array %s with last value, %e\n", valueStr, lastval);
				for (; i < size; ++i)
					(*values)[i] = lastval;
				break;
			}
		} else {
			// A single value was located, so populate the array */
			(*values)[i] = val;
			printf("valu = %f\n", val);
			lastval = val;
		}
	}

	// Check the data is of the correct type.
	if (checkArray(values, size, entry_type, valueStr))
		return index;

	return -1;
}

/**************************************************************************//**
 *	/brief This function is called when the FLAG_VERTDAY tag is found
 *
 *	Data will be read into the distribVERT_VERTICAL and distribINVERT_VERTICAL arrays.
 *
 *****************************************************************************/
void VERTFunctionXMLParamIO(MSEBoxModel *bm,  xmlDocPtr doc) {
    FPTYPE *dayValues = 0;
    int b;
    int day_part = 0;
    char *valueStr;
    char xpath[100];
	int cohort, dayIndex;
	int guild;
	
	/* Create a node for each functional group*/
	for(guild = 0; guild < bm->K_num_tot_sp; guild++){

		if(FunctGroupArray[guild].groupType == AGE_STRUCTURED){
			for(dayIndex = 0; dayIndex < 2; dayIndex++){
				for(cohort = 0; cohort<2; cohort++){
					sprintf(xpath, "/AtlantisBiology/VerticalDistribution/%s/%s/%s", FunctGroupArray[guild].groupCode, dayStrings[dayIndex], cohortString[cohort]);
					valueStr = getNodeValue(doc, xpath);
			
			 		// Read the data into a temp array.
    				readXMLArray(&dayValues, bm->wcnz, valueStr, probability_check);
    		
    				for (b=0; b<bm->wcnz; b++) 
        				distrib_VERTICAL[dayIndex][b][cohort][guild] = dayValues[b];
				}
			}
        }
        
        if(FunctGroupArray[guild].groupType == AGE_STRUCTURED_BIOMASS || FunctGroupArray[guild].invert_type == LG_ZOO || FunctGroupArray[guild].invert_type == SM_ZOO){
			for(dayIndex = 0; dayIndex < 2; dayIndex++){
					sprintf(xpath, "/AtlantisBiology/VerticalDistribution/%s/%s", FunctGroupArray[guild].groupCode, dayStrings[dayIndex]);
					valueStr = getNodeValue(doc, xpath);
			
			 		// Read the data into a temp array.
    				readXMLArray(&dayValues, bm->wcnz, valueStr, probability_check);
    		
    				for (b=0; b<bm->wcnz; b++){
        				distrib_VERTICAL[day_part][b][adult_id][guild] = dayValues[b];
        				distrib_VERTICAL[day_part][b][juv_id][guild] = dayValues[b];
    				}
			}
        }
	}

    // Free allocated memory
    free(dayValues);
}

