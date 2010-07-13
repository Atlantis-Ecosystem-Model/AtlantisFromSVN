/************************************************************************//**
 *	\file
 *	\brief This file contains function associated with loading the fishery information.
 *	\brief \ingroup atUtil
 *
 * Revisions:
	 29-06-2009 Bec Gorton
	 Created the fisheries input file.

	 28-10-2009 Bec Gorton
	 Added code to close the fishery input file.

*/
/*  Open library routines */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <ctype.h>
#include <sjwlib.h>
#include <netcdf.h>
#include <atlantisboxmodel.h>
#include <atlantisutil.h>


/*
 * /brief This function reads in the fishery definition input file.
 *
 *	The data from the functional group definition file is read in the Fishery array.
 *	This is an array of bm->K_num_fisheries length of FisheryStruct structures. *
 *
 */
int readFisheryInput(MSEBoxModel *bm, char *fileName, FILE *llogfp)
{
	int		buflen = 2000, i = 0;
    char	ch,  buf[2000], seps[] = ",";
    char	*varStr;
	FILE *inputFP;
    int debug = FALSE;
	int numExpectedTokens = 4;
	int count = 0;

	printf("fileName = %s\n", fileName);
	FisheryArray = (FisheryStruct *)malloc(sizeof(FisheryStruct) * (bm->K_num_fisheries + 1));

	// Open the file.
	if ((inputFP = fopen(fileName, "rt")) == NULL)
	{
	  fprintf(stderr, "Cannot open fishery input file. \n");
	  return FALSE;
	}

    fseek ( inputFP, 0L, 0 );

	/* Get the first line */
	fgets ( buf, buflen, inputFP );


	/* First we need to check that the number of tokens is correct */
	varStr = strtok ( buf, seps );
	while(varStr != NULL){
		varStr = strtok ( NULL, seps );
		count++;
	}

	if(count != numExpectedTokens){
		fprintf(stderr, "%s", buf);
		quit("\n\nERROR: The Fishery input file does not have the correct number of columns %d it has %d columns\n\n", numExpectedTokens, count);
	}

    while ( fgets ( buf, buflen, inputFP ) != NULL )
    {

		if(strstr(buf, "Code") != NULL)
			continue;

		ch = buf[0];

		if(ch != '\t' && ch != '\n' && ch != '#')
		{
			if(debug)
				printf("buf = %s\n",buf);
			// Get the group code.
			// Get the first token in the line.
			varStr = strtok ( buf, seps );
			strcpy(FisheryArray[i].fisheryCode, varStr);
			//printf("FunctGroupArray: %s, varStr: %s\n", FunctGroupArray[i].groupCode, varStr);

            if(debug)
                fprintf(llogfp, "FisheryArray[%d].fisheryCode = '%s'\n", i, FisheryArray[i].fisheryCode);

			// Get the index.
			varStr = strtok ( NULL, seps );
			FisheryArray[i].index = atoi(varStr);
            if(debug)
                fprintf(llogfp, "FisheryArray[%d].index = %d\n", i, FisheryArray[i].index);


			// Check that this value is within the expected range.
			checkFGValue(FisheryArray[i].fisheryCode, FisheryArray[i].index, 0, bm->K_num_fisheries);

			// Get the name
			varStr = strtok ( NULL, seps );
			if(strcmp(varStr, "-1")==0)
				strcpy(FisheryArray[i].name, "");
			else
				strcpy(FisheryArray[i].name, varStr);

            if(debug)
                fprintf(llogfp, "FisheryArray[%d].name = '%s'\n", i, FisheryArray[i].name);

            /* Get the isRec flag */
            varStr = strtok ( NULL, seps );
			FisheryArray[i].isRec = atoi(varStr);
			if(debug)
				fprintf(llogfp, "FisheryArray[%d].isRec = %d\n", i, FisheryArray[i].isRec);


			i++;
		}
    }



	//TODO: check that the larger groups have diagtol== 2
	//quit("");
	if(debug)
        quit("");

	fclose(inputFP);
	return TRUE;
}
/**
 *\brief Free up the FisheryArray memory.
 *
 *	Frees up each of the tracer arrays and then the FisheryArray array.
 */
void freeFisheryMemory(MSEBoxModel *bm)
{
	free(FisheryArray);
}

