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

*********************************************************************/

#include <stdio.h>
#include <string.h>
#include <math.h>
#include <sjwlib.h>
#include <netcdf.h>
#include <atlantisboxmodel.h>

/* Prototypes */
void    get_temp(MSEBoxModel *bm);
void    get_salt(MSEBoxModel *bm);
void    open_tempsalt(MSEBoxModel *bm, char *namet, char *names);
void    close_tempsalt(MSEBoxModel *bm, int index);

/* Routine to initialisation temperature and salinity forcing files */
void tempsalt_init(MSEBoxModel *bm)
{
    FILE *fp;
	int i = 0;
	bm->tempid = -1;
	bm->saltid = -1;

	for(i=0; i<bm->ntracer; i++) {
		if( strcmp(bm->tinfo[i].name, "Temp") == 0)
			bm->tempid = bm->tinfo[i].n;
		if( strcmp(bm->tinfo[i].name, "salt") == 0)
			bm->saltid = bm->tinfo[i].n;
	}

	if(bm->tempid == -1)
		quit("tempsalt_init: no tempid set\n");
	if(bm->saltid == -1)
		quit("tempsalt_init: no saltid set\n");

    /* Open the file containing the list of hydro input files */
    if( (fp=fopen(bm->forceIfname,"r")) == NULL )
		quit("tempsalt_init: Can't open %s\n",bm->forceIfname);

    /* Set error routine to quit if parameters not found */
    set_keyprm_errfn(quit);

     /* Read the list of files */
	readkeyprm_i(fp,"use_tempfiles",&bm->use_tempfiles);
	if(bm->use_tempfiles){
		printf("use_tempfiles: %d\n", bm->use_tempfiles);

		/* Read the number of files */
		readkeyprm_i(fp,"ntempfiles",&bm->tsinput.ntempFiles);
		if( bm->tsinput.ntempFiles < 1 )
			quit("tempsalt_init: Must be at least 1 temperature input file (%d in %s)\n",bm->tsinput.ntempFiles,bm->forceIfname);

		printf("bm->tsinput.ntempFiles  = %d\n", bm->tsinput.ntempFiles);
		/* Allocate memory for file names if necessary */
		bm->tsinput.tempfname = c_alloc2d(BMSLEN,bm->tsinput.ntempFiles);

	   // readkeyprm_s(fp,"Temperature",bm->tsinput.tempfname);

	    /* Read the list of files */
		for(i=0; i<bm->tsinput.ntempFiles; i++) {
			char key[BMSLEN];
			sprintf(key,"Temperature%d.name",i);
			printf("key = %s\n", key);
			readkeyprm_s(fp,key,bm->tsinput.tempfname[i]);
		}
	}

	readkeyprm_i(fp,"use_saltfiles",&bm->use_saltfiles);
	if(bm->use_saltfiles){
	    /* Read the number of files */
		readkeyprm_i(fp,"nsaltfiles",&bm->tsinput.nsaltFiles);
		if( bm->tsinput.nsaltFiles < 1 )
			quit("tempsalt_init: Must be at least 1 salinity input file (%d in %s)\n",bm->tsinput.nsaltFiles, bm->forceIfname);

		/* Allocate memory for file names if necessary */
		bm->tsinput.saltfname = c_alloc2d(BMSLEN,bm->tsinput.nsaltFiles);

	   // readkeyprm_s(fp,"Temperature",bm->tsinput.tempfname);

		/* Read the list of files */
		for(i=0; i<bm->tsinput.nsaltFiles; i++) {
			char key[BMSLEN];
			sprintf(key,"Salinity%d.name",i);
			readkeyprm_s(fp,key,bm->tsinput.saltfname[i]);
		}
	}


    /* Close the parameter file */
    fclose(fp);


    warn("tempsalt_init: Starting from beginning of salt and temp inputs\n"
	 "This will probably be incorrect for a 'hot' start of the model\n\n");

    bm->tsinput.curTempFile = 0;
    bm->tsinput.curSaltFile = 0;


    if(bm->use_tempfiles){
    	open_tempsalt(bm,bm->tsinput.tempfname[0],0);
	}
	if(bm->use_saltfiles){
		open_tempsalt(bm, 0,bm->tsinput.saltfname[0]);
	}

    /* Read first set of data */
    get_temp(bm);
}


