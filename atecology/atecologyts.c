/**************************************************************************//**
\file
\brief Routines dealing with point sources/sinks for use by numerical models
\ingroup atecology

    File:           pointsourcesink.c

    Created:        Sat Dec 30 12:02:20 EST 1995

    Author:         Stephen Walker
                    CSIRO Division of Oceanography

    Purpose:        Routines dealing with point sources/sinks for use by numerical models

    Arguments:      See routines below

    Returns:        See below

    Revisions:      28/9/2005 Created using pointsourcesink.c

******************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <sjwlib.h>
#include "atmanage.h"

/**************************************************************************//**
 *	\brief Reads a list of time series of recruitment forcing from an ascii file.
 *
 *	@param bm Pointer to box model
 *	@param key Pointer to name of series to read
 *	@param ts Pointer to array of TimeSeries structures to populate - not yet allocated.
 *	@param t_units Pointer to time units used by the hydrological model
 *	@param err Pointer to the error function to be called if there is an error.
 *****************************************************************************/
void readRecruitTimeSeries(MSEBoxModel *bm, char *key, TimeSeries **ts, char *t_units, void (*err)(char *format, ...))
{
    FILE *fp;
	char buf[BMSLEN];

	/* Open the file */
    if( (fp=fopen(bm->forceIfname,"r")) == NULL )
        quit("readRecruitTimeSeries: Can't open %s\n",bm->forceIfname);

	/** Get recruitment time series **/
    /* Find time series name in parameter file */
    set_keyprm_errfn(err);
    if( !readkeyprm_s(fp,key,buf) ){
    	fclose(fp);
		return;
    }

    if( verbose )
		fprintf(stderr,"readRecruitTimeSeries: reading from %s\n",key);

   /* Allocate space for time series */
    if( *ts == NULL && (*ts=(TimeSeries *)malloc(sizeof(TimeSeries))) == NULL )
		quit("readRecruitTimeSeries: Can't allocate memory for %s time series\n",key);

    /* Read recruitment series data */
    tsRead(buf,*ts);

	/* Check data time units */
    if( strcmp(t_units,(*ts)->t_units) != 0 )
	tsNewTimeUnits(*ts,t_units);

    /* Close the file */
    fclose(fp);

	return;
}

/**************************************************************************//**
 *
 *	\brief Read recruitment environment forcing time series
 *
 *****************************************************************************/
void readEnviroForcing(MSEBoxModel *bm, char *key, TimeSeries **ts, char *t_units, void (*err)(char *format, ...))
{
    FILE *fp;
    char buf[BMSLEN];

    /* Open the file */
	 if( (fp=fopen(bm->forceIfname,"r")) == NULL )
		quit("readEnviroForcing: Can't open %s\n",bm->forceIfname);

    /* Find time series name in parameter file */
    set_keyprm_errfn(err);
    if( !readkeyprm_s(fp,key,buf) ){
    	/* Close the file */
    	fclose(fp);
    	return;
    }

    if( verbose )
	fprintf(stderr,"EnviroForcing: reading from %s\n",key);

   /* Allocate space for time series */
    if( *ts == NULL && (*ts=(TimeSeries *)malloc(sizeof(TimeSeries))) == NULL )
    	quit("readEnviroForcing: Can't allocate memory for %s time series\n",key);

    /* Read forcing data */
    tsRead(buf,*ts);

	/* Check data time units */
    if( strcmp(t_units,(*ts)->t_units) != 0 )
	tsNewTimeUnits(*ts,t_units);

    /* Close the file */
    fclose(fp);
}
