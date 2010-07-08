/**
 \file
 \brief Initialises assessment model arrays and reads-in assessment parameters
 \ingroup atassess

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


 02-02-2009 Bec Gorton
 Added code to free up the bm->rand and bm->tassPatchy arrays.
 Also added some code to check that the numsamples will be greater than one.
 If not the code will quit with an error message.
 This check is currently commented out for debugging purposes as its often
 useful to run short models.

 14-04-2009 Bec Gorton
 Changed the code that allocated the CPUETrend array. If pseudo_assess is true
 then space is allocated for each year of the model run regardless of the
 tassessstart value.

 03-01-2009 Beth Fulton
Changed first tassess data to tassesststart+tassessinc (so don't get 3 samples in the first year instead of two)

 22-04-2009 Bec Gorton
 Added the atassesssModule code. This structure is used to contain the
 assessment arrays and state data.

 02-11-2009 Bec Gorton
 Changed the assessment xml file to use the management input file name as a guide.

 09-03-2010 Bec Gorton
 Resized all K_num_vert_sp arrays.

 07-04-2010 Bec Gorton
 Resized the invstockinfo array from bm->K_num_invfished to K_num_tot_sp
 Resized the globalfledge array from K_num_charis to K_num_tot_sp
 Resized the food array from bm->K_num_eweinvert + bm->K_num_detritus to k_num_tot_sp, 2;
 Removed the global array contribvert - its now just a local array in the function that its used.
 Removed the rhsmat and coefftmat arrays - its also now a local array.

 12-04-2010 Bec Gorton
 Resized the oi array.
 Resized all the network arrays from :

 (FPTYPE **) alloc2d(bm->nfzones + 1, bm->K_num_tot_assess + 1);
 to:
 (FPTYPE ***) alloc3d(bm->nfzones + 1, 2, bm->K_num_tot_assess + 1);

 Resized the following:

 bioleat = (FPTYPE **) alloc2d(bm->nbox, bm->K_num_eat);
 biolprod = (FPTYPE **) alloc2d(bm->nbox, bm->K_num_prod);
 to:

 bioleat = (FPTYPE **) alloc2d(bm->nbox, bm->K_num_tot_sp);
 biolprod = (FPTYPE **) alloc2d(bm->nbox, bm->K_num_tot_sp);

 12-05-2010 Bec Gorton
 Resize the sampleprod array to from K_num_prop to K_num_tot_sp.

 14-05-2010 Bec Gorton
 Trunk merge 1558.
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
#include <convertXML.h>

static void Setup_Biased_Sample_Values(MSEBoxModel *bm, FILE *llogfp);

/******************** Assessment models main call routined ***************************/
void initAssess(MSEBoxModel *bm, FILE *llogfp) {

	// int i, b, nk, nyr, max_nbs, nkk, numageclass, maxageclass, nsp, maxspage, spage, numyears, numsamples, nsb, sp, nf, j;
	int i, b, nk, nyr, max_nbs, nkk, numageclass, maxageclass, nsp, maxspage, spage, numyears, numsamples, sp, nf, j;
	FPTYPE max_avail = 0;
	char convertedXMLFileName[50];

	if (verbose)
		fprintf(stderr, "Initialise assessment model\n");

	TINY = 1.0e-20;
	minpool = 1.0e-6;

	/* Allocate memory for the assess structure */
	allocateAssessStruct(bm);

	/* Build the converted filename */
	sprintf(convertedXMLFileName, "%s", bm->assessprmIfname);
	*(strstr(convertedXMLFileName, ".prm")) = '\0';
	strcat(convertedXMLFileName, ".xml");

	/* Convert the input file to XML */
	convertAssessToXML(bm, bm->assessprmIfname, convertedXMLFileName);

	readModelAssessmentParameters(bm, convertedXMLFileName);



	Setup_Biased_Sample_Values(bm, llogfp);

	/* Read the model run parameters */
	//readAssessParams1st(bm->assessprmIfname,bm);

	/* Set up group name vectors (for error message clarity) */
	spNetName = (char **) c_alloc2d(15, bm->K_num_tot_assess);
	spInvName = (char **) c_alloc2d(15, bm->K_num_invert + (bm->K_num_detritus * 2));

	//    printf("Create global assessment box arrays\n");
	//	nsb = max(bm->nsbox_i, bm->nsbox_o);
	//    bm->nsboxes = (int *)i_alloc1d(nsb); //number of sampling locations
	//
	//	bm->nsboxes_other = (int *)i_alloc1d(bm->nsbox_o); //number of sampling locations
	//	bm->nsboxes_intense = (int *)i_alloc1d(bm->nsbox_i); //number of sampling locations
	//
	//    /* form of lwprm assumes
	//    lwprm[0][vert] = li_a = coefficient in allometric relationship between weight and length
	//    lwprm[1][vert] = li_b = exponent in allometric relationship between weight and length
	//    lwprm[2][vert] = size of length bin
	//    lwprm[3][vert] = size length bin start with (so if 0 then first bin size <= length bin
	//    but if x then first bin size <= length bin + x
	//    */
	//    printf("Create global assessment parameter arrays\n");
	// lwprm = (FPTYPE **)alloc2d(bm->K_num_vert_sp,4);
	//limaxi = (FPTYPE *)alloc1d(bm->K_num_impacted_sp);
	/* form of qprm assumes
	 qprm[0][fish] = q_lsm = length half the population is selected
	 qprm[1][fish] = q_sigma = spread of selectivity curve
	 qprm[2][fish] = selcurve = flag for selectivity curve
	 */
	//    qprm = (FPTYPE **)alloc2d(bm->K_num_fisheries,3);
	//
	//    /* form of qprm assumes
	//    qprm[chrt][fish] = availability of chrt of fish to fishing gear
	//    (to save memory, adults treated as same chrt as have same availability)
	//    */
	//    aprm = (FPTYPE **)alloc2d(bm->K_num_fisheries,bm->K_num_vert_sp);
	//
	//
	//    /* identifier as producer or consumer
	//    CON = 0 if a non-consumer, 1 for consumer */
	//    printf("Create assessment consumer parameter vectors\n");
	//    CON = (int *)i_alloc1d(bm->K_num_tot_assess);
	//
	//    /* detritus inputs and flows */
	//    printf("Create assessment detritus flow vectors\n");
	//    detrit_import = (FPTYPE **)alloc2d(bm->nfzones,bm->K_num_detritus);
	//    DiscardFate = (FPTYPE *)alloc1d(bm->K_num_detritus);
	//
	//    /* PBR parameters */
	//    printf("Create assessment PBR parameter vector\n");
	//    Rmax = (FPTYPE *)alloc1d(bm->K_num_vert_sp+1);
	//
	//    /* Create vector of average invertebrate sizes */
	//    printf("Create assessment average invertebrate size parameter vector\n");
	//    avginvsze = (FPTYPE *)alloc1d(bm->K_num_invert);
	//
	//    /* Classification of zone as inshore or offshore */
	//    printf("Create assessment inshore-offshore classification vector\n");
	//    InOffshorei = (int *)i_alloc1d(bm->nfzones);

	/* Read the rest of the model run parameters */
	printf("Read the rest of the parameter values\n");

	//readAssessParams2nd(bm->assessprmIfname,bm);

	/* Setup preference matrix array */
	//dietpref = (FPTYPE **)alloc2d(bm->K_num_tot_assess,bm->K_num_tot_assess);
	dietpref = (FPTYPE ****) d_alloc4d(2, bm->K_num_tot_sp, 2, bm->K_num_tot_sp);

	/* Copy over consumer status to integer vector and free read-in vector
	 in setPreferenceMatrix() */
	//    for (i=0; i<bm->K_num_tot_assess; i++)
	//        CON[i] = (int)(CONii[i]);

	/**** Memory allocation *******************************************************/
	/* NOTES on arrays - particularly sampling arrays and what each vetcor is storing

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
	samplearea = (FPTYPE *) alloc1d(bm->nsbox);
	totalarea = (FPTYPE *) alloc1d(bm->nsbox);
	zonearea = (FPTYPE *) alloc1d(bm->nfzones);
    zoneboxes = (int *)i_alloc1d(bm->nfzones);

	/* Id arrays */
	SPfishedid = (int *) i_alloc1d(bm->K_num_invfished);
	SPAguildid = (int *) i_alloc1d(bm->K_num_invert);
	SPmappreyid = (int *) i_alloc1d(bm->K_num_tot_assess);
	SPpreyid = (int *) i_alloc1d(bm->K_num_tot_assess);

	/* Data storage */
	//biolbiom = (FPTYPE **)alloc2d(bm->nbox,bm->K_num_invert+bm->K_num_detritus);
	biolbiom = (FPTYPE ***) alloc3d(2, bm->nbox, bm->K_num_tot_sp);
	bioleat = (FPTYPE **) alloc2d(bm->nbox, bm->K_num_tot_sp);
	biolprod = (FPTYPE **) alloc2d(bm->nbox, bm->K_num_tot_sp);
	biolVERTinfo = (FPTYPE ****) alloc4d(bm->nbox, bm->K_num_cohorts, bm->K_num_tot_sp, 7);

	phys = (double **)d_alloc2d(bm->nbox,num_sampled_phy_id);
	physprocess = (FPTYPE **) alloc2d(bm->nbox, 3);

	/* Sampled data (mostly fisheries independent) */
	individVERTinfo = (FPTYPE *****) d_alloc5d(2, bm->nfzones, bm->K_num_vert_sp, bm->K_num_size, K_num_individ_char);
	invstockinfo = (FPTYPE ****) alloc4d(2, bm->nfzones, bm->K_num_tot_sp, 3);
	pop_fraction = (FPTYPE ***) alloc3d(bm->nfzones, bm->K_num_vert_sp, 2);
	samplebiom = (FPTYPE ***) alloc3d(2, bm->nfzones, bm->K_num_tot_sp);
	sampledetbiom = (FPTYPE ****) alloc4d(2, bm->nfzones, 2, bm->K_num_detritus);
	sampleeat = (FPTYPE ***) alloc3d(2, bm->nfzones, bm->K_num_tot_sp);
	samplephys = (FPTYPE ***) alloc3d(2, bm->nfzones, num_sampled_phy_id - 2); // Don't need to sample depth and area.
	sampleprocess = (FPTYPE ***) alloc3d(2, bm->nfzones, 3);
	sampleprod = (FPTYPE ***) alloc3d(2, bm->nfzones, bm->K_num_tot_sp);
	stockinfo = (FPTYPE ****) alloc4d(2, bm->nfzones, bm->K_num_vert_sp, 11);

	/* Fisheries data */
	agelengthkey = (FPTYPE *****) d_alloc5d(2, bm->nfzones, bm->K_num_vert_sp, bm->maxage, bm->K_num_size);
	agebins = (FPTYPE *****) d_alloc5d(2, bm->K_num_size, bm->maxage, bm->nfzones, bm->K_num_vert_sp);
	fishery = (FPTYPE *****) d_alloc5d(2, bm->nbox, bm->K_num_tot_sp, bm->K_num_fisheries, 3);
	samplenums = (FPTYPE **) alloc2d(3, bm->K_num_sampleage);
	sizebins = (FPTYPE ******) d_alloc6d(2, 2, bm->K_num_size, bm->nfzones, bm->K_num_vert_sp, 5);

	/* Diet information */
	//	inshorediet = (FPTYPE **) alloc2d(bm->K_num_tot_assess, bm->K_num_tot_assess);
	//	intruediet = (FPTYPE **) alloc2d(bm->K_num_tot_assess, bm->K_num_tot_assess);
	//	offshorediet = (FPTYPE **) alloc2d(bm->K_num_tot_assess, bm->K_num_tot_assess);
	//	offtruediet = (FPTYPE **) alloc2d(bm->K_num_tot_assess, bm->K_num_tot_assess);
	//	totareadiet = (FPTYPE **) alloc2d(bm->K_num_tot_assess, bm->K_num_tot_assess);
	//	tottruediet = (FPTYPE **) alloc2d(bm->K_num_tot_assess, bm->K_num_tot_assess);

	inshorediet = (FPTYPE ****) alloc4d(2, bm->K_num_tot_sp, 2, bm->K_num_tot_sp);
	intruediet = (FPTYPE ****) alloc4d(2, bm->K_num_tot_sp, 2, bm->K_num_tot_sp);
	offshorediet = (FPTYPE ****) alloc4d(2, bm->K_num_tot_sp, 2, bm->K_num_tot_sp);
	offtruediet = (FPTYPE ****) alloc4d(2, bm->K_num_tot_sp, 2, bm->K_num_tot_sp);
	totareadiet = (FPTYPE ****) alloc4d(2, bm->K_num_tot_sp, 2, bm->K_num_tot_sp);
	tottruediet = (FPTYPE ****) alloc4d(2, bm->K_num_tot_sp, 2, bm->K_num_tot_sp);
	TL = (FPTYPE ***) alloc3d(2, bm->K_num_tot_sp, 6);
	trueTL = (FPTYPE ***) alloc3d(2, bm->K_num_tot_sp, 6);

	/*
	 * Replace K_num_tot_assess with
	 * [k_num_tot_sp][2] to allow for adult juv values.
	 * Just not sure what to do about the sediment values
	 * If i include these i end up with a 6D array which is just silly
	 *
	 * I could just have a WC or SED value for the prey as detritus is not a predator.
	 *
	 * So it would be:
	 * K_num_tot_sp, 2, K_num_tot_sp, 2, 2
	 */
	//inshorediet = (FPTYPE **) alloc2d(bm->K_num_tot_assess, bm->K_num_tot_assess);

	/* Temporary data processing arrays */
	maxageclass = 0;
	for (nsp = 0; nsp < bm->K_num_vert_sp; nsp++) {
		if (!FunctGroupArray[nsp].speciesParams[AgeClassSize_id])
			quit("%s ageclass size set to 0 in biology.prm correct this and restart (set to 1 if group not active)\n", FunctGroupArray[nsp].groupCode);

		if (FunctGroupArray[nsp].speciesParams[AgeClassSize_id] > maxageclass)
			maxageclass = (int) (FunctGroupArray[nsp].speciesParams[AgeClassSize_id]);
	}
	numageclass = maxageclass * bm->K_num_cohorts;

	altavailfood = (FPTYPE ****) alloc4d(2, bm->K_num_tot_sp, 2, bm->K_num_tot_sp);
	availfood = (FPTYPE ****) alloc4d(2, bm->K_num_tot_sp, 2, bm->K_num_tot_sp);
	biom = (FPTYPE ***) alloc3d(2, bm->nfzones, bm->K_num_vert_sp);
	globalnums = (FPTYPE ***) alloc3d(2, 2, bm->K_num_macrofauna - bm->K_num_bacteria);
	nsq = (int ****) i_alloc4d(2, bm->K_num_size, bm->nfzones, bm->K_num_vert_sp);
	nums = (FPTYPE **) alloc2d(2, bm->K_num_macrofauna - bm->K_num_bacteria);
	num_nyr = (FPTYPE **) alloc2d(2, numageclass);
	oldbaby = (FPTYPE ***) alloc3d(2, bm->nfzones, bm->K_num_charis);
	totn = (FPTYPE *) alloc1d(3);
	totnums = (FPTYPE ***) alloc3d(bm->nfzones, bm->K_num_vert_sp, 4);
	totsamplebiom = (FPTYPE **) alloc2d(bm->nfzones + 1, 3);
	checkedz = (int *) i_alloc1d(bm->nfzones);

	/* Network calculation arrays */
	biomnetwk = (FPTYPE ***) alloc3d(bm->nfzones + 1, 2, bm->K_num_tot_sp + 1);
	eatnetwk = (FPTYPE ***) alloc3d(bm->nfzones + 1, 2, bm->K_num_tot_sp + 1);
	exportnetwk = (FPTYPE ***) alloc3d(bm->nfzones + 1, 2, bm->K_num_tot_sp + 1);
	importnetwk = (FPTYPE ***) alloc3d(bm->nfzones + 1, 2, bm->K_num_tot_sp + 1);
	mortnetwk = (FPTYPE ***) alloc3d(bm->nfzones + 1, 2, bm->K_num_tot_sp + 1);
	prodnetwk = (FPTYPE ***) alloc3d(bm->nfzones + 1, 2, bm->K_num_tot_sp + 1);
	respnetwk = (FPTYPE ***) alloc3d(bm->nfzones + 1, 2, bm->K_num_tot_sp + 1);

	/* Network indice calculation arrays */
	//coefftmat = (FPTYPE **) alloc2d(bm->K_num_tot_assess, bm->K_num_tot_assess);
	//contribvert = (FPTYPE **) alloc2d(bm->K_num_tot_sp, 2);
	cvsample = (FPTYPE ***) alloc3d(bm->nfzones, bm->K_num_tot_sp, 3);
	divfn = (int **) i_alloc2d(bm->nfzones, bm->K_num_vert_sp);
	divsp = (int **) i_alloc2d(bm->nfzones, bm->K_num_invert + bm->K_num_vert_sp);
    sampledSigma = (double **)d_alloc2d(bm->nfzones, bm->K_num_tot_assess+1);
    cvphys = (double ***)d_alloc3d(bm->nfzones,num_sampled_phy_id+1,3);
    physicalSigma = (double **)d_alloc2d(bm->nfzones, num_sampled_phy_id);

	/* Allow for the sediment and wc value of detritus  - could possibly be smarter about this or split them.*/
	//food = (FPTYPE *) alloc2d(2, bm->K_num_tot_sp);

	globalfledge = (FPTYPE **) alloc2d(bm->K_num_tot_sp, 3);
	globalpd = (FPTYPE **) alloc2d(6, 2);
	// mineat = (FPTYPE *)alloc1d(bm->nfzones);
	mineat = AllocInit2DArrayDouble(2, bm->nfzones + 1, MAXDOUBLE);
	numsort = (int *) i_alloc1d(bm->K_num_macrofauna - bm->K_num_bacteria);
	oi = (FPTYPE ***) alloc3d(2, bm->K_num_tot_sp, 3);
	PBRglobal = (FPTYPE **) alloc2d(2, bm->K_num_tot_sp);
	permpivot = (int *) i_alloc1d(bm->K_num_tot_assess + 1);
	//rhsmat = (FPTYPE *) alloc1d(bm->K_num_tot_assess);
	stomachs = (int **) i_alloc2d(2, bm->K_num_tot_sp);
	zasum = (FPTYPE *) alloc1d(bm->nfzones + 1);

	/* Arrays for indices */
	avgtl = (FPTYPE **) alloc2d(bm->nfzones + 2, 8);
	cvt = (FPTYPE *) alloc1d(bm->nfzones + 1);
	endnums = (FPTYPE ***) alloc3d(bm->nfzones + 1, 2, bm->K_num_abcbin);
	endnumsbig = (FPTYPE ***) alloc3d(bm->nfzones + 1, 2, bm->K_num_abcbin - bm->K_num_microfauna + bm->K_num_bacteria); // as K_num_microfauna includes K_num_bacteria
	disrate = (FPTYPE *) alloc1d(bm->nfzones + 1);
	divindx = (int **) i_alloc2d(bm->nfzones + 1, 2);
	fledge = (FPTYPE **) alloc2d(bm->nfzones + 1, bm->K_num_charis * 2);
	habindx = (FPTYPE **) alloc2d(bm->nfzones + 1, 2);
	monbet = (FPTYPE **) alloc2d(bm->nfzones + 1, 2);
	netwkindx = (FPTYPE **) alloc2d(bm->nfzones + 1, K_netwk_properties);
	nppb = (FPTYPE *) alloc1d(bm->nfzones + 1);
	PBRcat = (FPTYPE **) alloc2d(bm->nfzones + 1, bm->K_num_vert_sp + 1);
	pd = (FPTYPE **) alloc2d(bm->nfzones + 1, 3);
	pdcat = (FPTYPE **) alloc2d(bm->nfzones + 1, 3);
	pelbin = (FPTYPE ***) alloc3d(bm->nfzones + 1, 2, bm->K_num_pelbin);
	sedbin = (FPTYPE **) alloc2d(bm->nfzones + 1, bm->K_num_sedbin);
	soi = (FPTYPE *) alloc1d(bm->nfzones + 1);
	trophspect = (FPTYPE ***) alloc3d(bm->nfzones + 2, 2, bm->K_num_trophbin);

	max_lngth = (FPTYPE **) alloc2d(3, bm->nfzones + 1);
	bm->rep_box_of_zone = (int ***)i_alloc3d(2, bm->nfzones, bm->K_num_tot_sp);

	/* Stock assessment arrays */
	if (bm->tassessstart > bm->tstop){
		if(bm->pseudo_assess == TRUE){
			nyr = (int)floor(ROUNDGUARD + ((bm->tstop - bm->tstart)/(86400.0*365.0) + 1.0));
		}else
			nyr = 1;
	}else{
		nyr = (int)floor(ROUNDGUARD + (((bm->tstop / 86400.0) - bm->tassessstart)/365.0 + 1.0));
	}

	CPUEtrend = (FPTYPE **) alloc2d(nyr, bm->K_num_fished_sp);

	nk = bm->K_num_cohorts * nyr + 1;
	BootResu = (FPTYPE *) alloc1d(nk);
	CData = (FPTYPE **) alloc2d(bm->K_num_cohorts, nyr);
	IData = (FPTYPE **) alloc2d(bm->K_num_cohorts, nyr);
	IDatahat = (FPTYPE **) alloc2d(bm->K_num_cohorts, nyr);

	if (bm->K_num_cohorts > num_est_prm)
		nk = bm->K_num_cohorts;
	else
		nk = num_est_prm;

	NEst = (FPTYPE **) alloc2d(nk, nyr);
	Resu = (FPTYPE **) alloc2d(nk, nyr);
	F = (FPTYPE **) alloc2d(nk, nyr);
	P = (FPTYPE **) alloc2d(nk, nk);
	X = (FPTYPE *) alloc1d(nk);
	Y = (FPTYPE *) alloc1d(nk);

	nkk = (int) floor(ROUNDGUARD + (floor(bm->tstop / 365.0)));
	if (nkk < 1)
		nkk = 1;
	XX = (FPTYPE *) alloc1d(nkk);
	YY = (FPTYPE *) alloc1d(nkk);

	max_nbs = 0;
	for (i = 0; i < bm->K_num_fished_sp; i++) {
		nk = bm->SPid[i];
		if ((int) (FunctGroupArray[i].speciesParams[assess_bootstrap_id]) > max_nbs)
			max_nbs = (int) (FunctGroupArray[i].speciesParams[assess_bootstrap_id]);
	}

	nk = max_nbs+2;  // One spare in case of overlaps
	NResult = (FPTYPE ***) alloc3d(nk, bm->K_num_cohorts, nyr);
	ResultToSort = (FPTYPE *) alloc1d(nk);
	ResultSorted = (FPTYPE *) alloc1d(nk);
	nbsSort = (int *) i_alloc1d(nk);

	fprintf(llogfp,"nk: %d\n", nk);

	/* Determine maximum vertebrate ageclass size */
	maxspage = 0;
	for (i = 0; i < bm->K_num_tot_sp; i++) {
		if (FunctGroupArray[i].isVertebrate == TRUE) {
			spage = (int) (FunctGroupArray[i].speciesParams[AgeClassSize_id]);
			if (spage > maxspage)
				maxspage = spage;
		}
	}
	zoneVERTpopratio = (FPTYPE ****) alloc4d(bm->nfzones, maxspage, bm->K_num_cohorts, bm->K_num_fished_sp);

	/* Allocate the memory for the vertInfoArray array*/
	//biolInfoArray = (biolInfoStruct ***)malloc(sizeof(biolInfoStruct) * alloc4d(bm->nbox,bm->K_num_cohorts,bm->K_num_vert_sp,7);
	bioInfoArray = malloc(bm->K_num_tot_sp * sizeof(biolInfoStruct **));

	for (i = 0; i < bm->K_num_tot_sp; i++) {
		bioInfoArray[i] = malloc(bm->K_num_cohorts * sizeof(biolInfoStruct *));
		for (j = 0; j < bm->K_num_cohorts; j++) {
			bioInfoArray[i][j] = malloc(bm->nbox * sizeof(biolInfoStruct));
		}
	}

	/* Set up global indexs and constants */
	setConstantSampleID(bm);

	/* Setup preference matrix */
	setPreferenceMatrix(bm, llogfp);

	/* Initialise arrays */
	for (i = 0; i < bm->nfzones; i++) {
		zonearea[i] = 0.0;
		for (b = 0; b < 8; b++)
			avgtl[b][i] = 0.0;
	}

	for (b = 0; b < bm->nsbox; b++) {
		samplearea[b] = 0.0;
		totalarea[b] = 0.0;
	}

	bm->tassess = bm->tassessstart + bm->tassessinc;
	bm->teatassess = bm->tassessstart + bm->teatassessinc;
	datain = 0;
	firstdata = 1;

	numsteps = (int)(floor(364.0/bm->tassessinc + 0.5));
	numsteps_orig = numsteps;

	fprintf(llogfp,"tassess: %e, numsteps: %d, tassessinc: %e, ratio: %e\n", bm->tassess, numsteps, bm->tassessinc, 364.0/bm->tassessinc);

	if(numsteps < 0){
		numsteps_orig = 0;
		numsteps = 1;
	}

	if(bm->flagcont && (numsteps > 0) && ((numsteps * bm->tassessinc) > 364)){
		quit("With the current configuration of tassessinc (%e) which gives numsteps = %d annual samping will fail as would happen after end of year, so won't happen as reset for the new year\n",
			bm->tassessinc, numsteps);
	}

	bm->sample_now = 1;
	bm->annual_assess = 0;
	if(numsteps_orig < 1){
		bm->annual_assess = 1;
	}

	printf("numsteps %d, floor: %e, bracket: %e, annual_assess: %d\n", numsteps, floor(364.0 / bm->tassessinc + 0.5),
			floor(364.0 / bm->tassessinc + 0.5) - 1.0, bm->annual_assess);

	/** Set up random arrays - strating by defining actual arrays **/
	numyears = (int) (ceil((bm->tstop - bm->tstart) / (365.0 * 86400.0)));
	numsamples = (int) (ceil((bm->tstop - bm->tstart) / (bm->minfreq * 86400.0)));

	bm->rand = (FPTYPE ***) alloc3d(numyears, nrand_id, bm->K_num_fished_sp);

	/* Numsamples +1 for time 0 and extra +1 for time after tstop (never executed but so don't trip nextij++) */
	bm->tassPatchy = (FPTYPE **) d_alloc2d(2, numsamples + 2);

	if (bm->flagrandom == 1) {
		if (bm->flaggen == 1) {
			/* Generate and record random numbers */
			for (b = 0; b < numsamples; b++) {
				bm->tassPatchy[b][tass_id] = bm->tassessinc / drandom(bm->minfreq, bm->maxfreq);
				bm->tassPatchy[b][tasseat_id] = bm->teatassessinc / drandom(bm->minfreq, bm->maxfreq);
			}
			for (i = 0; i < bm->K_num_fished_sp; i++) {
				for (b = 0; b < numyears; b++) {
					bm->rand[i][startN_id][b] = Add_Error(flagprms, 1.0, k_avgprms, k_varprms);
					bm->rand[i][calcF_id][b] = Add_Error(flagprms, 1.0, k_avgprms, k_varprms);
					bm->rand[i][calcM_id][b] = Add_Error(flagprms, 1.0, k_avgprms, k_varprms);
				}
			}
			WriteRandom(bm, numyears, numsamples);
		} else {
			/* Read in random numbers */
			//readRandParams(bm->assessprmIfname,bm, numsamples, numyears);
		}
	} else {
		/* No randomisation so make all scalars 1.0 */
		for (b = 0; b < numsamples; b++) {
			bm->tassPatchy[b][tass_id] = 1.0;
			bm->tassPatchy[b][tasseat_id] = 1.0;
		}
		for (i = 0; i < bm->K_num_fished_sp; i++) {
			for (b = 0; b < numyears; b++) {
				bm->rand[i][startN_id][b] = 1.0;
				bm->rand[i][calcF_id][b] = 1.0;
				bm->rand[i][calcM_id][b] = 1.0;
			}
		}
	}

	/* No patch sampling so set scalar to 1.0 */
	if (bm->flagpatchy != 1) {
		for (b = 0; b < numsamples; b++) {
			bm->tassPatchy[b][tass_id] = 1.0;
			bm->tassPatchy[b][tasseat_id] = 1.0;
		}
	}
	nextij = 0;
	nexteatij = 0;

	/* Find the primary fishery to sample */
	for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
		if (FunctGroupArray[sp].isVertebrate == TRUE) {
			max_avail = 0;
			for (nf = 0; nf < bm->K_num_fisheries; nf++) {
				if (aprm[sp][nf] > max_avail) {
					FunctGroupArray[sp].speciesParams[primary_fishery_id] = nf;
					max_avail = aprm[sp][nf];
				}
			}
		}
	}

	Open_Attribute_Files(bm);
	Open_Index_Files(bm);

	return;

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
	for (b = 0; b < bm->K_num_invert; b++)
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
	SPfishedid[CEPguild_id - CEPguild_id] = CEPinv_id;
	SPfishedid[PWNguild_id - CEPguild_id] = PWNinv_id;
	SPfishedid[BFSguild_id - CEPguild_id] = BFSinv_id;
	SPfishedid[BFFguild_id - CEPguild_id] = BFFinv_id;
	SPfishedid[BFDguild_id - CEPguild_id] = BFDinv_id;
	SPfishedid[BGguild_id - CEPguild_id] = BGinv_id;
	SPfishedid[BMDguild_id - CEPguild_id] = BMDinv_id;
	SPfishedid[BMLguild_id - CEPguild_id] = BMLinv_id;
	SPfishedid[BMSguild_id - CEPguild_id] = BMSinv_id;
	SPfishedid[ZLguild_id - CEPguild_id] = ZLinv_id;
	SPfishedid[BCguild_id - CEPguild_id] = BCinv_id;
	SPfishedid[MBguild_id - CEPguild_id] = MBinv_id;
	SPfishedid[MAguild_id - CEPguild_id] = MAinv_id;
	SPfishedid[ZGguild_id - CEPguild_id] = ZGinv_id;
	SPfishedid[BDguild_id - CEPguild_id] = BDinv_id;
	SPfishedid[SGguild_id - CEPguild_id] = SGinv_id;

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
	SPpreyid[DLpred_id] = DLinv_id;
	SPpreyid[DLsedpred_id] = DLsedinv_id;
	SPpreyid[DRpred_id] = DRinv_id;
	SPpreyid[DRsedpred_id] = DRsedinv_id;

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
	sprintf(spNetName[PLpred_id], "%s", "PL");
	sprintf(spNetName[DFpred_id], "%s", "DF");
	sprintf(spNetName[PSpred_id], "%s", "PS");
	sprintf(spNetName[ZSpred_id], "%s", "ZS");
	sprintf(spNetName[ZMpred_id], "%s", "ZM");
	sprintf(spNetName[ZLpred_id], "%s", "ZL");
	sprintf(spNetName[ZGpred_id], "%s", "ZG");
	sprintf(spNetName[CEPpred_id], "%s", "CEP");
	sprintf(spNetName[PWNpred_id], "%s", "PWN");
	sprintf(spNetName[BDpred_id], "%s", "BD");
	sprintf(spNetName[BDpred_id], "%s", "BD");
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
	sprintf(spNetName[FVBeatj_id], "%s", "FVBj");
	sprintf(spNetName[FVBeata_id], "%s", "FVBa");
	sprintf(spNetName[FVTeatj_id], "%s", "FVTj");
	sprintf(spNetName[FVTeata_id], "%s", "FVTa");
	sprintf(spNetName[FVOeatj_id], "%s", "FVOj");
	sprintf(spNetName[FVOeata_id], "%s", "FVOa");
	sprintf(spNetName[FMMeatj_id], "%s", "FMMj");
	sprintf(spNetName[FMMeata_id], "%s", "FMMa");
	sprintf(spNetName[FMNeatj_id], "%s", "FMNj");
	sprintf(spNetName[FMNeata_id], "%s", "FMNa");
	sprintf(spNetName[FBPeatj_id], "%s", "FBPj");
	sprintf(spNetName[FBPeata_id], "%s", "FBPa");
	sprintf(spNetName[FDDeatj_id], "%s", "FDDj");
	sprintf(spNetName[FDDeata_id], "%s", "FDDa");
	sprintf(spNetName[FDEeatj_id], "%s", "FDEj");
	sprintf(spNetName[FDEeata_id], "%s", "FDEa");
	sprintf(spNetName[FDSeatj_id], "%s", "FDSj");
	sprintf(spNetName[FDSeata_id], "%s", "FDSa");
	sprintf(spNetName[FDMeatj_id], "%s", "FDMj");
	sprintf(spNetName[FDMeata_id], "%s", "FDMa");
	sprintf(spNetName[FDPeatj_id], "%s", "FDPj");
	sprintf(spNetName[FDPeata_id], "%s", "FDPa");
	sprintf(spNetName[FDBeatj_id], "%s", "FDBj");
	sprintf(spNetName[FDBeata_id], "%s", "FDBa");
	sprintf(spNetName[FDCeatj_id], "%s", "FDCj");
	sprintf(spNetName[FDCeata_id], "%s", "FDCa");
	sprintf(spNetName[FDOeatj_id], "%s", "FDOj");
	sprintf(spNetName[FDOeata_id], "%s", "FDOa");
	sprintf(spNetName[FDFeatj_id], "%s", "FDFj");
	sprintf(spNetName[FDFeata_id], "%s", "FDFa");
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
	sprintf(spNetName[WHBeatj_id], "%s", "WHBj");
	sprintf(spNetName[WHBeata_id], "%s", "WHBa");
	sprintf(spNetName[WHSeatj_id], "%s", "WHSj");
	sprintf(spNetName[WHSeata_id], "%s", "WHSa");
	sprintf(spNetName[WHTeatj_id], "%s", "WHTj");
	sprintf(spNetName[WHTeata_id], "%s", "WHTa");
	sprintf(spNetName[WDGeatj_id], "%s", "WDGj");
	sprintf(spNetName[WDGeata_id], "%s", "WDGa");
	sprintf(spNetName[DLpred_id], "%s", "DL");
	sprintf(spNetName[DLsedpred_id], "%s", "DLsed");
	sprintf(spNetName[DRpred_id], "%s", "DR");
	sprintf(spNetName[DRsedpred_id], "%s", "DRsed");
	sprintf(spNetName[DCpred_id], "%s", "DC");
	sprintf(spNetName[DCsedpred_id], "%s", "DCsed");

	/* Pair up invertebrate groups and their names as strings (to aid in writing output) */
	sprintf(spInvName[PLinv_id], "%s", "PL");
	sprintf(spInvName[DFinv_id], "%s", "DF");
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
void freeAssess(MSEBoxModel *bm) {
	int i, j;
	c_free2d(spNetName);
	c_free2d(spInvName);
	//free2d(lwprm);
	// free1d(limaxi);
	free2d(qprm);
	free2d(aprm);
	//i_free1d(CON);
	free2d(detrit_import);
	free1d(DiscardFate);
	free1d(Rmax);
	free1d(avginvsze);
	i_free1d(InOffshorei);
	d_free4d(dietpref);
	free1d(samplearea);
	free1d(totalarea);
	free1d(zonearea);
    i_free1d(zoneboxes);
	i_free1d(SPfishedid);
	i_free1d(SPAguildid);
	i_free1d(SPpreyid);
	free3d(biolbiom);
	free2d(bioleat);
	free2d(biolprod);
	free4d(biolVERTinfo);
	free2d(phys);
	free2d(physprocess);
	d_free5d(individVERTinfo);
	free4d(invstockinfo);
	free3d(pop_fraction);
	free3d(samplebiom);
	free4d(sampledetbiom);
	free3d(sampleeat);
	free3d(samplephys);
	free3d(sampleprocess);
	free3d(sampleprod);
	free4d(stockinfo);
	d_free5d(agelengthkey);
	d_free5d(agebins);
	d_free5d(fishery);
	free2d(samplenums);
	d_free6d(sizebins);
	//	free2d(inshorediet);
	//	free2d(intruediet);
	//	free2d(offshorediet);
	//	free2d(offtruediet);
	//	free2d(totareadiet);
	//	free2d(tottruediet);
	//
	free4d(inshorediet);
	free4d(intruediet);
	free4d(offshorediet);
	free4d(offtruediet);
	free4d(totareadiet);
	free4d(tottruediet);

	free3d(TL);
	free3d(trueTL);
	free4d(altavailfood);
	free4d(availfood);
	free3d(biom);
	free3d(globalnums);
	i_free4d(nsq);
	free2d(nums);
	free3d(oldbaby);
	free1d(totn);
	free3d(totnums);
	free2d(totsamplebiom);
	free3d(biomnetwk);
	free3d(eatnetwk);
	free3d(exportnetwk);
	free3d(importnetwk);
	free3d(mortnetwk);
	free3d(prodnetwk);
	free3d(respnetwk);
	//free2d(coefftmat);
	//free2d(contribvert);
	free3d(cvsample);
    d_free2d(sampledSigma);
    d_free2d(physicalSigma);
    d_free3d(cvphys);
	i_free2d(divfn);
	i_free2d(divsp);
	//free2d(food);
	free2d(globalfledge);

	free2d(globalpd);
	free2d(mineat);
	i_free1d(numsort);
	free3d(oi);
	free2d(PBRglobal);
	i_free1d(permpivot);
	//free1d(rhsmat);
	i_free2d(stomachs);
	free1d(zasum);
	free2d(avgtl);
	free1d(cvt);
	free3d(endnums);
	free3d(endnumsbig);
	free1d(disrate);
	i_free2d(divindx);
	free2d(fledge);
	free2d(habindx);
	free2d(monbet);
	free2d(netwkindx);
	free1d(nppb);
	free2d(PBRcat);
	free2d(pd);
	free2d(pdcat);
	free3d(pelbin);
	free2d(sedbin);
	free1d(soi);
	free3d(trophspect);
	free2d(max_lngth);
	free1d(BootResu);
	free2d(CData);
	free2d(IData);
	free2d(IDatahat);
	free2d(NEst);
	free2d(Resu);
	free2d(F);
	free2d(P);
	free1d(X);
	free1d(Y);
	free3d(NResult);
	free1d(ResultToSort);
	free1d(ResultSorted);
	i_free1d(nbsSort);
	d_free4d(zoneVERTpopratio);
	i_free1d(SPmappreyid);
	i_free1d(checkedz);
	d_free2d(CPUEtrend);
	d_free2d(num_nyr);
	d_free1d(XX);
	d_free1d(YY);

	free3d(bm->rand);
	free2d(bm->tassPatchy);
	i_free3d(bm->rep_box_of_zone);

	/* Free up the error structure */
	free(spErrorStructure);

	for (i = 0; i < bm->K_num_tot_sp; i++) {
		for (j = 0; j < bm->K_num_cohorts; j++) {
			free(bioInfoArray[i][j]);
		}
		free(bioInfoArray[i]);
	}
	free(bioInfoArray);

	/* Close the output files */
	Close_Attribute_Files(bm);
	Close_Index_Files(bm);

	freeAssessStruct(bm);

	return;
}

