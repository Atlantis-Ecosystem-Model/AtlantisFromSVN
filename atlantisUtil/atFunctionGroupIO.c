/************************************************************************//**
 *	\file 
 *	\brief This file contains function associated with loading the functional group information.
 * 
 * Revisions:
 * 
 * 			28-05-2008 Bec Gorton
 * 			Fixed a bug in the code that sets the Growth and Eat tracer arrays. The 
 * 			Demersal_M_fish was being allocated to FDE and Demeral_P_Fish was being 
 * 			allocated to FDF. Changed these to be set correctly.
 * 
 *          06-06-2008 Bec Gorton
 *          Added code to read in the full functional group name, the diagnositic
 *          name and the diagnostic tolerance. The full functional group name is used
 *          to build the functional group tracer names. The diagnostic parameters are
 *          used to build the diagnostic tracer names. 
 *          Changed the readFunctionalGroupInput function to expect a pointer to the log 
 *          file. If debug is set to true the functional group values will be printed out 
 *          to the log file as they are read in.
 *          Added code to read in the isPrey and isCover from the input file. Also added code
 *          to determine if the functional group is a producer and if its a grazer.
 * 
 *          14-06-2008 Bec Gorton
 *          Added code to read in isGrazer from the functional group input file.
 *          Also removed the assignTracerArrays function as its no longer used.
 * 
 * 
 *
***************************************************************************/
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
#include "hash.h"
#include "regex.h"
#include "regExUtil.h"
#include "atlantisutil.h"
#ifdef _WIN32
#ifdef _DEBUG
   #include <crtdbg.h>
#endif
#endif


#define newCode 1

int numInvertTypes = 16;
invertTypesStruct invertTypes[] = 
{
	{LG_PHY, "LG_PHY"},
	{SM_PHY, "SM_PHY"},
	{SM_ZOO, "SM_ZOO"},
	{LG_ZOO, "LG_ZOO"},
	{CEP, "CEP"},
	{PWN, "PWN"},
	{PL_BACT, "PL_BACT"},
	{SED_BACT, "SED_BACT"},
	{SM_INF, "SM_INF"},
	{LG_INF, "LG_INF"},
	{SED_EP_FF, "SED_EP_FF"},
	{SED_EP_OTHER, "SED_EP_OTHER"},
	{MOB_EP_OTHER, "MOB_EP_OTHER"},
	{PHYTOBEN, "PHYTOBEN"},
    {LAB_DET, "LAB_DET"},
    {REF_DET, "REF_DET"}    
};


void checkFGValue(char *code, int value, int min, int max)
{
	// Check that this value is within the expected range.
	if(value < min || value > max)
	{
		quit("Index %d of %s is outside the allowed range of %d - %d\n", 
			value,
			code,
			min,
			max
			);
	}
}

char *TrimString(char *str)
{
    str++;
   *( str + strlen(str) - 1) = '\0';
    
    return str;
}
/** 
 * /brief This function reads in the functional group definition input file.
 *
 *	The data from the functional group def file is read in the FunctGroupArray array.
 *	This is an array of bm->K_num_tot_sp length of FunctionalGroupStruct structures.
 *
 *
 *
 */
