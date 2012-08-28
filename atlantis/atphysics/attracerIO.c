/*******************************************************************//**
 \file
 \brief Routines which deal with tracer data files. These files are in netCDF format
 and should be read, written and created using the routines below.

 File:           attracerIO.c

 Created:        Thu Nov 17 15:41:37 EST 1994

 Author:         Stephen Walker
 CSIRO Division of Oceanography

 Purpose:        Routines which deal with tracer data
 files. These files are in netCDF format
 and should be read, written and created
 using the routines below.

 Arguments:      See each routine below

 Returns:        See each routine below

 Revisions:      8/8/2004 EA Fulton
 Ported across the code from the southeast (sephys) model

 17/11/2004 EA Fulton
 Converted original routine definitions from
 void
 routine_name(blah,blahblah)
 int blah;
 double blahblah;

 to

 void routine_name(int blah, double blahblah)

 28/3/2005 Added bm->tinfo[n].flagid to indicate whether a
 group is active and so can be advected/diffused (so that
 only active groups are advected and avoid accumulation of
 1e-8 rounding errors in backwaters).

 8/3/2005 EA Fulton
 Added flagid check added so only output active groups.

 *********************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <sjwlib.h>
#include <netcdf.h>
#include <atlantisboxmodel.h>
#include <regex.h>
#include <hash.h>
#include <regExUtil.h>
#include <atlantisutil.h>

/*****************************************************************************************//**
 Routine to create general data summary file
 ********************************************************************************************/
int createBMDataFile(char *destFolder, char *name, MSEBoxModel *bm, int dtype)
{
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
	ncdimdef(fid, "z", bm->wcnz + bm->sednz);

	/* Global attributes */
	ncattput(fid, NC_GLOBAL, "title", NC_CHAR, (int) strlen(bm->title) + 1, bm->title);
	ncattput(fid, NC_GLOBAL, "geometry", NC_CHAR, (int) strlen(bm->geomIfname) + 1, bm->geomIfname);
	ncattput(fid, NC_GLOBAL, "parameters", NC_CHAR, (int) strlen(bm->params) + 1, bm->params);
	ncattput(fid, NC_GLOBAL, "wcnz", NC_LONG, 1, &bm->wcnz);
	ncattput(fid, NC_GLOBAL, "sednz", NC_LONG, 1, &bm->sednz);

	/* Variables and their attributes
	 Note that dtype streaming will mean appropriate data entered in
	 each case
	 */
	writeBMphysInfo(fid, bm, dtype);
	writeBMTracerInfo(fid, bm, dtype);
	writeBMEpiInfo(fid, bm, dtype);
	writeBMDiagInfo(fid, bm, dtype);
	writeBMFisheriesInfo(fid, bm, dtype);

	/* Exit from netCDF define mode */
	ncendef(fid);
	ncsync(fid);

	return (fid);
}

