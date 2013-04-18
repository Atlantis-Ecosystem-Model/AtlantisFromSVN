/*
 * atRatioIO.c
 *
 *  Created on: Feb 4, 2013
 *      Author: bec
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <sjwlib.h>
#include <netcdf.h>
#include <atlantisboxmodel.h>
#include <atUtilLib.h>

/*******************************************************************//**
 Routine to read the model epis from a netCDF file.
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

 // A typical tracer entry
 double salt(t,b,z);            // Salinity values
 salt:bmtype = "tracer";      // This is a tracer variable
 salt:units = "PSU";          // Units for salt
 salt:long_name = "Salinity"; // Long name of salt
 salt:dtype = 0;              // Flag => general data type (1 if fisheries data)
 salt:inwc = 1;               // Flag => exists in water column
 salt:insed = 1;              // Flag => exists in sediment
 salt:dissol = 1;             // Flag => dissolved
 salt:partic = 0;             // Flag => particulate
 salt:decay = 0.0;            // Decay constant
 salt:svel = 0.0;             // Settling velocity

 // A typical epibenthos entry
 double weed(t,b);                // Weed values
 weed:bmtype = "epibenthos";    // This is an epibenthos variable
 weed:units = "Percent";        // Units for weed
 weed:long_name = "Weed Cover"; // Long name of weed
 weed:dtype = 0;                // Flag => general data type (1 if fisheries data)

 // The netCDF file has global attributes as follows
 :title = "Description of this data set";
 :geometry = "Name of geometry file";
 :parameters = "Name of parameter file";
 :wcnz = N;     // Number of water column layers
 :sednz = N;    // Number of sediment layers

 The routine finds out how many epi variables there
 are, allocates memory and reads the information and
 values for each epi.

 *********************************************************************/
void readBMRatioInfo(int fid, MSEBoxModel *bm) {
	int ndims = 0; /* Number of dimensions */
	int nvars = 0; /* Number of variables */
	int ngatts = 0; /* Number of global attributes */
	int recdim = 0; /* ID of unlimited dimension */
	int t_id = 0; /* Dimension ids */
	int b_id = 0;
	int z_id = 0; /* Layer dimension id */
	int dims[MAX_NC_DIMS];
	int *idlist;
	long n = 0;
	int i = 0;
	int b;

	/* Set netCDF library error handling */
	ncopts = NC_VERBOSE | NC_FATAL;

	if (verbose > 1)
		fprintf(stderr, "Entering readBMRatioInfo\n");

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


	/* Find and count tracer variables */
	dims[0] = t_id;
	dims[1] = b_id;
	dims[2] = z_id;
	idlist = i_alloc1d(nvars);

	n = ncvarfind(fid, 2, dims, "bmtype", "ratio", idlist);
	if (n < 1)
		warn("readBMRatioInfo: No ratio variables\n");
	if (verbose > 1)
		fprintf(stderr, "readBMRatioInfo: %ld ratio variables\n", n);

	/* Allocate space for epi info */
	if ((bm->ratioinfo = (RatioInfo *) malloc(n * sizeof(RatioInfo))) == NULL)
		quit("readBMRatioInfo: Can't allocate memory for info\n");

	/* Clear tracer info */
	memset(bm->ratioinfo, 0, n * sizeof(RatioInfo));

	/* Loop over the epi variables to read info */
	for (i = 0; i < n; i++) {
		nc_type dt;
		int nd;
		int d[3];
		int na;
		int len;

		/* Ratio number (must be equal to i) */
		bm->ratioinfo[i].n = i;
		/* Ratio name */
		ncvarinq(fid, idlist[i], bm->ratioinfo[i].name, &dt, &nd, d, &na);
		/* Ratio attributes */

		/* Units */
		ncattget(fid, idlist[i], "units", bm->ratioinfo[i].units);

		/* Long name */
		ncattget(fid, idlist[i], "long_name", bm->ratioinfo[i].long_name);

		/* Data type */
		ncattinq(fid, ncvarid(fid, bm->ratioinfo[i].name), "dtype", &dt, &len);
		if (nctypelen(dt) != sizeof(bm->ratioinfo[i].dtype))
			quit("readBMRatioInfo: dtype attribute wrong type (%s)\n", bm->einfo[i].name);
		ncattget(fid, idlist[i], "dtype", &bm->ratioinfo[i].dtype);

		/* Sum type */
		ncattinq(fid, ncvarid(fid, bm->ratioinfo[i].name), "sumtype", &dt, &len);
		if (nctypelen(dt) != sizeof(bm->ratioinfo[i].sumtype))
			quit("readBMRatioInfo: sumtype attribute wrong type (%s)\n", bm->ratioinfo[i].name);
		ncattget(fid, idlist[i], "sumtype", &bm->ratioinfo[i].sumtype);

		bm->ratioinfo[i].flagid = 1;

		if (verbose > 1)
			fprintf(stderr, "readBMRatioInfo: %s info read\n", bm->ratioinfo[i].name);
	}

	/* Store number of tracers */
	bm->nratio = n;
	for (b = 0; b < bm->nbox; b++) {
		bm->boxes[b].ratio = bm->ratio[b];
	}


	/* Store number of ratios */
	bm->nratio = n;

	fprintf(stderr, "Read in %d ratio variables\n", bm->nratio);

	/* Free ratio variable id array */
	i_free1d(idlist);
}

