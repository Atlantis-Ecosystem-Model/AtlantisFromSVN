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
#include "hash.h"
#include "regex.h"
#include "atFileConvert.h"

int econConvertParamIndex  = 0;
int numEconomicParams = 10;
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
 *	Convert the economic input file. 
 *	This function will open the specified economic input file and check to 
 *	see if there is a convert tag present. This tag is added to the file when it
 *	is converted. If this tag is present then 0 is returned indicating that the
 *	file has already been converted. If the tag is not present the file is converted 
 *	and 1 is returned indicating that the file had to be converted.
 *
 */
int econ_convertFile ( char *inputFileName, char *outputFileName )
{
    FILE *inputFP, *outputFP;
	int i;
	
	econ_convertSetup();

    // Open the file.
    if ( ( inputFP = fopen ( inputFileName, "rt" ) ) == NULL ) {
        fprintf ( stderr, "Cannot open economic input file. \n" );
		quit("Error in economic parameter file !! \n");
    }

	set_keyprm_errfn(warn);
    // Check the input file has not already been converted.
    if ( skipToKeyEnd ( inputFP, atConvertTag ) != 0 ){
		set_keyprm_errfn(quit);
        // file has already been convert. close and return.
        printf ( "Economic file already converted\n" );
        fclose ( inputFP );
        return 0;
    }
	set_keyprm_errfn(quit);

    // Open the file.
	if ( ( outputFP = fopen ( outputFileName, "w" ) ) == NULL ){
        fprintf ( stderr, "Cannot open economic file convert output file. \n" );
        return FALSE;
    }

	// Convert the file
    at_FCconvertInput ( inputFP, outputFP, EconomicConvertArray, numEconomicParams);

	// Now free up the memory
	for(i = 0; i < numEconomicParams; i++)
		regfree(&(EconomicConvertArray[i].regBuffer));

	free(EconomicConvertArray);
	return 1;
}	