/*******************************************************************//**
 Routine to read the tracer information from a netCDF file.
 This routine assumes that the file has the following
 format (roughly written in CDL).

 dimensions:

 t = unlimited;    // Time dimension
 b = N;            // Number of boxes
 z = N;	    // Number of layers (water column + sediment)

 // z values correspont to vertical positions as follows:
 // z = 0             Bottom water layer
 // z = wcnz-1        Surface water column layer
 // z = wcnz          Uppermost sediment layer
 // z = wcnz+sednz-1  Deepest sediment layer

 variables:

 // A typical dissolved tracer entry
 double salt(t,b,z);            // Salinity values
 salt:bmtype = "tracer";      // This is a tracer variable
 salt:units = "PSU";          // Units for salt
 salt:long_name = "Salinity"; // Long name of salt
 salt:dtype = 0;              // Flag => general data type (1 if fisheries data)
 salt:inwc = 1;               // Flag => exists in water column
 salt:insed = 1;              // Flag => exists in sediment
 salt:decay = 0.0;            // Decay constant
 salt:dissol = 1;             // Flag => dissolved
 salt:partic = 0;             // Flag => particulate

 // A typical particulate tracer entry
 double sand(t,b,z);            // Sand concentration values
 sand:bmtype = "tracer";      // This is a tracer variable
 sand:units = "kg m-3";       // Units for sand
 sand:long_name = "Sand";     // Long name of sand
 salt:dtype = 0;              // Flag => general data type (1 if fisheries data)
 sand:inwc = 1;               // Flag => exists in water column
 sand:insed = 1;              // Flag => exists in sediment
 sand:decay = 0.0;            // Decay constant
 sand:dissol = 0;             // Flag => dissolved
 sand:partic = 1;             // Flag => particulate
 sand:svel = -0.02;           // Settling velocity
 sand:psize = 0.0002;         // Particle size
 sand:b_dens = 2000.0;        // Bulk grain density
 sand:i_conc = 500.0;         // Initial deposit concentration
 sand:f_conc = 600.0;         // Final deposit concentration
 sand:_FillValue = 35.0;      // Default value

 // The netCDF file has global attributes as follows
 :title = "Description of this data set";
 :geometry = "Name of geometry file";
 :parameters = "command line used to create this run";
 :wcnz = N;     // Number of water column layers
 :sednz = N;    // Number of sediment layers

 The routine finds out how many tracer variables there
 are, allocates memory and reads the tracer information.

 *********************************************************************/
