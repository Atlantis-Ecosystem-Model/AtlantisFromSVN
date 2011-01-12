/**
 \file
 \brief Routines dealing with point sources/sinks for use by numerical models
 \ingroup atEcology

 File:           pointsourcesink.c

 Created:        Sat Dec 30 12:02:20 EST 1995

 Author:         Stephen Walker
 CSIRO Division of Oceanography

 Purpose:        Routines dealing with point sources/sinks for use by numerical models

 Arguments:      See routines below

 Returns:        See below

 Revisions:      28/9/2005 Created using pointsourcesink.c

 Changes:

 10-05-2010 Bec Gorton
 Added code to read in a setup a new linear mortality time series.


 **/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <sjwlib.h>
#include "atecology.h"

static void Read_Ecology_Time_Series(MSEBoxModel *bm, char *key, TimeSeries **ts, char *t_units, void(*err)(char *format, ...)) {
	FILE *fp;
	char buf[BMSLEN];

	/* Open the file */
	if ((fp = fopen(bm->forceIfname, "r")) == NULL)
		quit("Read_Ecology_Time_Series: Can't open %s\n", bm->forceIfname);

	/** Get recruitment time series **/
	/* Find time series name in parameter file */
	set_keyprm_errfn(err);
	if (!readkeyprm_s(fp, key, buf)) {
		fclose(fp);
		return;
	}

	if (verbose)
		fprintf(stderr, "Read_Ecology_Time_Series: reading from %s\n", key);

	/* Allocate space for time series */
	if (*ts == NULL && (*ts = (TimeSeries *) malloc(sizeof(TimeSeries))) == NULL)
		quit("Read_Ecology_Time_Series: Can't allocate memory for %s time series\n", key);

	/* Read recruitment series data */
	tsRead(buf, *ts);

	printf("comparing units %s with %s\n", t_units, (*ts)->t_units);

	/* Check data time units */
	if (strcmp(t_units, (*ts)->t_units) != 0)
		tsNewTimeUnits(*ts, t_units);

	/* Close the file */
	fclose(fp);

	return;
}

/**
 *	\brief Reads a list of time series of recruitment forcing from an ascii file.
 *
 *	@param bm Pointer to box model
 *	@param key Pointer to name of series to read
 *	@param ts Pointer to array of TimeSeries structures to populate - not yet allocated.
 *	@param t_units Pointer to time units used by the hydrological model
 *	@param err Pointer to the error function to be called if there is an error.
 */
void Ecology_Read_Recruit_TS(MSEBoxModel *bm, char *key, TimeSeries **ts, char *t_units, void(*err)(char *format, ...)) {
	FILE *fp;
	char buf[BMSLEN];

	/* Open the file */
	if ((fp = fopen(bm->forceIfname, "r")) == NULL)
		quit("Ecology_Read_Recruit_TS: Can't open %s\n", bm->forceIfname);

	/** Get recruitment time series **/
	/* Find time series name in parameter file */
	set_keyprm_errfn(err);
	if (!readkeyprm_s(fp, key, buf)) {
		fclose(fp);
		return;
	}

	if (verbose)
		fprintf(stderr, "Ecology_Read_Recruit_TS: reading from %s\n", key);

	/* Allocate space for time series */
	if (*ts == NULL && (*ts = (TimeSeries *) malloc(sizeof(TimeSeries))) == NULL)
		quit("Ecology_Read_Recruit_TS: Can't allocate memory for %s time series\n", key);

	/* Read recruitment series data */
	tsRead(buf, *ts);

	/* Check data time units */
	if (strcmp(t_units, (*ts)->t_units) != 0)
		tsNewTimeUnits(*ts, t_units);

	/* Close the file */
	fclose(fp);

	return;
}

/**
 *
 *	\brief Read recruitment environment forcing time series
 *
 */
