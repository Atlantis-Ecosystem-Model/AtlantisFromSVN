/*********************************************************************

    File:           timeseries.h
    
    Created:        Wed Dec 14 12:14:42 EST 1994
    
    Author:         Stephen Walker
                    CSIRO Division of Oceanography
    
    Purpose:        Include file for routines which deal with
		    time series data.
    
    Revisions:      11/06/97 JRW
		    Support for polar grids added.

		    06/08/97 JRW
		    Timeseries is now a convenience facility for
		    Datafile.

    $Id$

*********************************************************************/

#ifndef _TIMESERIES_H
#define _TIMESERIES_H




/* Time series types */
#define        TS_ASCII     0  /* Ascii file */
#define        TS_NC0       1  /* netCDF with 0 spatial dimensions */
#define        TS_NC1       2  /* netCDF with 1 spatial dimension */
#define        TS_NC2       3  /* netCDF with 2 spatial dimensions */
#define        TS_NC3       4  /* netCDF with 3 spatial dimensions */


/* In converting timeseries to datafile, only a subset of the more
 * commonly accessed structure variables have been preserved.
 * this facilitates some backwards compatibility */
typedef struct {
    int	 type;		/* Timeseries type */
    char *name;         /* Time series name */
    long nt;            /* Number of time values */
    int ti;             /* Index of time variable */
    char *t_units;      /* Time units string */
    FPTYPE *t;          /* time values */
    int nv;             /* Number of variables */
    char **varname;     /* Variable names */
    char **varunit;     /* Variable units */
    Datafile *df;	/* Pointer to the data file */
} TimeSeries;


/* Prototypes */
void    tsRead(char *name, TimeSeries *ts);
void    tsSetGeoType(TimeSeries *ts, char *type);
void    tsSetDefaultGeoType(char *type);
FPTYPE  tsEval(TimeSeries *ts, int varid, FPTYPE t);
FPTYPE  tsEvalEx(TimeSeries *ts, int varid, FPTYPE t);
FPTYPE  tsEvalR(TimeSeries *ts, int varid, FPTYPE t, int rwindid);
FPTYPE  tsEvalXY(TimeSeries *ts, int varid, FPTYPE t, FPTYPE x, FPTYPE y);
FPTYPE  tsEvalXYR(TimeSeries *ts, int varid, FPTYPE t, FPTYPE x, FPTYPE y, int rwindid);
FPTYPE  tsEvalXYZ(TimeSeries *ts, int varid, FPTYPE t, FPTYPE x, FPTYPE y, FPTYPE z);
FPTYPE  tsEvalXYZR(TimeSeries *ts, int id, FPTYPE t, FPTYPE x, FPTYPE y, FPTYPE z, int rwindid);
int  tsMultiCheck(int ntsfiles, TimeSeries *tsfiles, char *var,
			FPTYPE tstart, FPTYPE tstop);
FPTYPE  tsMultiEvalXYZ(int ntsfiles, TimeSeries *tsfiles, char *var,
			 FPTYPE t, FPTYPE x, FPTYPE y, FPTYPE z);
int     tsIndex(TimeSeries *ts, char *varname);
void    tsNewTimeUnits(TimeSeries *ts, char *newunits);
void    tsFindTime(TimeSeries *ts, FPTYPE t, int *before, int *after, FPTYPE *frac);
void    tsFree(TimeSeries *ts);
void    tsCheckTimes(TimeSeries *ts);
void    tsPrintInfo(TimeSeries *ts, FILE *fp);
void    ts_ascii_write(FILE *fp, TimeSeries *ts);


#endif /* _TIMESERIES_H */

