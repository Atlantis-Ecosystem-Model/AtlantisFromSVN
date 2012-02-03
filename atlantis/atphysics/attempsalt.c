/*********************************************************************

 File:           attempsalt.c

 Created:        Sun Dec 5 15:56:52 EST 2004

 Author:         Beth Fulton
 CSIRO Division of Marine Research

 Purpose:        Routines which deal with 3d temperature and salinity input.

 Arguments:

 Revisions:		22/04/2009 Bec Gorton
 Added code to free the array and value arrays in the get_temp function.


 22-May-2009 Bec Gorton
 Changed the ncopen calls to use sjw_ncopen. This function checks that the
 netcdf file exits before calling ncopen which will crash if the file is not
 found.

 19-07-2009 Bec Gorton
 Changed the temperature and salinity code to allow for more than
 a single temperature and salinity file to be specified in the forcing input file.
 This will require changes to all model run files - documentation will be on the wiki for users.

 28-10-2009 Bec Gorton
 Added the close_tempSaltFinal - this will free up the arrays
 allocated to store the file names and then close any open files.

 30-09-2009 Bec Gorton
 Trunk Merge 1195 - Added a new function freeTempSalt to free up the new arrays bm->tsinput.tempfname
 and bm->tsinput.saltfname. This is called by freePhysics().

 02-08-2011 Bec Gorton
 Split the TempSaltData structure into a structure per property so we can add pH.

 27-11-2011 Beth Fulton
Added some routines for pH

 *********************************************************************/

#include <stdio.h>
#include <string.h>
#include <math.h>
#include <sjwlib.h>
#include <netcdf.h>
#include <atlantisboxmodel.h>
#include <atUtilLib.h>

/* Prototypes */
void get_property(MSEBoxModel *bm, PhyPropertyData *propInput);
void open_phyprop(MSEBoxModel *bm, PhyPropertyData *propInput);
void close_phyprop(MSEBoxModel *bm, PhyPropertyData *propInput);