/**** Free any memory allocated during a readBMRatioInfo call.
 ****/
void freeBMRatioInfo(MSEBoxModel *bm) {
	free(bm->ratioinfo);
}



/*********//**
 Routine to write tracer info to general data file
 ***********/
void writeBMRatioInfo(int fid, MSEBoxModel *bm, int dtype) {
	int i = 0;
	nc_type dt;
	int dim[3];
	int vid;
	doubleINPUT value;

	/* set netCDF data type */
	dt = NC_DOUBLE;

	/* Get dimension ids */
	dim[0] = ncdimid(fid, "t");
	dim[1] = ncdimid(fid, "b");
	dim[2] = ncdimid(fid, "z");

	/* Loop over the tracers */
	for (i = 0; i < bm->nratio; i++) {
		/* Check to see which output stream being dealt with */
		if (dtype == bm->ratioinfo[i].dtype && bm->ratioinfo[i].flagid) {

			/* Define the variable */
			if (verbose > 1)
				printf("bm->ratioinfo[%d].name = %s\n", i, bm->ratioinfo[i].name);

			vid = ncvardef(fid, bm->ratioinfo[i].name, dt, 3, dim);

			/* Set the attributes */
			ncattput(fid, vid, "bmtype", NC_CHAR, (int) strlen("ratio") + 1, "ratio");
			ncattput(fid, vid, "units", NC_CHAR, (int) strlen(bm->ratioinfo[i].units) + 1, bm->ratioinfo[i].units);
			ncattput(fid, vid, "long_name", NC_CHAR, (int) strlen(bm->ratioinfo[i].long_name) + 1, bm->ratioinfo[i].long_name);
			ncattput(fid, vid, "dtype", NC_LONG, 1, &bm->ratioinfo[i].dtype);
			ncattput(fid, vid, "sumtype", NC_LONG, 1, &bm->ratioinfo[i].sumtype);

			if (verbose > 1)
				fprintf(stderr, "writeBMRatioInfo: %s info written\n", bm->ratioinfo[i].name);

		}
	}
}

/*******************************************************************//**
 Routine to read the tracer data from a netCDF file. This routine
 assumes that the tracer information in the MSEBoxModel is valid and
 corresponds with the netCDF file. Minimal checking for consistency
 is done here.
 *********************************************************************/