void readBMTracerInfo(int fid, MSEBoxModel *bm)
{
	int ndims = 0; /* Number of dimensions */
	int nvars = 0; /* Number of variables */
	int ngatts = 0; /* Number of global attributes */
	int recdim = 0; /* ID of unlimited dimension */
	int t_id = 0; /* Time dimension id */
	int b_id = 0; /* Box dimension id */
	int z_id = 0; /* Layer dimension id */
	int dims[MAX_NC_DIMS];
	int *idlist = 0;
	long n = 0;
	int i = 0;
	int b = 0;

	if (verbose > 1)
		fprintf(stderr, "Entering readBMTracerInfo\n");

	/* Set netCDF library error handling */
	ncopts = NC_VERBOSE | NC_FATAL;

	/* Inquire about this file */
	ncinquire(fid, &ndims, &nvars, &ngatts, &recdim);
	if (ndims < 3)
		quit("readBMTracerInfo: not enough dimensions\n");
	if (nvars < 2)
		quit("readBMTracerInfo: not enough variables\n");
	if (ngatts < 2)
		quit("readBMTracerInfo: not enough attributes\n");

	/* Check dimensions are as expected */
	if ((t_id = ncdimid(fid, "t")) == -1)
		quit("readBMTracerInfo: no t dimension");
	if (t_id != recdim)
		quit("readBMTracerInfo: t dimension not unlimited\n");
	if ((b_id = ncdimid(fid, "b")) == -1)
		quit("readBMTracerInfo: no b dimension\n");
	if ((z_id = ncdimid(fid, "z")) == -1)
		quit("readBMTracerInfo: no z dimension\n");

	/* Get dimension sizes and check against geometry */
	ncdiminq(fid, b_id, NULL, &n);
	if (n != bm->nbox)
		quit("readBMTracerInfo: Number of boxes (%ld) doesn't match geometry (%d)\n", n, bm->nbox);

	ncdiminq(fid, z_id, NULL, &n);
	if (n != bm->wcnz + bm->sednz)
		quit("readBMTracerInfo: Total layers (%ld) doesn't match geometry (%d+%d)\n", n, bm->wcnz, bm->sednz);

	/* Check numbers of layers from attributes against geometry */
	ncattget(fid, NC_GLOBAL, "wcnz", &n);
	if (n != bm->wcnz)
		quit("readBMTracerInfo: Number of layers in water doesn't match geometry\n");

	ncattget(fid, NC_GLOBAL, "sednz", &n);
	if (n != bm->sednz)
		quit("readBMTracerInfo: Number of layers in sediment doesn't match geometry\n");

	/* Clear water id in model */
	bm->waterid = -1;

	/* Find and count tracer variables */
	dims[0] = t_id;
	dims[1] = b_id;
	dims[2] = z_id;
	idlist = i_alloc1d(nvars);

	/* Get number of tracer variables */
	n = ncvarfind(fid, 3, dims, "bmtype", "tracer", idlist);
	if (n < 1)
		quit("readBMTracerInfo: No tracers in file\n");

	if (verbose > 1)
		fprintf(stderr, "readBMTracerInfo: %ld tracers in file\n", n);

	/* Allocate space for tracer info */
	if ((bm->tinfo = (TracerInfo *) malloc(n * sizeof(TracerInfo))) == NULL)
		quit("readBMTracerInfo: Can't allocate memory for info\n");

	/* Clear tracer info */
	memset(bm->tinfo, 0, n * sizeof(TracerInfo));

	/* Loop over the tracer variables to read info */
	for (i = 0; i < n; i++) {
		nc_type dt;
		int nd;
		int d[3];
		int na;
		int len;

		/* Tracer number (must be equal to i) */
		bm->tinfo[i].n = i;
		/* Tracer name */
		ncvarinq(fid, idlist[i], bm->tinfo[i].name, &dt, &nd, d, &na);

		//if( verbose > 1 )
		//	fprintf(stderr,"readBMTracerInfo: %s info reading\n",bm->tinfo[i].name);

		/* Find water id */
		if (strcmp(bm->tinfo[i].name, WATER) == 0)
			bm->waterid = i;
		/* Tracer attributes */

		/* Units */
		if (verbose > 2)
			fprintf(stderr, "readBMTracerInfo: reading units\n");
		ncattget(fid, idlist[i], "units", bm->tinfo[i].units);

		if (verbose > 2)
			fprintf(stderr, "readBMTracerInfo: reading long_name\n");
		ncattget(fid, idlist[i], "long_name", bm->tinfo[i].long_name);

		/* Dtype */
		if (verbose > 2)
			fprintf(stderr, "readBMTracerInfo: reading dtype\n");
		ncattinq(fid, ncvarid(fid, bm->tinfo[i].name), "dtype", &dt, &len);

		if (nctypelen(dt) != sizeof(bm->tinfo[i].dtype))
			quit("readBMTracerInfo: dtype attribute wrong type (%s)\n",	bm->tinfo[i].name);
		ncattget(fid, idlist[i], "dtype", &bm->tinfo[i].dtype);

		/* SumType */
		if (verbose > 2)
			fprintf(stderr, "readBMTracerInfo: reading sumtype\n");
		ncattinq(fid, ncvarid(fid, bm->tinfo[i].name), "sumtype", &dt, &len);

		if (nctypelen(dt) != sizeof(bm->tinfo[i].sumtype))
			quit("readBMTracerInfo: sumtype attribute wrong type (%s)\n", bm->tinfo[i].name);
		ncattget(fid, idlist[i], "sumtype", &bm->tinfo[i].sumtype);

		/* in water column*/
		if (verbose > 2)
			fprintf(stderr, "readBMTracerInfo: reading inwc\n");
		ncattinq(fid, ncvarid(fid, bm->tinfo[i].name), "inwc", &dt, &len);

		if (nctypelen(dt) != sizeof(bm->tinfo[i].inwc))
			quit("readBMTracerInfo: inwc attribute wrong type (%s)\n", bm->tinfo[i].name);
		ncattget(fid, idlist[i], "inwc", &bm->tinfo[i].inwc);

		/* in sediment */
		if (verbose > 2)
			fprintf(stderr, "readBMTracerInfo: reading insed\n");
		ncattinq(fid, ncvarid(fid, bm->tinfo[i].name), "insed", &dt, &len);

		if (nctypelen(dt) != sizeof(bm->tinfo[i].insed))
			quit("readBMTracerInfo: insed attribute wrong type (%s)\n", bm->tinfo[i].name);
		ncattget(fid, idlist[i], "insed", &bm->tinfo[i].insed);

		/* Decay rate */
		if (verbose > 2)
			fprintf(stderr, "readBMTracerInfo: reading decay\n");
		ncattinq(fid, ncvarid(fid, bm->tinfo[i].name), "decay", &dt, &len);

		if (nctypelen(dt) != sizeof(bm->tinfo[i].decay))
			quit("readBMTracerInfo: decay attribute wrong type (%s)\n", bm->tinfo[i].name);
		ncattget(fid, idlist[i], "decay", &bm->tinfo[i].decay);

		if (bm->tinfo[i].decay > 0)
			printf("bm->tinfo[i].decay = %e\n", bm->tinfo[i].decay);

		/* dissolved flag */
		if (verbose > 2)
			fprintf(stderr, "readBMTracerInfo: reading dissol\n");
		ncattinq(fid, ncvarid(fid, bm->tinfo[i].name), "dissol", &dt, &len);

		if (nctypelen(dt) != sizeof(bm->tinfo[i].dissol))
			quit("readBMTracerInfo: dissol attribute wrong type (%s)\n", bm->tinfo[i].name);
		ncattget(fid, idlist[i], "dissol", &bm->tinfo[i].dissol);

		/* particulate flag */
		if (verbose > 2)
			fprintf(stderr, "readBMTracerInfo: reading partic\n");
		ncattinq(fid, ncvarid(fid, bm->tinfo[i].name), "partic", &dt, &len);

		if (nctypelen(dt) != sizeof(bm->tinfo[i].partic))
			quit("readBMTracerInfo: partic attribute wrong type (%s)\n", bm->tinfo[i].name);
		ncattget(fid, idlist[i], "partic", &bm->tinfo[i].partic);

//		/* fillValue flag */
//		if (verbose > 2)
//			fprintf(stderr, "readBMTracerInfo: reading fillValue\n");
//		printf("bm->tinfo[i].name = %s\n", bm->tinfo[i].name);
//		fflush(stdout);
//		ncattinq(fid, ncvarid(fid, bm->tinfo[i].name), "_FillValue", &dt, &len);
//
//		if (nctypelen(dt) != sizeof(bm->tinfo[i].fillValue))
//			quit("readBMTracerInfo: FillValue attribute wrong type (%s)\n",
//					bm->tinfo[i].name);
//		ncattget(fid, idlist[i], "_FillValue", &bm->tinfo[i].fillValue);

		/* Get additional attributes for particulate tracers */
		if (bm->tinfo[i].partic != 0) {
			/* Active vs Passive rating */
			if (verbose > 2)
				fprintf(stderr, "readBMTracerInfo: reading passive\n");
			ncattinq(fid, ncvarid(fid, bm->tinfo[i].name), "passive", &dt, &len);

			if (nctypelen(dt) != sizeof(bm->tinfo[i].passive))
				quit("readBMTracerInfo: passive attribute wrong type (%s)\n", bm->tinfo[i].name);
			ncattget(fid, idlist[i], "passive", &bm->tinfo[i].passive);

			/* Settling velocity */
			if (verbose > 2)
				fprintf(stderr, "readBMTracerInfo: reading svel\n");
			ncattinq(fid, ncvarid(fid, bm->tinfo[i].name), "svel", &dt, &len);

			if (nctypelen(dt) != sizeof(bm->tinfo[i].svel))
				quit("readBMTracerInfo: svel attribute wrong type (%s)\n", bm->tinfo[i].name);
			ncattget(fid, idlist[i], "svel", &bm->tinfo[i].svel);

			/* Extra settling velocity - due to migration of nutrient limitation */
			if (verbose > 2)
				fprintf(stderr, "readBMTracerInfo: reading xvel\n");
			ncattinq(fid, ncvarid(fid, bm->tinfo[i].name), "xvel", &dt, &len);

			if (nctypelen(dt) != sizeof(bm->tinfo[i].xvel))
				quit("readBMTracerInfo: xvel attribute wrong type (%s)\n", bm->tinfo[i].name);
			ncattget(fid, idlist[i], "xvel", &bm->tinfo[i].xvel);

			/* Particle size */
			if (verbose > 2)
				fprintf(stderr, "readBMTracerInfo: reading psize\n");
			ncattinq(fid, ncvarid(fid, bm->tinfo[i].name), "psize", &dt, &len);

			if (nctypelen(dt) != sizeof(bm->tinfo[i].psize))
				quit("readBMTracerInfo: psize attribute wrong type (%s)\n",	bm->tinfo[i].name);
			ncattget(fid, idlist[i], "psize", &bm->tinfo[i].psize);

			/* Particle bulk density */
			if (verbose > 2)
				fprintf(stderr, "readBMTracerInfo: reading b_dens\n");
			ncattinq(fid, ncvarid(fid, bm->tinfo[i].name), "b_dens", &dt, &len);

			if (nctypelen(dt) != sizeof(bm->tinfo[i].b_dens))
				quit("readBMTracerInfo: b_dens attribute wrong type (%s)\n", bm->tinfo[i].name);
			ncattget(fid, idlist[i], "b_dens", &bm->tinfo[i].b_dens);

			/* Initial concentration for deposition */
			if (verbose > 2)
				fprintf(stderr, "readBMTracerInfo: reading i_conc\n");
			ncattinq(fid, ncvarid(fid, bm->tinfo[i].name), "i_conc", &dt, &len);

			if (nctypelen(dt) != sizeof(bm->tinfo[i].i_conc))
				quit("readBMTracerInfo: i_conc attribute wrong type (%s)\n", bm->tinfo[i].name);
			ncattget(fid, idlist[i], "i_conc", &bm->tinfo[i].i_conc);

			/* Final concentration for deposit after compaction */
			if (verbose > 2)
				fprintf(stderr, "readBMTracerInfo: reading f_conc\n");
			ncattinq(fid, ncvarid(fid, bm->tinfo[i].name), "f_conc", &dt, &len);

			if (nctypelen(dt) != sizeof(bm->tinfo[i].f_conc))
				quit("readBMTracerInfo: f_conc attribute wrong type (%s)\n", bm->tinfo[i].name);
			ncattget(fid, idlist[i], "f_conc", &bm->tinfo[i].f_conc);

		}

		bm->tinfo[i].flagid = 1;

		/*	if( verbose > 1 )
		 fprintf(stderr,"readBMTracerInfo: %s info read\n",bm->tinfo[i].name);
		 fprintf(stderr,"with units: %s\n",bm->tinfo[i].units);
		 fprintf(stderr,"and long name: %s\n",bm->tinfo[i].long_name);
		 */
	}

	/* Store number of tracers */
	bm->ntracer = n;
	for (b = 0; b < bm->nbox; b++) {
		bm->boxes[b].ntr = n;
		bm->boxes[b].sm.ntr = n;
	}

	fprintf(stderr, "Read in %d tracers\n", bm->ntracer);

	/* Free tracer id array */
	i_free1d(idlist);
}