/* Routine to initialisation temperature and salinity forcing files */
void tempsalt_init(MSEBoxModel *bm) {
	FILE *fp;
	int i = 0;
	bm->tempid = -1;
	bm->saltid = -1;
	bm->pHid = -1;

	for (i = 0; i < bm->ntracer; i++) {
		if (strcmp(bm->tinfo[i].name, "Temp") == 0)
			bm->tempid = bm->tinfo[i].n;
		if (strcmp(bm->tinfo[i].name, "salt") == 0)
			bm->saltid = bm->tinfo[i].n;
		if(strcmp(bm->tinfo[i].name, "pH") == 0)
			bm->pHid = bm->tinfo[i].n;
	}

	if (bm->tempid == -1)
		quit("tempsalt_init: no tempid set\n");
	if (bm->saltid == -1)
		quit("tempsalt_init: no saltid set\n");


	/* Open the file containing the list of hydro input files */
	if ((fp = fopen(bm->forceIfname, "r")) == NULL)
		quit("tempsalt_init: Can't open %s\n", bm->forceIfname);

	/* Set error routine to quit if parameters not found */
	set_keyprm_errfn(quit);

	/* Read the list of files */
	readkeyprm_i(fp, "use_tempfiles", &bm->use_tempfiles);
	if (bm->use_tempfiles) {
		//printf("use_tempfiles: %d\n", bm->use_tempfiles);

		/* Read the number of files */
		readkeyprm_i(fp, "ntempfiles", &bm->tempinput.nFiles);
		if (bm->tempinput.nFiles < 1)
			quit("tempsalt_init: Must be at least 1 temperature input file (%d in %s)\n", bm->tempinput.nFiles, bm->forceIfname);

		//printf("bm->tempinput.nFiles  = %d\n", bm->tempinput.nFiles);
		/* Allocate memory for file names if necessary */
		bm->tempinput.fname = c_alloc2d(BMSLEN, bm->tempinput.nFiles);
		bm->tempinput.variableName = c_alloc1d(BMSLEN);
		sprintf(bm->tempinput.variableName, "temperature");

		// readkeyprm_s(fp,"Temperature",bm->tsinput.tempfname);

		/* Read the list of files */
		for (i = 0; i < bm->tempinput.nFiles; i++) {
			char key[BMSLEN];
			sprintf(key, "Temperature%d.name", i);
			//printf("key = %s\n", key);
			readkeyprm_s(fp, key, bm->tempinput.fname[i]);
		}
	}

	readkeyprm_i(fp, "use_saltfiles", &bm->use_saltfiles);
	if (bm->use_saltfiles) {
		/* Read the number of files */
		readkeyprm_i(fp, "nsaltfiles", &bm->saltinput.nFiles);
		if (bm->saltinput.nFiles < 1)
			quit("tempsalt_init: Must be at least 1 salinity input file (%d in %s)\n", bm->saltinput.nFiles, bm->forceIfname);

		/* Allocate memory for file names if necessary */
		bm->saltinput.fname = c_alloc2d(BMSLEN, bm->saltinput.nFiles);
		bm->saltinput.variableName = c_alloc1d(BMSLEN);
		sprintf(bm->saltinput.variableName, "salinity");

		// readkeyprm_s(fp,"Temperature",bm->tsinput.tempfname);

		/* Read the list of files */
		for (i = 0; i < bm->saltinput.nFiles; i++) {
			char key[BMSLEN];
			sprintf(key, "Salinity%d.name", i);
			readkeyprm_s(fp, key, bm->saltinput.fname[i]);
		}
	}

	if(bm->flagmodelpH)
		bm->use_pHfiles = 0;
	else
		readkeyprm_i(fp, "use_phFiles", &bm->use_pHfiles);
	if (bm->use_pHfiles) {
		if (bm->pHid == -1)
			quit("tempsalt_init: no pHid set\n");

		/* Read the number of files */
		readkeyprm_i(fp, "npHfiles", &bm->pHinput.nFiles);
		if (bm->pHinput.nFiles < 1)
			quit("tempsalt_init: Must be at least 1 pH input file (%d in %s)\n", bm->pHinput.nFiles, bm->forceIfname);

		/* Allocate memory for file names if necessary */
		bm->pHinput.fname = c_alloc2d(BMSLEN, bm->pHinput.nFiles);
		bm->pHinput.variableName = c_alloc1d(BMSLEN);
		sprintf(bm->pHinput.variableName, "pH");

		/* Read the list of files */
		for (i = 0; i < bm->pHinput.nFiles; i++) {
			char key[BMSLEN];
			sprintf(key, "pH%d.name", i);
			readkeyprm_s(fp, key, bm->pHinput.fname[i]);
		}
	}

	/* Close the parameter file */
	fclose(fp);

	warn("tempsalt_init: Starting from beginning of salt and temp inputs\n"
		"This will probably be incorrect for a 'hot' start of the model\n\n");

	bm->tempinput.curFile = 0;
	bm->saltinput.curFile = 0;
	bm->pHinput.curFile = 0;

	if (bm->use_tempfiles) {
		open_phyprop(bm, &(bm->tempinput));
	}
	if (bm->use_saltfiles) {
		open_phyprop(bm, &(bm->saltinput));
	}
	if (bm->use_pHfiles) {
		open_phyprop(bm, &(bm->pHinput));
	}

	/* Read first set of data */
	if (bm->use_tempfiles) {
		printf("init - filename = %s, fid = %d\n", bm->tempinput.fname[bm->tempinput.curFile], bm->tempinput.fid);
		get_property(bm, &(bm->tempinput));
	}
}

/**
 * \brief This will close the temeprature and salinity files as well
 * as free up any memory allocated.
 *
 */
void freeTempSalt(MSEBoxModel *bm) {

	if (bm->use_pHfiles){
		c_free2d(bm->pHinput.fname);
		c_free1d(bm->pHinput.variableName);
		close_phyprop(bm, &(bm->pHinput));
	}
	if (bm->use_saltfiles){
		c_free2d(bm->saltinput.fname);
		c_free1d(bm->saltinput.variableName);
		close_phyprop(bm, &(bm->saltinput));
	}
	if (bm->use_tempfiles){
		c_free2d(bm->tempinput.fname);
		c_free1d(bm->tempinput.variableName);
		close_phyprop(bm, &(bm->tempinput));
	}

}

/* Routine to get the property data for this time step.
 * This may involve reading the netCDF input file if the
 * data is not already in the memory buffers
 */