void readBMRatioData(int fid, int dump, MSEBoxModel *bm) {
	int i, sp, found_partial_match = 0, this_sp;
	doubleINPUT **val;
	long int start[3];
	long int count[3];
	long n = 0;
	char *pdest;
	char *pdestsp;
	char denstr[] = "_Nums";


	/* Set netCDF library error handling */
	ncopts = NC_VERBOSE | NC_FATAL;

	/* Check that requested dump exists in file */
	ncdiminq(fid, ncdimid(fid, "t"), NULL, &n);
	if (dump >= n)
		quit("readBMRatioData: dump %d not in file (%ld records)\n", dump, n);

	/* Allocate temporary storage for one tracer */
	val = (doubleINPUT **) alloc2dInput(bm->wcnz + bm->sednz, bm->nbox);

	/* Set indices for reading tracers */
	start[0] = dump;
	start[1] = 0;
	start[2] = 0;
	count[0] = 1;
	count[1] = bm->nbox;
	count[2] = bm->wcnz + bm->sednz;

	/* Loop over each tracer */
	for (i = 0; i < bm->nratio; i++) {
		int b;
		int k;

		/* Read data */
		ncvarread(fid, bm->ratioinfo[i].name, sizeof(doubleINPUT), start, count, val[0]);
		checkNetCDFData2D("readBMRatioData", bm->ratioinfo[i].name, val,  bm->nbox, bm->wcnz);

		/* Check that we actually have some data */
		for (b = 0; b < bm->nbox; b++) {
			for (k = 0; k < bm->wcnz; k++) {
				if(NC_FILL_DOUBLE == val[b][k]){
					fprintf(stderr, "\n\nERROR: readBMRatioData - Undefined data for tracer %s in box %d, layer %d in your initial conditions file.\n\n",
							bm->tinfo[i].name, b, k);
					fprintf(stderr, "Please make sure all variables in your initial conditions file either have a fill value or have defined data values\n");
					quit("");
				}
			}
		}


		/* Move water column data to model storage */
		for (b = 0; b < bm->nbox; b++) {
			for (k = 0; k < bm->wcnz; k++) {
				bm->ratio[b][k][i] = (double) val[b][k];
				if (!(_finite(bm->wctr[b][k][i]))) {
					quit("readBMRatioData - box: %d, layer: %d %s (%d) localpool set to: %e.\n", b, k, bm->ratioinfo[i].name, i, bm->ratio[b][k][i]);
				}
			}
		}

		/* Move sediment data to model storage */
		bm->supplied_stress = 0;
		for (b = 0; b < bm->nbox; b++) {
			for (k = 0; k < bm->sednz; k++)
				bm->sedtr[b][k][i] = (double) val[b][k + bm->wcnz];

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
	free2dInput((doubleINPUT **) val);
	//free2d((double **)val);

}

/*******************************************************************//**
 Routine to write the tracer data to a netCDF file. This routine
 assumes that the tracer information in the MSEBoxModel is valid and
 corresponds with the netCDF file. Minimal checking for consistency
 is done here. Does check to see if going to correct output file, depending
 on whether fisheries or general data type.
 *********************************************************************/
void writeBMRatioData(int fid, int dump, MSEBoxModel *bm, int dtype) {
	int i = 0;
	doubleINPUT **val;
	long start[3];
	long count[3];
	int n = 0;

	if (verbose > 0)
		fprintf(stderr, "Entering writeBMTracerData\n");

	/* Set netCDF library error handling */
	ncopts = NC_VERBOSE | NC_FATAL;

	/* Allocate temporary storage for one tracer */
	val = (doubleINPUT **) alloc2dInput(bm->wcnz + bm->sednz, bm->nbox);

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
		if (dtype == bm->tinfo[i].dtype && bm->tinfo[i].flagid && bm->tinfo[i].isUsed) {
			/* Get netCDF variable id */
			vid = ncvarid(fid, bm->tinfo[i].name);

			/* Check double compatibility */
			if ((n = ncvarsize(fid, vid)) != sizeof(doubleINPUT))
				quit("writeBMTracerData: %s has %d bytes per value in file, code compiled with %d\n", bm->tinfo[i].name, n, sizeof(doubleINPUT));

			/* Get water column data from model storage */
			for (b = 0; b < bm->nbox; b++) {
				kdiff = bm->wcnz - bm->boxes[b].nz;
				for (k = 0; k < bm->wcnz; k++) {
					if (k < kdiff)
						val[b][k] = 0.0;
					else
						val[b][k] = (double)(bm->wctr[b][k - kdiff][i]);
				}
			}

			/* Get sediment data from model storage */
			for (b = 0; b < bm->nbox; b++)
				for (k = 0; k < bm->sednz; k++)
					val[b][k + bm->wcnz] = (double)bm->sedtr[b][k][i];

			/* Write data */
			ncvarput(fid, vid, start, count, val[0]);
		}
	}

	/* Free temporary storage */
	free2dInput((doubleINPUT **) val);

}