/**
 * \brief This will close the temeprature and salinity files as well
 * as free up any memory allocated.
 *
 */
void freeTempSalt(MSEBoxModel *bm)
{
	close_tempsalt(bm, 0);
	close_tempsalt(bm, 1);
	if(bm->use_saltfiles)
		c_free2d(bm->tsinput.saltfname);
	if(bm->use_tempfiles)
		c_free2d(bm->tsinput.tempfname);

}

/* Routine to get the temperature data for this time step.
 * This may involve reading the netCDF input file if the
 * data is not already in the memory buffers
 */
void get_temp(MSEBoxModel *bm)
{
    long offset = 0;
    long tstepnum = bm->tsinput.tnextrec;
	int i = 0, j = 0, k =0;
	int totnz = bm->wcnz + bm->sednz;
    FPINPUTTYPE *value;
    FPINPUTTYPE ***array;

    ncopts = NC_VERBOSE | NC_FATAL;

	if(!bm->use_tempfiles)
		return;

    /* Have we finished this temperature file? */
    if( tstepnum >= bm->tsinput.tnstep ) {
	/* Yes - close it and open the next one */
		close_tempsalt(bm,0);
		bm->tsinput.curTempFile = (bm->tsinput.curTempFile+1)%bm->tsinput.ntempFiles;
		open_tempsalt(bm,bm->tsinput.tempfname[bm->tsinput.curTempFile],0);
		tstepnum = bm->tsinput.tnextrec;
    }


    array = alloc3dInput(bm->wcnz, bm->nbox, min(bm->tsinput.tnbuf, bm->tsinput.tnstep-tstepnum));
    value = alloc1dInput(bm->tsinput.tnbuf);

    /* Is the requested data already in the memory buffers? */
    if( tstepnum < bm->tsinput.tbufstart || tstepnum > bm->tsinput.tbufend ) {

	/* Data must be read from file, so we might as well
	 * read bm->tsinput.tnstep records, starting at the requested
	 * record number (ensuring, of course, that we don't try
	 * to read past the last record in the file).
	 */
		long start[3];
		long count[3];

		start[0] = tstepnum;
		start[1] = 0;
		start[2] = 0;
		count[0] = min(bm->tsinput.tnbuf, bm->tsinput.tnstep-tstepnum);
		count[1] = bm->nbox;
		count[2] = bm->wcnz;

		ncvarget(bm->tsinput.tempfid,bm->tsinput.tt_vid,start,count,value);
        for(i = 0; i < bm->tsinput.tnbuf; i++)
            bm->tsinput.ttbuf[i] = value[i];

		ncvarget(bm->tsinput.tempfid,bm->tsinput.temp_vid,start,count,array[0][0]);
        for(i = 0; i < count[0]; i++)
            for(j = 0; j < count[1]; j++)
                for(k = 0; k < count[2]; k++)
                    bm->tsinput.tempbuf[i][j][k] = array[i][j][k];

		bm->tsinput.tbufstart = tstepnum;
		bm->tsinput.tbufend = tstepnum + count[0] - 1;
    }

    /* Data must now be in buffers, so adjust pointers */
    offset = tstepnum - bm->tsinput.tbufstart;
    bm->tsinput.degC = bm->tsinput.tempbuf[offset];

    /* Store hydrodynamic time value */
    bm->tsinput.tt = bm->tsinput.ttbuf[offset] + bm->tsinput.tdt/2.0;

    /* Reset time left for this hydrodynamic step */
    bm->tsinput.ttleft = bm->tsinput.tdt;

    /* Increment next record number */
    bm->tsinput.tnextrec++;

	/* Reset the checked array */
	for(i=0; i<bm->nbox; i++){
		for(j=0; j<totnz; j++){
			bm->checkedalready[i][j] = 0;
		}
	}

    free3dInput(array);
    free1dInput(value);

}

/* Routine to get the salinity data for this time step.
 * This may involve reading the netCDF input file if the
 * data is not already in the memory buffers
 */