void get_property(MSEBoxModel *bm, PhyPropertyData *propInput){

	long offset = 0;
	long tstepnum = propInput->nextrec;
	int i, j, k;
	int totnz = bm->wcnz + bm->sednz;
	doubleINPUT *value;
	doubleINPUT ***array;

	ncopts = NC_VERBOSE | NC_FATAL;
	/* Have we finished this temperature file? */
	if (tstepnum >= propInput->nstep) {
		/* Yes - close it and open the next one */
		close_phyprop(bm, propInput);

		propInput->curFile = (propInput->curFile + 1) % propInput->nFiles;
		open_phyprop(bm, propInput);
		tstepnum = propInput->nextrec;
	}

	array = alloc3dInput(bm->wcnz, bm->nbox, min(propInput->nbuf, propInput->nstep-tstepnum));
	value = alloc1dInput(propInput->nbuf);

	/* Is the requested data already in the memory buffers? */
	if (tstepnum < propInput->bufstart || tstepnum > propInput->bufend) {

		/* Data must be read from file, so we might as well
		 * read propInput->nstep records, starting at the requested
		 * record number (ensuring, of course, that we don't try
		 * to read past the last record in the file).
		 */
		long start[3];
		long count[3];

		start[0] = tstepnum;
		start[1] = 0;
		start[2] = 0;
		count[0] = min(propInput->nbuf, propInput->nstep-tstepnum);
		count[1] = bm->nbox;
		count[2] = bm->wcnz;

		ncvarget(propInput->fid, propInput->t_vid, start, count, value);
		for (i = 0; i < propInput->nbuf; i++)
			propInput->tbuf[i] = (double)value[i];

		ncvarget(propInput->fid, propInput->prop_vid, start, count, array[0][0]);
		for (i = 0; i < count[0]; i++)
			for (j = 0; j < count[1]; j++)
				for (k = 0; k < count[2]; k++)
					propInput->valuebuf[i][j][k] = (double)array[i][j][k];

		propInput->bufstart = tstepnum;
		propInput->bufend = tstepnum + count[0] - 1;
	}

	/* Data must now be in buffers, so adjust pointers */
	offset = tstepnum - propInput->bufstart;
	propInput->dataBuffer = propInput->valuebuf[offset];

	/* Store hydrodynamic time value */
	propInput->t = propInput->tbuf[offset] + propInput->dt / 2.0;

	/* Reset time left for this hydrodynamic step */
	propInput->tleft = propInput->dt;

	/* Increment next record number */
	propInput->nextrec++;

	/* Reset the checked array */
	for (i = 0; i < bm->nbox; i++) {
		for (j = 0; j < totnz; j++) {
			bm->checkedalready[i][j] = 0;
		}
	}

	free3dInput(array);
	free1dInput(value);
}

/* Routine to open a hydrodynamic input file and check
 * that it has appropriate structure.
 */

/* Maximum amount of memory to allocate for exchange values */
#define MAXBUFMEM (2L*1024L*1024L)

