/*************************************************************************************

    File:           atfisheriests.c
    
    Created:        Sat Dec 30 12:02:20 EST 1995
    
    Author:         Stephen Walker
                    CSIRO Division of Oceanography
    
    Purpose:        Routines dealing with point sources/sinks
		    for use by numerical models
    
    Arguments:      See routines below

    Returns:        See below
    
    Revisions:      28/9/2005 Created using pointsourcesink.c

****************************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <sjwlib.h>
#include "atmanage.h"

/**************************************************************************************
 Reads a list of time series of catch or effort from an ascii file.
  * The time series are specified as shown below.
  * fishtsnn means ts followed by the integer box number time series is in nn
  * (with the minimum number of digits needed).
  * Here, S is a string (which must not contain whitespace),
  * N is an integer and X, Y, Z and A are floating point
  * numbers.
  * 
  * This routine depends on the existence of a global variable:
  * verbose -   Sets level of messages printed
  * 
\begin{verbatim
# Number of fisheries time series (supposed to be one per box)
nfishts     N

# Parameters for each fisheries time series
# Point source/sink name
fishtsnn.name    S

# Location ( x y )
fishtsnn.location X Y

# Box_location 
fishtsnn.boxid B

# Data - the next line is a time series definition
# as used by my timeseries routines in sjwlib. The example
# below assumes that the data is in an ascii or netCDF file.
fishtsnn.data  filename
\end{verbatim}
  * 
  * Input variables and parameters:
  * name:		Name of ascii file containing list of fisheries time series
  * tsname:		Name of times series (catch or effort) being read
  * t_units:	Time units to be used for time series
  * fishts:		Returned pointer to fisheries time series list
  * nts:		Returned number of fisheries time series
  */
void readFisheriesTimeSeries(char *name, char *tsname, char *t_units, FisheryTimeSeries **ts, int *nts, int *typets)
{
    FILE *fp;
	char keyn[BMSLEN];
    int nnts = 0;
	int typts = 0;
    FisheryTimeSeries *fts = NULL;
    int i;
    
    /* Open the file */
    if( (fp=fopen(name,"r")) == NULL )
        quit("readFisheriesTimeSeries: Can't open %s\n",name);

    /* Print a heading on stderr if verbose enough */
    if( verbose > 1)
		fprintf(stderr, "Reading Fisheries Time Series %s\n",name);

    /* Get the number of time series */
	sprintf(keyn,"n%sts",tsname);
    readkeyprm_i(fp,keyn,&nnts);

	/* Get the type of time series */
	sprintf(keyn, "type%sts",tsname);
    readkeyprm_i(fp,keyn,&typts);
    
    /* Allocate memory for list of time series */
    if( (fts=(FisheryTimeSeries *)malloc(nnts*sizeof(FisheryTimeSeries))) == NULL )
        quit("readFisheriesTimeSeries: Can't allocate memory for fisheries %s time series list\n", tsname);
    
    /* Read each fisheries time series input */
    for(i=0; i<nnts; i++) {
        char key[MAXLINELEN];
		char buf[MAXLINELEN];

		/* Location */
        sprintf(key,"%sts%d.location",tsname,i);
		readkeyprm_s(fp,key,buf);
		if( sscanf(buf,"%lf %lf %d",&fts[i].x,&fts[i].y,&fts[i].b) != 3 )
			quit("Incorrect information specified for %s, need x y box format", key);
		
		/* Data */
        sprintf(key,"%sts%d.data",tsname,i);

		fprintf(stderr, "Loading %s for box %d\n", key, fts[i].b);

		readkeyprm_s(fp,key,buf);
        tsRead(buf,&fts[i].ts);
		if(verbose > 1)
			tsPrintInfo(&fts[i].ts,stderr);

		fprintf(stderr,"Loaded %s\n", fts[i].ts.df->name);

		/* Check data time units */
		if( strcmp(fts[i].ts.t_units,t_units) != 0 ) {
			if( verbose > 1) {
			  fprintf(stderr,"Converting %s time series time units\n",tsname);
			  fprintf(stderr,"    Was %s\n",fts[i].ts.t_units);
			  fprintf(stderr,"    Now %s\n",t_units);
			}
			tsNewTimeUnits(&fts[i].ts,t_units);
		}
	}

    /* Close the file */
    fclose(fp);
    
    /* Store pointer to list of point source/sinks */
    *ts = fts;
    *nts = nnts;
	*typets = typts;

	return;
}