int readFunctionalGroupInput(MSEBoxModel *bm, char *fileName, FILE *llogfp)
{
	int		buflen = 2000, i;
    char	ch,  buf[2000], seps[] = " ,\t";
    char	*varStr;
	FILE *inputFP;
	int j;
    int debug = FALSE;

	printf("fileName = %s\n", fileName);
	FunctGroupArray = (FunctionalGroupStruct *)malloc(sizeof(FunctionalGroupStruct) * bm->K_num_tot_sp);

	// Open the file.
	if ((inputFP = fopen(fileName, "rt")) == NULL)
	{
	  fprintf(stderr, "Cannot open functional group input file. \n");
	  return FALSE;
	}

	printf("bm->K_num_tot_sp = %d\n", bm->K_num_tot_sp);
    /* Loop for all lines */
    fseek ( inputFP, 0L, 0 );

	i = 0;

    while ( fgets ( buf, buflen, inputFP ) != NULL )
    {

		if(strstr(buf, "Code") != NULL)
			continue;

		ch = buf[0];

		if(ch != '\t' && ch != '\n' && ch != '#')
		{
			// Get the group code.
			// Get the first token in the line.
			varStr = strtok ( buf, seps );

			strcpy(FunctGroupArray[i].groupCode, varStr);
            if(debug)
                fprintf(llogfp, "FunctGroupArray[%d].groupCode = '%s'\n", i, FunctGroupArray[i].groupCode);
			
			// Get the index.
			varStr = strtok ( NULL, seps );
			FunctGroupArray[i].index = atoi(varStr);
            if(debug)
                fprintf(llogfp, "FunctGroupArray[%d].index = %d\n", i, FunctGroupArray[i].index);
            

			// Check that this value is within the expected range.
			checkFGValue(FunctGroupArray[i].groupCode, FunctGroupArray[i].index, 0, bm->K_num_tot_sp);
			
			// Get the name
			varStr = strtok ( NULL, seps );
			if(strcmp(varStr, "-1")==0)
				strcpy(FunctGroupArray[i].name, "");
			else
				strcpy(FunctGroupArray[i].name, varStr);
                
            if(debug)
                fprintf(llogfp, "FunctGroupArray[%d].name = '%s'\n", i, FunctGroupArray[i].name);
                
//            // Get the full name
//            varStr = strtok ( NULL, seps );
//            if(strcmp(varStr, "-1")==0)
//                strcpy(FunctGroupArray[i].fullName, "");
//            else
//                strcpy(FunctGroupArray[i].fullName, TrimString(varStr));
//                
//            if(debug)
//                fprintf(llogfp, "FunctGroupArray[%d].fullName = '%s'\n", i, FunctGroupArray[i].fullName);                           
//                            
                            
            // Get the diagName
            varStr = strtok ( NULL, seps );
            if(strcmp(varStr, "-1")==0)
                strcpy(FunctGroupArray[i].diagName, "");
            else
                strcpy(FunctGroupArray[i].diagName, varStr);
                
            strcpy(FunctGroupArray[i].fullName, FunctGroupArray[i].diagName);
                
                
            if(debug)
                fprintf(llogfp, "FunctGroupArray[%d].diagName = '%s'\n", i, FunctGroupArray[i].diagName);
                              
              
            // Get the diagnostic tolerance value.
            varStr = strtok ( NULL, seps );
            FunctGroupArray[i].diagTol = atoi(varStr);
            if(debug)
                fprintf(llogfp, "FunctGroupArray[%d].diagTol = %d\n", i, FunctGroupArray[i].diagTol);
                
           
			// Get the isVertebrate value.
			varStr = strtok ( NULL, seps );
			FunctGroupArray[i].isVertebrate = atoi(varStr);
            if(debug)
                fprintf(llogfp, "FunctGroupArray[%d].isVertebrate = %d\n", i, FunctGroupArray[i].isVertebrate);
                

			// Get the number of cohorts
			varStr = strtok ( NULL, seps );
			FunctGroupArray[i].numCohorts = atoi(varStr);
            if(debug)
               fprintf(llogfp, "FunctGroupArray[%d].numCohorts = %d\n", i, FunctGroupArray[i].numCohorts);
                
           
			// get the isVerticalMigrator value.
			varStr = strtok ( NULL, seps );
			FunctGroupArray[i].isVerticalMigrator = atoi(varStr);
            if(debug)
               fprintf(llogfp, "FunctGroupArray[%d].isVerticalMigrator = %d\n", i, FunctGroupArray[i].isVerticalMigrator);
                

			// get the sp_geo_move value.
			varStr = strtok ( NULL, seps );
			FunctGroupArray[i].sp_geo_move = atoi(varStr);
            if(debug)
               fprintf(llogfp, "FunctGroupArray[%d].sp_geo_move = %d\n", i, FunctGroupArray[i].sp_geo_move);

			// Get the move_id
			varStr = strtok ( NULL, seps );
			FunctGroupArray[i].moveID = atoi(varStr);
            if(debug)
               fprintf(llogfp, "FunctGroupArray[%d].moveID = %d\n", i, FunctGroupArray[i].moveID);            

			// Get the habitat type
			varStr = strtok ( NULL, seps );
			FunctGroupArray[i].habitat_type = atoi(varStr);
            if(debug)
               fprintf(llogfp, "FunctGroupArray[%d].habitat_type = %d\n", i, FunctGroupArray[i].habitat_type);            

			//isHarvested 
			varStr = strtok ( NULL, seps );
			FunctGroupArray[i].isHarvested = atoi(varStr);
            if(debug)
               fprintf(llogfp, "FunctGroupArray[%d].isHarvested = %d\n", i, FunctGroupArray[i].isHarvested);            

			//invert type
			varStr = strtok ( NULL, seps );
            
            FunctGroupArray[i].invert_type = -1;
			if(FunctGroupArray[i].isVertebrate == FALSE){
				for(j = 0; j < numInvertTypes; j++){
					if(strcmp(varStr, invertTypes[j].str) == 0){
						FunctGroupArray[i].invert_type = invertTypes[j].invert_type;
						break;
					}
				}
                if(debug)
                    fprintf(llogfp, "FunctGroupArray[%d].invert_type = %d\n", i, FunctGroupArray[i].invert_type);            
                
			}
            
            /* Is Prey */
            varStr = strtok ( NULL, seps );
            FunctGroupArray[i].isPrey = atoi(varStr);
            if(debug)
               fprintf(llogfp, "FunctGroupArray[%d].isPrey = %d\n", i, FunctGroupArray[i].isPrey);            
            
            
            /* Is Cover */
            varStr = strtok ( NULL, seps );
            FunctGroupArray[i].isCover = atoi(varStr);
            if(debug)
               fprintf(llogfp, "FunctGroupArray[%d].isCover = %d\n", i, FunctGroupArray[i].isCover);            
 
             /* Is Grazer */
            varStr = strtok ( NULL, seps );
            FunctGroupArray[i].isGrazer = atoi(varStr);
            if(debug)
               fprintf(llogfp, "FunctGroupArray[%d].isGrazer = %d\n\n", i, FunctGroupArray[i].isGrazer);            
 
            
            /* Is producer */
            FunctGroupArray[i].isProducer = FALSE;
            if(FunctGroupArray[i].isVertebrate == FALSE){
                
                if(FunctGroupArray[i].invert_type != LAB_DET && FunctGroupArray[i].invert_type != REF_DET)
                    FunctGroupArray[i].isProducer = TRUE;
                   
            }
            
			i++;
		}
	}
    
    if(debug)
        quit("");

	// Allocate the tracer array memory for each functional group.

	for(i = 0; i < bm->K_num_tot_sp; i++)
	{
		if(FunctGroupArray[i].isVertebrate == TRUE)
		{
			FunctGroupArray[i].structNTracers = AllocInit1DArrayInt(bm->K_num_cohorts, 0);
			FunctGroupArray[i].resNTracers = AllocInit1DArrayInt(bm->K_num_cohorts, 0);
			FunctGroupArray[i].NumsTracers = AllocInit1DArrayInt(bm->K_num_cohorts, 0);
			FunctGroupArray[i].GrowthTracers = AllocInit1DArrayInt(bm->K_num_cohorts, 0);
			FunctGroupArray[i].EatTracers = AllocInit1DArrayInt(bm->K_num_cohorts, 0);
			FunctGroupArray[i].CatchTracers = AllocInit1DArrayInt(bm->K_num_cohorts, 0);
			FunctGroupArray[i].DiscardsTracers = AllocInit1DArrayInt(bm->K_num_cohorts, 0);
			FunctGroupArray[i].totNTracers = AllocInit1DArrayInt(bm->K_num_cohorts, 0);
		}
		else
		{
			FunctGroupArray[i].totNTracers = AllocInit1DArrayInt(bm->K_num_cohorts, 0);
			FunctGroupArray[i].prodnTracers = AllocInit1DArrayInt(bm->K_num_cohorts, 0);
			FunctGroupArray[i].GrazingTracers = AllocInit1DArrayInt(bm->K_num_cohorts, 0);
		}
	}


#ifdef _WIN32 
#ifdef _DEBUG
	_ASSERTE( _CrtCheckMemory( ) );
#endif
#endif

	return TRUE;
}