/**** Free any memory allocated during a readBMTracerInfo call.
 ****/
void freeBMTracerInfo(MSEBoxModel *bm) {
	free(bm->tinfo);
}

/*************************************************************************************//**
 Routine to write tracer info to general data file
 ***************************************************************************************/
void writeBMTracerInfo(int fid, MSEBoxModel *bm, int dtype) {
	int i = 0;
	nc_type dt;
	int dim[3];

	/* set netCDF data type */
	switch (sizeof(FPTYPE)) {
	case sizeof(double):
		dt = NC_DOUBLE;
		break;
	case sizeof(float):
		dt = NC_FLOAT;
		break;
	default:
		quit("writeBMTracerInfo: unknown FPTYPE\n");
	}

	/* Get dimension ids */
	dim[0] = ncdimid(fid, "t");
	dim[1] = ncdimid(fid, "b");
	dim[2] = ncdimid(fid, "z");

	/* Loop over the tracers */
	for (i = 0; i < bm->ntracer; i++) {
		int vid;

		/* Check to see which output stream being dealt with */
		if (dtype == bm->tinfo[i].dtype && bm->tinfo[i].flagid) {

			/* Define the variable */
			vid = ncvardef(fid, bm->tinfo[i].name, dt, 3, dim);

			/* Set the attributes */
			ncattput(fid, vid, "bmtype", NC_CHAR, (int) strlen("tracer") + 1, "tracer");
			ncattput(fid, vid, "units", NC_CHAR, (int) strlen(bm->tinfo[i].units) + 1, bm->tinfo[i].units);
			ncattput(fid, vid, "long_name", NC_CHAR, (int) strlen(bm->tinfo[i].long_name) + 1, bm->tinfo[i].long_name);
			ncattput(fid, vid, "dtype", NC_LONG, 1, &bm->tinfo[i].dtype);
			ncattput(fid, vid, "sumtype", NC_LONG, 1, &bm->tinfo[i].sumtype);
			ncattput(fid, vid, "inwc", NC_LONG, 1, &bm->tinfo[i].inwc);
			ncattput(fid, vid, "insed", NC_LONG, 1, &bm->tinfo[i].insed);
			ncattput(fid, vid, "decay", NC_DOUBLE, 1, &bm->tinfo[i].decay);
			ncattput(fid, vid, "dissol", NC_LONG, 1, &bm->tinfo[i].dissol);
			ncattput(fid, vid, "partic", NC_LONG, 1, &bm->tinfo[i].partic);
			if (bm->tinfo[i].partic) {
				ncattput(fid, vid, "svel", NC_DOUBLE, 1, &bm->tinfo[i].svel);
				ncattput(fid, vid, "xvel", NC_DOUBLE, 1, &bm->tinfo[i].xvel);
				ncattput(fid, vid, "psize", NC_DOUBLE, 1, &bm->tinfo[i].psize);
				ncattput(fid, vid, "b_dens", NC_DOUBLE, 1, &bm->tinfo[i].b_dens);
				ncattput(fid, vid, "i_conc", NC_DOUBLE, 1, &bm->tinfo[i].i_conc);
				ncattput(fid, vid, "f_conc", NC_DOUBLE, 1, &bm->tinfo[i].f_conc);
			}

			if (verbose > 1)
				fprintf(stderr, "writeBMTracerInfo: %s info written\n",
						bm->tinfo[i].name);

		}
	}
}

