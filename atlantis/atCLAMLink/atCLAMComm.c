/**************************************************************************//**
\file
\brief The code to interface with the CLAM model.
\ingroup atCLAMLink

    File:       atCLAMLink.c
    Created:    4/9/2008
    Author:     Bec Gorton,   CSIRO Marine Laboratories,  2009
    Purpose:    The code to link to the CLAM model.
    Note:

    Revisions:

*************/
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <math.h>
#include <ctype.h>
#include <time.h>
#include <string.h>
#include <sjwlib.h>
#include <atlantisboxmodel.h>
#include <hash.h>
#include <regex.h>
#include <regExUtil.h>
#include <atlantisutil.h>
#include <atlink.h>
//#include <windows.h>
#include "atCLAMLinkPrivate.h"


void createCLAMInputFile(MSEBoxModel *bm);

#ifdef _WIN32

/************************************************************************************
Routine to start the CLAM Process.
*/

void startCLAM(MSEBoxModel *bm, char *inputFileName)
{
    FILE *fp;
    STARTUPINFO si;
    PROCESS_INFORMATION pi;

    /* Might need to delete path contents for each call */

    /* Create the CLAM input file */
    createCLAMInputFile(bm);

    ZeroMemory( &si, sizeof(si) );
    si.cb = sizeof(si);
    ZeroMemory( &pi, sizeof(pi) );

    printf("atCLAMLink: Creating CLAM process.\n");

    // Start the child process.
    if( !CreateProcess( NULL,               // No module name (use command line)
        linkData.commandLinesStr,           // Command line
        NULL,                               // Process handle not inheritable
        NULL,           // Thread handle not inheritable
        FALSE,          // Set handle inheritance to FALSE
        0,              // No creation flags
        NULL,           // Use parent's environment block
        NULL,           // Use parent's starting directory
        &si,            // Pointer to STARTUPINFO structure
        &pi )           // Pointer to PROCESS_INFORMATION structure
    ){
        printf( "CreateProcess failed (%d)\n", GetLastError() );
        return;
    }

    /* Add a check to see that the CLAM model has started */
    /* Want to wait a small amount of time - check that the 'started' file has been created - if not then quit */

    /* Wait for a little period of time to see if the 'started' file has been created */
    WaitForSingleObject( pi.hProcess, linkData.startedWaitTime);

    /* Check to see that the file has been created */
    if( (fp = fopen(linkData.startedFileName, "r")) == NULL){
        /* Terminate the process */
        TerminateProcess(pi.hProcess, 0);
        quit("CLAM Model did not start\n");
    }
    fclose(fp);

    printf("atCLAMLink: CLAM process sucessfully started.\n");

    /* Wait until child process exits. */
    WaitForSingleObject( pi.hProcess, linkData.processWaitTime );

    printf("atCLAMLink: CLAM process finished - checking to see if that was sucessful.\n");

    /* Now see if there is a file called error.txt*/
    if( (fp = fopen(linkData.errorFileName, "r")) != NULL){
        /* Terminate the process */
        TerminateProcess(pi.hProcess, 0);
        fclose(fp);
        quit("There was an error with the CLAM model. Please check the error file %s for more information.\n", linkData.errorFileName);
    }

    printf("atCLAMLink: No CLAM error file found. Thats a good thing!\n");

    /* Now see if there is a file called finished.txt*/
    if( (fp = fopen(linkData.finishedFileName, "r")) == NULL){
        /* Terminate the process */
        TerminateProcess(pi.hProcess, 0);
        quit("CLAM Model did not finsihed sucessfully. Please check the error file %s.\n", linkData.errorFileName);
    }
    fclose(fp);

    printf("atCLAMLink: CLAM finished file found.\n");


    printf("atCLAMLink: Finished reading in the CLAM output data.\n");

    /* Close process and thread handles. */
    CloseHandle( pi.hProcess );
    CloseHandle( pi.hThread );

    printf("atCLAMLink: All Done. Freeing memory and continuing with the Atlantis model run.\n");
}
#else
void startCLAM(MSEBoxModel *bm, char *inputFileName){
}
#endif


/**
 *  /brief Shutdown the CLAM and Atlantis linking module.
 *
 *  This function frees any memory allocated.
 *
 *
 */
void shutdownCLAMLink(MSEBoxModel *bm){
}

