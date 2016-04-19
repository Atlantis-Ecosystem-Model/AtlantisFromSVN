/*********************************************************************

 File:           atsummaryIO.c

 Created:        Sun Dec 5 11:05:21 EST 2004

 Author:         Beth Fulton
 CSIRO Division of Marine Research

 Purpose:        Routines which deal with summary tracer data
 files. These files are in netCDF format
 and should be written and created using the routines below.

 Arguments:      See each routine below

 Returns:        See each routine below

 Revisions:

 21/10/2008 Bec Gorton
 Changed the order of the volume values written to the output netCDF file. The
 values in the water column are reversed, but the sediment is read in as is

 30-03-2009 Bec Gorton
 Added code to initialise the start and count arrays in writeBMphysData.

 *********************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <sjwlib.h>
#include <netcdf.h>
#include <atlantisboxmodel.h>
#include <atUtilLib.h>

void Write_Box_Report_Card_Info(int fid, MSEBoxModel *bm);
void Write_Region_Report_Card_Info(int fid, MSEBoxModel *bm);

/*******************************************************************************************
 Routine to create overall data summary file
 ****************/
int Create_Box_Report_Card_DataFile(char *destFolder, char *name, MSEBoxModel *bm) {
	int fid;
    char fileName[BMSLEN];

	sprintf(fileName, "%s%s", destFolder, name);

	/* Set netCDF error handling */
	ncopts = NC_VERBOSE | NC_FATAL;

	/* Create new netCDF file */
	if (bm->flagreusefile == 2)
		fid = nccreate(fileName, NC_CLOBBER);
	else
		fid = nccreate(fileName, NC_NOCLOBBER);

	/* Define dimensions */
	ncdimdef(fid, "t", NC_UNLIMITED);
	ncdimdef(fid, "b", bm->nbox);

	/* Global attributes */
	ncattput(fid, NC_GLOBAL, "title", NC_CHAR, (int) strlen(bm->title) + 1, bm->title);
	ncattput(fid, NC_GLOBAL, "geometry", NC_CHAR, (int) strlen(bm->geomIfname) + 1, bm->geomIfname);
	ncattput(fid, NC_GLOBAL, "parameters", NC_CHAR, (int) strlen(bm->params) + 1, bm->params);

	/* Variables and their attributes */
	Write_Box_Report_Card_Info(fid, bm);

	/* Exit from netCDF define mode */
	ncendef(fid);
	ncsync(fid);

	bm->reportCard->boxReportCardCDFDump = 0;

	return (fid);
}

/***************************************************************************************
 Routine to write summary tracer info to general data file
 ***********/
void Write_Box_Report_Card_Info(int fid, MSEBoxModel *bm) {
	int i = 0, vid;
	nc_type dt = NC_DOUBLE;	/* set netCDF data type */
	int dim[2];
	char name[200];

	/* Get dimension ids */
	dim[0] = ncdimid(fid, "t");
	dim[1] = ncdimid(fid, "b");

	/* Define time variable */
	i = ncvardef(fid, "t", NC_DOUBLE, 1, dim);
	ncattput(fid, i, "units", NC_CHAR, (int) strlen(bm->t_units) + 1, bm->t_units);

	/* Loop over the report card measures */
	for (i = 0; i < bm->reportCard->numMeasures; i++) {

		sprintf(name, "Box_%s", bm->reportCard->measures[i].measureName);

		/* Define the variable */
		vid = ncvardef(fid, name, dt, 2, dim);

		/* Set the attributes */
		ncattput(fid, vid, "units", NC_CHAR, (int) strlen("score") + 1, "score");
	}

	/* Loop over the report card sub-indicators */
	for (i = 0; i < bm->reportCard->numSubIndicators; i++) {

		sprintf(name, "Box_%s", bm->reportCard->subIndicators[i].name);

		/* Define the variable */
		vid = ncvardef(fid, name, dt, 2, dim);

		/* Set the attributes */
		ncattput(fid, vid, "units", NC_CHAR, (int) strlen("score") + 1, "score");
	}

	/* Loop over the report card indicators */
	for (i = 0; i < bm->reportCard->numIndicators; i++) {

		sprintf(name, "Box_%s", bm->reportCard->indicators[i].name);

		/* Define the variable */
		vid = ncvardef(fid, name, dt, 2, dim);

		/* Set the attributes */
		ncattput(fid, vid, "units", NC_CHAR, (int) strlen("score") + 1, "score");
	}


}

/*********************************************************************

 *********************************************************************/