/**
 *\brief Free up the functGroupArray memory.
 *
 *	Frees up each of the tracer arrays and then the functGroupArray array.
 */
void freeFunctionalGroupMemory(MSEBoxModel *bm)
{
	int i;

	for(i = 0; i < bm->K_num_tot_sp; i++){
		if(FunctGroupArray[i].isVertebrate == TRUE){
			i_free1d(FunctGroupArray[i].structNTracers);
			i_free1d(FunctGroupArray[i].resNTracers);
			i_free1d(FunctGroupArray[i].NumsTracers);
			i_free1d(FunctGroupArray[i].GrowthTracers);
			i_free1d(FunctGroupArray[i].EatTracers);
			i_free1d(FunctGroupArray[i].CatchTracers);
			i_free1d(FunctGroupArray[i].DiscardsTracers);
		}
		else{
			i_free1d(FunctGroupArray[i].totNTracers);
			i_free1d(FunctGroupArray[i].prodnTracers);
			i_free1d(FunctGroupArray[i].GrazingTracers);
		}
	}

	free(FunctGroupArray);
}

void outputTracerArrays(MSEBoxModel *bm, FILE *fp)
{
	int i, cohort;

	for(i = 0; i < bm->K_num_tot_sp; i++)
	{
		if(FunctGroupArray[i].isVertebrate == TRUE)
		{
			for(cohort = 0; cohort < bm->K_num_cohorts; cohort++)
				fprintf(fp, "FunctGroupArray[%d].totNTracers = %d\n", i, FunctGroupArray[i].totNTracers[cohort]);
			
			for(cohort = 0; cohort < bm->K_num_cohorts; cohort++)
				fprintf(fp, "FunctGroupArray[%d].structNTracers = %d\n", i, FunctGroupArray[i].structNTracers[cohort]);

			for(cohort = 0; cohort < bm->K_num_cohorts; cohort++)
				fprintf(fp, "FunctGroupArray[%d].resNTracers = %d\n", i, FunctGroupArray[i].resNTracers[cohort]);

			for(cohort = 0; cohort < bm->K_num_cohorts; cohort++)
				fprintf(fp, "FunctGroupArray[%d].NumsTracers = %d\n", i, FunctGroupArray[i].NumsTracers[cohort]);

			for(cohort = 0; cohort < bm->K_num_cohorts; cohort++)
				fprintf(fp, "FunctGroupArray[%d].GrowthTracers = %d\n", i, FunctGroupArray[i].GrowthTracers[cohort]);

			for(cohort = 0; cohort < bm->K_num_cohorts; cohort++)
				fprintf(fp, "FunctGroupArray[%d].EatTracers = %d\n", i, FunctGroupArray[i].EatTracers[cohort]);

			for(cohort = 0; cohort < bm->K_num_cohorts; cohort++)
				fprintf(fp, "FunctGroupArray[%d].CatchTracers = %d\n", i, FunctGroupArray[i].CatchTracers[cohort]);

			for(cohort = 0; cohort < bm->K_num_cohorts; cohort++)
				fprintf(fp, "FunctGroupArray[%d].DiscardTracers = %d\n", i, FunctGroupArray[i].DiscardsTracers[cohort]);
			
		}
		else
		{
			for(cohort = 0; cohort < bm->K_num_cohorts; cohort++)
				fprintf(fp, "FunctGroupArray[%d].totNTracers = %d\n", i, FunctGroupArray[i].totNTracers[cohort]);

			for(cohort = 0; cohort < bm->K_num_cohorts; cohort++)
				fprintf(fp, "FunctGroupArray[%d].prodnTracers = %d\n", i, FunctGroupArray[i].prodnTracers[cohort]);

			for(cohort = 0; cohort < bm->K_num_cohorts; cohort++)
				fprintf(fp, "FunctGroupArray[%d].GrazingTracers = %d\n", i, FunctGroupArray[i].GrazingTracers[cohort]);

		}
	}
}