/**
 *  /brief Create the CLAM input file that specifies the management scenario and output options.
 *
 *
 */
void createCLAMInputFile(MSEBoxModel *bm){
    int i;
    FILE *fp;

    /* Create file */
    if( (fp=fopen(bm->atCLAMLinkModule->inputFileName,"w")) == NULL )
        quit("createCLAMInputFile: Can't open input file '%s'\n",bm->atCLAMLinkModule->inputFileName);

    fprintf(fp, "INPUT RULES\n");
    for(i = 0; i < numScenarioOptions; i++){
        if(CLAMScenarioOptions[i].optionSelected > CLAMScenarioOptions[i].maxOptionValue)
            quit("createCLAMInputFile The CLAM Scenario option for %s is greater than the allowed value. You selected %d but the max index is %d\n", CLAMScenarioOptions[i].scenarioOptionName, CLAMScenarioOptions[i].optionSelected, CLAMScenarioOptions[i].maxOptionValue);
        fprintf(fp, "%s,%d\n", CLAMScenarioOptions[i].scenarioOptionName, CLAMScenarioOptions[i].optionSelected);
    }

    fprintf(fp, "OUTPUT RULES\n");
    for(i = 0; i < numOutputOptions; i++){
        if(CLAMOutputOptions[i].optionSelected != 0 && CLAMOutputOptions[i].optionSelected != 1)
            quit("createCLAMInputFile The CLAM Output option for %s is greater than the allowed value. You selected %d but the value should be 0 or 1.\n", CLAMOutputOptions[i].outputOptionName, CLAMOutputOptions[i].optionSelected);
        fprintf(fp, "%s,%d\n", CLAMOutputOptions[i].outputOptionName, CLAMOutputOptions[i].optionSelected);
    }
    fclose(fp);

    printf("atCLAMLink: CLAM input file sucessfully created.\n");
}

/**
 *  \brief Create the ini file that is used to init the CLAM model.
 *
 *  This file contains things like where the input csv file is,
 *  the path of the folder to store the output file.
 *
 *
 */
void createCLAMiniFile(MSEBoxModel *bm){
    FILE *fp;

    /* Create file */
    if( (fp=fopen(bm->atCLAMLinkModule->iniFileName,"w")) == NULL )
        quit("createCLAMiniFile: Can't open ini file - '%s'\n",bm->atCLAMLinkModule->iniFileName);

    fprintf(fp, "[autoPluginCLAM]\n");

    fprintf(fp, ";Folder to write the output to (do not add final )\n");
    fprintf(fp, "where_to_write=%s\n", bm->atCLAMLinkModule->outputFolderPath);

    fprintf(fp, ";File that drives the automation\n");
    fprintf(fp, "driver_file=%s\n", bm->atCLAMLinkModule->inputFileName);

    fclose(fp);

    printf("atCLAMLink: CLAM ini file sucessfully created.\n");
}

/**
 *  \brief Parse the CLAM output file.
 *
 *
 *
 *
 */
void parseCLAMOutputFile(MSEBoxModel *bm){
    char    ch,  buf[200], seps[] = ",";
    char    *varStr, *valueStr;
    int     buflen = 200;
    int     i;
    FILE    *infile;
    int     indicatorIndex;

    /* Create file */
    if( (infile=fopen(bm->atCLAMLinkModule->outputFileName,"r")) == NULL )
        quit("createCLAMiniFile: Can't open %s\n",bm->atCLAMLinkModule->outputFileName);


   /* Loop for all lines */
    fseek(infile, 0L, 0);
    while (fgets(buf, buflen, infile) != NULL) {
        ch = buf[0];

        printf("buf = %s\n", buf);
        varStr = strtok( buf, seps);
        printf("Output Parameter = %s\n", varStr);

        /* Find the index of this output parameter  */
        indicatorIndex = getCLAMIndicatorID(bm, varStr);

        indicatorIndex = 1;

        /* Ignore indicators we are not interested in */
        if(indicatorIndex != -1){
            printf("indicatorIndex = %d\n", indicatorIndex);

            i = 0;
            while((valueStr = strtok( NULL, seps)) != NULL){
                bm->atCLAMLinkModule->outcomeValueArray[i] = atof(valueStr);
                printf("%e, ", bm->atCLAMLinkModule->outcomeValueArray[i]);
                i++;
            }

            printf("\n\n");
        }
    }
    fclose(infile);
}
