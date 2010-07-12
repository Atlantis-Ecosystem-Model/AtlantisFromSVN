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

				 10-05-2010 Bec Gorton
				 Added code to read in a setup a new linear mortality time series.

 ******************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <sjwlib.h>
#include "atmanage.h"
#include <hash.h>
#include <regex.h>
#include <regExUtil.h>
#include <atlantisutil.h>

static void readEcologyTimeSeries(MSEBoxModel *bm, char *key, TimeSeries **ts,
		char *t_units, void(*err)(char *format, ...)) {
	FILE *fp;
	char buf[BMSLEN];

	/* Open the file */
	if ((fp = fopen(bm->forceIfname, "r")) == NULL)
		quit("readEcologyTimeSeries: Can't open %s\n", bm->forceIfname);

	/** Get recruitment time series **/
	/* Find time series name in parameter file */
	set_keyprm_errfn(err);
	if (!readkeyprm_s(fp, key, buf)) {
		fclose(fp);
		return;
	}

	if (verbose)
		fprintf(stderr, "readEcologyTimeSeries: reading from %s\n", key);

	/* Allocate space for time series */
	if (*ts == NULL && (*ts = (TimeSeries *) malloc(sizeof(TimeSeries)))
			== NULL)
		quit(
				"readEcologyTimeSeries: Can't allocate memory for %s time series\n",
				key);

	/* Read recruitment series data */
	tsRead(buf, *ts);

	/* Check data time units */
	printf("comparing units %s with %s\n", t_units, (*ts)->t_units);

	if (strcmp(t_units, (*ts)->t_units) != 0)
		tsNewTimeUnits(*ts, t_units);

	/* Close the file */
	fclose(fp);

	return;
}
/**************************************************************************//**
 *	\brief Reads a list of time series of recruitment forcing from an ascii file.
 *
 *	@param bm Pointer to box model
 *	@param key Pointer to name of series to read
 *	@param ts Pointer to array of TimeSeries structures to populate - not yet allocated.
 *	@param t_units Pointer to time units used by the hydrological model
 *	@param err Pointer to the error function to be called if there is an error.
 *****************************************************************************/
void readRecruitTimeSeries(MSEBoxModel *bm, char *key, TimeSeries **ts,
		char *t_units, void(*err)(char *format, ...)) {

	FILE *fp;
	char buf[BMSLEN];

	/* Open the file */
	if ((fp = fopen(bm->forceIfname, "r")) == NULL)
		quit("readRecruitTimeSeries: Can't open %s\n", bm->forceIfname);

	/** Get recruitment time series **/
	/* Find time series name in parameter file */
	set_keyprm_errfn(err);
	if (!readkeyprm_s(fp, key, buf)) {
		fclose(fp);
		return;
	}

	if (verbose)
		fprintf(stderr, "readRecruitTimeSeries: reading from %s\n", key);

	/* Allocate space for time series */
	if (*ts == NULL && (*ts = (TimeSeries *) malloc(sizeof(TimeSeries)))
			== NULL)
		quit(
				"readRecruitTimeSeries: Can't allocate memory for %s time series\n",
				key);

	/* Read recruitment series data */
	tsRead(buf, *ts);

	/* Check data time units */
	if (strcmp(t_units, (*ts)->t_units) != 0)
		tsNewTimeUnits(*ts, t_units);

	/* Close the file */
	fclose(fp);

	return;
}

/**************************************************************************//**
 *
 *	\brief Read recruitment environment forcing time series
 *
 *****************************************************************************/
void readEnviroForcing(MSEBoxModel *bm, char *key, TimeSeries **ts,
		char *t_units, void(*err)(char *format, ...)) {
	FILE *fp;
	char buf[BMSLEN];

	/* Open the file */
	if ((fp = fopen(bm->forceIfname, "r")) == NULL)
		quit("readEnviroForcing: Can't open %s\n", bm->forceIfname);

	/* Find time series name in parameter file */
	set_keyprm_errfn(err);
	if (!readkeyprm_s(fp, key, buf)) {
		/* Close the file */
		fclose(fp);
		return;
	}

	if (verbose)
		fprintf(stderr, "EnviroForcing: reading from %s\n", key);

	/* Allocate space for time series */
	if (*ts == NULL && (*ts = (TimeSeries *) malloc(sizeof(TimeSeries)))
			== NULL)
		quit("readEnviroForcing: Can't allocate memory for %s time series\n",
				key);

	/* Read forcing data */
	tsRead(buf, *ts);

	/* Check data time units */
	if (strcmp(t_units, (*ts)->t_units) != 0)
		tsNewTimeUnits(*ts, t_units);

	/* Close the file */
	fclose(fp);
}

/**************************************************************************//**
 *	\brief Reads a list of time series of linear mortality scaling forcing from an ascii file.
 *
 *	@param bm Pointer to box model
 *	@param key Pointer to name of series to read
 *	@param ts Pointer to array of TimeSeries structures to populate - not yet allocated.
 *	@param t_units Pointer to time units used by the hydrological model
 *	@param err Pointer to the error function to be called if there is an error.
 *****************************************************************************/