/******************************************************************************************
Routine to recalculate CatchTS_agedistrib and DiscardTS_agedistrib when age classes are
exhausted or reintroduced.

Essentially compact the distribution onto top most age class with any individuals left.
Reset discarding of this top age class to be fished to that of more preferable age class
under original distribution (to reflect changing size preferences).  
******************************************************************************************/
void Recalc_TsDistrib(MSEBoxModel *bm, double **sptotden, int sp, int decdis, FILE *llogfp)
{
	int ij, ncum;
	int fishery_id = 0;
	double cumtot, sumtotc, sumtotd;

	sumtotc = 0;
	sumtotd = 0;
	/* Contracting the distribution - so use current distribution and squeeze it top down */
	if(decdis){
		cumtot = 0;
		ncum = 0;
		for(ij=bm->K_num_cohorts-1; ij>=0; ij--){
			if((bm->which_check == sp) && (bm->debug == debug_fishing)){
				fprintf(llogfp, "Time: %e, %s-%d startcatchTS: %e ",
					bm->dayt, bm->spNAME[sp], ij, bm->CatchTS_agedistrib[fishery_id][sp][ij]);
			}

			if(sptotden[sp][ij] < (bm->min_dens * bm->nbox * 2)){
				cumtot += bm->CatchTS_agedistrib[fishery_id][sp][ij];
				bm->CatchTS_agedistrib[fishery_id][sp][ij] = 0;
				ncum++;
				bm->pSPcheck[sp][ij] = 1;
			} else {
				bm->CatchTS_agedistrib[fishery_id][sp][ij] += cumtot;
				bm->DiscardTS_agedistrib[fishery_id][sp][ij] = bm->DiscardTS_agedistribOrig[fishery_id][sp][ij+ncum];
				cumtot = 0;
				bm->pSPcheck[sp][ij] = 0;
			}

			sumtotc += bm->CatchTS_agedistrib[fishery_id][sp][ij];
			sumtotd += bm->DiscardTS_agedistrib[fishery_id][sp][ij];

			if((bm->which_check == sp) && (bm->debug == debug_fishing)){
				fprintf(llogfp, "contracts to: %e (sumtotc: %e)\n", bm->CatchTS_agedistrib[fishery_id][sp][ij], sumtotc);
			}
		}
	} else {
	/* Expanding the distribution - so use original distribution and squeeze it top down in case
		some ages still depleted 
	*/
		cumtot = 0;
		ncum = 0;
		for(ij=bm->K_num_cohorts-1; ij>=0; ij--){
			if((bm->which_check == sp) && (bm->debug == debug_fishing)){
				fprintf(llogfp, "Time: %e, %s-%d startcatchTS: %e ",
					bm->dayt, bm->spNAME[sp], ij, bm->CatchTS_agedistrib[fishery_id][sp][ij]);
			}

			if(sptotden[sp][ij] < (bm->min_dens * bm->nbox * 2)){
				cumtot += bm->CatchTS_agedistribOrig[fishery_id][sp][ij];
				bm->CatchTS_agedistrib[fishery_id][sp][ij] = 0;
				ncum++;
				bm->pSPcheck[sp][ij] = 1;
			} else {
				bm->CatchTS_agedistrib[fishery_id][sp][ij] += bm->CatchTS_agedistribOrig[fishery_id][sp][ij] + cumtot;
				bm->DiscardTS_agedistrib[fishery_id][sp][ij] = bm->DiscardTS_agedistribOrig[fishery_id][sp][ij+ncum];
				cumtot = 0;
				bm->pSPcheck[sp][ij] = 0;
			}

			sumtotc += bm->CatchTS_agedistrib[fishery_id][sp][ij];
			sumtotd += bm->DiscardTS_agedistrib[fishery_id][sp][ij];

			if((bm->which_check == sp) && (bm->debug == debug_fishing)){
				fprintf(llogfp, "expands to: %e (sumtotc: %e)\n", bm->CatchTS_agedistrib[fishery_id][sp][ij], sumtotc);
			}
		}
	}

	/* Normalise resulting distributions */
	for(ij=0; ij<bm->K_num_cohorts; ij++){
		bm->CatchTS_agedistrib[fishery_id][sp][ij] /= (sumtotc + small);
		bm->DiscardTS_agedistrib[fishery_id][sp][ij] /= (sumtotd + small);

		if((bm->which_check == sp) && (bm->debug == debug_fishing)){
			fprintf(llogfp,"Time: %e, %s-%d new_catchTSdistrib: %e\n", 
				bm->dayt, bm->spNAME[sp], ij, bm->CatchTS_agedistrib[fishery_id][sp][ij]);
		}
	}

	/* Assign to all other fisheries - FIX - if ever get fishery specific patterns
	   then make above loop per fishery not one size fits all 
	*/
	for(fishery_id=1; fishery_id<bm->K_num_fisheries; fishery_id++){
		for(ij=0; ij<bm->K_num_cohorts; ij++){
			bm->CatchTS_agedistrib[fishery_id][sp][ij] = bm->CatchTS_agedistrib[0][sp][ij];
			bm->DiscardTS_agedistrib[fishery_id][sp][ij] = bm->DiscardTS_agedistrib[0][sp][ij];
		}
	}		

	return;
}