static void Set_Species_Biased_Value(ErrorStructure *spErrorStructure, INVERT_TYPES type, int flag, FPTYPE WC_k_avg_bb, FPTYPE WC_k_var_bb,
		FPTYPE SED_k_avg_bb, FPTYPE SED_k_var_bb, FPTYPE k_avg_pp, FPTYPE k_var_pp, FPTYPE k_avg_eat, FPTYPE k_var_eat) {

	spErrorStructure[type].spErrorStructureFlag = flag;
	spErrorStructure[type].k_avg_Biomass[WC] = WC_k_avg_bb;
	spErrorStructure[type].k_var_Biomass[WC] = WC_k_var_bb;
	spErrorStructure[type].k_avg_Biomass[SED] = SED_k_avg_bb;
	spErrorStructure[type].k_var_Biomass[SED] = SED_k_var_bb;
	spErrorStructure[type].k_avg_pp = k_avg_pp;
	spErrorStructure[type].k_var_pp = k_var_pp;
	spErrorStructure[type].k_avg_eat = k_avg_eat;
	spErrorStructure[type].k_var_eat = k_var_eat;
}

static void Setup_Biased_Sample_Values(MSEBoxModel *bm, FILE *llogfp) {

	spKAvg = AllocInit2DArrayDouble(2, NUM_INVERT_TYPES, 0.0);
	spKVar = AllocInit2DArrayDouble(2, NUM_INVERT_TYPES, 0.0);
	//spErrorStructureFlag = AllocInit1DArrayInt(NUM_INVERT_TYPES, 0.0);

	spErrorStructure = (ErrorStructure *) malloc(sizeof(ErrorStructure) * NUM_INVERT_TYPES);

	Set_Species_Biased_Value(spErrorStructure, LG_PHY, flaginvpbiom, k_avgphytl, k_varphytl, 0, 0, k_avgpelpp, k_varpelpp, 0, 0);
	Set_Species_Biased_Value(spErrorStructure, SM_PHY, flaginvpbiom, k_avgphyts, k_varphyts, 0, 0, k_avgpelpp, k_varpelpp, 0, 0);
	// TODO: no values read in for DF and its not handled in code. Need to check with Beth about this.
	Set_Species_Biased_Value(spErrorStructure, DINOFLAG, flagdetbiom, k_avgphyts, k_varphyts, 0, 0, k_avgpelpp, k_varpelpp, 0, 0);

	Set_Species_Biased_Value(spErrorStructure, SM_ZOO, flaginvpbiom, k_avgzoops, k_varzoops, 0, 0, k_avgzoopp, k_varzoopp, k_avgzoopeat, k_varzoopeat);
	Set_Species_Biased_Value(spErrorStructure, LG_ZOO, flaginvpbiom, k_avgzoopl, k_varzoopl, 0, 0, k_avgzoopp, k_varzoopp, k_avgzoopeat, k_varzoopeat);
	Set_Species_Biased_Value(spErrorStructure, CEP, flaginvpbiom, k_avgcep, k_varcep, 0, 0, k_avgcepp, k_varcepp, k_avgcepeat, k_varcepeat);

	Set_Species_Biased_Value(spErrorStructure, SED_EP_FF, flagepibiom, k_avgepif1, k_varepif1, 0, 0, k_avgepi1p, k_varepi1p, k_avgepi1eat, k_varepi1eat);
	Set_Species_Biased_Value(spErrorStructure, SED_EP_OTHER, flagepibiom, k_avgepif1, k_varepif1, 0, 0, k_avgepi2p, k_varepi2p, k_avgepi2eat, k_varepi2eat);

	Set_Species_Biased_Value(spErrorStructure, PWN, k_varepif2, k_avgepif2, k_varepif2, 0, 0, k_avgepi2p, k_varepi2p, k_avgepi2eat, k_varepi2eat);
	Set_Species_Biased_Value(spErrorStructure, MOB_EP_OTHER, k_varepif2, k_avgepif2, k_varepif2, 0, 0, k_avgepi2p, k_varepi2p, k_varepi2eat, k_varepi2eat);

	Set_Species_Biased_Value(spErrorStructure, PL_BACT, flaginvpbiom, k_avgpbact, k_varpbact, 0, 0, k_avgpbactp, k_varpbactp, k_avgpbacteat, k_varpbacteat);
	Set_Species_Biased_Value(spErrorStructure, SED_BACT, flaginvpbiom, k_avgsbact, k_varsbact, 0, 0, k_avgsbactp, k_varsbactp, k_avgsbacteat, k_varsbacteat);

	Set_Species_Biased_Value(spErrorStructure, SM_INF, flaginfbiom, k_avginfs, k_varinfs, 0, 0, k_avginfsp, k_varinfsp, k_avginfseat, k_varinfseat);
	Set_Species_Biased_Value(spErrorStructure, LG_INF, flaginfbiom, k_avginfl, k_varinfl, 0, 0, k_avginflp, k_varinflp, k_avginfleat, k_varinfleat);

	Set_Species_Biased_Value(spErrorStructure, PHYTOBEN, flagepibiom, k_avgppben, k_varppben, 0, 0, k_avgbenpp, k_varbenpp, 0, 0);
	Set_Species_Biased_Value(spErrorStructure, MICROPHTYBENTHOS, flagepibiom, k_avgppben, k_varppben, 0, 0, k_avgbenpp, k_varbenpp, 0, 0);
	Set_Species_Biased_Value(spErrorStructure, SEAGRASS, flagepibiom, k_avgppben, k_varppben, 0, 0, k_avgbenpp, k_varbenpp, 0, 0);

	Set_Species_Biased_Value(spErrorStructure, LAB_DET, flagdetbiom, k_avgldet, k_varldet, 0, 0, 0, 0, 0, 0);
	Set_Species_Biased_Value(spErrorStructure, CARRION, flagdetbiom, k_avgldet, k_varldet, 0, 0, 0, 0, 0, 0);

	Set_Species_Biased_Value(spErrorStructure, REF_DET, flagdetbiom, k_avgrdet, k_varrdet, k_avgrdet, k_varrdet, 0, 0, 0, 0);
	Set_Species_Biased_Value(spErrorStructure, LAB_DET, flagdetbiom, k_avgrdet, k_varrdet, k_avgrdet, k_varrdet, 0, 0, 0, 0);
	Set_Species_Biased_Value(spErrorStructure, CARRION, flagdetbiom, k_avgrdet, k_varrdet, k_avgrdet, k_varrdet, 0, 0, 0, 0);

}