void readLinearMortalityTimeSeries(MSEBoxModel *bm, char *key, TimeSeries **ts,
		char *t_units, void(*err)(char *format, ...)) {

	printf("Reading in linear mortality time series forcing file with units %s\n", t_units);
	if (verbose > 1)
		fprintf(bm->logFile,
				"Reading in linear mortality time series forcing file\n");
	readEcologyTimeSeries(bm, key, ts, t_units, err);
}


/**
 * \brief Setup the links between the variables defined in the linear mortality time series file
 * and each of the functional groups. The resulting indices are stored in the bm->Sp_prms array.
 */
void Setup_Linear_Mortality_Indicies(MSEBoxModel *bm) {
	int b, sp;
	char str[50];

	for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
		/* By default values are set to -1 so we can easily determine it values are not in the ts file */
		bm->SP_prms[sp][jmL_scale_id] = -1;
		bm->SP_prms[sp][mL_scale_id] = -1;
	}
	if(bm->tslinearMort != NULL){
		/* Set up the indexing on the names in the forcing file */
		for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
			if (FunctGroupArray[sp].groupType == AGE_STRUCTURED
					|| FunctGroupArray[sp].groupType == AGE_STRUCTURED_BIOMASS) {

				sprintf(str, "juv_%s", bm->spNAME[sp]);
				for (b = 0; b < bm->tslinearMort->nv; b++) {
					if (strcmp(str, bm->tslinearMort->varname[b]) == 0){
						bm->SP_prms[sp][jmL_scale_id] = b;
						//fprintf(bm->logFile, "bm->SP_prms[%s][mL_scale_id] = %d\n",bm->spNAME[sp], (int)bm->SP_prms[sp][mL_scale_id]);
					}
				}

				sprintf(str, "adult_%s", bm->spNAME[sp]);
				for (b = 0; b < bm->tslinearMort->nv; b++) {
					if (strcmp(str, bm->tslinearMort->varname[b]) == 0){
						bm->SP_prms[sp][mL_scale_id] = b;
						//fprintf(bm->logFile, "%s - bm->SP_prms[sp][mL_scale_id] = %d\n",str, (int)bm->SP_prms[sp][mL_scale_id]);
					}
				}
			} else {
				/* Biomass pool so don't worry about adult and juv values */

				for (b = 0; b < bm->tslinearMort->nv; b++) {
					if (strcmp(bm->spNAME[sp], bm->tslinearMort->varname[b]) == 0){
						bm->SP_prms[sp][mL_scale_id] = b;
						//fprintf(bm->logFile, "Biomass pool - bm->SP_prms[%s][mL_scale_id] = %d\n", bm->spNAME[sp], (int)bm->SP_prms[sp][mL_scale_id]);
					}
				}
			}
		}
	}
}


/**************************************************************************//**
 *	\brief Reads a list of time series of size (sn and rn) scaling forcing from an ascii file.
 *
 *	@param bm Pointer to box model
 *	@param key Pointer to name of series to read
 *	@param ts Pointer to array of TimeSeries structures to populate - not yet allocated.
 *	@param t_units Pointer to time units used by the hydrological model
 *	@param err Pointer to the error function to be called if there is an error.
 *****************************************************************************/
void readSizeChangeTimeSeries(MSEBoxModel *bm, char *key, TimeSeries **ts,
		char *t_units, void(*err)(char *format, ...)) {

	printf("Reading in size change time series forcing file with units %s\n", t_units);
	if (verbose > 1)
		fprintf(bm->logFile,
				"Reading in szie change time series forcing file\n");
	readEcologyTimeSeries(bm, key, ts, t_units, err);
}

/**
 * \brief Setup the links between the variables defined in the size change time series file
 * and each of the functional groups. The resulting indices are stored in the bm->Sp_prms array.
 */
void Setup_Size_Change_Indicies(MSEBoxModel *bm) {
	int b, sp;
	char str[50];

	for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
		/* By default values are set to -1 so we can easily determine it values are not in the ts file */
		bm->SP_prms[sp][size_scale_id] = -1;
	}
	if(bm->tsSizeChange != NULL){
		/* Set up the indexing on the names in the forcing file */
		for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
			if (FunctGroupArray[sp].isVertebrate == TRUE) {

				sprintf(str, "%s_0", bm->spNAME[sp]);
				for (b = 0; b < bm->tsSizeChange->nv; b++) {
					if (strcmp(str, bm->tsSizeChange->varname[b]) == 0){
						bm->SP_prms[sp][size_scale_id] = b;
						fprintf(bm->logFile, "bm->SP_prms[%s][size_scale_id] = %d\n",bm->spNAME[sp], (int)bm->SP_prms[sp][size_scale_id]);
					}
				}

			}
		}
	}
}