/*******************************************************************//**
 Routine to read the tracer data from a netCDF file. This routine
 assumes that the tracer information in the MSEBoxModel is valid and
 corresponds with the netCDF file. Minimal checking for consistency
 is done here.
 *********************************************************************/
void readBMTracerData(int fid, int dump, MSEBoxModel *bm) {
	int i = 0, sp = 0, found_partial_match = 0, this_sp = 0;
	FPTYPE **val;
	long start[3];
	long count[3];
	long n = 0;
	char *pdest;
	char *pdestsp;
	char denstr[] = "_Nums";
	int useFill = FALSE;

	if( verbose > 1)
		printf("Reading tracer data\n");

	/* Set netCDF library error handling */
	ncopts = NC_VERBOSE | NC_FATAL;

	/* Check that requested dump exists in file */
	ncdiminq(fid, ncdimid(fid, "t"), NULL, &n);
	if (dump >= n)
		quit("readBMTracerData: dump %d not in file (%ld records)\n", dump, n);

	/* Allocate temporary storage for one tracer */
	switch (sizeof(FPTYPE)) {
	case sizeof(float):
		val = (FPTYPE **) f_alloc2d(bm->wcnz + bm->sednz, bm->nbox);
		break;
	case sizeof(double):
		val = (FPTYPE **) d_alloc2d(bm->wcnz + bm->sednz, bm->nbox);
		break;
	default:
		quit("readBMTracerData: Unknown size for FPTYPE\n");
	}

	/* Set indices for reading tracers */
	start[0] = dump;
	start[1] = 0;
	start[2] = 0;
	count[0] = 1;
	count[1] = bm->nbox;
	count[2] = bm->wcnz + bm->sednz;

	/* Loop over each tracer */
	for (i = 0; i < bm->ntracer; i++) {
		int b;
		int k;

		/* Read data */
		ncvarread(fid, bm->tinfo[i].name, sizeof(FPTYPE), start, count, val[0]);
		//fprintf(bm->logFile, "%s,%.20e\n", bm->tinfo[i].name, 0.0);

		/* check to see if they are all the same as the fill value */

//		for (b = 0; b < bm->nbox; b++) {
//			useFill = TRUE;
//			for (k = 0; k < bm->wcnz; k++) {
//				if (val[b][k] != bm->tinfo[i].fillValue) {
//					useFill = FALSE;
//					break;
//				}
//			}
//
//			for (k = 0; k < bm->sednz; k++) {
//				if (val[b][k + bm->wcnz] != bm->tinfo[i].fillValue) {
//					useFill = FALSE;
//					break;
//				}
//
//			}
//
//			if(useFill == FALSE){
//				fprintf(bm->logFile, "%s,%d", bm->tinfo[i].name, b);
//				for (k = 0; k < bm->wcnz; k++) {
//
//					fprintf(bm->logFile, ",%7.16f", val[b][k]);
//
//				}
//
//				for (k = 0; k < bm->sednz; k++) {
//					fprintf(bm->logFile, ",%7.16f", val[b][k + bm->wcnz]);
//
//				}
//				fprintf(bm->logFile, "\n");
//			}
//
//		}
		/* Check if need to scale inital vertebrate numbers */
		if (bm->flagscaleinit) {
			found_partial_match = 0;
			this_sp = bm->K_num_vert_sp;
			/* Identify scalar to use */
			pdest = strstr(bm->tinfo[i].name, denstr);
			if (pdest != NULL) {
				found_partial_match = 1;
				/* Had a match now figure out what species it was */
				for (sp = 0; sp < bm->K_num_vert_sp; sp++) {
					pdestsp = strstr(bm->tinfo[i].name,	FunctGroupArray[sp].name);//bm->spSTRNAME[sp]);
					if (pdestsp != NULL) {
						this_sp = sp;
						break;
					}

				}
			}

			/* If a species was found scale */
			if (this_sp < bm->K_num_vert_sp) {
				warn("%s scaled by %e\n", bm->tinfo[i].name, bm->init_scalar[this_sp]);
				for (b = 0; b < bm->nbox; b++) {

					for (k = 0; k < bm->wcnz; k++) {
						val[b][k] *= bm->init_scalar[this_sp];
					}
				}
			} else if (found_partial_match) {
				warn("run.prm file says scale initial vertebrate numbers, but no string matches found, no scaling performed for %s\n", bm->tinfo[i].name);
			}
		}

		/* Move water column data to model storage */
		for (b = 0; b < bm->nbox; b++) {
			for (k = 0; k < bm->wcnz; k++) {
				bm->wctr[b][k][i] = val[b][k];
			}
		}

		/* Move sediment data to model storage */
		bm->supplied_stress = 0;
		for (b = 0; b < bm->nbox; b++) {
			for (k = 0; k < bm->sednz; k++)
				bm->sedtr[b][k][i] = val[b][k + bm->wcnz];

			/* If the stress tracer then store in box stress attribute */
			if (!strcmp(bm->tinfo[i].name, "Stress")) {
				if (bm->sedtr[b][0][i] > 0) {
					bm->boxes[b].stress = bm->sedtr[b][0][i];
					bm->supplied_stress = 1;
				}
			}
		}
	} //for

	if (bm->supplied_stress)
		printf("Bottom stress values found in input file\n");

	/* Free temporary storage */
	switch (sizeof(FPTYPE)) {
	case sizeof(float):
		f_free2d((float **) val);
		break;
	case sizeof(double):
		d_free2d((double **) val);
		break;
	default:
		quit("readBMTracerData: Unknown size for FPTYPE\n");
	}

	if( verbose > 1)
		printf("Finish reading tracer data\n");
}

