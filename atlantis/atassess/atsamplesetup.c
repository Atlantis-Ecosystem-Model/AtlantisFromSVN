/**********************************************************************

    File:       atsamplesetup.c
	
	Author:	    Beth Fulton
	
	date:	    26/8/2004

	comments:   Initialises assessment model arrays and reads-in assessment 
			    parameters

    revisions:  26/8/2004 Created from initialisation parts of sesample.c 

				11/9/2004 Removed arrays used in Ecopath calculations
				(no longer required)

				18/9/2004 Added creation of the stock assessment arrays

				7/10/2004 Added arrays and strong vectors additional bioloigcal groups
				(PWN, BFF, BML, FBP, FDE, FDF, FVB, SHR, SSK, REP, SP, WDG). Also
				added the spInvName vector.

				22/10/2004 Replaced K_num_tot with K_num_tot_assess

				19/1/2005 Added Microphytobenthos

*************************************************************************/

#include <stdarg.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <math.h>
#include <string.h>
#include <sjwlib.h>
#include "atsample.h"
#include "atsamplesetup.h"

/******************** Assessment models main call routined ***************************/
void initAssess(MSEBoxModel *bm, FILE *llogfp)
{

	int i, b;
	

	if( verbose )
		fprintf(stderr,"Initialise assessment model\n");

	TINY = 1.0e-20;
	minpool = 1.0e-6;

	/* Read the model run parameters */
    readAssessParams1st(bm->assessprmIfname,bm);

	/* Set up group name vectors (for error message clarity) */
	spNetName = (char **)c_alloc2d(15, bm->K_num_tot_assess);
	spInvName = (char **)c_alloc2d(15, bm->K_num_invert+bm->K_num_detritus);

	printf("Create global assessment box arrays\n");
    bm->nsboxes = (int *)i_alloc1d(bm->nsbox); //number of sampling locations 

	/* form of lwprm assumes
	lwprm[0][vert] = li_a = coefficient in allometric relationship between weight and length
	lwprm[1][vert] = li_b = exponent in allometric relationship between weight and length
	lwprm[2][vert] = size of length bin
	lwprm[3][vert] = size length bin start with (so if 0 then first bin size <= length bin
	but if x then first bin size <= length bin + x
	*/
	printf("Create global assessment parameter arrays\n");
    lwprm = (double **)d_alloc2d(bm->K_num_vert_sp,4);
	limaxi = (double *)d_alloc1d(bm->K_num_impacted_sp);
	/* form of qprm assumes
	qprm[0][fish] = q_lsm = length half the population is selected
	qprm[1][fish] = q_sigma = spread of selectivity curve
	qprm[2][fish] = selcurve = flag for selectivity curve
	*/
	qprm = (double **)d_alloc2d(bm->K_num_fisheries,3);

	/* form of qprm assumes
	qprm[chrt][fish] = availability of chrt of fish to fishing gear 
	(to save memory, adults treated as same chrt as have same availability)
	*/
	aprm = (double **)d_alloc2d(bm->K_num_fisheries,bm->K_num_vert_sp);

	/* sub-sample size */
	printf("Create assessment sample size vector\n");
    samplesize = (int *)i_alloc1d(bm->K_num_vert_sp);

	/* identifier as producer or consumer 
	CON = 0 if a non-consumer, 1 for consumer */
	printf("Create assessment consumer parameter vectors\n");
	CON = (int *)i_alloc1d(bm->K_num_tot_assess);

	/* detritus inputs and flows */
	printf("Create assessment detritus flow vectors\n");
	detrit_import = (double **)d_alloc2d(bm->nfzones,bm->K_num_detritus);
	DiscardFate = (double *)d_alloc1d(bm->K_num_detritus);

	/* PBR parameters */
	printf("Create assessment PBR parameter vector\n");
	Rmax = (double *)d_alloc1d(bm->K_num_vert_sp+1);
	
	/* Create vector of average invertebrate sizes */
	printf("Create assessment average invertebrate size parameter vector\n");
	avginvsze = (double *)d_alloc1d(bm->K_num_invert);

	/* Classification of zone as inshore or offshore */
	printf("Create assessment inshore-offshore classification vector\n");
	InOffshorei = (int *)i_alloc1d(bm->nfzones);	

	/* Read the rest of the model run parameters */
	printf("Read the rest of the parameter values\n");

    readAssessParams2nd(bm->assessprmIfname,bm);

	/* Setup preference matrix array */
	dietpref = (double **)d_alloc2d(bm->K_num_tot_assess,bm->K_num_tot_assess);

	/* Copy over consumer status to integer vector and free read-in vector 
	in setPreferenceMatrix() */
	for(i=0; i<bm->K_num_tot_assess; i++)
		CON[i] = (int)(CONii[i]);

	allocateArrays(bm);
	
	/**** Memory allocation *******************************************************/
	/* NOTES on arrays - particularly sampling arrays and what each vector is storing

	1. Groups follow id number given in setConstantID() 

	2. size bins assumes:
	[0][group][zone][bin] = weights
	[1][group][zone][bin] = numbers in stock
	[2][group][zone][bin] = numbers in catch
	[3][group][zone][bin] = numbers in discards
	[4][group][zone][bin] = numbers for selectivity estimate

	
	3. Stock arrays use:
	[0][group][zones] = biomass
	[1][group][zones] = total numbers in the stock
	[2][group][zones] = numbers in the catch
	[3][group][zones] = production
	[4][group][zones] = consumption
	[5][group][zones] = numbers in the discards (across fisheries)
	[6][group][zones] = total catch (across fisheries)
	[7][group][zones] = total effort (across fisheries)
	[8][group][zones] = discards (across fisheries)
	[9][group][zones] = size at maturity
	
	
	4. Invert stock arrays use:
	[0][group][zones] = total catch (across fisheries)
	[1][group][zones] = total effort (across fisheries)
	[2][group][zones] = discards (across fisheries)
	
	Note: this replaced samplecatch[][], samplediscards[][]
	and sampleeffort [][] 
	
	5. The individual arrays use:
	[0][size][zones] = weight
	[1][size][zones] = numbers in the stock
	[2][size][zones] = numbers in the catch
	[3][size][zones] = biomass
	[4][size][zones] = discards
	[5][size][zones] = q
	[6][size][zones] = condition

    Note for birds only use the first 3 size bins, as only classified as
	fledgling, juvenile and adult not actually sized
	*/

	/* Constants */
	//samplearea = (double *)d_alloc1d(bm->nsbox);
	//totalarea = (double *)d_alloc1d(bm->nsbox);
	//zonearea = (double *)d_alloc1d(bm->nfzones);

	///* Id arrays */
	//SPfishedid  = (int *)i_alloc1d(bm->K_num_invfished);
 //   SPAguildid = (int *)i_alloc1d(bm->K_num_invert);
	//SPmappreyid = (int *)i_alloc1d(bm->K_num_tot_assess);
	//SPpreyid = (int *)i_alloc1d(bm->K_num_tot_assess);
	//
	///* Data storage */
 //   biolbiom = (double **)d_alloc2d(bm->nbox,bm->K_num_invert+bm->K_num_detritus);	
	//bioleat = (double **)d_alloc2d(bm->nbox,bm->K_num_eat);
	//biolprod = (double **)d_alloc2d(bm->nbox,bm->K_num_prod);
	//biolVERTinfo = (double ****)d_alloc4d(bm->nbox,bm->K_num_cohorts,bm->K_num_vert_sp,7);
 //   phys = (double **)d_alloc2d(bm->nbox,9);
	//physprocess = (double **)d_alloc2d(bm->nbox,3);
	//
 //   /* Sampled data (mostly fisheries independent) */
	//individVERTinfo = (double ****)d_alloc4d(bm->nfzones,bm->K_num_vert_sp,bm->K_num_size,bm->K_num_cohorts);    
	//invstockinfo = (double ***)d_alloc3d(bm->nfzones,bm->K_num_invfished,3); 
	//pop_fraction = (double ***)d_alloc3d(bm->nfzones,bm->K_num_vert_sp,2);
	//samplebiom = (double **)d_alloc2d(bm->nfzones,bm->K_num_invert+bm->K_num_detritus);	
	//sampleeat = (double **)d_alloc2d(bm->nfzones,bm->K_num_eat);
	//samplephys = (double **)d_alloc2d(bm->nfzones,6);     // Don't need to sample depth and area.
	//sampleprocess = (double **)d_alloc2d(bm->nfzones,3);
 //   sampleprod = (double **)d_alloc2d(bm->nfzones,bm->K_num_prod);
	//stockinfo = (double ***)d_alloc3d(bm->nfzones,bm->K_num_vert_sp,11);    

	///* Fisheries data */
	//agelengthkey = (double ****)d_alloc4d(bm->nfzones,bm->K_num_vert_sp,bm->maxage,bm->K_num_size);
	//agebins = (double ****)d_alloc4d(bm->K_num_size,bm->maxage,bm->nfzones,bm->K_num_vert_sp);
	//fishery = (double ****)d_alloc4d(bm->nbox,bm->K_num_impacted_sp,bm->K_num_fisheries,3);
	//samplenums = (double **)d_alloc2d(3,bm->K_num_sampleage);
	//sizebins = (double *****)d_alloc5d(2,bm->K_num_size,bm->nfzones,bm->K_num_vert_sp,5);
	//
	///* Diet information */
	//inshorediet = (double **)d_alloc2d(bm->K_num_tot_assess,bm->K_num_tot_assess);
	//intruediet = (double **)d_alloc2d(bm->K_num_tot_assess,bm->K_num_tot_assess);
	//offshorediet = (double **)d_alloc2d(bm->K_num_tot_assess,bm->K_num_tot_assess);
	//offtruediet = (double **)d_alloc2d(bm->K_num_tot_assess,bm->K_num_tot_assess);
	//totareadiet = (double **)d_alloc2d(bm->K_num_tot_assess,bm->K_num_tot_assess);
	//tottruediet = (double **)d_alloc2d(bm->K_num_tot_assess,bm->K_num_tot_assess);
	//TL = (double **)d_alloc2d(bm->K_num_tot_assess,6);
	//trueTL = (double **)d_alloc2d(bm->K_num_tot_assess,6);

	///* Temporary data processing arrays */
	//maxageclass = 0;
	//for(nsp=0; nsp<bm->K_num_vert_sp; nsp++){
	//	if(bm->SP_prms[nsp][AgeClassSize_id] > maxageclass)
	//		maxageclass = (int)(bm->SP_prms[nsp][AgeClassSize_id]);
	//}
	//numageclass = maxageclass * bm->K_num_cohorts;

	//altavailfood = (double **)d_alloc2d(bm->K_num_tot_assess,bm->K_num_tot_assess);
	//availfood = (double **)d_alloc2d(bm->K_num_tot_assess,bm->K_num_tot_assess);
	//biom = (double **)d_alloc2d(bm->nfzones,bm->K_num_vert_sp);
	//globalnums = (double ***)d_alloc3d(2,2,bm->K_num_live-10);
	//nsq = (int ***)i_alloc3d(bm->K_num_size,bm->nfzones,bm->K_num_vert_sp);
	//nums = (double **)d_alloc2d(2,bm->K_num_live-10);
	//num_nyr = (double **)d_alloc2d(2,numageclass);
	//oldbaby = (double **)d_alloc2d(bm->nfzones,bm->K_num_charis);
	//totn = (double *)d_alloc1d(3);	
	//totnums = (double ***)d_alloc3d(bm->nfzones,bm->K_num_vert_sp,4);
	//totsamplebiom = (double **)d_alloc2d(bm->nfzones+1,3);
	//checkedz = (int *)i_alloc1d(bm->nfzones);
	//
	///* Network calculation arrays */
	//biomnetwk = (double **)d_alloc2d(bm->nfzones+1,bm->K_num_tot_assess+1);
	//eatnetwk = (double **)d_alloc2d(bm->nfzones+1,bm->K_num_tot_assess+1);
	//exportnetwk = (double **)d_alloc2d(bm->nfzones+1,bm->K_num_tot_assess+1);
	//importnetwk = (double **)d_alloc2d(bm->nfzones+1,bm->K_num_tot_assess+1);
	//mortnetwk = (double **)d_alloc2d(bm->nfzones+1,bm->K_num_tot_assess+1);
	//prodnetwk = (double **)d_alloc2d(bm->nfzones+1,bm->K_num_tot_assess+1);
	//respnetwk = (double **)d_alloc2d(bm->nfzones+1,bm->K_num_tot_assess+1);
	//
	///* Network indice calculation arrays */
	//coefftmat = (double **)d_alloc2d(bm->K_num_tot_assess,bm->K_num_tot_assess);
	//contribvert = (double *)d_alloc1d(bm->K_num_vert_sp*2);
	//cvsample = (double ***)d_alloc3d(bm->nfzones,bm->K_num_tot_assess+1,3);
	//divfn = (int **)i_alloc2d(bm->nfzones,bm->K_num_vert_sp);
	//divsp = (int **)i_alloc2d(bm->nfzones,bm->K_num_invert+bm->K_num_vert_sp);
	//food = (double *)d_alloc1d(bm->K_num_eweinvert+bm->K_num_detritus);
	//fooditems = (double *)d_alloc1d(bm->K_num_tot_assess);
	//globalfledge = (double **)d_alloc2d(bm->K_num_charis,3);
	//globalpd = (double **)d_alloc2d(6,2);
	//mineat = (double *)d_alloc1d(bm->nfzones);
	//numsort = (int *)i_alloc1d(bm->K_num_live-10);
	//oi = (double **)d_alloc2d(bm->K_num_tot_assess,3);
	//PBRglobal = (double **)d_alloc2d(2,bm->K_num_vert_sp);	
	//permpivot = (int *)i_alloc1d(bm->K_num_tot_assess+1);
	//rhsmat = (double *)d_alloc1d(bm->K_num_tot_assess);
	//stomachs = (int **)i_alloc2d(bm->K_num_tot_assess,bm->K_num_tot_assess);
	//zasum = (double *)d_alloc1d(bm->nfzones+1);
	//
	///* Arrays for indices */
	//avgtl = (double **)d_alloc2d(bm->nfzones+2,8);
	//cvt = (double *)d_alloc1d(bm->nfzones+1);
	//endnums = (double ***)d_alloc3d(bm->nfzones+1,2,bm->K_num_abcbin);
	//endnumsbig = (double ***)d_alloc3d(bm->nfzones+1,2,bm->K_num_abcbin-7);
	//disrate = (double *)d_alloc1d(bm->nfzones+1);
	//divindx = (int **)i_alloc2d(bm->nfzones+1,2);
	//fledge = (double **)d_alloc2d(bm->nfzones+1,bm->K_num_charis*2);
	//habindx = (double **)d_alloc2d(bm->nfzones+1,2);
	//monbet = (double **)d_alloc2d(bm->nfzones+1,2);
	//netwkindx = (double **)d_alloc2d(bm->nfzones+1,13);
	//nppb = (double *)d_alloc1d(bm->nfzones+1);
	//PBRcat = (double **)d_alloc2d(bm->nfzones+1,bm->K_num_vert_sp+1);
	//pd = (double **)d_alloc2d(bm->nfzones+1,3);
	//pdcat = (double **)d_alloc2d(bm->nfzones+1,3);
	//pelbin = (double ***)d_alloc3d(bm->nfzones+1,2,bm->K_num_pelbin);
	//sedbin = (double **)d_alloc2d(bm->nfzones+1,bm->K_num_sedbin);
	//soi = (double *)d_alloc1d(bm->nfzones+1);
	//trophspect = (double ***)d_alloc3d(bm->nfzones+2,2,bm->K_num_trophbin);
	//
	//max_lngth = (double **)d_alloc2d(3,bm->nfzones+1);	
	//
	///* Stock assessment arrays */
	//if(bm->tassessstart > bm->tstop)
	//	nyr = 1;
	//else
	//	nyr = (int)((bm->tstop - bm->tassessstart)/(86400.0 * 365.0) + 1.0);

	//CPUEtrend = (double **)d_alloc2d(nyr,bm->K_num_fished_sp);

	//nk = bm->K_num_cohorts * nyr + 1;
	//BootResu = (double *)d_alloc1d(nk);
	//CData = (double **)d_alloc2d(bm->K_num_cohorts,nyr);
	//IData = (double **)d_alloc2d(bm->K_num_cohorts,nyr);
	//IDatahat = (double **)d_alloc2d(bm->K_num_cohorts,nyr);
	//
	//if(bm->K_num_cohorts > num_est_prm)
	//	nk = bm->K_num_cohorts;
	//else 
	//	nk = num_est_prm;
	//
	//NEst = (double **)d_alloc2d(nk,nyr);
	//Resu = (double **)d_alloc2d(nk,nyr);
	//F = (double **)d_alloc2d(nk,nyr);
	//P = (double **)d_alloc2d(nk,nk);
	//X = (double *)d_alloc1d(nk);
	//Y = (double *)d_alloc1d(nk);

	//nkk = (int)(floor(bm->tstop / 365.0));
	//if(nkk < 1)
	//	nkk = 1;
	//XX = (double *)d_alloc1d(nkk);
	//YY = (double *)d_alloc1d(nkk);
	//
	//max_nbs = 0;
	//for(i=0; i<bm->K_num_fished_sp; i++){
	//	nk = bm->SPid[i];
	//	if((int)(bm->SP_prms[i][assess_bootstrap_id]) > max_nbs)
	//		max_nbs = (int)(bm->SP_prms[i][assess_bootstrap_id]);		
	//}

	//nk = max_nbs+1;
	//NResult = (double ***)d_alloc3d(nk,bm->K_num_cohorts,nyr);
	//ResultToSort = (double *)d_alloc1d(nk);
	//ResultSorted = (double *)d_alloc1d(nk);
	//nbsSort = (int *)i_alloc1d(nk);

		/* Determine maximum vertebrate ageclass size */
	/*maxspage = 0;
	for(i=0; i<bm->K_num_vert_sp; i++){
		spage = (int) (bm->SP_prms[i][AgeClassSize_id]);
		if(spage > maxspage)
			maxspage = spage;
	}
	zoneVERTpopratio = (double ****)d_alloc4d(bm->nfzones,maxspage,bm->K_num_cohorts,bm->K_num_fished_sp);*/

	/* Set up global indexs and constants */
	setConstantSampleID(bm);

	/* Setup preference matrix */
	setPreferenceMatrix(bm,llogfp);
			
	/* Initialise arrays */
	for(i=0; i<bm->nfzones; i++){
		zonearea[i] = 0.0;
		for(b=0; b<8; b++)
			avgtl[b][i] = 0.0;
	}
	
	for(b=0; b<bm->nsbox; b++){
		samplearea[b] = 0.0;
		totalarea[b] = 0.0;
	}

	bm->tassess = bm->tassessstart;
	bm->teatassess = bm->tassessstart;
	datain = 0;
	firstdata = 1;

	numsteps = (int)(floor(364.0/bm->tassessinc + 0.5) - 1.0);
	
	return;

}
//TODO: Check that moving this code into here was ok.
/**** Memory allocation *******************************************************/
	/* NOTES on arrays - particularly sampling arrays and what each vector is storing

	1. Groups follow id number given in setConstantID() 

	2. size bins assumes:
	[0][group][zone][bin] = weights
	[1][group][zone][bin] = numbers in stock
	[2][group][zone][bin] = numbers in catch
	[3][group][zone][bin] = numbers in discards
	[4][group][zone][bin] = numbers for selectivity estimate

	
	3. Stock arrays use:
	[0][group][zones] = biomass
	[1][group][zones] = total numbers in the stock
	[2][group][zones] = numbers in the catch
	[3][group][zones] = production
	[4][group][zones] = consumption
	[5][group][zones] = numbers in the discards (across fisheries)
	[6][group][zones] = total catch (across fisheries)
	[7][group][zones] = total effort (across fisheries)
	[8][group][zones] = discards (across fisheries)
	[9][group][zones] = size at maturity
	
	
	4. Invert stock arrays use:
	[0][group][zones] = total catch (across fisheries)
	[1][group][zones] = total effort (across fisheries)
	[2][group][zones] = discards (across fisheries)
	
	Note: this replaced samplecatch[][], samplediscards[][]
	and sampleeffort [][] 
	
	5. The individual arrays use:
	[0][size][zones] = weight
	[1][size][zones] = numbers in the stock
	[2][size][zones] = numbers in the catch
	[3][size][zones] = biomass
	[4][size][zones] = discards
	[5][size][zones] = q
	[6][size][zones] = condition

    Note for birds only use the first 3 size bins, as only classified as
	fledgling, juvenile and adult not actually sized
	*/
