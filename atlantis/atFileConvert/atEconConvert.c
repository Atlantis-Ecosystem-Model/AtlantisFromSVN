/**************************************************************************//**
\file
\brief Convert economic input files.
\ingroup atFileConvert

	Revisions:

	24-06-2008 Bec Gorton

	Changed the conversion code to always convert the input files.
	The converted file is also deleted when the loading is complete.

******************************************************************************/

/*  Open library routines */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <ctype.h>
#include <malloc.h>
#include <sjwlib.h>
#include <netcdf.h>
#include "ateconomic.h"
#include <hash.h>
#include <regex.h>
#include "atFileConvert.h"

int econConvertParamIndex  = 0;
int numEconomicParams = 11;
FileConvertRegExStruct *EconomicConvertArray;

void econ_convertSetup(void)
{
	char *str;
	char tempStr[50];
	int i;

	str = (char *)malloc(sizeof(char) * 5000);

	// Work out how many regular expressions there will be.
	EconomicConvertArray = (FileConvertRegExStruct *)malloc(sizeof(FileConvertRegExStruct) * numEconomicParams);

	at_FCaddConvertTag(EconomicConvertArray, &econConvertParamIndex, "FLAG_MARKET",			"^MARKET");
	at_FCaddConvertTag(EconomicConvertArray, &econConvertParamIndex, "FLAG_MARKET_COEFF",	"MarketCoefft[12]$");
	at_FCaddConvertTag(EconomicConvertArray, &econConvertParamIndex, "FLAG_MONTH_COEFF",	"FuelMonthCoefft");
	at_FCaddConvertTag(EconomicConvertArray, &econConvertParamIndex, "FLAG_OWNQUOTA",		"^OwnQuota");
	at_FCaddConvertTag(EconomicConvertArray, &econConvertParamIndex, "FLAG_CATCH",			"Catch");
	at_FCaddConvertTag(EconomicConvertArray, &econConvertParamIndex, "FLAG_EFFORT",			"Effort_");
	at_FCaddConvertTag(EconomicConvertArray, &econConvertParamIndex, "FLAG_CPUE",			"CPUE_");
	at_FCaddConvertTag(EconomicConvertArray, &econConvertParamIndex, "FLAG_SALEPRICE",		"saleprice$");
	at_FCaddConvertTag(EconomicConvertArray, &econConvertParamIndex, "FLAG_TAX",			"tax$");


	*str = '\0';
	for(i = 0; i <K_sub_fleet_params; i++)
	{
		if(strcmp(EconIndicatorInputNames[i], "") != 0)
		{
			if(i == nboat_id){
				sprintf(tempStr, "([A-Z]|fish)_%s$", EconIndicatorInputNames[i]);
			}
			else{
				sprintf(tempStr, "%s$", EconIndicatorInputNames[i]);
			}

			if(i > 0)
				str = strcat(str, "|");
			str = strcat(str, tempStr);
		}
	}
	at_FCaddConvertTag(EconomicConvertArray, &econConvertParamIndex, "FLAG_ECON_IND",	str);

	*str = '\0';
	for(i = 0; i < K_num_entry_indabc; i++)
	{
		sprintf(tempStr, "_%s$", entryInputNames[i]);
		if(i > 0)
			str = strcat(str, "|");
		str = strcat(str, tempStr);
	}
	at_FCaddConvertTag(EconomicConvertArray, &econConvertParamIndex, "FLAG_ENTRY_INPUT",	str);
	free(str);
}

/**
 *	\brief Convert the economic input file.
 *
 */
int econ_convertFile ( char *inputFileName, char *outputFileName )
{
    FILE *inputFP, *outputFP, *databaseOutput;
	int i;
	char databaseOutputStr[200];
	sprintf(databaseOutputStr, "%s_%s", "dbOut", inputFileName);

	econ_convertSetup();

    // Open the file.
    if ( ( inputFP = fopen ( inputFileName, "rt" ) ) == NULL ) {
        fprintf ( stderr, "Cannot open economic input file. \n" );
		quit("Error in economic parameter file !! \n");
    }

    // Open the file.
	if ( ( outputFP = fopen ( outputFileName, "w" ) ) == NULL ){
        fprintf ( stderr, "Cannot open economic file convert output file. \n" );
        return FALSE;
    }

	// Open the file.
	if ( ( databaseOutput = fopen ( databaseOutputStr, "w" ) ) == NULL ){
		quit ("Cannot open biological database file %s. \n", databaseOutputStr);
	}

	// Convert the file
    at_FCconvertInput ( inputFP, outputFP, EconomicConvertArray, numEconomicParams, databaseOutput);

	fclose(inputFP);
	fclose(outputFP);


	// Now free up the memory
	for(i = 0; i < numEconomicParams; i++)
		regfree(&(EconomicConvertArray[i].regBuffer));

	free(EconomicConvertArray);
	return 1;
}