/*******************************************************************//**
 Routine to write the tracer data to a netCDF file. This routine
 assumes that the tracer information in the MSEBoxModel is valid and
 corresponds with the netCDF file. Minimal checking for consistency
 is done here. Does check to see if going to correct output file, depending
 on whether fisheries or general data type.
 *********************************************************************/
void writeBMTracerData(int fid, int dump, MSEBoxModel *bm, int dtype)
{
	int i = 0;
	FPTYPE **val;
	long start[3];
	long count[3];
	int n = 0;

	if (verbose > 0)
		fprintf(stderr, "Entering writeBMTracerData\n");

	/* Set netCDF library error handling */
	ncopts = NC_VERBOSE | NC_FATAL;

	/* Allocate temporary storage for one tracer */
	switch (sizeof(FPTYPE)) {
	case sizeof(float):
		val = (FPTYPE **) f_alloc2d(bm->wcnz + bm->sednz, bm->nbox);
		break;
	case sizeof(double):
		val = (FPTYPE **) d_alloc2d(bm->wcnz + bm->sednz, bm->nbox);
		break;
	default:
		quit("writeBMTracerData: Unknown size for FPTYPE\n");
	}

	/* Set indices for writing tracers */
	start[0] = dump;
	start[1] = 0;
	start[2] = 0;
	count[0] = 1;
	count[1] = bm->nbox;
	count[2] = bm->wcnz + bm->sednz;

	/* Loop over each tracer */
	for (i = 0; i < bm->ntracer; i++) {
		int vid;
		int b;
		int k;
		int kdiff;

		/* Check to see which output stream being dealt with */
		if (dtype == bm->tinfo[i].dtype && bm->tinfo[i].flagid) {
			/* Get netCDF variable id */
			vid = ncvarid(fid, bm->tinfo[i].name);

			/* Check FPTYPE compatibility */
			if ((n = ncvarsize(fid, vid)) != sizeof(FPTYPE))
				quit("writeBMTracerData: %s has %d bytes per value in file, code compiled with %d\n", bm->tinfo[i].name, n, sizeof(FPTYPE));

			/* Get water column data from model storage */
			for (b = 0; b < bm->nbox; b++) {
				kdiff = bm->wcnz - bm->boxes[b].nz;
				for (k = 0; k < bm->wcnz; k++) {
					if (k < kdiff)
						val[b][k] = 0.0;
					else
						val[b][k] = bm->wctr[b][k - kdiff][i];
				}
			}

			/* Get sediment data from model storage */
			for (b = 0; b < bm->nbox; b++)
				for (k = 0; k < bm->sednz; k++)
					val[b][k + bm->wcnz] = bm->sedtr[b][k][i];

			/* Write data */
			ncvarput(fid, vid, start, count, val[0]);
		}
	}

	/* Free temporary storage */
	switch (sizeof(FPTYPE)) {
	case sizeof(float):
		f_free2d((float **) val);
		break;
	case sizeof(double):
		d_free2d((double **) val);
		break;
	default:
		quit("writeBMTracerData: Unknown size for FPTYPE\n");
	}
}