void allocateArrays(MSEBoxModel *bm)
{
	
//	int i, b, nk, nyr, max_nbs, nkk, numageclass, maxageclass, nsp, maxspage, spage;
	int i, nk, nyr, maxageclass, nsp, nkk, numageclass, max_nbs, maxspage,spage;


	/* Constants */
	samplearea = (double *)d_alloc1d(bm->nsbox);
	totalarea = (double *)d_alloc1d(bm->nsbox);
	zonearea = (double *)d_alloc1d(bm->nfzones);

	/* Id arrays */
	SPfishedid  = (int *)i_alloc1d(bm->K_num_invfished);
    SPAguildid = (int *)i_alloc1d(bm->K_num_invert);
	SPmappreyid = (int *)i_alloc1d(bm->K_num_tot_assess);
	SPpreyid = (int *)i_alloc1d(bm->K_num_tot_assess);
	
	/* Data storage */
    biolbiom = (double **)d_alloc2d(bm->nbox,bm->K_num_invert+bm->K_num_detritus);	
	bioleat = (double **)d_alloc2d(bm->nbox,bm->K_num_eat);
	biolprod = (double **)d_alloc2d(bm->nbox,bm->K_num_prod);
	biolVERTinfo = (double ****)d_alloc4d(bm->nbox,bm->K_num_cohorts,bm->K_num_vert_sp,7);
    phys = (double **)d_alloc2d(bm->nbox,9);
	physprocess = (double **)d_alloc2d(bm->nbox,3);
	
    /* Sampled data (mostly fisheries independent) */
	individVERTinfo = (double ****)d_alloc4d(bm->nfzones,bm->K_num_vert_sp,bm->K_num_size,bm->K_num_cohorts);    
	invstockinfo = (double ***)d_alloc3d(bm->nfzones,bm->K_num_invfished,3); 
	pop_fraction = (double ***)d_alloc3d(bm->nfzones,bm->K_num_vert_sp,2);
	samplebiom = (double **)d_alloc2d(bm->nfzones,bm->K_num_invert+bm->K_num_detritus);	
	sampleeat = (double **)d_alloc2d(bm->nfzones,bm->K_num_eat);
	samplephys = (double **)d_alloc2d(bm->nfzones,6);     // Don't need to sample depth and area.
	sampleprocess = (double **)d_alloc2d(bm->nfzones,3);
    sampleprod = (double **)d_alloc2d(bm->nfzones,bm->K_num_prod);
	stockinfo = (double ***)d_alloc3d(bm->nfzones,bm->K_num_vert_sp,11);    

	/* Fisheries data */
	agelengthkey = (double ****)d_alloc4d(bm->nfzones,bm->K_num_vert_sp,bm->maxage,bm->K_num_size);
	agebins = (double ****)d_alloc4d(bm->K_num_size,bm->maxage,bm->nfzones,bm->K_num_vert_sp);
	fishery = (double ****)d_alloc4d(bm->nbox,bm->K_num_impacted_sp,bm->K_num_fisheries,3);
	samplenums = (double **)d_alloc2d(3,bm->K_num_sampleage);
	sizebins = (double *****)d_alloc5d(2,bm->K_num_size,bm->nfzones,bm->K_num_vert_sp,5);
	
	/* Diet information */
	inshorediet = (double **)d_alloc2d(bm->K_num_tot_assess,bm->K_num_tot_assess);
	intruediet = (double **)d_alloc2d(bm->K_num_tot_assess,bm->K_num_tot_assess);
	offshorediet = (double **)d_alloc2d(bm->K_num_tot_assess,bm->K_num_tot_assess);
	offtruediet = (double **)d_alloc2d(bm->K_num_tot_assess,bm->K_num_tot_assess);
	totareadiet = (double **)d_alloc2d(bm->K_num_tot_assess,bm->K_num_tot_assess);
	tottruediet = (double **)d_alloc2d(bm->K_num_tot_assess,bm->K_num_tot_assess);
	TL = (double **)d_alloc2d(bm->K_num_tot_assess,6);
	trueTL = (double **)d_alloc2d(bm->K_num_tot_assess,6);

	/* Temporary data processing arrays */
	maxageclass = 0;
	for(nsp=0; nsp<bm->K_num_vert_sp; nsp++){
		if(bm->SP_prms[nsp][AgeClassSize_id] > maxageclass)
			maxageclass = (int)(bm->SP_prms[nsp][AgeClassSize_id]);
	}
	numageclass = maxageclass * bm->K_num_cohorts;

	altavailfood = (double **)d_alloc2d(bm->K_num_tot_assess,bm->K_num_tot_assess);
	availfood = (double **)d_alloc2d(bm->K_num_tot_assess,bm->K_num_tot_assess);
	biom = (double **)d_alloc2d(bm->nfzones,bm->K_num_vert_sp);
	globalnums = (double ***)d_alloc3d(2,2,bm->K_num_live-10);
	nsq = (int ***)i_alloc3d(bm->K_num_size,bm->nfzones,bm->K_num_vert_sp);
	nums = (double **)d_alloc2d(2,bm->K_num_live-10);
	num_nyr = (double **)d_alloc2d(2,numageclass);
	oldbaby = (double **)d_alloc2d(bm->nfzones,bm->K_num_charis);
	totn = (double *)d_alloc1d(3);	
	totnums = (double ***)d_alloc3d(bm->nfzones,bm->K_num_vert_sp,4);
	totsamplebiom = (double **)d_alloc2d(bm->nfzones+1,3);
	checkedz = (int *)i_alloc1d(bm->nfzones);
	
	/* Network calculation arrays */
	biomnetwk = (double **)d_alloc2d(bm->nfzones+1,bm->K_num_tot_assess+1);
	eatnetwk = (double **)d_alloc2d(bm->nfzones+1,bm->K_num_tot_assess+1);
	exportnetwk = (double **)d_alloc2d(bm->nfzones+1,bm->K_num_tot_assess+1);
	importnetwk = (double **)d_alloc2d(bm->nfzones+1,bm->K_num_tot_assess+1);
	mortnetwk = (double **)d_alloc2d(bm->nfzones+1,bm->K_num_tot_assess+1);
	prodnetwk = (double **)d_alloc2d(bm->nfzones+1,bm->K_num_tot_assess+1);
	respnetwk = (double **)d_alloc2d(bm->nfzones+1,bm->K_num_tot_assess+1);
	
	/* Network indice calculation arrays */
	coefftmat = (double **)d_alloc2d(bm->K_num_tot_assess,bm->K_num_tot_assess);
	contribvert = (double *)d_alloc1d(bm->K_num_vert_sp*2);
	cvsample = (double ***)d_alloc3d(bm->nfzones,bm->K_num_tot_assess+1,3);
	divfn = (int **)i_alloc2d(bm->nfzones,bm->K_num_vert_sp);
	divsp = (int **)i_alloc2d(bm->nfzones,bm->K_num_invert+bm->K_num_vert_sp);
	food = (double *)d_alloc1d(bm->K_num_eweinvert+bm->K_num_detritus);
	fooditems = (double *)d_alloc1d(bm->K_num_tot_assess);
	globalfledge = (double **)d_alloc2d(bm->K_num_charis,3);
	globalpd = (double **)d_alloc2d(6,2);
	mineat = (double *)d_alloc1d(bm->nfzones);
	numsort = (int *)i_alloc1d(bm->K_num_live-10);
	oi = (double **)d_alloc2d(bm->K_num_tot_assess,3);
	PBRglobal = (double **)d_alloc2d(2,bm->K_num_vert_sp);	
	permpivot = (int *)i_alloc1d(bm->K_num_tot_assess+1);
	rhsmat = (double *)d_alloc1d(bm->K_num_tot_assess);
	stomachs = (int **)i_alloc2d(bm->K_num_tot_assess,bm->K_num_tot_assess);
	zasum = (double *)d_alloc1d(bm->nfzones+1);
	
	/* Arrays for indices */
	avgtl = (double **)d_alloc2d(bm->nfzones+2,8);
	cvt = (double *)d_alloc1d(bm->nfzones+1);
	endnums = (double ***)d_alloc3d(bm->nfzones+1,2,bm->K_num_abcbin);
	endnumsbig = (double ***)d_alloc3d(bm->nfzones+1,2,bm->K_num_abcbin-7);
	disrate = (double *)d_alloc1d(bm->nfzones+1);
	divindx = (int **)i_alloc2d(bm->nfzones+1,2);
	fledge = (double **)d_alloc2d(bm->nfzones+1,bm->K_num_charis*2);
	habindx = (double **)d_alloc2d(bm->nfzones+1,2);
	monbet = (double **)d_alloc2d(bm->nfzones+1,2);
	netwkindx = (double **)d_alloc2d(bm->nfzones+1,13);
	nppb = (double *)d_alloc1d(bm->nfzones+1);
	PBRcat = (double **)d_alloc2d(bm->nfzones+1,bm->K_num_vert_sp+1);
	pd = (double **)d_alloc2d(bm->nfzones+1,3);
	pdcat = (double **)d_alloc2d(bm->nfzones+1,3);
	pelbin = (double ***)d_alloc3d(bm->nfzones+1,2,bm->K_num_pelbin);
	sedbin = (double **)d_alloc2d(bm->nfzones+1,bm->K_num_sedbin);
	soi = (double *)d_alloc1d(bm->nfzones+1);
	trophspect = (double ***)d_alloc3d(bm->nfzones+2,2,bm->K_num_trophbin);
	
	max_lngth = (double **)d_alloc2d(3,bm->nfzones+1);	
	
	/* Stock assessment arrays */
	if(bm->tassessstart > bm->tstop)
		nyr = 1;
	else
		nyr = (int)((bm->tstop - bm->tassessstart)/(86400.0 * 365.0) + 1.0);

	CPUEtrend = (double **)d_alloc2d(nyr,bm->K_num_fished_sp);

	nk = bm->K_num_cohorts * nyr + 1;
	BootResu = (double *)d_alloc1d(nk);
	CData = (double **)d_alloc2d(bm->K_num_cohorts,nyr);
	IData = (double **)d_alloc2d(bm->K_num_cohorts,nyr);
	IDatahat = (double **)d_alloc2d(bm->K_num_cohorts,nyr);
	
	if(bm->K_num_cohorts > num_est_prm)
		nk = bm->K_num_cohorts;
	else 
		nk = num_est_prm;
	
	NEst = (double **)d_alloc2d(nk,nyr);
	Resu = (double **)d_alloc2d(nk,nyr);
	F = (double **)d_alloc2d(nk,nyr);
	P = (double **)d_alloc2d(nk,nk);
	X = (double *)d_alloc1d(nk);
	Y = (double *)d_alloc1d(nk);

	nkk = (int)(floor(bm->tstop / 365.0));
	if(nkk < 1)
		nkk = 1;
	XX = (double *)d_alloc1d(nkk);
	YY = (double *)d_alloc1d(nkk);
	
	max_nbs = 0;
	for(i=0; i<bm->K_num_fished_sp; i++){
		nk = bm->SPid[i];
		if((int)(bm->SP_prms[i][assess_bootstrap_id]) > max_nbs)
			max_nbs = (int)(bm->SP_prms[i][assess_bootstrap_id]);		
	}

	nk = max_nbs+1;
	NResult = (double ***)d_alloc3d(nk,bm->K_num_cohorts,nyr);
	ResultToSort = (double *)d_alloc1d(nk);
	ResultSorted = (double *)d_alloc1d(nk);
	nbsSort = (int *)i_alloc1d(nk);

		/* Determine maximum vertebrate ageclass size */
	maxspage = 0;
	for(i=0; i<bm->K_num_vert_sp; i++){
		spage = (int) (bm->SP_prms[i][AgeClassSize_id]);
		if(spage > maxspage)
			maxspage = spage;
	}
	zoneVERTpopratio = (double ****)d_alloc4d(bm->nfzones,maxspage,bm->K_num_cohorts,bm->K_num_fished_sp);
}
/*************************** Model ID Set-up Routines ****************************/
void setAssessNameID(MSEBoxModel *bm)
/* This routine names the classical assessment parameters that are estimated
*/
{
	sprintf(bm->NAssessNAME[est_med_recruit_id], "%s", "Med_Recruit");
	sprintf(bm->NAssessNAME[est_top_recruit_id], "%s", "Top_Recruit");
	sprintf(bm->NAssessNAME[est_bot_recruit_id], "%s", "Bott_Recruit");
	sprintf(bm->NAssessNAME[est_med_prm2_id], "%s", "Med_Prm2");
	sprintf(bm->NAssessNAME[est_top_prm2_id], "%s", "Top_Prm2");
	sprintf(bm->NAssessNAME[est_bot_prm2_id], "%s", "Bott_Prm2");
	sprintf(bm->NAssessNAME[est_med_stock_id], "%s", "Med_Stock");
	sprintf(bm->NAssessNAME[est_top_stock_id], "%s", "Top_Stock");
	sprintf(bm->NAssessNAME[est_bot_stock_id], "%s", "Bott_Stock");
	sprintf(bm->NAssessNAME[est_SS_id], "%s", "Sum_Sq");
	sprintf(bm->NAssessNAME[est_FrefA_id], "%s", "FrefA");
	sprintf(bm->NAssessNAME[est_FrefC_id], "%s", "FrefC");
	sprintf(bm->NAssessNAME[est_Fcurr_id], "%s", "Fcurr");
	sprintf(bm->NAssessNAME[est_M_id], "%s", "M_est");
	sprintf(bm->NAssessNAME[est_Ccurr_id], "%s", "AvgCurrentCatch");
	sprintf(bm->NAssessNAME[est_Cslope_id], "%s", "CPUEtrend");
	sprintf(bm->NAssessNAME[est_numyr_id], "%s", "CPUErun");
	sprintf(bm->NAssessNAME[est_CPUEnow_id], "%s", "CPUEnow");
	sprintf(bm->NAssessNAME[est_CPUEstart_id], "%s", "CPUEtrendStart");

	return;
}