void open_phyprop(MSEBoxModel *bm, PhyPropertyData *propInput) {
	int ndims = 0;
	int nvars = 0;
	int natts = 0;
	int recdim = 0;
	int len = 0;
	long n = 0;
	nc_type daty;
	int dims[MAX_NC_DIMS];
	char hdu[BMSLEN];
	char bmu[BMSLEN];
	long bytes = 0;
	doubleINPUT value;

	/* Set netCDF library error handling */
	ncopts = NC_VERBOSE;

	/* Open the temperature file */

	if ((propInput->fid =  Util_ncopen("", propInput->fname[propInput->curFile], NC_NOWRITE)) < 0)
		quit("open_phyprop: Can't open temperature input data file %s\n", propInput->fname[propInput->curFile]);

	printf("filename = %s, fid = %d\n", propInput->fname[propInput->curFile], propInput->fid);


	/* Inquire about this file */
	ncopts = NC_VERBOSE;// | NC_FATAL;
	ncinquire(propInput->fid, &ndims, &nvars, &natts, &recdim);
	if (ndims < 3)
		quit("open_phyprop: not enough dimensions in %s\n", propInput->fname[propInput->curFile]);
	if (nvars < 2)
		quit("open_phyprop: not enough variables in %s\n", propInput->fname[propInput->curFile]);

	/* Check dimensions are as expected */
	if ((propInput->t_did = ncdimid(propInput->fid, "t")) == -1)
		quit("open_phyprop: no t dimension in %s\n", propInput->fname[propInput->curFile]);
	if (propInput->t_did != recdim)
		quit("open_phyprop: t dimension not unlimited in %s\n", propInput->fname[propInput->curFile]);
	if ((propInput->b_did = ncdimid(propInput->fid, "b")) == -1)
		quit("open_phyprop: no b dimension in %s\n", propInput->fname[propInput->curFile]);
	if ((propInput->z_did = ncdimid(propInput->fid, "z")) == -1)
		quit("open_phyprop: no z dimension in %s\n", propInput->fname[propInput->curFile]);

	/* Get dimension sizes and check against geometry */
	ncdiminq(propInput->fid, propInput->b_did, NULL, &n);
	if (n != bm->nbox)
		quit("open_phyprop: Number of boxes (%ld) in %s doesn't match geometry (%d)\n", n, propInput->fname[propInput->curFile], bm->nbox);

	ncdiminq(propInput->fid, propInput->z_did, NULL, &n);
	if (n != bm->wcnz + bm->sednz)
		quit("open_phyprop: Number of layers (%ld) in %s doesn't match geometry (%d)\n", n, propInput->fname[propInput->curFile], (bm->wcnz + bm->sednz));

	/* Check that time units and steps match this model */
	propInput->t_vid = ncvarid(propInput->fid, "t");
	if (propInput->t_vid < 0)
		quit("open_tempsalt: no t variable in %s\n", propInput->fname[propInput->curFile]);

	memset(propInput->t_units, 0, BMSLEN);
	ncattget(propInput->fid, propInput->t_vid, "units", propInput->t_units);
	sscanf(propInput->t_units, "%s", hdu);
	sscanf(bm->t_units, "%s", bmu);
	if (strcmp(hdu, bmu) != 0)
		quit("open_phyprop: Time units (%s) don't match model time units (%s)\n", hdu, bmu);

	ncattinq(propInput->fid, propInput->t_vid, "dt", &daty, &len);
	if (nctypelen(daty) != sizeof(doubleINPUT))
		quit("open_phyprop: temperature dt attribute wrong type\n");

	ncattget(propInput->fid, propInput->t_vid, "dt", &value);
	propInput->dt = (double) value;
	if (propInput->dt <= 0.0)
		quit("open_phyprop: %s dt attribute must have positive value\n", propInput->variableName);

	/* Find out how many time steps are in the file */
	ncdiminq(propInput->fid, propInput->t_did, NULL, &propInput->nstep);

	/* Get other variable ids */
	propInput->prop_vid = ncvarid(propInput->fid, propInput->variableName);
	if (propInput->prop_vid < 0)
		quit("open_tempsalt: no %s variable in %s\n", propInput->variableName, propInput->fname[propInput->curFile]);

	/* Check variable types and dimensions */
	ncvarinq(propInput->fid, propInput->prop_vid, NULL, &daty, &ndims, dims, &natts);
	if (nctypelen(daty) != sizeof(doubleINPUT))
		quit("open_phyprop: Type of temperature variable doesn't match model\n");
	if (ndims != 3 || dims[0] != propInput->t_did || dims[1] != propInput->b_did || dims[2] != propInput->z_did)
		quit("open_phyprop: %s variable has incorrect dimensions\n", propInput->variableName);

	/* Calculate a reasonable number of time steps
	 * to store in buffers in memory
	 */
	bytes = sizeof(double) * bm->nbox * bm->wcnz;
	propInput->nbuf = min(MAXBUFMEM/bytes, propInput->nstep);
	if (propInput->nbuf < 1)
		propInput->nbuf = 1;

	/* Allocate memory for data buffers */
	propInput->tbuf = alloc1d(propInput->nbuf);
	propInput->valuebuf = (double ***) alloc3d(bm->wcnz, bm->nbox, propInput->nbuf);

	/* Signify that buffers are empty */
	propInput->bufstart = -1;
	propInput->bufend = -1;
	propInput->nextrec = 0;

	/* Reset netCDF error handling */
	ncopts = NC_VERBOSE | NC_FATAL;
}


/* Routine to close an already open hydrodynamic input file */
void close_phyprop(MSEBoxModel *bm, PhyPropertyData *propInput){

	/* Close salinity file */
	if (propInput->fid >= 0)
		ncclose(propInput->fid);
	propInput->fid = -1;

	/* Free buffers */
	free1d(propInput->tbuf);
	free3d((double ***) propInput->valuebuf);

	propInput->tbuf = NULL;
	propInput->valuebuf = NULL;
}


