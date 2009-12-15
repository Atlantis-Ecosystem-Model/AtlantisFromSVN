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
#include <windows.h>
#include "atCLAMLinkPrivate.h"

void createCLAMInputFile(MSEBoxModel *bm, atCLAMAtlantisLinkStructure *linkData);
void createCLAMiniFile(MSEBoxModel *bm, atCLAMAtlantisLinkStructure *linkData);
void initCLAMLink(MSEBoxModel *bm, char *inputFileName, atCLAMAtlantisLinkStructure *linkData);
void parseCLAMOutputFile(MSEBoxModel *bm, atCLAMAtlantisLinkStructure *linkData);

/************************************************************************************
Routine to start the CLAM Process.
*/

void startCLAM(MSEBoxModel *bm, char *inputFileName)
{
    FILE *fp;
    STARTUPINFO si;
    PROCESS_INFORMATION pi;
    atCLAMAtlantisLinkStructure linkData;

    /* Allocate memory and set the file paths  - this would also eventually read in the input params */
    initCLAMLink(bm, inputFileName, &linkData);

    /* Create the CLAM ini file */
    createCLAMiniFile(bm, &linkData);

    /* Create the CLAM input file */
    createCLAMInputFile(bm, &linkData);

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

    /* Right - its should be all good now - so read in the data file */
    printf("atCLAMLink: Reading in the CLAM output data.\n");
    parseCLAMOutputFile(bm, &linkData);

    printf("atCLAMLink: Finished reading in the CLAM output data.\n");

    /* Close process and thread handles. */
    CloseHandle( pi.hProcess );
    CloseHandle( pi.hThread );

    printf("atCLAMLink: All Done. Freeing memory and continuing with the Atlantis model run.\n");
}

/**
 *  /brief Initialise the CLAM and Atlantis linking module.
 *
 *  This function sets the paths and allocates any memory required.
 *  All of these values are hard coded for now but eventually the would be read in from an input file.
 *
 *
 */
void initCLAMLink(MSEBoxModel *bm, char *inputFileName, atCLAMAtlantisLinkStructure *linkData){

    FILE *fp;
    char str[200];

    /* Create file */
    if( (fp=fopen(inputFileName,"r")) == NULL )
        quit("createCLAMInputFile: Can't open %s\n",inputFileName);

    readkeyprm_s(fp, "outputFolderPath", linkData->outputFolderPath);
    readkeyprm_s(fp, "outputFileName", linkData->outputFileName);
    readkeyprm_s(fp, "inputFileName", linkData->inputFileName);
    readkeyprm_s(fp, "iniFileName", linkData->iniFileName);
    readkeyprm_s(fp, "startedFileName", linkData->startedFileName);
    readkeyprm_s(fp, "errorFileName", linkData->errorFileName);
    readkeyprm_s(fp, "finishedFileName", linkData->finishedFileName);

    readkeyprm_s(fp, "pathToICMSBuilder", linkData->pathToICMSBuilder);
    readkeyprm_s(fp, "ICMSProject", linkData->ICMSProject);
    readkeyprm_s(fp, "ICMSDLL", linkData->ICMSDLL);

    //strcpy(linkData->commandLinesStr, "C:\\ICMS\\Builder\\ICMSBuilder.exe \"C:\\ICMS\\Builder\\Projects\\empty.icm\" autoPluginCLAM.dll");
    sprintf(linkData->commandLinesStr, "%s \"%s\" %s",linkData->pathToICMSBuilder,  linkData->ICMSProject, linkData->ICMSDLL);

    printf("linkData->commandLinesStr = %s\n", linkData->commandLinesStr);
    linkData->processWaitTime = 1000 * 60* 2;
    linkData->startedWaitTime = 1000 * 60 *2;

    /* Clear the output folder before the CLAM model is called */
    sprintf(str, "del /Q %s\\*.*", linkData->outputFolderPath);
    printf("str = %s\n", str);
    system(str);
}


/**
 *  /brief Shutdown the CLAM and Atlantis linking module.
 *
 *  This function frees any memory allocated.
 *
 *
 */
void shutdownCLAMLink(MSEBoxModel *bm, atCLAMAtlantisLinkStructure *linkData){

}

/**
 *  /brief Create the CLAM input file that specifies the management scenario and output options.
 *
 *
 */
void createCLAMInputFile(MSEBoxModel *bm, atCLAMAtlantisLinkStructure *linkData){
    int i;
    FILE *fp;

    /* Create file */
    if( (fp=fopen(linkData->inputFileName,"w")) == NULL )
        quit("createCLAMInputFile: Can't open %s\n",linkData->inputFileName);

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
void createCLAMiniFile(MSEBoxModel *bm, atCLAMAtlantisLinkStructure *linkData){
    FILE *fp;

    /* Create file */
    if( (fp=fopen(linkData->iniFileName,"w")) == NULL )
        quit("createCLAMiniFile: Can't open %s\n",linkData->iniFileName);

    fprintf(fp, "[autoPluginCLAM]\n");

    fprintf(fp, ";Folder to write the output to (do not add final )\n");
    fprintf(fp, "where_to_write=%s\n", linkData->outputFolderPath);

    fprintf(fp, ";File that drives the automation\n");
    fprintf(fp, "driver_file=%s\n", linkData->inputFileName);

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
void parseCLAMOutputFile(MSEBoxModel *bm, atCLAMAtlantisLinkStructure *linkData){
    char    ch,  buf[200], seps[] = ",";
    char    *varstr, *valuestr;
    int     buflen = 200;
    double *valueArray;
    int     arraySize, i;
    FILE    *infile;


    /* Create file */
    if( (infile=fopen(linkData->outputFileName,"r")) == NULL )
        quit("createCLAMiniFile: Can't open %s\n",linkData->outputFileName);


   /* Loop for all lines */
    fseek(infile, 0L, 0);
    while (fgets(buf, buflen, infile) != NULL) {
        ch = buf[0];

        varstr = strtok( buf, seps);
        arraySize = atoi(varstr);

        valueArray = d_alloc1d(arraySize);

        valuestr = strtok( NULL, seps);

        printf("%s: \n", valuestr);

        valuestr = strtok( NULL, seps);

        for(i = 0; i < arraySize; i++){
            valuestr = strtok( NULL, seps);
            valueArray[i] = atof(varstr);
            printf("%e, ", valueArray[i]);
        }

        printf("\n\n");


        d_free1d(valueArray);
    }
    fclose(infile);
}