void setConstantSampleID(MSEBoxModel *bm)
/* This sets the id numbers use to refer to entires in the arrays
 */
{
	int b;

	/* Pair up K_num_invertebrate species and SPAguildid */
	for(b=0; b<bm->K_num_invert; b++)
		SPAguildid[b] = Not_fished_id;
	SPAguildid[CEPinv_id] = CEPguild_id;
	SPAguildid[PWNinv_id] = PWNguild_id;
	SPAguildid[BFSinv_id] = BFSguild_id;
	SPAguildid[BFFinv_id] = BFFguild_id;
	SPAguildid[BFDinv_id] = BFDguild_id;
	SPAguildid[BGinv_id] = BGguild_id;
	SPAguildid[BMDinv_id] = BMDguild_id;
	SPAguildid[BMLinv_id] = BMLguild_id;
	SPAguildid[BMSinv_id] = BMSguild_id;
	SPAguildid[ZLinv_id] = ZLguild_id;
	SPAguildid[BCinv_id] = BCguild_id;
	SPAguildid[MBinv_id] = MBguild_id;
	SPAguildid[MAinv_id] = MAguild_id;
	SPAguildid[ZGinv_id] = ZGguild_id;
	SPAguildid[BDinv_id] = BDguild_id;
	SPAguildid[SGinv_id] = SGguild_id;

	/* Pair up fished K_num_invertebrate species and SPid */
	SPfishedid[CEPguild_id-CEPguild_id] = CEPinv_id;
	SPfishedid[PWNguild_id-CEPguild_id] = PWNinv_id;
	SPfishedid[BFSguild_id-CEPguild_id] = BFSinv_id;
	SPfishedid[BFFguild_id-CEPguild_id] = BFFinv_id;
	SPfishedid[BFDguild_id-CEPguild_id] = BFDinv_id;
	SPfishedid[BGguild_id-CEPguild_id] = BGinv_id;
	SPfishedid[BMDguild_id-CEPguild_id] = BMDinv_id;
	SPfishedid[BMLguild_id-CEPguild_id] = BMLinv_id;
	SPfishedid[BMSguild_id-CEPguild_id] = BMSinv_id;
	SPfishedid[ZLguild_id-CEPguild_id] = ZLinv_id;
	SPfishedid[BCguild_id-CEPguild_id] = BCinv_id;
	SPfishedid[MBguild_id-CEPguild_id] = MBinv_id;
	SPfishedid[MAguild_id-CEPguild_id] = MAinv_id;
	SPfishedid[ZGguild_id-CEPguild_id] = ZGinv_id;
	SPfishedid[BDguild_id-CEPguild_id] = BDinv_id;
	SPfishedid[SGguild_id-CEPguild_id] = SGinv_id;

	/* Pair up species and their diet/pred/prey ids */
	SPpreyid[PLpred_id] = PLinv_id;
	SPpreyid[PSpred_id] = PSinv_id;
	SPpreyid[ZSpred_id] = ZSinv_id;
	SPpreyid[ZMpred_id] = ZMinv_id;
	SPpreyid[ZLpred_id] = ZLinv_id;
	SPpreyid[ZGpred_id] = ZGinv_id;
	SPpreyid[CEPpred_id] = CEPinv_id;
	SPpreyid[PWNpred_id] = PWNinv_id;
	SPpreyid[BDpred_id] = BDinv_id;
	SPpreyid[BCpred_id] = BCinv_id;
	SPpreyid[BFSpred_id] = BFSinv_id;
	SPpreyid[BFFpred_id] = BFFinv_id;
	SPpreyid[BFDpred_id] = BFDinv_id;
	SPpreyid[BGpred_id] = BGinv_id;
	SPpreyid[BMSpred_id] = BMSinv_id;
	SPpreyid[BMLpred_id] = BMLinv_id;
	SPpreyid[BMDpred_id] = BMDinv_id;
	SPpreyid[MApred_id] = MAinv_id;
	SPpreyid[MBpred_id] = MBinv_id;
	SPpreyid[SGpred_id] = SGinv_id;
	SPpreyid[FPLeatj_id] = FPL_id;
	SPpreyid[FPLeata_id] = FPL_id;
	SPpreyid[FPOeatj_id] = FPO_id;
	SPpreyid[FPOeata_id] = FPO_id;
	SPpreyid[FPSeatj_id] = FPS_id;
	SPpreyid[FPSeata_id] = FPS_id;
	SPpreyid[FVDeatj_id] = FVD_id;
	SPpreyid[FVDeata_id] = FVD_id;
	SPpreyid[FVVeatj_id] = FVV_id;
	SPpreyid[FVVeata_id] = FVV_id;
	SPpreyid[FVSeatj_id] = FVS_id;
	SPpreyid[FVSeata_id] = FVS_id;
	SPpreyid[FVTeatj_id] = FVT_id;
	SPpreyid[FVTeata_id] = FVT_id;
	SPpreyid[FVOeatj_id] = FVO_id;
	SPpreyid[FVOeata_id] = FVO_id;
	SPpreyid[FVBeatj_id] = FVB_id;
	SPpreyid[FVBeata_id] = FVB_id;
	SPpreyid[FMMeatj_id] = FMM_id;
	SPpreyid[FMMeata_id] = FMM_id;
	SPpreyid[FMNeatj_id] = FMN_id;
	SPpreyid[FMNeata_id] = FMN_id;
	SPpreyid[FBPeatj_id] = FBP_id;
	SPpreyid[FBPeata_id] = FBP_id;
	SPpreyid[FDDeatj_id] = FDD_id;
	SPpreyid[FDDeata_id] = FDD_id;
	SPpreyid[FDSeatj_id] = FDS_id;
	SPpreyid[FDSeata_id] = FDS_id;
	SPpreyid[FDBeatj_id] = FDB_id;
	SPpreyid[FDBeata_id] = FDB_id;
	SPpreyid[FDCeatj_id] = FDC_id;
	SPpreyid[FDCeata_id] = FDC_id;
	SPpreyid[FDOeatj_id] = FDO_id;
	SPpreyid[FDOeata_id] = FDO_id;
	SPpreyid[FDEeatj_id] = FDE_id;
	SPpreyid[FDEeata_id] = FDE_id;
	SPpreyid[FDFeatj_id] = FDF_id;
	SPpreyid[FDFeata_id] = FDF_id;
	SPpreyid[FDMeatj_id] = FDM_id;
	SPpreyid[FDMeata_id] = FDM_id;
	SPpreyid[FDPeatj_id] = FDP_id;
	SPpreyid[FDPeata_id] = FDP_id;
	SPpreyid[SHBeatj_id] = SHB_id;
	SPpreyid[SHBeata_id] = SHB_id;
	SPpreyid[SHDeatj_id] = SHD_id;
	SPpreyid[SHDeata_id] = SHD_id;
	SPpreyid[SHCeatj_id] = SHC_id;
	SPpreyid[SHCeata_id] = SHC_id;
	SPpreyid[SHPeatj_id] = SHP_id;
	SPpreyid[SHPeata_id] = SHP_id;
	SPpreyid[SHReatj_id] = SHR_id;
	SPpreyid[SHReata_id] = SHR_id;
	SPpreyid[SSKeatj_id] = SSK_id;
	SPpreyid[SSKeata_id] = SSK_id;
	SPpreyid[SBeatj_id] = SB_id;
	SPpreyid[SBeata_id] = SB_id;
	SPpreyid[SPeatj_id] = SP_id;
	SPpreyid[SPeata_id] = SP_id;
	SPpreyid[PINeatj_id] = PIN_id;
	SPpreyid[PINeata_id] = PIN_id;
	SPpreyid[REPeatj_id] = REP_id;
	SPpreyid[REPeata_id] = REP_id;
	SPpreyid[WDGeatj_id] = WDG_id;
	SPpreyid[WDGeata_id] = WDG_id;
	SPpreyid[WHBeatj_id] = WHB_id;
	SPpreyid[WHBeata_id] = WHB_id;
	SPpreyid[WHSeatj_id] = WHS_id;
	SPpreyid[WHSeata_id] = WHS_id;
	SPpreyid[WHTeatj_id] = WHT_id;
	SPpreyid[WHTeata_id] = WHT_id;
	SPpreyid[DLpred_id] = DLpred_id;
	SPpreyid[DLsedpred_id] = DLsedpred_id;
	SPpreyid[DRpred_id] = DRpred_id;
	SPpreyid[DRsedpred_id] = DRsedpred_id;

	/* Pair up species and their diet/pred/prey ids */
	SPmappreyid[PLpred_id] = PLguild_id;
	SPmappreyid[PSpred_id] = PSguild_id;
	SPmappreyid[ZSpred_id] = ZSguild_id;
	SPmappreyid[ZMpred_id] = ZMguild_id;
	SPmappreyid[ZLpred_id] = ZLguild_id;
	SPmappreyid[ZGpred_id] = ZGguild_id;
	SPmappreyid[CEPpred_id] = CEPguild_id;
	SPmappreyid[PWNpred_id] = PWNguild_id;
	SPmappreyid[BDpred_id] = BDguild_id;
	SPmappreyid[BCpred_id] = BCguild_id;
	SPmappreyid[BFSpred_id] = BFSguild_id;
	SPmappreyid[BFFpred_id] = BFFguild_id;
	SPmappreyid[BFDpred_id] = BFDguild_id;
	SPmappreyid[BGpred_id] = BGguild_id;
	SPmappreyid[BMSpred_id] = BMSguild_id;
	SPmappreyid[BMLpred_id] = BMLguild_id;
	SPmappreyid[BMDpred_id] = BMDguild_id;
	SPmappreyid[MApred_id] = MAguild_id;
	SPmappreyid[MBpred_id] = MBguild_id;
	SPmappreyid[SGpred_id] = SGguild_id;
	SPmappreyid[FPLeatj_id] = FPL_id;
	SPmappreyid[FPLeata_id] = FPL_id;
	SPmappreyid[FPOeatj_id] = FPO_id;
	SPmappreyid[FPOeata_id] = FPO_id;
	SPmappreyid[FPSeatj_id] = FPS_id;
	SPmappreyid[FPSeata_id] = FPS_id;
	SPmappreyid[FVDeatj_id] = FVD_id;
	SPmappreyid[FVDeata_id] = FVD_id;
	SPmappreyid[FVVeatj_id] = FVV_id;
	SPmappreyid[FVVeata_id] = FVV_id;
	SPmappreyid[FVSeatj_id] = FVS_id;
	SPmappreyid[FVSeata_id] = FVS_id;
	SPmappreyid[FVTeatj_id] = FVT_id;
	SPmappreyid[FVTeata_id] = FVT_id;
	SPmappreyid[FVOeatj_id] = FVO_id;
	SPmappreyid[FVOeata_id] = FVO_id;
	SPmappreyid[FVBeatj_id] = FVB_id;
	SPmappreyid[FVBeata_id] = FVB_id;
	SPmappreyid[FMMeatj_id] = FMM_id;
	SPmappreyid[FMMeata_id] = FMM_id;
	SPmappreyid[FMNeatj_id] = FMN_id;
	SPmappreyid[FMNeata_id] = FMN_id;
	SPmappreyid[FBPeatj_id] = FBP_id;
	SPmappreyid[FBPeata_id] = FBP_id;
	SPmappreyid[FDDeatj_id] = FDD_id;
	SPmappreyid[FDDeata_id] = FDD_id;
	SPmappreyid[FDSeatj_id] = FDS_id;
	SPmappreyid[FDSeata_id] = FDS_id;
	SPmappreyid[FDBeatj_id] = FDB_id;
	SPmappreyid[FDBeata_id] = FDB_id;
	SPmappreyid[FDCeatj_id] = FDC_id;
	SPmappreyid[FDCeata_id] = FDC_id;
	SPmappreyid[FDOeatj_id] = FDO_id;
	SPmappreyid[FDOeata_id] = FDO_id;
	SPmappreyid[FDEeatj_id] = FDE_id;
	SPmappreyid[FDEeata_id] = FDE_id;
	SPmappreyid[FDFeatj_id] = FDF_id;
	SPmappreyid[FDFeata_id] = FDF_id;
	SPmappreyid[FDMeatj_id] = FDM_id;
	SPmappreyid[FDMeata_id] = FDM_id;
	SPmappreyid[FDPeatj_id] = FDP_id;
	SPmappreyid[FDPeata_id] = FDP_id;
	SPmappreyid[SHBeatj_id] = SHB_id;
	SPmappreyid[SHBeata_id] = SHB_id;
	SPmappreyid[SHDeatj_id] = SHD_id;
	SPmappreyid[SHDeata_id] = SHD_id;
	SPmappreyid[SHCeatj_id] = SHC_id;
	SPmappreyid[SHCeata_id] = SHC_id;
	SPmappreyid[SHPeatj_id] = SHP_id;
	SPmappreyid[SHPeata_id] = SHP_id;
	SPmappreyid[SHReatj_id] = SHR_id;
	SPmappreyid[SHReata_id] = SHR_id;
	SPmappreyid[SSKeatj_id] = SSK_id;
	SPmappreyid[SSKeata_id] = SSK_id;
	SPmappreyid[SBeatj_id] = SB_id;
	SPmappreyid[SBeata_id] = SB_id;
	SPmappreyid[SPeatj_id] = SP_id;
	SPmappreyid[SPeata_id] = SP_id;
	SPmappreyid[PINeatj_id] = PIN_id;
	SPmappreyid[PINeata_id] = PIN_id;
	SPmappreyid[REPeatj_id] = REP_id;
	SPmappreyid[REPeata_id] = REP_id;
	SPmappreyid[WDGeatj_id] = WDG_id;
	SPmappreyid[WDGeata_id] = WDG_id;
	SPmappreyid[WHBeatj_id] = WHB_id;
	SPmappreyid[WHBeata_id] = WHB_id;
	SPmappreyid[WHSeatj_id] = WHS_id;
	SPmappreyid[WHSeata_id] = WHS_id;
	SPmappreyid[WHTeatj_id] = WHT_id;
	SPmappreyid[WHTeata_id] = WHT_id;
	SPmappreyid[DLpred_id] = DLguild_id;
	SPmappreyid[DLsedpred_id] = DLsedguild_id;
	SPmappreyid[DRpred_id] = DRguild_id;
	SPmappreyid[DRsedpred_id] = DRsedguild_id;

	/* Pair up groups in the network submodel and their names as strings
	(to aid in error messages) */
	sprintf(spNetName[PLinv_id], "%s", "PL");
	sprintf(spNetName[PSinv_id], "%s", "PS");
	sprintf(spNetName[ZSinv_id], "%s", "ZS");
	sprintf(spNetName[ZMinv_id], "%s", "ZM");
	sprintf(spNetName[ZLinv_id], "%s", "ZL");
	sprintf(spNetName[ZGinv_id], "%s", "ZG");
	sprintf(spNetName[CEPinv_id], "%s", "CEP");
	sprintf(spNetName[PWNinv_id], "%s", "PWN");
	sprintf(spNetName[BDpred_id], "%s", "BD");
	sprintf(spNetName[BCpred_id], "%s", "BC");
	sprintf(spNetName[BFSpred_id], "%s", "BFS");
	sprintf(spNetName[BFFpred_id], "%s", "BFF");
	sprintf(spNetName[BFDpred_id], "%s", "BFD");
	sprintf(spNetName[BGpred_id], "%s", "BG");
	sprintf(spNetName[BMSpred_id], "%s", "BMS");
	sprintf(spNetName[BMLpred_id], "%s", "BML");
	sprintf(spNetName[BMDpred_id], "%s", "BMD");
	sprintf(spNetName[MApred_id], "%s", "MA");
	sprintf(spNetName[MBpred_id], "%s", "MB");
	sprintf(spNetName[SGpred_id], "%s", "SG");
	sprintf(spNetName[FPLeatj_id], "%s", "FPLj");
	sprintf(spNetName[FPLeata_id], "%s", "FPLa");
	sprintf(spNetName[FPOeatj_id], "%s", "FPOj");
	sprintf(spNetName[FPOeata_id], "%s", "FPOa");
	sprintf(spNetName[FPSeatj_id], "%s", "FPSj");
	sprintf(spNetName[FPSeata_id], "%s", "FPSa");
	sprintf(spNetName[FVDeatj_id], "%s", "FVDj");
	sprintf(spNetName[FVDeata_id], "%s", "FVDa");
	sprintf(spNetName[FVVeatj_id], "%s", "FVVj");
	sprintf(spNetName[FVVeata_id], "%s", "FVVa");
	sprintf(spNetName[FVSeatj_id], "%s", "FVSj");
	sprintf(spNetName[FVSeata_id], "%s", "FVSa");
	sprintf(spNetName[FVTeatj_id], "%s", "FVTj");
	sprintf(spNetName[FVTeata_id], "%s", "FVTa");
	sprintf(spNetName[FVOeatj_id], "%s", "FVOj");
	sprintf(spNetName[FVOeata_id], "%s", "FVOa");
	sprintf(spNetName[FVBeatj_id], "%s", "FVBj");
	sprintf(spNetName[FVBeata_id], "%s", "FVBa");
	sprintf(spNetName[FMMeatj_id], "%s", "FMMj");
	sprintf(spNetName[FMMeata_id], "%s", "FMMa");
	sprintf(spNetName[FMNeatj_id], "%s", "FMNj");
	sprintf(spNetName[FMNeata_id], "%s", "FMNa");
	sprintf(spNetName[FDDeatj_id], "%s", "FDDj");
	sprintf(spNetName[FDDeata_id], "%s", "FDDa");
	sprintf(spNetName[FDSeatj_id], "%s", "FDSj");
	sprintf(spNetName[FDSeata_id], "%s", "FDSa");
	sprintf(spNetName[FDBeatj_id], "%s", "FDBj");
	sprintf(spNetName[FDBeata_id], "%s", "FDBa");
	sprintf(spNetName[FDCeatj_id], "%s", "FDCj");
	sprintf(spNetName[FDCeata_id], "%s", "FDCa");
	sprintf(spNetName[FDOeatj_id], "%s", "FDOj");
	sprintf(spNetName[FDOeata_id], "%s", "FDOa");
	sprintf(spNetName[FDEeatj_id], "%s", "FDEj");
	sprintf(spNetName[FDEeata_id], "%s", "FDEa");
	sprintf(spNetName[FDFeatj_id], "%s", "FDFj");
	sprintf(spNetName[FDFeata_id], "%s", "FDFa");
	sprintf(spNetName[FDMeatj_id], "%s", "FDMj");
	sprintf(spNetName[FDMeata_id], "%s", "FDMa");
	sprintf(spNetName[FDPeatj_id], "%s", "FDPj");
	sprintf(spNetName[FDPeata_id], "%s", "FDPa");
	sprintf(spNetName[SHBeatj_id], "%s", "SHBj");
	sprintf(spNetName[SHBeata_id], "%s", "SHBa");
	sprintf(spNetName[SHDeatj_id], "%s", "SHDj");
	sprintf(spNetName[SHDeata_id], "%s", "SHDa");
	sprintf(spNetName[SHCeatj_id], "%s", "SHCj");
	sprintf(spNetName[SHCeata_id], "%s", "SHCa");
	sprintf(spNetName[SHPeatj_id], "%s", "SHPj");
	sprintf(spNetName[SHPeata_id], "%s", "SHPa");
	sprintf(spNetName[SHReatj_id], "%s", "SHRj");
	sprintf(spNetName[SHReata_id], "%s", "SHRa");
	sprintf(spNetName[SSKeatj_id], "%s", "SSKj");
	sprintf(spNetName[SSKeata_id], "%s", "SSKa");
	sprintf(spNetName[SBeatj_id], "%s", "SBj");
	sprintf(spNetName[SBeata_id], "%s", "SBa");
	sprintf(spNetName[SPeatj_id], "%s", "SPj");
	sprintf(spNetName[SPeata_id], "%s", "SPa");
	sprintf(spNetName[PINeatj_id], "%s", "PINj");
	sprintf(spNetName[PINeata_id], "%s", "PINa");
	sprintf(spNetName[REPeatj_id], "%s", "REPj");
	sprintf(spNetName[REPeata_id], "%s", "REPa");
	sprintf(spNetName[WDGeatj_id], "%s", "WDGj");
	sprintf(spNetName[WDGeata_id], "%s", "WDGa");
	sprintf(spNetName[WHBeatj_id], "%s", "WHBj");
	sprintf(spNetName[WHBeata_id], "%s", "WHBa");
	sprintf(spNetName[WHSeatj_id], "%s", "WHSj");
	sprintf(spNetName[WHSeata_id], "%s", "WHSa");
	sprintf(spNetName[WHTeatj_id], "%s", "WHTj");
	sprintf(spNetName[WHTeata_id], "%s", "WHTa");
	sprintf(spNetName[DLpred_id], "%s", "DL");
	sprintf(spNetName[DLsedpred_id], "%s", "DLsed");
	sprintf(spNetName[DRpred_id], "%s", "DR");
	sprintf(spNetName[DRsedpred_id], "%s", "DRsed");
	sprintf(spNetName[DCpred_id], "%s", "DC");
	sprintf(spNetName[DCsedpred_id], "%s", "DCsed");

	/* Pair up invertebrate groups and their names as strings (to aid in writing output) */
	sprintf(spInvName[PLinv_id], "%s", "PL");
	sprintf(spInvName[PSinv_id], "%s", "PS");
	sprintf(spInvName[ZSinv_id], "%s", "ZS");
	sprintf(spInvName[ZMinv_id], "%s", "ZM");
	sprintf(spInvName[ZLinv_id], "%s", "ZL");
	sprintf(spInvName[ZGinv_id], "%s", "ZG");
	sprintf(spInvName[CEPinv_id], "%s", "CEP");
	sprintf(spInvName[PWNinv_id], "%s", "PWN");
	sprintf(spInvName[PBinv_id], "%s", "PB");
	sprintf(spInvName[BBinv_id], "%s", "BB");
	sprintf(spInvName[BOinv_id], "%s", "BO");
	sprintf(spInvName[BDinv_id], "%s", "BD");
	sprintf(spInvName[BCinv_id], "%s", "BC");
	sprintf(spInvName[BFSinv_id], "%s", "BFS");
	sprintf(spInvName[BFFinv_id], "%s", "BFF");
	sprintf(spInvName[BFDinv_id], "%s", "BFD");
	sprintf(spInvName[BGinv_id], "%s", "BG");
	sprintf(spInvName[BMSinv_id], "%s", "BMS");
	sprintf(spInvName[BMLinv_id], "%s", "BML");
	sprintf(spInvName[BMDinv_id], "%s", "BMD");
	sprintf(spInvName[MAinv_id], "%s", "MA");
	sprintf(spInvName[SGinv_id], "%s", "SG");
	sprintf(spInvName[MBinv_id], "%s", "MB");
	sprintf(spInvName[DLinv_id], "%s", "DL");
	sprintf(spInvName[DLsedinv_id], "%s", "DLsed");
	sprintf(spInvName[DRinv_id], "%s", "DR");
	sprintf(spInvName[DRsedinv_id], "%s", "DRsed");
	sprintf(spInvName[DCinv_id], "%s", "DC");
	sprintf(spInvName[DCsedinv_id], "%s", "DCsed");

	return;

}