void Ecology_Read_Enviro_Forcing(MSEBoxModel *bm, char *key, TimeSeries **ts, char *t_units, void(*err)(char *format, ...)) {
	FILE *fp;
	char buf[BMSLEN];

	/* Open the file */
	if ((fp = fopen(bm->forceIfname, "r")) == NULL)
		quit("Ecology_Read_Enviro_Forcing: Can't open %s\n", bm->forceIfname);

	/* Find time series name in parameter file */
	set_keyprm_errfn(err);
	if (!readkeyprm_s(fp, key, buf)) {
		/* Close the file */
		fclose(fp);
		return;
	}

	if (verbose)
		fprintf(stderr, "Ecology_Read_Enviro_Forcing: reading from %s\n", key);

	/* Allocate space for time series */
	if (*ts == NULL && (*ts = (TimeSeries *) malloc(sizeof(TimeSeries))) == NULL)
		quit("Ecology_Read_Enviro_Forcing: Can't allocate memory for %s time series\n", key);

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
void Ecology_Read_LinearMortality_TS(MSEBoxModel *bm, char *key, TimeSeries **ts, char *t_units, void(*err)(char *format, ...)) {

	if (verbose > 1)
		fprintf(bm->logFile, "Reading in linear mortality time series forcing file\n");
	Read_Ecology_Time_Series(bm, key, ts, t_units, err);
}

/**
 * \brief Setup the links between the variables defined in the linear mortality time series file
 * and each of the functional groups. The resulting indices are stored in the bm->Sp_prms array.
 */
void Setup_Linear_Mortality_Indicies(MSEBoxModel *bm) {
	int b, sp;
	char str[50];

	for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
		if (FunctGroupArray[sp].groupType == AGE_STRUCTURED || FunctGroupArray[sp].groupType == AGE_STRUCTURED_BIOMASS) {

			FunctGroupArray[sp].cohortSpeciesParams[juv_id][mL_scale_id] = -1;
			FunctGroupArray[sp].cohortSpeciesParams[adult_id][mL_scale_id] = -1;
		} else {
			FunctGroupArray[sp].cohortSpeciesParams[0][mL_scale_id] = -1;
		}
	}
	if (bm->tslinearMort != NULL) {
		/* Set up the indexing on the names in the forcing file */
		for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
			if (FunctGroupArray[sp].groupType == AGE_STRUCTURED || FunctGroupArray[sp].groupType == AGE_STRUCTURED_BIOMASS) {

				sprintf(str, "juv_%s", FunctGroupArray[sp].groupCode);
				for (b = 0; b < bm->tslinearMort->nv; b++) {
					if (strcmp(str, bm->tslinearMort->varname[b]) == 0) {
						FunctGroupArray[sp].cohortSpeciesParams[juv_id][mL_scale_id] = b;
						//fprintf(bm->logFile, "%s - bm->SP_prms[%d][jmL_scale_id] = %d\n",str, sp, (int)FunctGroupArray[sp].cohortSpeciesParams[juv_id][mL_scale_id]);
					}
				}

				sprintf(str, "adult_%s", FunctGroupArray[sp].groupCode);
				for (b = 0; b < bm->tslinearMort->nv; b++) {
					if (strcmp(str, bm->tslinearMort->varname[b]) == 0) {
						FunctGroupArray[sp].cohortSpeciesParams[adult_id][mL_scale_id] = b;
						//fprintf(bm->logFile, "%s - bm->SP_prms[%d][mL_scale_id] = %d\n",str, sp, (int)FunctGroupArray[sp].cohortSpeciesParams[adult_id][mL_scale_id]);
					}
				}

			} else {
				/* Biomass pool so don't worry about adult and juv values */

				for (b = 0; b < bm->tslinearMort->nv; b++) {
					if (strcmp(FunctGroupArray[sp].groupCode, bm->tslinearMort->varname[b]) == 0) {
						FunctGroupArray[sp].cohortSpeciesParams[adult_id][mL_scale_id] = b;
						//fprintf(bm->logFile, "Biomass pool %s- bm->SP_prms[sp][mL_scale_id] = %d\n", FunctGroupArray[sp].groupCode, (int)FunctGroupArray[sp].cohortSpeciesParams[adult_id][mL_scale_id]);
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
void Ecology_Read_Size_Change_TS(MSEBoxModel *bm, char *key, TimeSeries **ts, char *t_units, void(*err)(char *format, ...)) {

	printf("Reading in size change time series forcing file with units %s\n", t_units);
	if (verbose > 1)
		fprintf(bm->logFile, "Reading in size change time series forcing file\n");
	Read_Ecology_Time_Series(bm, key, ts, t_units, err);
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
		FunctGroupArray[sp].speciesParams[size_scale_id] = -1;
	}
	if (bm->tsSizeChange != NULL) {
		/* Set up the indexing on the names in the forcing file */
		for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
			if (FunctGroupArray[sp].isVertebrate == TRUE) {

				sprintf(str, "%s_0", FunctGroupArray[sp].groupCode);
				for (b = 0; b < bm->tsSizeChange->nv; b++) {
					if (strcmp(str, bm->tsSizeChange->varname[b]) == 0) {
						FunctGroupArray[sp].speciesParams[size_scale_id] = b;
						fprintf(bm->logFile, "bm->SP_prms[%s][size_scale_id] = %d\n", FunctGroupArray[sp].groupCode,
								(int) FunctGroupArray[sp].speciesParams[size_scale_id]);
					}
				}

			}
		}
	}
}