/*********************************************************************/
void temperatureBM(MSEBoxModel *bm, double ***newwc) {
	int b = 0;
	int k = 0;
	double tleft = bm->dt;
	double dt;

	if (verbose)
		fprintf(stderr, "Entering temperatureBM\n");

	/* Loop while more time remains in this transport time step */
	while (tleft > 0) {

		/* Get more temperature data if necessary */
		if (bm->tempinput.tleft <= 0)
			get_property(bm, &(bm->tempinput));

		/* Calculate time step allowed */
		dt = min(tleft, bm->tempinput.tleft);

		/* Loop over each box to check temperatures */
		for(b=0; b<bm->nbox; b++) {
			Box *bp = &bm->boxes[b];
			/* Loop through water column */
			for(k=0; k<bp->nz; k++) {
				newwc[b][k][bm->tempid] = bm->tempinput.dataBuffer[b][k];
				if(!_finite(newwc[b][k][bm->tempid])){
					quit("Temperature in %d:%d at time %e is not finite %e\n", b, k, bm->dayt, newwc[b][k][bm->tempid]);
				}
			}
		}

		bm->tempinput.tleft -= dt;
		tleft -= dt;
	}

	/* Get more temperature data if necessary, so that temperature time
	 * is updated appropriately
	 */
	if (bm->tempinput.tleft <= 0)
		get_property(bm, &(bm->tempinput));
}

/*********************************************************************/
void salinityBM(MSEBoxModel *bm, double ***newwc) {
	int b = 0;
	int k = 0;
	double dt;
	double tleft = bm->dt;

	if (verbose)
		fprintf(stderr, "Entering salinityBM\n");

	/* Loop while more time remains in this transport time step */
	while (tleft > 0) {

		/* Get more temperature data if necessary */
		if (bm->saltinput.tleft <= 0)
			get_property(bm, &(bm->saltinput));

		/* Calculate time step allowed */
		dt = min(tleft, bm->saltinput.tleft);

		/* Loop over each box to check temperatures */
		for(b=0; b<bm->nbox; b++) {
			Box *bp = &bm->boxes[b];
			/* Loop through water column */
			for(k=0; k<bp->nz; k++) {
				newwc[b][k][bm->saltid] = bm->saltinput.dataBuffer[b][k];
				if(!_finite(newwc[b][k][bm->saltid])){
					quit("Salinity in %d:%d at time %e is not finite %e\n", b, k, bm->dayt, newwc[b][k][bm->saltid]);
				}
			}
		}

		bm->saltinput.tleft -= dt;
		tleft -= dt;

	}

	/* Get more salinity data if necessary, so that salinity time
	 * is updated appropriately
	 */
	if (bm->saltinput.tleft <= 0)
		get_property(bm, &(bm->saltinput));

}

/*********************************************************************/
void pHBM(MSEBoxModel *bm, double ***newwc) {
	int b = 0;
	int k = 0;
	double dt;
	double tleft = bm->dt;

	if (verbose)
		fprintf(stderr, "Entering salinityBM\n");

	/* Loop while more time remains in this transport time step */
	while (tleft > 0) {

		/* Get more temperature data if necessary */
		if (bm->pHinput.tleft <= 0)
			get_property(bm, &(bm->pHinput));

		/* Calculate time step allowed */
		dt = min(tleft, bm->pHinput.tleft);

		/* Loop over each box to check temperatures */
		for(b=0; b<bm->nbox; b++) {
			Box *bp = &bm->boxes[b];
			/* Loop through water column */
			for(k=0; k<bp->nz; k++) {
				newwc[b][k][bm->pHid] = bm->pHinput.dataBuffer[b][k];
				if(!_finite(newwc[b][k][bm->pHid])){
					quit("pH in %d:%d at time %e is not finite %e\n", b, k, bm->dayt, newwc[b][k][bm->pHid]);
				}
			}
		}

		bm->pHinput.tleft -= dt;
		tleft -= dt;

	}

	/* Get more pH data if necessary, so that salinity time
	 * is updated appropriately
	 */
	if (bm->pHinput.tleft <= 0)
		get_property(bm, &(bm->pHinput));

}