/******************** Free assessment arrays ***************************/
void freeAssess(MSEBoxModel *bm)
{
	printf("Freeing assessment specific arrays\n");

	c_free2d(spNetName);
	c_free2d(spInvName);
    d_free2d(lwprm);
	d_free1d(limaxi);
	d_free2d(qprm);
	d_free2d(aprm);
    i_free1d(samplesize);
	i_free1d(CON);
	d_free2d(detrit_import);
	d_free1d(DiscardFate);
	d_free1d(Rmax);
	d_free1d(avginvsze);
	i_free1d(InOffshorei);	
	d_free2d(dietpref);
	d_free1d(samplearea);
	d_free1d(totalarea);
	d_free1d(zonearea);
	i_free1d(SPfishedid);
    i_free1d(SPAguildid);
	i_free1d(SPpreyid);
    d_free2d(biolbiom);	
	d_free2d(bioleat);
	d_free2d(biolprod);
	d_free4d(biolVERTinfo);
    d_free2d(phys);
	d_free2d(physprocess);
	d_free4d(individVERTinfo);    
	d_free3d(invstockinfo); 
	d_free3d(pop_fraction);
	d_free2d(samplebiom);	
	d_free2d(sampleeat);
	d_free2d(samplephys);
	d_free2d(sampleprocess);
    d_free2d(sampleprod);
	d_free3d(stockinfo);    
	d_free4d(agelengthkey);
	d_free4d(agebins);
	d_free4d(fishery);
	d_free2d(samplenums);
	d_free5d(sizebins);
	d_free2d(inshorediet);
	d_free2d(intruediet);
	d_free2d(offshorediet);
	d_free2d(offtruediet);
	d_free2d(totareadiet);
	d_free2d(tottruediet);
	d_free2d(TL);
	d_free2d(trueTL);
	d_free2d(altavailfood);
	d_free2d(availfood);
	d_free2d(biom);
	d_free3d(globalnums);
	i_free3d(nsq);
	d_free2d(nums);
	d_free2d(oldbaby);
	d_free1d(totn);	
	d_free3d(totnums);
	d_free2d(totsamplebiom);
	d_free2d(biomnetwk);
	d_free2d(eatnetwk);
	d_free2d(exportnetwk);
	d_free2d(importnetwk);
	d_free2d(mortnetwk);
	d_free2d(prodnetwk);
	d_free2d(respnetwk);
	d_free2d(coefftmat);
	d_free1d(contribvert);
	d_free3d(cvsample);
	i_free2d(divfn);
	i_free2d(divsp);
	d_free1d(food);
	d_free1d(fooditems);
	d_free2d(globalfledge);
	d_free2d(globalpd);
	d_free1d(mineat);
	i_free1d(numsort);
	d_free2d(oi);
	d_free2d(PBRglobal);	
	i_free1d(permpivot);
	d_free1d(rhsmat);
	i_free2d(stomachs);
	d_free1d(zasum);
	d_free2d(avgtl);
	d_free1d(cvt);
	d_free3d(endnums);
	d_free3d(endnumsbig);
	d_free1d(disrate);
	i_free2d(divindx);
	d_free2d(fledge);
	d_free2d(habindx);
	d_free2d(monbet);
	d_free2d(netwkindx);
	d_free1d(nppb);
	d_free2d(PBRcat);
	d_free2d(pd);
	d_free2d(pdcat);
	d_free3d(pelbin);
	d_free2d(sedbin);
	d_free1d(soi);
	d_free3d(trophspect);	
	d_free2d(max_lngth);	
	d_free1d(BootResu);
	d_free2d(CData);
	d_free2d(IData);
	d_free2d(IDatahat);
	d_free2d(NEst);
	d_free2d(Resu);
	d_free2d(F);
	d_free2d(P);
	d_free1d(X);
	d_free1d(Y);
	d_free3d(NResult);
	d_free1d(ResultToSort);
	d_free1d(ResultSorted);
	i_free1d(nbsSort);

	return;
}