void Write_Box_Report_Card_Data(int fid, int dump, MSEBoxModel *bm) {
	int i = 0, vid, n, b;
	doubleINPUT *val;
	long start[2];
	long count[2];
	char name[200];
	doubleINPUT value;


	printf("in Write_Report_Card_Data\n");

	if (verbose > 0)
		fprintf(stderr, "Entering writeReportCardData\n");

	/* Set netCDF library error handling */
	ncopts = NC_VERBOSE | NC_FATAL;

	/* Allocate temporary storage for one measure variable */
	val = (doubleINPUT *) alloc1dInput(bm->nbox);

	/* Write time value */
	start[0] = dump;
	start[1] = 0;
	count[0] = 1L;
	count[1] = 1L;

	value = (double) bm->t;
	ncvarput(fid, ncvarid(fid, "t"), start, count, &value);

	/* Set indices for writing epis */
	start[0] = dump;
	start[1] = 0;
	count[0] = 1;
	count[1] = bm->nbox;

	/* Loop over each report card measure */
	for (i = 0; i < bm->reportCard->numMeasures; i++) {

		sprintf(name, "Box_%s", bm->reportCard->measures[i].measureName);

		/* Get netCDF variable id */
		vid = ncvarid(fid, name);

		/* Check double compatibility */
		if ((n = ncvarsize(fid, vid)) != sizeof(doubleINPUT))
			quit("writeReportCardData: %s has %d bytes per value in file, code compiled with %d\n", name, n, sizeof(doubleINPUT));

		/* Get epi data from model storage */
		for (b = 0; b < bm->nbox; b++) {
			val[b] = bm->reportCard->measures[i].boxIndices[b];
		}

		/* Write data */
		ncvarput(fid, vid, start, count, val);
	}

	/* Loop over each report card sub-indicator */
	for (i = 0; i < bm->reportCard->numSubIndicators; i++) {

		sprintf(name, "Box_%s", bm->reportCard->subIndicators[i].name);

		/* Get netCDF variable id */
		vid = ncvarid(fid, name);

		/* Check double compatibility */
		if ((n = ncvarsize(fid, vid)) != sizeof(doubleINPUT))
			quit("writeReportCardData: %s has %d bytes per value in file, code compiled with %d\n", name, n, sizeof(doubleINPUT));

		/* Get epi data from model storage */
		for (b = 0; b < bm->nbox; b++) {
			val[b] = bm->reportCard->subIndicators[i].boxIndices[b];
		}

		/* Write data */
		ncvarput(fid, vid, start, count, val);
	}


	/* Loop over each report card indicator */
	for (i = 0; i < bm->reportCard->numIndicators; i++) {

		sprintf(name, "Box_%s", bm->reportCard->indicators[i].name);

		/* Get netCDF variable id */
		vid = ncvarid(fid, name);

		/* Check double compatibility */
		if ((n = ncvarsize(fid, vid)) != sizeof(doubleINPUT))
			quit("writeReportCardData: %s has %d bytes per value in file, code compiled with %d\n", name, n, sizeof(doubleINPUT));

		/* Get epi data from model storage */
		for (b = 0; b < bm->nbox; b++) {
			val[b] = bm->reportCard->indicators[i].boxIndices[b];
		}

		/* Write data */
		ncvarput(fid, vid, start, count, val);
	}


	/* Free temporary storage */
	free1dInput((doubleINPUT *) val);
}

/*******************************************************************************************
 Routine to create overall data summary file
 ****************/
int Create_Region_Report_Card_DataFile(char *destFolder, char *name, MSEBoxModel *bm) {
	int fid;
    char fileName[BMSLEN];

	sprintf(fileName, "%s%s", destFolder, name);

	/* Set netCDF error handling */
	ncopts = NC_VERBOSE | NC_FATAL;

	/* Create new netCDF file */
	if (bm->flagreusefile == 2)
		fid = nccreate(fileName, NC_CLOBBER);
	else
		fid = nccreate(fileName, NC_NOCLOBBER);

	printf("Create_Report_Card_DataFile\n");
	/* Define dimensions */
	ncdimdef(fid, "t", NC_UNLIMITED);
	ncdimdef(fid, "r", bm->reportCard->numRegions);

	printf("Create_Report_Card_DataFile 1\n");

	/* Global attributes */
	ncattput(fid, NC_GLOBAL, "title", NC_CHAR, (int) strlen(bm->title) + 1, bm->title);
	//ncattput(fid, NC_GLOBAL, "geometry", NC_CHAR, (int) strlen(bm->reportCard->regionsBGMFileName) + 1, bm->reportCard->regionsBGMFileName);
	ncattput(fid, NC_GLOBAL, "parameters", NC_CHAR, (int) strlen(bm->params) + 1, bm->params);

	/* Variables and their attributes */
	Write_Region_Report_Card_Info(fid, bm);

	/* Exit from netCDF define mode */
	ncendef(fid);
	ncsync(fid);

	bm->reportCard->regionReportCardCDFDump = 0;

	return (fid);
}

/***************************************************************************************
 Routine to write summary tracer info to general data file
 ***********/