void get_salt(MSEBoxModel *bm)
{
    long offset = 0;
    long sstepnum = bm->tsinput.snextrec;
	int i = 0, j = 0, k = 0;
	int totnz = bm->wcnz + bm->sednz;
    FPINPUTTYPE *value;
    FPINPUTTYPE ***array;


    ncopts = NC_VERBOSE | NC_FATAL;

    if(!bm->use_saltfiles)
		return;

    /* Have we finished this salinity file? */
    if( sstepnum >= bm->tsinput.snstep ) {
    	/* Yes - close it and open the next one */
		close_tempsalt(bm,1);
		bm->tsinput.curSaltFile = (bm->tsinput.curSaltFile+1)%bm->tsinput.nsaltFiles;
		open_tempsalt(bm,0,bm->tsinput.saltfname[bm->tsinput.curSaltFile]);

		sstepnum = bm->tsinput.snextrec;
    }

    array = alloc3dInput(bm->wcnz, bm->nbox, min(bm->tsinput.snbuf, bm->tsinput.snstep-sstepnum));
    value = alloc1dInput(bm->tsinput.snbuf);

    /* Is the requested data already in the memory buffers? */
    if( sstepnum < bm->tsinput.sbufstart || sstepnum > bm->tsinput.sbufend ) {
	/* Data must be read from file, so we might as well
	 * read bm->tsinput.snstep records, starting at the requested
	 * record number (ensuring, of course, that we don't try
	 * to read past the last record in the file).
	 */
		long start[3];
		long count[3];

		start[0] = sstepnum;
		start[1] = 0;
		start[2] = 0;
		count[0] = min(bm->tsinput.snbuf, bm->tsinput.snstep-sstepnum);
		count[1] = bm->nbox;
		count[2] = bm->wcnz;

		ncvarget(bm->tsinput.saltfid,bm->tsinput.st_vid,start,count,value);
        for(i = 0; i < bm->tsinput.tnbuf; i++)
            bm->tsinput.stbuf[i] = value[i];

		ncvarget(bm->tsinput.saltfid,bm->tsinput.salt_vid,start,count,array[0][0]);
        for(i = 0; i < count[0]; i++)
            for(j = 0; j < count[1]; j++)
                for(k = 0; k < count[2]; k++)
                    bm->tsinput.saltbuf[i][j][k] = array[i][j][k];


		bm->tsinput.sbufstart = sstepnum;
		bm->tsinput.sbufend = sstepnum + count[0] - 1;
    }

    /* Data must now be in buffers, so adjust pointers */
    offset = sstepnum - bm->tsinput.sbufstart;
    bm->tsinput.ppt = bm->tsinput.saltbuf[offset];

    /* Store hydrodynamic time value */
    bm->tsinput.st = bm->tsinput.stbuf[offset] + bm->tsinput.sdt/2.0;

    /* Reset time left for this hydrodynamic step */
    bm->tsinput.stleft = bm->tsinput.sdt;

    /* Increment next record number */
    bm->tsinput.snextrec++;

	/* Reset the checked array */
	for(i=0; i<bm->nbox; i++){
		for(j=0; j<totnz; j++){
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

void open_tempsalt(MSEBoxModel *bm, char *namet, char *names)
{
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
    FPTYPE value;

    /* Set netCDF library error handling */
    ncopts = NC_VERBOSE;

    /* Open the temperature file */
	if(!namet){
		/* Nothing to do */
	} else if(bm->use_tempfiles){

		if( (bm->tsinput.tempfid=sjw_ncopen(namet,NC_NOWRITE)) < 0 )
		   quit("open_tempsalt: Can't open temperature input data file %s\n",namet);

		/* Inquire about this file */
		ncopts = NC_VERBOSE | NC_FATAL;
		ncinquire(bm->tsinput.tempfid,&ndims,&nvars,&natts,&recdim);
		if( ndims < 3 )
			quit("open_tempsalt: not enough dimensions in %s\n",namet);
		if( nvars < 2 )
			quit("open_tempsalt: not enough variables in %s\n",namet);

		/* Check dimensions are as expected */
		if( (bm->tsinput.tt_did = ncdimid(bm->tsinput.tempfid,"t"))  == -1 )
			quit("open_tempsalt: no t dimension in %s\n",namet);
		if( bm->tsinput.tt_did != recdim )
			quit("open_tempsalt: t dimension not unlimited in %s\n",namet);
		if( (bm->tsinput.tb_did = ncdimid(bm->tsinput.tempfid,"b"))  == -1 )
			quit("open_tempsalt: no b dimension in %s\n",namet);
		if( (bm->tsinput.tz_did = ncdimid(bm->tsinput.tempfid,"z"))  == -1 )
			quit("open_tempsalt: no z dimension in %s\n",namet);

		/* Get dimension sizes and check against geometry */
		ncdiminq(bm->tsinput.tempfid,bm->tsinput.tb_did,NULL,&n);
		if( n != bm->nbox )
			quit("open_tempsalt: Number of boxes (%ld) in %s doesn't match geometry (%d)\n",n,namet,bm->nbox);

		ncdiminq(bm->tsinput.tempfid,bm->tsinput.tz_did,NULL,&n);
		if( n != bm->wcnz+bm->sednz )
			quit("open_tempsalt: Number of layers (%ld) in %s doesn't match geometry (%d)\n",n,namet,bm->wcnz);

		/* Check that time units and steps match this model */
		bm->tsinput.tt_vid = ncvarid(bm->tsinput.tempfid,"t");
		if( bm->tsinput.tt_vid < 0 )
			quit("open_tempsalt: no t variable in %s\n",namet);

		memset(bm->tsinput.tt_units,0,BMSLEN);
		ncattget(bm->tsinput.tempfid,bm->tsinput.tt_vid,"units",bm->tsinput.tt_units);
		sscanf(bm->tsinput.tt_units,"%s",hdu);
		sscanf(bm->t_units,"%s",bmu);
		if( strcmp(hdu,bmu) != 0 )
			quit("open_tempsalt: Time units (%s) don't match model time units (%s)\n",hdu,bmu);

		ncattinq(bm->tsinput.tempfid,bm->tsinput.tt_vid,"dt",&daty,&len);
		if( nctypelen(daty) != sizeof(FPINPUTTYPE) )
			quit("open_tempsalt: temperature dt attribute wrong type\n");

		ncattget(bm->tsinput.tempfid,bm->tsinput.tt_vid,"dt",&value);
        bm->tsinput.tdt = (FPTYPE)value;
		if( bm->tsinput.tdt <= 0.0 )
		quit("open_tempsalt: temperature dt attribute must have positive value\n");

		/* Find out how many time steps are in the file */
		ncdiminq(bm->tsinput.tempfid,bm->tsinput.tt_did,NULL,&bm->tsinput.tnstep);

		/* Get other variable ids */
		bm->tsinput.temp_vid = ncvarid(bm->tsinput.tempfid,"temperature");
		if( bm->tsinput.temp_vid < 0 )
		quit("open_tempsalt: no temperature variable in %s\n",namet);

		/* Check variable types and dimensions */
		ncvarinq(bm->tsinput.tempfid,bm->tsinput.temp_vid,NULL,&daty,&ndims,dims,&natts);
		if( nctypelen(daty) != sizeof(FPINPUTTYPE) )
			quit("open_tempsalt: Type of temperature variable doesn't match model\n");
		if( ndims != 3 || dims[0] != bm->tsinput.tt_did || dims[1] != bm->tsinput.tb_did ||
			dims[2] != bm->tsinput.tz_did)
			quit("open_tempsalt: temperature variable has incorrect dimensions\n");

		/* Calculate a reasonable number of time steps
		 * to store in buffers in memory
		 */
		bytes = sizeof(FPTYPE)*bm->nbox*bm->wcnz;
		bm->tsinput.tnbuf = min(MAXBUFMEM/bytes, bm->tsinput.tnstep);
		if( bm->tsinput.tnbuf < 1 ) bm->tsinput.tnbuf = 1;

		/* Allocate memory for data buffers */
		bm->tsinput.ttbuf = alloc1d(bm->tsinput.tnbuf);
		bm->tsinput.tempbuf = (FPTYPE ***)alloc3d(bm->wcnz,bm->nbox,bm->tsinput.tnbuf);

		/* Signify that buffers are empty */
		bm->tsinput.tbufstart = -1;
		bm->tsinput.tbufend = -1;
		bm->tsinput.tnextrec = 0;

	}


    /* Reset netCDF library error handling */
    ncopts = NC_VERBOSE;

    /* Open the salinity file */
	if(!names){
		/* Nothing to do */
	} else if(bm->use_saltfiles){

		if( (bm->tsinput.saltfid=sjw_ncopen(names,NC_NOWRITE)) < 0 )
		   quit("open_tempsalt: Can't open salinity input data file %s\n",namet);

		/* Inquire about this file */
		ncopts = NC_VERBOSE | NC_FATAL;
		ncinquire(bm->tsinput.saltfid,&ndims,&nvars,&natts,&recdim);
		if( ndims < 3 )
			quit("open_tempsalt: not enough dimensions in %s\n",names);
		if( nvars < 2 )
			quit("open_tempsalt: not enough variables in %s\n",names);

		/* Check dimensions are as expected */
		if( (bm->tsinput.st_did = ncdimid(bm->tsinput.saltfid,"t"))  == -1 )
			quit("open_tempsalt: no t dimension in %s\n",names);
		if( bm->tsinput.st_did != recdim )
			quit("open_tempsalt: t dimension not unlimited in %s\n",names);
		if( (bm->tsinput.sb_did = ncdimid(bm->tsinput.saltfid,"b"))  == -1 )
			quit("open_tempsalt: no b dimension in %s\n",names);
		if( (bm->tsinput.sz_did = ncdimid(bm->tsinput.saltfid,"z"))  == -1 )
			quit("open_tempsalt: no z dimension in %s\n",names);

		/* Get dimension sizes and check against geometry */
		ncdiminq(bm->tsinput.saltfid,bm->tsinput.sb_did,NULL,&n);
		if( n != bm->nbox )
			quit("open_tempsalt: Number of boxes (%ld) in %s doesn't match geometry (%d)\n",n,names,bm->nbox);
		ncdiminq(bm->tsinput.saltfid,bm->tsinput.sz_did,NULL,&n);
		if( n != bm->wcnz+bm->sednz )
			quit("open_tempsalt: Number of layers (%ld) in %s doesn't match geometry (%d)\n",n,names,bm->wcnz);

		/* Check that time units and steps match this model */
		bm->tsinput.st_vid = ncvarid(bm->tsinput.saltfid,"t");
		if( bm->tsinput.st_vid < 0 )
			quit("open_tempsalt: no t variable in %s\n",names);
		memset(bm->tsinput.st_units,0,BMSLEN);
		ncattget(bm->tsinput.saltfid,bm->tsinput.st_vid,"units",bm->tsinput.st_units);
		sscanf(bm->tsinput.st_units,"%s",hdu);
		sscanf(bm->t_units,"%s",bmu);
		if( strcmp(hdu,bmu) != 0 )
			quit("open_tempsalt: Time units (%s) don't match model time units (%s)\n",hdu,bmu);

		ncattinq(bm->tsinput.saltfid,bm->tsinput.st_vid,"dt",&daty,&len);
		if( nctypelen(daty) != sizeof(FPINPUTTYPE))
			quit("open_tempsalt: salinity dt attribute wrong type\n");

		ncattget(bm->tsinput.saltfid,bm->tsinput.st_vid,"dt",&value);
        bm->tsinput.sdt = value;
		if( bm->tsinput.sdt <= 0.0 )
			quit("open_tempsalt: salinity dt attribute must have positive value\n");

		/* Find out how many time steps are in the file */
		ncdiminq(bm->tsinput.saltfid,bm->tsinput.st_did,NULL,&bm->tsinput.snstep);

		/* Get other variable ids */
		bm->tsinput.salt_vid = ncvarid(bm->tsinput.saltfid,"salinity");
		if( bm->tsinput.salt_vid < 0 )
			quit("open_tempsalt: no salinity variable in %s\n",names);

		/* Check variable types and dimensions */
		ncvarinq(bm->tsinput.saltfid,bm->tsinput.salt_vid,NULL,&daty,&ndims,dims,&natts);
		if( nctypelen(daty) != sizeof(FPINPUTTYPE) )
			quit("open_tempsalt: Type of salinity variable doesn't match model\n");
		if( ndims != 3 || dims[0] != bm->tsinput.st_did || dims[1] != bm->tsinput.sb_did ||
			dims[2] != bm->tsinput.sz_did)
			quit("open_tempsalt: salinity variable has incorrect dimensions\n");

		/* Calculate a reasonable number of time steps
		 * to store in buffers in memory
		 */
		bytes = sizeof(FPTYPE)*bm->nbox*bm->wcnz;
		bm->tsinput.snbuf = min(MAXBUFMEM/bytes, bm->tsinput.snstep);
		if( bm->tsinput.snbuf < 1 ) bm->tsinput.snbuf = 1;

		/* Allocate memory for data buffers */
		bm->tsinput.stbuf = alloc1d(bm->tsinput.snbuf);
		bm->tsinput.saltbuf = (FPTYPE ***)alloc3d(bm->wcnz,bm->nbox,bm->tsinput.snbuf);


		/* Signify that buffers are empty */
		bm->tsinput.sbufstart = -1;
		bm->tsinput.sbufend = -1;
		bm->tsinput.snextrec = 0;

	}

    /* Reset netCDF error handling */
    ncopts = NC_VERBOSE | NC_FATAL;
}

/**
 * This function is called at the end of the model run to close the hydro files and
 * free the bm->hd.fname array.
 *
 */
void closeTempSaltFinal(MSEBoxModel *bm, int index)
{
	if(!index && bm->use_tempfiles){
		c_free2d(bm->tsinput.tempfname);
	}
	else if(bm->use_saltfiles){
		c_free2d(bm->tsinput.saltfname);
	}
	close_tempsalt(bm, index);

}

/* Routine to close an already open hydrodynamic input file */
void close_tempsalt(MSEBoxModel *bm, int index)
{
	if(!index && bm->use_tempfiles){
		/* Close temperature file */
		if( bm->tsinput.tempfid >= 0 )
			ncclose(bm->tsinput.tempfid);
		bm->tsinput.tempfid = -1;

		/* Free buffers */
		free1d(bm->tsinput.ttbuf);
		free3d((FPTYPE ***)bm->tsinput.tempbuf);


		bm->tsinput.ttbuf = NULL;
		bm->tsinput.tempbuf = NULL;
	} else if(bm->use_saltfiles){
		/* Close salinity file */
		if( bm->tsinput.saltfid >= 0 )
		ncclose(bm->tsinput.saltfid);
		bm->tsinput.saltfid = -1;

		/* Free buffers */
		free1d(bm->tsinput.stbuf);
		free3d((FPTYPE ***)bm->tsinput.saltbuf);


		bm->tsinput.stbuf = NULL;
		bm->tsinput.saltbuf = NULL;
	}
}

/*********************************************************************/
void temperatureBM(MSEBoxModel *bm, FPTYPE ***newwc)
{
    int b = 0;
    int k = 0;
    FPTYPE tleft = bm->dt;

    printf("tleft = %e\n",tleft);
	if( verbose )
		fprintf(stderr,"Entering temperatureBM\n");

    /* Loop while more time remains in this transport time step */
    while( tleft > 0 ) {
    	FPTYPE dt;

    	/* Get more temperature data if necessary */
    	if( bm->tsinput.ttleft <= 0 )
    	    get_temp(bm);

    	/* Calculate time step allowed */
        dt = min(tleft, bm->tsinput.ttleft);

    	/* Loop over each box to check temperatures */
    	for(b=0; b<bm->nbox; b++) {
    	    Box *bp = &bm->boxes[b];
    	    /* Loop through water column */
    	    for(k=0; k<bp->nz; k++) {
    			newwc[b][k][bm->tempid] = bm->tsinput.degC[b][k];
    	    }
    	}

    	bm->tsinput.ttleft -= dt;
        tleft -= dt;


	}

    /* Get more temperature data if necessary, so that temperature time
     * is updated appropriately
     */
    if( bm->tsinput.ttleft <= 0 )
		get_temp(bm);

}

/*********************************************************************/
void salinityBM(MSEBoxModel *bm, FPTYPE ***newwc)
{
    int b = 0;
    int k = 0;
    FPTYPE tleft = bm->dt;

	if( verbose )
		fprintf(stderr,"Entering salinityBM\n");

    /* Loop while more time remains in this transport time step */
    while( tleft > 0 ) {
	FPTYPE dt;

	/* Get more temperature data if necessary */
	if( bm->tsinput.stleft <= 0 )
	    get_salt(bm);

	/* Calculate time step allowed */
        dt = min(tleft, bm->tsinput.stleft);

	/* Loop over each box to check temperatures */
	for(b=0; b<bm->nbox; b++) {
	    Box *bp = &bm->boxes[b];
	    /* Loop through water column */
	    for(k=0; k<bp->nz; k++) {
			newwc[b][k][bm->saltid] = bm->tsinput.ppt[b][k];
	    }
	}

	bm->tsinput.stleft -= dt;
    tleft -= dt;

	}

    /* Get more temperature data if necessary, so that salinity time
     * is updated appropriately
     */
    if( bm->tsinput.stleft <= 0 )
		get_salt(bm);

}
