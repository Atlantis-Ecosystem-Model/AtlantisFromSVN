/*
 * atSS3Link.c
 *
 *  Created on: May 2, 2013
 *      Author: bec
 */
#include <sys/types.h>


#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <math.h>
#include <ctype.h>
#include <time.h>
#include <string.h>
#include <sjwlib.h>
#include <atlantisboxmodel.h>
#include <atUtilLib.h>
#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>

#endif
#include <atSS3LinkPrivate.h>

int SS3Link_Init(MSEBoxModel *bm, int species){

	//SS3_Test_Init(bm);

	/*  This is to generate historical data before the run begins */
	SS3_Find_Hist_Data(bm, species);

	return 0;
}
void SS3Link_Free(MSEBoxModel *bm){

}

/* Spawn a child process running a new program.  PROGRAM is the name
   of the program to run; the path will be searched for this program.
   ARG_LIST is a NULL-terminated list of character strings to be
   passed as the program's argument list.  Returns the process id of
   the spawned process.  */

int spawn (char* program, int timeout, int startTime, int sleepTime, char** arg_list)
{
#ifdef _WIN32
  pid_t child_pid;
  int started = FALSE;

  int time = 0;

  sleep(2);

  /* Duplicate this process.  */
  child_pid = fork ();
  if (child_pid != 0){
    /* This is the parent process.  */

	  /* First check that SS3 has started */
	  while(time < startTime){

		  sleep(sleepTime);
		  time += sleepTime;

		  /* Check for presence of runnumber.ss */
		  if( access( "runnumber.ss", F_OK ) != -1 ) {
			  started = TRUE;
			  printf("Successfully started SS3 model\n");
			  break;
		  }
	  }

	  if(started == TRUE){
	  /* First check that SS3 has started */
		  while(time < timeout){

			  sleep(sleepTime);
			  time += sleepTime;

			  /* Check for presence of ss3.log */
			  if( access( "ss3.log", F_OK ) != -1 ) {
				  break;
			  }
		  }
	  }else{
		  printf("SS3 model failed to start\n");
	  }

	  /* Check for presence of 'ss3.log' file */
    return child_pid;
  }else {
    /* Now execute PROGRAM, searching for it in the path.  */
    execvp (program, arg_list);
    /* The execvp function returns only if an error occurs.  */
    fprintf (stderr, "an error occurred in execvp\n");
    abort ();
  }
  sleep(2);
#else
  return 0;
#endif
}

//void Start_SS3_Link(MSEBoxModel *bm, char *folderName) {
void WriteSSFiles(MSEBoxModel *bm, int species, int year, FILE *llogfp){
	static int timeout = 60;
	static int sleepTime = 1;
	static int startTime = 10;
	int result;
	double RBC;
	char *folderName = "SS3LinkFolder";
	char dataFileName[STRLEN];
	char controlFileName[STRLEN];

	sprintf(dataFileName, "%sDatFile.dat", FunctGroupArray[species].groupCode);

	sprintf(controlFileName, "%sControlFile.ctl", FunctGroupArray[species].groupCode);

	/* First rm all the contents of the folder */
	result = chdir(folderName);

	if(result >=0){
		system("rm *.*");

		chdir("..");

		//system("cp Simple/simple.dat TestFolder");
		//system("cp Simple/simple.ctl TestFolder");
		//system("cp Simple/forecast.ss TestFolder");
	}

	Create_Starter_File(bm, folderName, species, 1);
	Write_Forecast_File(bm, folderName, 2007 - 1915, species, 1);

	printf("bm->thisyear = %d\n", bm->thisyear);


	/* Sample years/files only - need to test with real generated data */
	Write_SS_Data_File(bm, folderName, dataFileName, 2007 - 1915, species, 1);
	Write_SS_Control_File(bm, folderName, controlFileName, 2007 - 1915, species, 1);

	//abort();
	spawn("./child", timeout, startTime, sleepTime, NULL);

	result = chdir(folderName);

	if(result >=0){
		RBC = Read_SS3_Report_File(bm, folderName);
		printf("RBC = %e\n", RBC);
		chdir("..");
	}

	printf("got to here\n");
}