void Write_Region_Report_Card_Info(int fid, MSEBoxModel *bm) {
	int i = 0, vid;
	nc_type dt = NC_DOUBLE;	/* set netCDF data type */
	int region_dim[2];
	char name[200];

	/* Get dimension ids */
	region_dim[0] = ncdimid(fid, "t");
	region_dim[1] = ncdimid(fid, "r");

	/* Define time variable */
	i = ncvardef(fid, "t", NC_DOUBLE, 1, region_dim);
	ncattput(fid, i, "units", NC_CHAR, (int) strlen(bm->t_units) + 1, bm->t_units);

	/* Loop over the report card measures */
	for (i = 0; i < bm->reportCard->numMeasures; i++) {

		sprintf(name, "Region_%s", bm->reportCard->measures[i].measureName);

		/* Define the variable */
		vid = ncvardef(fid, name, dt, 2, region_dim);

		/* Set the attributes */
		ncattput(fid, vid, "units", NC_CHAR, (int) strlen("score") + 1, "score");
	}

	/* Loop over the report card sub-indicators */
	for (i = 0; i < bm->reportCard->numSubIndicators; i++) {

		sprintf(name, "Region_%s", bm->reportCard->subIndicators[i].name);

		/* Define the variable */
		vid = ncvardef(fid, name, dt, 2, region_dim);

		/* Set the attributes */
		ncattput(fid, vid, "units", NC_CHAR, (int) strlen("score") + 1, "score");
	}

	/* Loop over the report card indicators */
	for (i = 0; i < bm->reportCard->numIndicators; i++) {

		sprintf(name, "Region_%s", bm->reportCard->indicators[i].name);

		/* Define the variable */
		vid = ncvardef(fid, name, dt, 2, region_dim);

		/* Set the attributes */
		ncattput(fid, vid, "units", NC_CHAR, (int) strlen("score") + 1, "score");
	}

}


/*********************************************************************

 *********************************************************************/
void Write_Region_Report_Card_Data(int fid, int dump, MSEBoxModel *bm) {
	int i = 0, vid, b, n;
	doubleINPUT *region_val;
	long start[2];
	long region_count[2];
	char name[200];
	doubleINPUT value;


	printf("in Write_Report_Card_Data\n");

	if (verbose > 0)
		fprintf(stderr, "Entering writeReportCardData\n");

	/* Set netCDF library error handling */
	ncopts = NC_VERBOSE | NC_FATAL;

	/* Allocate temporary storage for one measure variable */
	region_val = (doubleINPUT *) alloc1dInput(bm->reportCard->numRegions);

	/* Write time value */
	start[0] = dump;
	start[1] = 0;
	region_count[0] = 1L;
	region_count[1] = 1L;

	value = (double) bm->t;
	ncvarput(fid, ncvarid(fid, "t"), start, region_count, &value);

	/* Set indices for writing region data */
	region_count[0] = 1;
	region_count[1] = bm->reportCard->numRegions;


	/* Loop over each report card measure */
	for (i = 0; i < bm->reportCard->numMeasures; i++) {

		sprintf(name, "Region_%s", bm->reportCard->measures[i].measureName);

		/* Get netCDF variable id */
		vid = ncvarid(fid, name);

		/* Check double compatibility */
		if ((n = ncvarsize(fid, vid)) != sizeof(doubleINPUT))
			quit("writeReportCardData: %s has %d bytes per value in file, code compiled with %d\n", name, n, sizeof(doubleINPUT));

		/* Get epi data from model storage */
		for (b = 0; b < bm->reportCard->numRegions; b++) {
			region_val[b] = bm->reportCard->measures[i].regionIndices[b];
		}

		/* Write data */
		ncvarput(fid, vid, start, region_count, region_val);
	}

	/* Loop over each report card sub-indicator */
	for (i = 0; i < bm->reportCard->numSubIndicators; i++) {

		sprintf(name, "Region_%s", bm->reportCard->subIndicators[i].name);

		/* Get netCDF variable id */
		vid = ncvarid(fid, name);

		/* Check double compatibility */
		if ((n = ncvarsize(fid, vid)) != sizeof(doubleINPUT))
			quit("writeReportCardData: %s has %d bytes per value in file, code compiled with %d\n", name, n, sizeof(doubleINPUT));

		/* Get epi data from model storage */
		for (b = 0; b < bm->reportCard->numRegions; b++) {
			region_val[b] = bm->reportCard->subIndicators[i].regionIndices[b];
		}

		/* Write data */
		ncvarput(fid, vid, start, region_count, region_val);
	}


	/* Loop over each report card indicator */
	for (i = 0; i < bm->reportCard->numIndicators; i++) {

		sprintf(name, "Region_%s", bm->reportCard->indicators[i].name);

		/* Get netCDF variable id */
		vid = ncvarid(fid, name);

		/* Check double compatibility */
		if ((n = ncvarsize(fid, vid)) != sizeof(doubleINPUT))
			quit("writeReportCardData: %s has %d bytes per value in file, code compiled with %d\n", name, n, sizeof(doubleINPUT));

		/* Get epi data from model storage */
		for (b = 0; b < bm->reportCard->numRegions; b++) {
			region_val[b] = bm->reportCard->indicators[i].regionIndices[b];
		}

		/* Write data */
		ncvarput(fid, vid, start,region_count, region_val);
	}


	/* Free temporary storage */
	free1dInput((doubleINPUT *) region_val);
}


