/*********************************************************************************//**
\file
\brief C file for running the setup of mangement modelsin south east.
\ingroup atmanage

    File:		atmanagesetup.c
	Created:	8/8/2004
	Author:		Beth Fulton,   CSIRO Marine Laboratories,  2004
				Based on work by Ouyang and Fulton for Port Phillip Bay
	Purpose:	C file for running the setup of mangement models
				in south east.

    Note:
 	1. Some names of variables or subroutines are self-explaining.
 	2. In the names or comments, WC means Water Column, Sm Sediment.

    Revisions: 10/8/2004 Created from the msebiolsetup.c file

			   17/8/2004 Moved all the management and effort arrays and parameters here
			      except for FISHERY_prms which is created and initialised in
				  atlantismain.c

			   21/9/2004 Renamed FSL, FSO, FSF, FST and FSG to generic names so apply to
 				   other models/generic case.
 				   FSL -> FDC  (Ling -> Demersal_DC_Fish)
 				   FSO -> FDO  (Orange_Roughy -> Demersal_O_Fish)
 				   FSF -> FDB  (Flathead -> Demersal_B_Fish)
 				   FST -> FVO  (Bluefin_Tuna -> Pisciv_O_Fish)
 				   FSG -> SHB  (Gummy_Shark -> Shark_B)

			   4/10/2004 Added parameter read-ins and array initalisation for
			       new fisheries (ptrawlPWN, dtrawlFBP, midwcZL, trapFDE,
				   dlineFDE, netFDE) and biological groups (BML, BFF, ZL, PWN,
				   FBP, FDE, FDF, FVB, SSK, SHR, SP, REP, WDG)

			   23/10/2004 Added midwcPWN and additional fisheries links

			   18/1/2005 Added bm->FisheriesID and moved all sp_fisheries to nfisheries
				   in readModelFCParameter() and modified initManage() tomatch for
				   the parameter arrays where reading in species specific parameters
				   foreach fishery (so now read in an entry for every fishery and then
				   use bm->FisheriesID tomap to valid fisheries). Also modfified age specific
				   selectivity to match (so read in adult and juvenile arrays for
				   this parameter and then match with correct entry in overall parameter
				   array).

			   19/1/2005 Added Microphytobenthos (MB)

			   8/6/2005 Added mowMA and moved target list from setDemPelFCID() to
				   readFCModelParameter(). Also added readFCTargetValue() to read
				   in strings of target species ids and added the 3 groups FDM, FDP, WHS.

			   15/8/2005 Updated SPtoCATid to include all species now accessible by fisheries
				   (either as target or bycatch)

			   16/8/2005 Replaced numbers in readFCValue calls with read-in type id numbers (no_checking,
				   binary_check, proportion_check, probability_check, integer_check). Also put
				   in default case for all switch statements

			   24/8/2005 Added basket quotas and started adding multiple stock structure and
			       RegionalData so can have regional management, such as regional TACs. Also
				   modified how MPAs read in so can have unlimioted number of rotational
				   and changing MPAs. Readin via Setup_MPA_Lists()

			   1/9/2005 Finished adding multiple stock structure (horizontal and vertical)

			   27/9/2005 Added catch and effort time series usage

			   17/8/2006 Fixed bug with Fcocatch array where reading it in as int not double
			      so always effectively set to zero (in effect)

				5/9/2006 Removed limitation on fisheries per group, so did away
				  with references to bm->FisheriesID and Fisheries_Indices. Kept
				  as legacy code for now, but will ultimately be done away with.

			  14/02/2008 - Bec Gorton

				Started moving the array loading code into functions. Following the standard format
				of using regular expressions for arrays.
				The manage code is being changed to use regular expressions to match the keys in the
				input files. The keys are also added to a hash table.
				When a key is matched to a regular expression it is also found in the has table.
				Each key is stored with a flag that is set to true when it is found in the input file.
				After the entire file is read the array of keys is checked to make sure they were all
				read in. If not an error message is printed and the program quits.

				The regular expressions and their associated functions are in atmanageRegEx.c.
				The hash table is generated in atmanageHashTable.c

			14/04/2008 Beth Fulton
				Added Kreg check so RegionalData array doesn't overflow if lots of regions.
				Also corrected bim to bm->BiM.

			26-05-2008 Bec Gorton
				Changed all references from bm->VERTind to the tracer arrays associated with
				each functional group.

			4/06/2008 Beth Fulton
				Removed Fisheries_Indices and FisheriesID as redundant in the new fully flexible structure

			6/12/2008 Beth Fulton
				Added tEnd_id and tStart_id so can have start and end date for dynamic fisheries

			16/6/2009 Beth Fulton
				Replaced SP_of_Concern[sp] with bm->SP_prms[sp][spconcern_id]

			11/11/2009 Beth Fulton
				Added start_manage_id and end_manage_id so can have more flexible within run management options

			11/11/2009 Beth Fulton
				Added flagADJUSTmanage_id so can tie all forms of management (gear, spatial, effort, TAC, seasons)
				to stock size

			26-04-2010 Bec Gorton
			Fixed a bug in the code that reads in the Effort time series. The code was actually using the Effort
			time series.

			05-05-2010 Bec Gorton
			Added code to initialise the new mFC_scale_id species fishery param. This is used to scale the mFC value
			when the broken stick management strategy is in use. The default value is 1.0 so it shouldn't have any effect
			when this is not turned on.

			25-05-2010 Beth Fulton
			Corrected  bm->SP_prms[b][spconcern_id] read-in as was point to [sp] not [b] originally

			01-02-2011 Beth Fulton
			Put in warning if no residuals for market (it used to cause a fail in econ code, but now just assumes
			zero residuals so warning needed here)

			03-10-2011 Beth Fulton
			Added tac_resetperiod_id read-in and initialised, plus added TotOldCumCatch[sp][nf] and TotOldCumDiscards[sp][nf] to deal with multiyear TAC.

			11-10-2011 Beth Fulton
			Added a check whether bulkTAC and if it is (i.e. multiyear spanning TAC) then apply a multiplication of
			TACamt * tac_resetperiod_id length so that annual size TAC read-in converted to multi-year TAC


************************************************************************************

  Table 1. Summary of Model State Variables.

Description	Symbol					Units
------------------              ------------
Large phytoplankton				PL	mg N m-3
Small phytoplankton	(pico)		PS	mg N m-3
Dinoflagellates					DF	mg N m-3
Seagrass						SG	mg N m-2
Macroalgae						MA	mg N m-2
Microphytobenthos				MB	mg N m-2
Small planktivorous fish        FPS special
Large planktivorous fish        FPL special
Other planktivorous fish        FPO special
Deep piscivorous fish           FVD special
Vulnerable piscivorous fish     FVV special
Shallow piscivorous fish        FVS special
Other piscivorous fish          FVB special
Large piscivorous fish (tuna)   FVT special
Other tuna                      FVO special
Migratory mesopelagics fish     FMM special
Non-migratory mesopelagics fish FMN special
Benthopelagics                  FBP special
Herbivorous demersal fish       FDE special
Shallow demersal fish           FDS special
Other shallow demersal fish     FDB special
Deep demersal fish              FDD special
Other deep demersal fish        FDC special
Longlived deep demersal fish    FDO special
Flat deep demersal fish         FDF special
Protected demersal fish         FDP special
Miscellaneous demersal fish     FDM special
Demersal sharks                 SHD special
Dogfish                         SHC special
Other demersal sharks           SHB special
Pelagic sharks                  SHP special
Reef sharks                     SHR special
Skates and rays                 SSK special
Seabirds                        SB  special
Penguins                        SP  special
Reptiles						REP special
Pinnipeds                       PIN special
Baleen whales                   WHB special
Small toothed whales            WHS special
Toothed whales                  WHT special
Dugongs                         WDG special
Prawns                          PWN mg N m-3
Cephalopods                     CEP mg N m-3
Gelatinous zooplankton			ZG	mg N m-3
Large carnivorous zooplankton	ZL	mg N m-3
Mesozooplankton					ZM	mg N m-3
Small zooplankton				ZS	mg N m-3
Pelagic associated bacteria		PB	mg N m-2
Sedimentary bacteria			BB	mg N m-2
Meiobenthos						BO	mg N m-2
Deposit feeders					BD	mg N m-2
Benthic infaunal carnivores		BC	mg N m-2
Benthic grazers					BG	mg N m-2
Benthic filter feeders shallow	BFS	mg N m-2
Benthic filter feeders deep		BFD	mg N m-2
Other benthic filter feeders	BFF	mg N m-2
Macrozoobenthos	shallow			BMS	mg N m-2
Macrozoobenthos	deep			BMD	mg N m-2
Megazoobenthos      			BML	mg N m-2
Labile detritus					DL	mg N m-3
Refractory detritus				DR	mg N m-3
Carrion							DC	mg N m-3
Dissolved organic nitrogen		DON	mg N m-3
Ammonia							NH	mg N m-3
Nitrate							NO	mg N m-3
Dissolved silica				Si	mg Si m-3
Biogenic silica					DSi	mg Si m-3
Dissolved oxygen				O2	mg O m-3
Light							IRR	W m-2

  Those marked with a + also have Si pool too.
  Those marked special have three pools, a sructural N (mg N individual-1),
  reserve N (mg N individual-1) and numbers (per box)
*************/


/*  Open library routines */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <sjwlib.h>
#include <attime.h>
#include <ctype.h>
#include <atlog.h>
#include "atmanage.h"
#include "atmanagesetup.h"
#include <hash.h>
#include <regex.h>
#include <regExUtil.h>
#include <atlantisutil.h>
#include "atFileConvert.h"
#include "atmanageParamIO.h"


void managePreLoadArrayAllocation ( MSEBoxModel *bm );
void managePostLoadArrayAllocation ( MSEBoxModel *bm );
void postLoadFISHERYParams ( MSEBoxModel *bm, int guild, int i );
int  getMaxFISHERYParmValue ( MSEBoxModel *bm, int paramIndex );
int  getMaxSP_FISHERYParmValue ( MSEBoxModel *bm, int paramIndex );
void setupFisheryPrmStrings(MSEBoxModel *bm);


/********************************************************************//**
 * Initialisation.
 *
 * This routine is to initialise management global data,
 * and is called by main() in transport module.
 *
 * The routine initManage() is called once at the beginning of
 * the run. It carries out the following steps.
 *
 * 1. Read harvest and management parameter files
 *
 * 2. It allocates space for management, catch and effort vectors used in the
 * harvest and management models.
 *
 */
void initManage ( MSEBoxModel *bm, FILE *llogfp )
{
	char convertedFileName[120];
	char   fisheriesfile[120];
	int *impose_classes;	// local array used in setting of flagimposeglobal
	double Wgt = 0, li = 0, wi = 0, w_on_a = 0, li_a = 0, li_b = 0, sel = 0, sel_b = 0, sel_lsm = 0, sel_sigma = 0,
		step1 = 0, step2 = 0, sel1 = 0, sel2 = 0, totTAC = 0, sumnz1 = 0, sumnz2 = 0, vertdistrib = 0, sumBiTAC = 0;
	int fishery_id = 0, guild = 0, nreg = 0, flagimposecatch = 0, flagimposeeffort = 0, nid = 0, flagF = 0,
		nummigsp = 0, sp = 0, b = 0, i = 0, flagrecruit_sp = 0, flagimposediscard = 0, nf = 0,
		nbasket = 0, count_it = 0, ij = 0, age50 = 0, age95 = 0, chrt = 0, sn = 0, rn = 0, sel_curve = 0, age_mat = 0,
		stage = 0, spid = 0, flag_sp = 0, flagspeffortmodel = 0, nimp = 0, maximp = 0, bim = 0, maxdeep = 0, flagfcmpa = 0,
		totaldeep = 0, diffdeep = 0, layerk = 0, k = 0, in_quota = 0, Kreg = 0, no_mEff = 0, has_effort = 0, has_F = 0,
		need_LeverQueue = 0, num_years = 0, tier = 0;
	int nfleets = bm->K_num_fisheries;
	int nfishedtacsp = bm->K_num_fishedtac_sp;
	int nimpactsp = bm->K_num_impacted_sp;
	FILE *infile;

    first_data_done = 0;
    bm->flagimposeglobal = 0;

    printf ( "Initialise fisheries\n" );

    /* Allocate the management module */
    allocateManageStruct(bm);

	setupFisheryPrmStrings(bm);

    if ( !bm->flag_fisheries_on )
    {
        /* If not using fishing don't bother with any of the parameters, set the ID match and leave */
        printf ( "Skipping fisheries as not active\n" );
        bm->SPtoGUILD = ( int * ) i_alloc1d ( K_num_prey );
        bm->GUILDtoSP = ( int * ) i_alloc1d ( bm->K_num_tot_sp );
        bm->reg_season = ( int * ) i_alloc1d ( bm->K_num_reg );
        setSPid ( bm );
        /* Create basket quota management arrays */
        nbasket = 1;
        bm->phased_out = AllocInit2DArrayDouble( nfleets, bm->K_num_fishedtac_sp, 1.0 );
        bm->sp_basket = AllocInit2DArrayInt( nbasket,nimpactsp, Not_fished_id );
        bm->BiTAC_sp = ( double **** ) d_alloc4d ( 2, bm->K_num_impacted_sp, totalreg_id+1, 6 );
        bm->BiTACamt = AllocInit4DArrayDouble ( 6, 2, nfleets, nfishedtacsp , 0.0);
        bm->TACamt = AllocInit3DArrayDouble ( 2, nfleets, nfishedtacsp, 0.0 );
        bm->TAC_over = AllocInit3DArrayInt( nbasket, nfleets, nfishedtacsp, 0);
        bm->TripCatch = AllocInit2DArrayDouble( nfleets, bm->K_num_fishedtac_sp, 0.0 );
        bm->TotCumRecCatch = AllocInit1DArrayDouble( bm->K_num_fishedtac_sp, 0.0 );
        bm->TotCumCatch = AllocInit2DArrayDouble( nfleets, bm->K_num_fishedtac_sp, 0.0 );
        bm->TotOldCumCatch = AllocInit2DArrayDouble( nfleets, bm->K_num_fishedtac_sp, 0.0 );
        bm->TotCumBiCatch = AllocInit2DArrayDouble(nfleets, bm->K_num_fishedtac_sp, 0.0 );
		bm->inQuota = AllocInit2DArrayInt(bm->K_num_impacted_sp, nfleets, 0);
		bm->TotCumDiscards = AllocInit2DArrayDouble( nfleets, bm->K_num_fishedtac_sp, 0.0 );
		bm->TotOldCumDiscards = AllocInit2DArrayDouble( nfleets, bm->K_num_fishedtac_sp, 0.0 );
		return;
    }

    /* Initialise ID array */
    bm->SPtoGUILD = ( int * ) i_alloc1d ( K_num_prey );
    bm->GUILDtoSP = ( int * ) i_alloc1d ( bm->K_num_tot_sp );
    setSPid ( bm );

    /* Init arrays */
    managePreLoadArrayAllocation ( bm );

    /* Build global vectors ******************************************************************
    Using sjwlib routines for doubles and ints but spell it out in standard c for Name case */
    strcpy ( fisheriesfile, bm->fishprmIfname );

	// Build the converted filename
	sprintf(convertedFileName, "con_%s", fisheriesfile);
	// Convert the file.

	// 0 is return is the file is already converted, else 1 is returned.
	if(manage_convertFile(fisheriesfile, convertedFileName) == 1)
	{
		strcpy(fisheriesfile, convertedFileName);
	}

    /* Read fisheries parameters ***************************************************/
    printf ( "Start reading fisheries parameters from %s.\n", fisheriesfile );
    if ( readModelFCParameter ( bm, fisheriesfile, llogfp ) == FALSE )
    {
        fprintf ( llogfp,"Error in fisheries parameter file !! \n" );
        quit ( "Error in fisheries parameter file !! \n" );
    }


    Q_max_num_changes = 1;
    if ( bm->flagchangeq )
        Q_max_num_changes = getMaxSP_FISHERYParmValue(bm, Q_num_changes_id) + 1;

    // Get the max number of discard changes.
    DISCRD_max_num_changes = 1;
    if ( bm->flagchangediscard )
        DISCRD_max_num_changes = getMaxSP_FISHERYParmValue(bm,DISCRD_num_changes_id)  + 1;

    Effort_max_num_changes = 1;
    if ( bm->flagchangeeffort )
        Effort_max_num_changes = getMaxFISHERYParmValue ( bm, EFF_num_changes_id );

    mFC_max_num_changes = getMaxSP_FISHERYParmValue(bm, mFC_num_changes_id) + 1;

    /* Make sure maximum number of events set correctly so arrays don't fail */

    SEL_max_num_changes = 1;
    if ( bm->flagchangesel )
        SEL_max_num_changes = getMaxFISHERYParmValue(bm, SEL_num_changes_id ) + 1;

    P_max_num_changes = 1;
    if ( bm->flagchangep )
        P_max_num_changes = getMaxFISHERYParmValue(bm, P_num_changes_id ) + 1;

    CAP_max_num_changes = 1;
    if ( bm->flagchangecap )
        CAP_max_num_changes = getMaxFISHERYParmValue(bm, CAP_num_changes_id ) + 1;

    SWEPT_max_num_changes = 1;
    if ( bm->flagchangeswept )
        SWEPT_max_num_changes = getMaxFISHERYParmValue(bm, SWEPT_num_changes_id ) + 1;

    TAC_max_num_changes = getMaxFISHERYParmValue(bm, TAC_num_changes_id ) + 1;

	//TODO: This might be a bug - should POP_changes be set to 0 intially?
    POP_changes = 1;
    for ( i=0; i<bm->K_num_ports; i++ )
    {
        POP_changes = (int)max ( (double) POP_changes, bm->Port_info[i][POP_num_changes_id] );
    }

    if ( POP_changes > 0 )
        bm->flagchangepop = 0;

    POP_max_num_changes = 1;
    if ( bm->flagchangepop )
		POP_max_num_changes = POP_changes + 1;

    /* Init arrays */
    managePostLoadArrayAllocation ( bm );

    nbasket = bm->K_num_basket;

    /* Check fishing flag ok */
    if ( ( bm->flagincidmort || bm->flagfinfish ) && !bm->flag_fisheries_on )
        bm->flag_fisheries_on = 1;

    /* Determine if using annual management based on stock or endangered groups sizes
    so can set flag indicating whether or not to keep a tally of total stock size
    for this groups */
    printf ( "Check array sizes needed\n" );
    if ( bm->flagendangered )
        bm->need_pops = 1;

    if ( !bm->need_pops )
    {
        for ( sp=0; sp<bm->K_num_fisheries; sp++ )
        {
            b = ( int ) ( bm->FISHERYprms[sp][flagmanage_id] );
            if ( b )
            {
                bm->need_pops = 1;
                break;
            }
        }
    }
    if ( !bm->need_pops )
    {
        for ( sp=0; sp<bm->K_num_vert_sp; sp++ )
        {
            flagrecruit_sp = ( int ) ( bm->SP_prms[sp][flagrecruit_id] );
            if ( flagrecruit_sp == 3 || flagrecruit_sp > 5 )
                bm->need_pops = 1;
        }
    }

    /* Parameter check *************************************************************/
    if ( bm->FISHERYprms[recfish_id][flageffortmodel_id] == 5 || bm->FISHERYprms[recfish_id][flageffortmodel_id] == 3 )
    {
        bm->FISHERYprms[recfish_id][flageffortmodel_id] = 4;
        fprintf ( llogfp,"Effort model for recreational fishing was set to dynamic effort, this is only appropriate for commerical fleets, so effort model reset to 4\n" );
        warn ( "Effort model for recreational fishing was set to dynamic effort, this is only appropriate for commerical fleets, so effort model reset to 4\n" );
    }

    bm->Council_needed = 0;
    for ( nf=0; nf<bm->K_num_fisheries; nf++ )
    {
        /* Check whether effort model uses previous days effort in setting new effort */
        flagspeffortmodel = ( int ) ( bm->FISHERYprms[nf][flageffortmodel_id] );
        if ( ( flagspeffortmodel < wgt_effort ) || ( flagspeffortmodel == ideal_distrib_effort ) )
        {
            bm->FISHERYprms[nf][flaguse_preveffort_id] = 0;
        }
        else
            bm->FISHERYprms[nf][flaguse_preveffort_id] = 1;
        /* Check to see if need to visit councils in a US-like system */
        flagspeffortmodel = ( int ) ( bm->FISHERYprms[nf][flagmanage_id] );
        bm->FISHERYprms[nf][visitcouncil_id] = 0;
        if ( flagspeffortmodel == cumTACclosure_mgmt )
        {
            bm->Council_needed = 1;
            bm->FISHERYprms[nf][visitcouncil_id] = 1;
        }
    }

	if ( bm->Council_needed &&  bm->K_num_reg > 2 ){
		quit ( "Current US-like management using cumulative trip limits and spatial closures can only support two management regions\n" );
    }

    /* If size based selectivity curves used in fisheries impacting squid warn that
    stage based constant selectivity will be used for cephalopods and prawns */
    if ( bm->FISHERYprms[midwcCEP_id][selcurve_id] > 1 )
    {
        fprintf ( llogfp,"initBiology: size-based selectivity curve set for midwcCEP fishery so stage based selectivity constants adopted for CEP\n" );
        warn ( "initBiology: size-based selectivity curve set for midwcCEP fishery so stage based selectivity constants adopted for CEP\n" );
    }
    if ( bm->FISHERYprms[jigCEP_id][selcurve_id] > 1 )
    {
        fprintf ( llogfp,"initBiology: size-based selectivity curve set for jigCEP fishery so stage based selectivity constants adopted for CEP\n" );
        warn ( "initBiology: size-based selectivity curve set for jigCEP fishery so stage based selectivity constants adopted for CEP\n" );
    }
    if ( bm->FISHERYprms[dtrawlCEP_id][selcurve_id] > 1 )
    {
        fprintf ( llogfp,"initBiology: size-based selectivity curve set for dtrawlCEP fishery so stage based selectivity constants adopted for CEP\n" );
        warn ( "initBiology: size-based selectivity curve set for dtrawlCEP fishery so stage based selectivity constants adopted for CEP\n" );
    }
    if ( bm->FISHERYprms[dtrawlFDB_id][selcurve_id] > 1 )
    {
        fprintf ( llogfp,"initBiology: size-based selectivity curve set for dtrawlFDB fishery so stage based selectivity constants adopted for CEP\n" );
        warn ( "initBiology: size-based selectivity curve set for dtrawlFDB fishery so stage based selectivity constants adopted for CEP\n" );
    }
    if ( bm->FISHERYprms[ptrawlPWN_id][selcurve_id] > 1 )
    {
        fprintf ( llogfp,"initBiology: size-based selectivity curve set for ptrawlPWN fishery so stage based selectivity constants adopted for PWN\n" );
        warn ( "initBiology: size-based selectivity curve set for ptrawlPWN fishery so stage based selectivity constants adopted for PWN\n" );
    }
    /* Setup memory for arrays ***********************************************************/
    printf ( "Create fisheries arrays\n" );

    /* Indices needed to define array size */
    i = 2*bm->K_num_vert_sp + K_num_prey;
    nummigsp = 2*bm->K_num_migout+1;
    sp = 2*bm->K_num_migout+1;
	impose_classes = AllocInit1DArrayInt(K_num_impose_classes, 0 );


    /* Set indices of all tracers and variables */
    InitialiseFCArrays ( bm );
    getCatchIndex ( bm );

    printf ( "Populate fisheries arrays\n" );

    /* Populate arrays ***********************************************************/
    /* Set vertebrate array values (i.e. populate the array with values, which are
    actual parameter values read in previously or defaults to be used if no
    parameters exist) */
    for ( b=0; b<bm->K_num_impacted_sp; b++ )
    {
        bm->SP_prms[b][spconcern_id] = ( int ) ( SP_of_Concernini[b] );

		fprintf(llogfp, "%s spconcern starts: %e\n",  bm->spNAME[b], bm->SP_prms[b][spconcern_id]); 
    }

    maxdeep = bm->wcnz;
    for ( b=0; b<bm->wcnz; b++ )
    {
        /* Determine how much of the effort in the box is applied actually at this depth.
        If considering a an area that is too shallow to have all
        the water column layers present	rescale (done in set-up, result read-in here */

        for ( nf=0; nf<bm->K_num_fisheries; nf++ )
        {
            for ( ij=0; ij<bm->nbox; ij++ )
            {
                totaldeep = bm->boxes[ij].nz;
                if ( b < totaldeep )
                {
                    diffdeep = 0;
                    layerk = 0;
                    if ( totaldeep < maxdeep )
                    {
                        diffdeep = maxdeep - totaldeep;
                        sumnz1 = 0.0;
                        sumnz2 = 0.0;
                        for ( k=0; k<bm->boxes[ij].nz; k++ )
                        {
                            layerk = k + diffdeep;
                            sumnz1 += origEffort_vdistrib[layerk][nf];
                            sumnz2 += origEffort_vdistrib[k][nf];
                        }
                        if ( sumnz1 < sumnz2 )
                        {
                            vertdistrib = origEffort_vdistrib[b][nf] / sumnz2;
                        }
                        else if ( !sumnz1 )
                        {
                            if ( bm->FISHERYprms[nf][flagdempelfishery_id] && ( b == 0 ) )
                            {
                                vertdistrib = 1;
                            }
                            else if ( !bm->FISHERYprms[nf][flagdempelfishery_id] && ( b == totaldeep - 1 ) )
                            {
                                vertdistrib = 1;
                            }
                            else
                            {
                                vertdistrib = 0;
                            }
                        }
                        else
                        {
                            layerk = b + diffdeep;
                            vertdistrib = origEffort_vdistrib[layerk][nf] / sumnz1;
                        }
                    }
                    else
                        vertdistrib = origEffort_vdistrib[b][nf];
                }
                else
                    vertdistrib = 0;
                Effort_vdistrib[ij][b][nf] = vertdistrib;
            }
        }
    }
    d_free2d ( origEffort_vdistrib );

    /* Set up initial BiTAC and regional scalars based on BiTACReg1 and BiTACReg2 */

    /* Read in BiTACs for use later */
    for ( bim=0; bim<6; bim++ )
    {

		/* FIX - need to generalise regional TAC so don't need to use this 2 region - north-south - assumption check */
		if(bm->K_num_active_reg > 2)
			Kreg = 2;
		else
			Kreg = bm->K_num_active_reg;

		/* Get total values and regional splits sorted */
		for(sp=0; sp<bm->K_num_impacted_sp; sp++){

			/* Total combined % of total TAC */
			for(nreg=0; nreg<Kreg; nreg++){
				bm->BiTAC_sp[bim][nreg][sp][now_id] = bm->BiTAC_sp[bim][nreg][sp][old_id];
			}
			for(nreg=0; nreg<2; nreg++){
				bm->BiTAC_sp[bim][totalreg_id][sp][nreg] = bm->BiTAC_sp[bim][0][sp][nreg] + bm->BiTAC_sp[bim][1][sp][nreg];
			}

			/* Regional splits - assumes only two regions and assumes using cumTAC management (US-like system) */
			for(nf=0; nf<bm->K_num_fisheries; nf++){
				if(bm->FISHERYprms[nf][flagmanage_id] == cumTACclosure_mgmt){
					for(nreg=0; nreg<Kreg; nreg++){
						bm->RegionalData[sp][nreg][reg_tac_id] = bm->BiTAC_sp[bim][nreg][sp][now_id] / (bm->BiTAC_sp[bim][totalreg_id][sp][now_id] + small_num);
					}
				}
			}
		}
    }

    /*	Group specific fisheries parameters (fishery specific parameters are
		read in directly in readModelFCParameter()
	*/
    for ( i=0; i<nfleets; i++ )
    {
        if ( bm->FISHERYprms[i][flagmanage_id] == coBRTACtrans_mgmt )
            quit("Code maybe incomplete, contact the idiot who wrote this and ask if the <companion, regional and basket TACs where basket groups can transition to individual TAC> option is complete yet\n" );


		//
        for ( sp=0; sp<bm->K_num_impacted_sp; sp++ )
        {
            postLoadFISHERYParams ( bm, sp, i );
        }

        /* Convert TACs from tonnes to kg */
        for ( guild=0; guild<bm->K_num_impacted_sp; guild++ )
        {
            spid = bm->SPid[guild];

			bm->SP_FISHERYprms[spid][i][trip_lim_id] *= (kg_2_mg / bm->X_CN);

            /* If at MAXDOUBLE already don't rescale */
            if ( bm->SP_FISHERYprms[spid][i][TAC_id] < MAXDOUBLE )
            {
                bm->SP_FISHERYprms[spid][i][TAC_id] *= 1000.0;
                bm->TACamt[guild][i][now_id] *= 1000.0;
                for ( bim=0; bim<6; bim++ )
                {
                    bm->BiTACamt[bim][guild][i][now_id] *= 1000.0;
                }
            }

            /* Convert catch_allowed from tonnes to mg */
//			if(guild == FVD_id){
//				fprintf(llogfp, "%s by %s catch_allowed %e (vs %e)\n", bm->spNAME[guild], bm->fisheryNAME[i], bm->SP_FISHERYprms[guild][i][catch_allowed], no_quota);
//			}

            if ( bm->SP_FISHERYprms[guild][i][catch_allowed] < no_quota )
            {
                bm->SP_FISHERYprms[guild][i][catch_allowed] *= ( t_2_mg / bm->X_CN );
                /* Identify fisheries participating in quotas (catch allowed set to TAC so use catch allowed here) */
				bm->inQuota[i][guild] = 1;
		   }

			if( bm->inQuota[i][guild] )
			{
              for ( bim=0; bim<6; bim++ )
	              bm->BiTACamt[bim][guild][i][now_id] = no_quota;
 			}

            /* Find out what setting of flagimpose global should be */
            for ( nimp=0; nimp <K_num_impose_classes; nimp++ )
            {
                if ( bm->SP_FISHERYprms[guild][i][flagimposecatch_id] > 0 )
                    impose_classes[nimp] += 1;
            }

            /* If using Bulk TAC then scale up TACamt accordingly */
            if( bm->bulkTAC && (bm->SP_prms[sp][tac_resetperiod_id] > 1.0)) {
            	bm->TACamt[guild][i][now_id] *= bm->SP_prms[guild][tac_resetperiod_id];
            }

        }
        if ( !i )
            bm->FISHERYprms[i][flagconflict_id] = 0;

        for ( fishery_id=0; fishery_id<nfleets; fishery_id++ )
        {
            if(gear_conflict[i][fishery_id])
                bm->FISHERYprms[i][flagconflict_id] = 1;
        }
    }

	/* Convert regional BiTAC from proportion to actual TAC for use later */
	for ( guild=0; guild<bm->K_num_impacted_sp; guild++ ){
		for(nreg=0; nreg<bm->K_num_active_reg; nreg++){
			for ( bim=0; bim<6; bim++ )	{
				sumBiTAC = 0;
				for ( i=0; i<nfleets; i++ ){
					sumBiTAC += bm->BiTAC_sp[bim][nreg][guild][now_id] * bm->TACamt[guild][i][now_id];
				}
				bm->BiTAC_sp[bim][nreg][guild][now_id] = sumBiTAC;
			}
		}
	}
    /* Find final flagimposeglobal setting - most common result across all groups */
    maximp = 0;
    for ( nimp=0; nimp<K_num_impose_classes; nimp++ )
    {
        if ( impose_classes[nimp] > maximp )
        {
            maximp = impose_classes[nimp];
            bm->flagimposeglobal = nimp;
        }
    }

    for ( i=0; i<bm->K_num_fished_sp; i++ )
    {
        b = 0;
        for ( fishery_id=0; fishery_id<bm->K_num_fisheries; fishery_id++ )
        {
            if ( bm->SP_FISHERYprms[i][fishery_id][flagimposecatch_id] > 0 )
                b++;
            if ( ( !bm->SP_FISHERYprms[i][fishery_id][FC_reportscale_id] ) && ( bm->SP_FISHERYprms[i][fishery_id][flagimposecatch_id] > 0 ) )
            {
                warn ( "%s fishing for %s imposed catches on, but got reportscale = 0 so no effective catch possible!\n", bm->spNAME[i], bm->fisheryNAME[fishery_id] );
            }
        }
        if ( b > 1 )
            quit ( "%s has > 1 fishery with flagimposecatch = 1 - with current code this will produce erroneously large catch, reset or recode\n", bm->spNAME[i] );
    }

    /* TAC and Fisheries_Indices Check */
    if ( bm->debug == debug_assess )
    {
        for ( sp=0; sp<bm->K_num_fished_sp; sp++ )
        {
            spid = bm->SPid[sp];
            flag_sp = ( int ) ( bm->SP_prms[spid][flag_id] );
            if ( flag_sp )
            {
                totTAC = 0;
                fprintf ( llogfp,"Time: %e %s", bm->dayt, bm->spNAME[spid] );
                for ( nf=0; nf<bm->K_num_fisheries; nf++ )
                {
					in_quota = bm->inQuota[nf][sp];
					if(in_quota){
                   		totTAC += bm->TACamt[sp][nf][now_id];
                    	fprintf ( llogfp," %s=%e", bm->fisheryNAME[nf], bm->TACamt[sp][nf][now_id] );
					}
                }
                if ( totTAC < 0 )
                    totTAC = 0;
                fprintf ( llogfp," TAC = %f (%e)", totTAC, totTAC );		/* No conversion necessary as already in tonnes */
                bm->SP_prms[spid][TACorig_id] = totTAC;
            }
            fprintf ( llogfp,"\n" );
        }
    }

    /* Make sure old and new TACs match in the beginning */
    for ( sp=0; sp<bm->K_num_fishedtac_sp; sp++ ){
        for ( b=0; b<nfleets; b++ ) {
            bm->TACamt[sp][b][old_id] = bm->TACamt[sp][b][now_id];
            for ( bim=0; bim<6; bim++ )
            {
                bm->BiTACamt[bim][sp][b][old_id] = bm->BiTACamt[bim][sp][b][now_id];
            }
        }
    }

    /* Set flag to say whether any catch imposed on the group and check
       whether discarding settings make sense if imposing catch */
    for ( sp=0; sp<bm->K_num_fished_sp; sp++ )
    {
        for ( i=0;i<bm->K_num_fisheries; i++ )
        {
            /* Check if catch imposed */
            if ( bm->SP_FISHERYprms[sp][i][flagimposecatch_id] > 0 )
            {
                bm->SP_prms[sp][flagimpose_id] = 1;
                /* Check for sensible discarding parameters */
                if ( !bm->SP_FISHERYprms[sp][i][flagdiscard_id] && bm->SP_FISHERYprms[sp][i][FFCDR_id] > 0.1 )
                {
                    warn ( "%s on %s has imposed catch, but also constant discarding that is > 0.1 (%e) - is that correct?\n", bm->fisheryNAME[i], bm->spNAME[sp], bm->SP_FISHERYprms[sp][i][FFCDR_id] );
                }
            }
        }

        /* Identify target and limit reference points */
        if ( whichrefi[sp] )
        {
            /* Target species reference points */
            bm->SP_prms[sp][BrefA_id] = bm->targ_refA;
            bm->SP_prms[sp][BrefB_id] = bm->targ_refB;
            bm->SP_prms[sp][BrefC_id] = bm->targ_refC;
            bm->SP_prms[sp][BrefD_id] = bm->targ_refD;
            bm->SP_prms[sp][Blim_id] = bm->lim_ref;
        }
        else
        {
            /* Forage species reference points */
            bm->SP_prms[sp][BrefA_id] = bm->forage_refA;
            bm->SP_prms[sp][BrefB_id] = bm->forage_refB;
            bm->SP_prms[sp][BrefC_id] = bm->forage_refC;
            bm->SP_prms[sp][BrefD_id] = bm->forage_refD;
            bm->SP_prms[sp][Blim_id] = bm->forage_lim_ref;
        }
    }

    for ( i=0; i<nfleets; i++ )
    {
        count_it = 0;
        for ( sp=0; sp<bm->K_num_fished_sp; sp++ )
        {
			if ( bm->FISHERYtarget[i][sp] ){
                count_it++;

				//fprintf(llogfp, "%s is target of %s\n", bm->spNAME[sp], bm->fisheryNAME[i]);
			}
        }
        bm->FISHERYprms[i][ntargets_id] = count_it;
    }

    for ( i=0; i<nfleets; i++ )
    {
        for ( b=0; b<bm->K_num_cohorts; b++ )
        {
            for ( guild=0; guild<bm->K_num_vert_sp; guild++ )
            {
                bm->CatchTS_agedistribOrig[i][guild][b] = bm->CatchTS_agedistrib[i][guild][b];
                bm->DiscardTS_agedistribOrig[i][guild][b] = bm->DiscardTS_agedistrib[i][guild][b];
            }

            /* Cephalopod and Prawn values */
            if ( b < K_num_invageclass )
            {
                bm->CatchTS_agedistribOrig[i][CEPguild_id][b] = bm->CatchTS_agedistrib[i][CEPguild_id][b];
                bm->CatchTS_agedistribOrig[i][PWNguild_id][b] = bm->CatchTS_agedistrib[i][PWNguild_id][b];
                bm->DiscardTS_agedistribOrig[i][CEPguild_id][b] = bm->DiscardTS_agedistrib[i][CEPguild_id][b];
                bm->DiscardTS_agedistribOrig[i][PWNguild_id][b] = bm->DiscardTS_agedistrib[i][PWNguild_id][b];
            }
        }
    }

    /* Load regional seasonal closure use */
    for ( i=0; i<bm->K_num_reg; i++ )
    {
        bm->reg_season[i] = RegSeasoni[i];
    }

    for ( i=0; i<POP_max_num_changes; i++ )
    {
        for ( b=0; b<bm->K_num_ports; b++ )
        {
            bm->POPchange[b][i][start_id] = 0;
            bm->POPchange[b][i][period_id] = 1;
            bm->POPchange[b][i][mult_id] = 1;
        }
    }

    /* Get discard co-occuring ids if needed */
    need_discard = 0;
    for ( sp=0; sp<bm->K_num_impacted_sp; sp++ )
    {
        for ( fishery_id=0; fishery_id<bm->K_num_fisheries; fishery_id++ )
        {
            if ( bm->SP_FISHERYprms[sp][fishery_id][flagdiscard_id] == depend_discard )
            {
                need_discard++;
            }
        }
    }
    bm->flagdepend_dis = 0;
    if(need_discard)
    	bm->flagdepend_dis = 1;

    /*
		Read in the second batchs of parameters.
		These are read in a second pass as they rely on values read in the first pass
	*/

    if ( ( infile = fopen ( fisheriesfile, "rt" ) ) == NULL )
    {
        fprintf ( stderr, "Cannot open fisheries input file. \n" );
        return;
    }

	at_readParams
		(
			bm,
			infile,
			numFirstPassParams,
			numFirstPassParams + numSecondPassParams,
			ManageParamStructArray,
			&manageArrayStrings,
			&manageArrayHashSize,
			"atManageSetup"
			);


    fclose ( infile );
    /*
    	Check the change effort values are valid
    */
    if ( bm->flagchangeeffort )
    {

        int fisheryIndex;

        for ( fisheryIndex = 0; fisheryIndex < bm->K_num_fisheries; fisheryIndex++ )
        {
            for ( i=0; i<bm->FISHERYprms[fisheryIndex][EFF_num_changes_id]; i++ )
            {
                if ( EFFORTchange[fisheryIndex][i][mult_id] < 0 )
                    quit ( "Effort_mult_%s must be >0, if not using it set it to 1.0, if want decrease make it a fraction\n", getFisheryName ( bm, fisheryIndex ) );
                if ( EFFORTchange[fisheryIndex][i][period_id] == 0 )
                    quit ( "EffortChange_period_%s must be >0, if not using it set it to 1, if want decrease make it a fraction\n", getFisheryName ( bm, fisheryIndex ) );
            }
        }
    }

    /* Constant selectivity parameters */
    for ( i=0; i<nfleets; i++ )
    {
        for ( b=0; b<2; b++ )
        {
            selectivity[BCguild_id][i][b] = bm->SP_FISHERYprms[BCguild_id][i][sel_id];//sel_BCi[i];
            selectivity[BDguild_id][i][b] = bm->SP_FISHERYprms[BDguild_id][i][sel_id];//sel_BDi[i];
            selectivity[BFSguild_id][i][b] = bm->SP_FISHERYprms[BFSguild_id][i][sel_id];//sel_BFSi[i];
            selectivity[BFFguild_id][i][b] = bm->SP_FISHERYprms[BFFguild_id][i][sel_id];//sel_BFFi[i];
            selectivity[BFDguild_id][i][b] = bm->SP_FISHERYprms[BFDguild_id][i][sel_id];//sel_BFDi[i];
            selectivity[BGguild_id][i][b] = bm->SP_FISHERYprms[BGguild_id][i][sel_id];//sel_BGi[i];
            selectivity[BMSguild_id][i][b] = bm->SP_FISHERYprms[BMSguild_id][i][sel_id];//sel_BMSi[i];
            selectivity[BMLguild_id][i][b] = bm->SP_FISHERYprms[BMLguild_id][i][sel_id];//sel_BMLi[i];
            selectivity[BMDguild_id][i][b] = bm->SP_FISHERYprms[BMDguild_id][i][sel_id];//sel_BMDi[i];
            selectivity[MAguild_id][i][b] = bm->SP_FISHERYprms[MAguild_id][i][sel_id];//sel_MAi[i];
            selectivity[SGguild_id][i][b] = bm->SP_FISHERYprms[SGguild_id][i][sel_id];//sel_SGi[i];
            selectivity[ZGguild_id][i][b] = bm->SP_FISHERYprms[ZGguild_id][i][sel_id];//sel_ZGi[i];
            selectivity[ZLguild_id][i][b] = bm->SP_FISHERYprms[ZLguild_id][i][sel_id];//sel_ZLi[i];
            selectivity[MBguild_id][i][b] = bm->SP_FISHERYprms[MBguild_id][i][sel_id];//sel_MBi[i];
        }

        /* Reset checks */
        bm->FISHERYprms[i][reset_id] = 1;
    }


    /* Sanity check on port activation */
    for ( i=0; i<bm->K_num_ports; i++ )
    {
        if ( bm->Port_info[i][port_start_id] > 0 )
            warn ( "Port %d will not start to day %e - OK if delayed start intended\n", i, bm->Port_info[i][port_start_id] );
    }

    /* Initialise fishery seasons */
    for ( sp=0; sp<bm->K_num_fisheries; sp++ )
    {
        SEASONAL[sp][0] = ( int ) ( bm->FISHERYprms[sp][seasonopen_id] );
        SEASONAL[sp][1] = ( int ) ( bm->FISHERYprms[sp][seasonclose_id] );
    }

    for ( b=0; b<bm->nbox; b++ )
    {
        /* Determine overlap with fisheries */
        Basic_Habitat_Overlap ( bm, b, llogfp );
    }

    /* Initialise catch and effort timeseries - start with checking if needed */
    flagimposecatch = 0;
    flagimposediscard = 0;
    for ( b=0; b<bm->K_num_fisheries; b++ )
    {
        for ( sp=0; sp<bm->K_num_tot_sp; sp++ )
        {
            if ( bm->SP_FISHERYprms[sp][b][flagimposecatch_id] > 0 )
                flagimposecatch = 1;
            if ( bm->SP_FISHERYprms[sp][b][flagdiscard_id] == impose_discard )
                flagimposediscard = 1;

        }
    }
    flagimposeeffort = 0;
    for ( b=0; b<bm->K_num_fisheries; b++ )
    {
        if ( ( int ) ( bm->FISHERYprms[b][flageffortmodel_id] ) == readts_effort )
            flagimposeeffort = 1;
    }

    /* Load catch time series */
    if ( flagimposecatch )
    {
        tsCatchwarned = 0;
        readFisheriesTimeSeries ( bm->forceIfname, "Catch", bm->t_units, &bm->tsCatch, &bm->ntsCatch, &bm->tsCatchtype );

        if ( bm->ntsCatch )
        {
            FisheryTimeSeries *this_ts = &bm->tsCatch[0];

            /* Assign species ids */
            for ( sp=0; sp<bm->K_num_fished_sp; sp++ )
            {
                bm->tscatchid[sp] = -1;
                nid = bm->SPid[sp];
                for ( b=0; b<this_ts->ts.nv; b++ )
                {
                    if ( ( bm->debug == debug_fishing ) || ( bm->debug == debug_histfishing ) )
                    {
                        fprintf ( llogfp,"checking %s vs %s (sp = %d b = %d)\n",
                                  bm->spNAME[nid], this_ts->ts.varname[b], sp, b );
                    }

                    if ( strcmp ( bm->spNAME[nid],this_ts->ts.varname[b] ) == 0 )
                    {
                        bm->tscatchid[sp] = b;
                        if ( bm->debug == debug_fishing )
                        {
                            fprintf ( llogfp,"tscatchid for %s is %d\n",
                                      bm->spNAME[nid], bm->tscatchid[sp] );
                        }
                        break;
                    }
                }
                if ( bm->tscatchid[sp] < 0 )
                    quit ( "Did not find time series of catches for %s - check catch ts files contain it\n", bm->spNAME[nid] );
            }

            /* Assign box map ids */
            if ( bm->flagimposeglobal == 1 )
            {
                /* If a global entry then one entry for all */
                for ( b=0; b<bm->nbox; b++ )
                {
                    BoxKeyMap[b][catchkey_id] = 0;
                }

                if ( bm->ntsCatch > 1 )
                    quit ( "flagimposeglobal = 1 assumes a single over all timeseries of catch being used, instead %d given\n", bm->ntsCatch );

            }
            else
            {
                /* If explicit then have explicit IDs */
                for ( b=0; b<bm->nbox; b++ )
                {
                    for ( sp=0; sp<bm->ntsCatch; sp++ )
                    {
                        if ( b == bm->tsCatch[sp].b )
                        {
                            BoxKeyMap[b][catchkey_id] = sp;
                        }
                    }
                }
            }
        }
        else
            quit ( "Expecting catch time series but didn't find any\n" );
    }
    else {
        bm->tsCatch = NULL;

        /* Set to -1 all round so that don't accidently try and use it even if no catch imposed */
         for ( b=0; b<bm->nbox; b++ )
         {
             BoxKeyMap[b][catchkey_id] = -1;
         }
    }

    /* Load discard time series */
    if ( flagimposediscard )
    {
        tsDiscardwarned = 0;
        readFisheriesTimeSeries ( bm->forceIfname, "Discard", bm->t_units, &bm->tsDiscard, &bm->ntsDiscard, &bm->tsDiscardtype );

        if ( bm->ntsDiscard )
        {
            FisheryTimeSeries *this_ts = &bm->tsDiscard[0];

            /* Assign species ids */
            for ( sp=0; sp<bm->K_num_fished_sp; sp++ )
            {
                bm->tsdiscardid[sp] = -1;
                nid = bm->SPid[sp];
                for ( b=0; b<this_ts->ts.nv; b++ )
                {
                    if ( strcmp ( bm->spNAME[nid],this_ts->ts.varname[b] ) == 0 )
                        bm->tsdiscardid[sp] = b;
                }
                if ( bm->tsdiscardid[sp] == -1 )
                    quit ( "Did not find time series of discardes for %s - check discard ts files contain it\n", bm->spNAME[nid] );
            }

            /* Assign box map ids */
            if ( bm->flagimposeglobal == 1 )
            {
                /* If a global entry then one entry for all */
                for ( b=0; b<bm->nbox; b++ )
                {
                    BoxKeyMap[b][discardkey_id] = 0;
                }
            }
            else
            {
                /* If explicit then have explicit IDs */
                for ( b=0; b<bm->nbox; b++ )
                {
                    for ( sp=0; sp<bm->ntsDiscard; sp++ )
                    {
                        if ( b == bm->tsDiscard[sp].b )
                        {
                            BoxKeyMap[b][discardkey_id] = sp;
                        }
                    }
                }
            }
        }
        else
            quit ( "Expecting discard time series but didn't find any\n" );
    }
    else {
        bm->tsDiscard = NULL;

        /* Set to -1 all round so that don't accidently try and use it even if no catch imposed */
         for ( b=0; b<bm->nbox; b++ )
         {
             BoxKeyMap[b][discardkey_id] = 0;
         }

    }

    /* Initialise effort timeseries */
    if ( flagimposeeffort )
    {
        readFisheriesTimeSeries ( bm->forceIfname, "Effort", bm->t_units, &bm->tsEffort, &bm->ntsEffort, &bm->tsEfforttype );

        if ( bm->ntsEffort )
        {
            FisheryTimeSeries *this_ts = &bm->tsEffort[0];

            for ( sp=0; sp<bm->K_num_fisheries; sp++ )
            {
                bm->tseffortid[sp] = -1;
                for ( b=0; b<this_ts->ts.nv; b++ )
                {
                    if ( strcmp ( bm->fisheryNAME[sp],this_ts->ts.varname[b] ) == 0 )
                        bm->tseffortid[sp] = b;
                }
                if ( bm->tseffortid[sp] == -1 )
                    warn ( "Did not find time series of efforts for %s\n", bm->fisheryNAME[sp] );
            }
        }
        else
            quit ( "Expecting effort time series but didn't find any\n" );
    }
    else
        bm->tsEffort = NULL;


    /* Get residuals - only one time series allowed for now */
    readFisheriesTimeSeries ( bm->forceIfname, "Residuals", bm->t_units, &bm->tsResid, &bm->ntsResid, &bm->tsResidtype );
    if ( bm->ntsResid )
    {
        FisheryTimeSeries *this_ts = &bm->tsResid[0];

        for ( sp=0; sp<bm->K_num_fished_sp; sp++ )
        {
            bm->tseconid[sp] = -1;
            nid = bm->SPid[sp];
            for ( b=0; b<this_ts->ts.nv; b++ )
            {
                if ( strcmp ( bm->spNAME[nid],this_ts->ts.varname[b] ) == 0 )
                    bm->tseconid[sp] = b;
            }
            if ( bm->tseconid[sp] == -1 )
                warn ( "Did not find time series of price residuals for %s\n", bm->spNAME[sp] );
        }
    } else {
    	warn("No market residual time series provided, this means that the pure market fish price model will be used rather than exact histroical prices through any historical period\n");
    }

    /* Set up desired cohorts for high grading purposes */
    if ( bm->flaghighgrading )
    {
        for ( nid=0; nid<bm->K_num_fished_sp; nid++ )
        {
            fishery_id = 0;
            sp = bm->SPid[nid];
            for ( ij=bm->K_num_cohorts-1; ij>=0; ij-- )
            {
                if ( bm->CatchTS_agedistrib[fishery_id][sp][ij] > bm->highgrade_thresh )
                {
                    bm->SP_FISHERYprms[sp][fishery_id][desired_chrt_id] = ij;
                }
            }

            /* Let all fisheries impacting the group know the new desired size for high grading */
            for ( fishery_id=1; fishery_id<bm->K_num_fisheries; fishery_id++ )
            {
                bm->SP_FISHERYprms[sp][fishery_id][desired_chrt_id] = bm->SP_FISHERYprms[sp][0][desired_chrt_id];
            }
        }
    }

    /* Calculate age of 50% and 95% capture defaults */
    for ( sp=0; sp<bm->K_num_vert_sp; sp++ )
    {
        li_a = bm->SP_prms[sp][li_a_id];
        li_b = 1.0 / ( bm->SP_prms[sp][li_b_id] + small_num );
        age50 = bm->K_num_cohorts-1;
        age95 = bm->K_num_cohorts-1;
        age_mat = ( int ) ( bm->SP_prms[sp][age_mat_id] );
        for ( chrt=0; chrt<bm->K_num_cohorts; chrt++ )
        {
            if ( chrt < age_mat )
                stage = 0;
            else
                stage = 1;

			sn = FunctGroupArray[sp].structNTracers[chrt];
			rn = FunctGroupArray[sp].resNTracers[chrt];

            Wgt = bm->boxes[0].tr[0][sn] + bm->boxes[0].tr[0][rn];
            wi = ( Wgt * k_wetdry * bm->X_CN ) / 1000.0;
            w_on_a = wi / ( li_a + small_num );
            li = pow ( w_on_a, li_b );
            for ( nf=0; nf<bm->K_num_fisheries; nf++ )
            {
                sel_curve = ( int ) ( bm->FISHERYprms[nf][selcurve_id] );

                switch ( sel_curve )
                {
                    case q_const_id:	/* Group specific constant */
                        sel = bm->SP_FISHERYprms[sp][nf][sel_id];
                        break;
                    case q_ageconst_id:	/* Constant proportion of maturity stage - also used for stages in cephalopods */
                        sel = selectivity[sp][nf][stage];
                        break;
                    case q_logistic_id:	/* Dynamic so selectivity based on size, logistic */
                        sel_b = bm->FISHERYprms[nf][sel_b_id];
                        sel_lsm = bm->FISHERYprms[nf][sel_lsm_id];
                        sel = 1.0 / ( 1.0 + exp ( -sel_b * ( li - sel_lsm ) ) );
                        break;
                    case q_norm_id:	/* Dynamic so selectivity based on size, normal */
                        sel_lsm = bm->FISHERYprms[nf][sel_normlsm_id];
                        sel_sigma = bm->FISHERYprms[nf][sel_normsigma_id];
                        step1 = li - sel_lsm;
                        step2 = - ( step1 * step1 ) / ( 2.0 * sel_sigma * sel_sigma + small_num );
                        sel = exp ( step2 );
                        break;
                    case q_lognorm_id:	/* Dynamic so selectivity based on size, lognormal */
                        sel_lsm = bm->FISHERYprms[nf][sel_lognormlsm_id];
                        sel_sigma = bm->FISHERYprms[nf][sel_lognormsigma_id];
                        sel = lognorm_distrib ( sel_lsm, sel_sigma, li );
                        break;
                    case q_gamma_id:	/* Dynamic so selectivity based on size, gamma */
                        sel_lsm = bm->FISHERYprms[nf][sel_gammalsm_id] + small_num;
                        sel_sigma = bm->FISHERYprms[nf][sel_gammasigma_id];
                        step1 = sel_lsm * sel_lsm + 4.0 * sel_sigma * sel_sigma;
                        step2 = ( sqrt ( step1 ) - sel_lsm ) / 2.0 + small_num;
                        sel = pow ( ( li / sel_lsm ), ( sel_lsm / step2 ) ) * exp ( ( sel_lsm - li ) / step2 );
                        break;
                    case q_knife_id: /* Knife edged */
                        if ( sp < CEPguild_id )
                        {
                            /* For vertebrates check to see if over minimum length */
                            sel_lsm = selectivity[sp][nf][juv_id];
                            if ( li < sel_lsm )
                                sel = 0.0;
                            else
                                sel = selectivity[sp][nf][adult_id];
                        }
                        else
                        {
                            /* For invertebrates assume all equally available as no size check possible */
                            sel = bm->SP_FISHERYprms[sp][nf][sel_id];
                        }
                        break;
                    case q_bimodal_id:	/* Bimodal "normal" selectivity curve based on size */
                        sel_lsm = bm->FISHERYprms[nf][sel_bilsm1_id];
                        sel_sigma = bm->FISHERYprms[nf][sel_bisigma_id];
                        step1 = li - sel_lsm;
                        step2 = - ( step1 * step1 ) / ( 2.0 * sel_sigma * sel_sigma + small_num );
                        sel1 = exp ( step2 );
                        sel_lsm = bm->FISHERYprms[nf][sel_bilsm2_id];
                        step1 = li - sel_lsm;
                        step2 = - ( step1 * step1 ) / ( 2.0 * sel_sigma * sel_sigma + small_num );
                        sel2 = exp ( step2 );
                        sel = max ( sel1, sel2 );
                        break;
                    default:
                        quit ( "No such selectivity curve defined (%d) - value must be between 0 and 6 currently\n", sel_curve );
                        break;
                }

                /* Ensure selecitivity is bounded between zero and one */
                if ( sel > 1.0 )
                    sel = 1.0;
                if ( sel < 0.0 )
                    sel = 0.0;

                //fprintf(llogfp, "For %s-%d in %s get sel = %e\n",	bm->spNAME[sp], chrt, bm->fisheryNAME[nf], sel);


                /* 50% vulnerability to the fisheries */
                if ( ( sel > 0.50 ) && ( chrt < age50 ) )
                {
                    bm->SP_prms[sp][Age50pcntV_id] = chrt;
                    age50 = chrt;
                }
                /* 95% vulnerability to the fisheries */
                if ( ( sel > 0.95 ) && ( chrt < age95 ) )
                {
                    bm->SP_prms[sp][Age95pcntV_id] = chrt;
                    age95 = chrt;
                }
            }
        }
        if ( verbose )
        {
            fprintf ( llogfp, "For %s setting Vage50 = %e, Vage95 = %e\n",
                      bm->spNAME[sp], bm->SP_prms[sp][Age50pcntV_id], bm->SP_prms[sp][Age95pcntV_id] );
        }
    }


    /* Check to see what recreational fishing model is in use - important for population updating */
    bm->flagForceRec = 0;
    for ( fishery_id=0; fishery_id<bm->K_num_fisheries; fishery_id++ )
    {
        bm->FISHERYprms[fishery_id][flagrecfish_id] = 0;

        /* Determine effort model type */
        flagspeffortmodel = ( int ) ( bm->FISHERYprms[fishery_id][flageffortmodel_id] );

        if ( flagspeffortmodel == rec_effort )
        {
            bm->flagForceRec = 1;
            bm->FISHERYprms[fishery_id][flagrecfish_id] = 1;
        }
        else if ( flagspeffortmodel == rec_econ_model )
        {
            bm->FISHERYprms[fishery_id][flagrecfish_id] = 1;
        }

	/* Also check if CPUE based efort model in use - so know if need port updating */
		switch(flagspeffortmodel){
		case const_effort:
		case const_qrt_effort:
		case cpue_effort:
		case array_effort:
		case wgt_effort:
		case rec_effort:
		case ideal_distrib_effort:
		case cpue_dyneffort:
		case readts_effort:
		case rec_econ_model:
		case econ_model_effort:
			bm->FISHERYprms[fishery_id][fisheries_need_port_id] = 0;
			break;
		case dist_effort:
		case alt_cpue_effort:
		case alt_cpue_scale_effort:
			bm->FISHERYprms[fishery_id][fisheries_need_port_id] = 1;
			break;
		default:
			quit("No such effort model %d for fishery %s\n", flagspeffortmodel, bm->fisheryNAME[fishery_id]);
		}
	}

	/* Set up check to see if only F forcing being used per species */
	for ( sp=0; sp<bm->K_num_fished_sp; sp++ ){
		nid = bm->SPid[sp];
		has_F = 0;
		has_effort = 0;
		for ( fishery_id=0; fishery_id<bm->K_num_fisheries; fishery_id++ ){
			flagF = ( int )( bm->SP_FISHERYprms[sp][fishery_id][flagF_id ]);
			if( flagF ){
				has_F = 1;
			}

			if( bm->FISHERYprms[fishery_id][EffortLevel_id] == 0 ){
				no_mEff = 1;
				for( ij=0; ij<4; ij++ ){
					if(mEff[fishery_id][ij] > 0)
						no_mEff = 0;
				}
				//fprintf(llogfp, "no_mEff = %d\n", no_mEff);

				if( no_mEff < 1 )
					has_effort = 1;
			} else
				has_effort = 1;
		}

		if((has_F) && (!has_effort)){
			bm->SP_prms[nid][flagFonly_id] = 1;
		}

		bm->SP_prms[nid][FrefA_id] = FrefAi[sp];
    }

	/* Check to see which (if any) stock based management routines are in play */
    for ( fishery_id=0; fishery_id<bm->K_num_fisheries; fishery_id++ ){
		bm->FISHERYprms[fishery_id][flagADJUSTmanage_id] = 0;

		/* Use perfect knowledge effort adjustments */
		if(bm->FISHERYprms[fishery_id][flagmanage_id] == 1)
			bm->FISHERYprms[fishery_id][flagADJUSTmanage_id] = 1;

		/* Use perfect knowledge seasonal adjustments */
		if(bm->FISHERYprms[fishery_id][flagchangeseason_id] == 1)
			bm->FISHERYprms[fishery_id][flagADJUSTmanage_id] = 1;

		/* Use perfect knowledge TAC adjustments */
		if(bm->FISHERYprms[fishery_id][TACchange_id] == change_dynamic)
			bm->FISHERYprms[fishery_id][flagADJUSTmanage_id] = 1;

		/* Use perfect knowledge gear adjustments */
		if(bm->FISHERYprms[fishery_id][flagchangeSEL_id] == change_dynamic)
			bm->FISHERYprms[fishery_id][flagADJUSTmanage_id] = 1;

		/* Use perfect knowledge spatial management adjustments */
		flagfcmpa = (int)(bm->FISHERYprms[fishery_id][flagmpa_id]);
		switch(flagfcmpa)
		{
		case no_mpa:	/* No spatial management - so set = 1.0 */
		case fix_mpa:	/* Spatial management fixed at initial distribution */
		case cycle_mpa:	/* Rotational spatial management */
		case mix_fix_rolling_mpa: /* Mix of fixed and rolling spatial management */
		case mix_f_r_spawn_mpa: /* Mix of fixed, rolling and seasonal spawning closures used in management */
		case depth_stock_mpa: /* US-like depth closures triggered when TAC exceeded */
		case council_stock_mpa: /* US-like closures (but based on biom distrib of groups) triggered when TAC exceeded */
		case pet_mpa:	/* Spatial management responds to the size of charismatic species population (using fixed mpas) */
		case cycle_pet_mpa:	/* Spatial management responds to the size of charismatic species population (using changing mpa locations) */
			/*** Nothing to do ***/
			break;
		case stock_mpa:	/* Spatial management responds to the size of the target species for this fishery (using fixed mpas) */
		case cycle_stock_mpa:	/* Spatial management responds to the size of the target
			species for this fishery (using changing mpa locations) */
		case stock_pet_mpa: /* Spatial management responds to the size of the target
			species for this fishery and the charismatic species populations (using fixed mpas) */
		case cycle_stock_pet_mpa:	/* Spatial management responds to the size of the target
			species for this fishery and the charismatic species populations (using changing mpa locations) */
			bm->FISHERYprms[fishery_id][flagADJUSTmanage_id] = 1;
			break;
		default:
			quit("No such mpa case defined (%d) - value must be between %d and %d currently\n",
				flagfcmpa, no_mpa, cycle_stock_pet_mpa);
			break;
		}
	}

	/* Check to see if any of the species use US-like MSY-based (tier6) management and
	   initialise the LeverQueue accordingly
	 */
	need_LeverQueue = 0;
	bm->LeverQueue = 0;
	for ( sp=0; sp<bm->K_num_fished_sp; sp++ ){
		nid = bm->SPid[sp];
		bm->SP_prms[nid][use_lever_id] = LeverUsei[sp];
		tier = (int)(bm->SP_prms[nid][tier_id]);
		if(tier == tier6){
			need_LeverQueue++;
		}
	}
	bm->do_MSY = 0;
	if(need_LeverQueue){
		/* Initialise LeverQueue array as using US-like MSY-based management */
		num_years = (int)(ceil((bm->tstop - bm->tstart)/(365.0 * 86400.0)));
		bm->LeverQueue = AllocInit3DArrayDouble(num_years, bm->K_num_fisheries, bm->K_num_fished_sp, 1.0);
		bm->do_MSY = 1;
	}

    /* Free memory for those parameter arrays no longer needed (as allocated
    to species/time/cohort specific entries of larger arrays */
    printf ( "Free unneeded memory\n" );
    FreeFCParamArrays ( bm );

    /* Free local array */
    i_free1d ( impose_classes );

	free(ManageParamStructArray);

    return;
}


void setfisheryNameID ( MSEBoxModel *bm )
{
    /* Pair up fisheries and their names as strings (to aid in error messages) */
    sprintf ( bm->fisheryNAME[midwcCEP_id], "%s", "midwcCEP" );
    sprintf ( bm->fisheryNAME[jigCEP_id], "%s", "jigCEP" );
    sprintf ( bm->fisheryNAME[midwcFP_id], "%s", "midwcFP" );
    sprintf ( bm->fisheryNAME[dredgeBFS_id], "%s", "dredgeBFS" );
    sprintf ( bm->fisheryNAME[netFD_id], "%s", "netFD" );
    sprintf ( bm->fisheryNAME[netSH_id], "%s", "netSH" );
    sprintf ( bm->fisheryNAME[plineFVO_id], "%s", "plineFVO" );
    sprintf ( bm->fisheryNAME[pseineFVO_id], "%s", "pseineFVO" );
    sprintf ( bm->fisheryNAME[pseineFP_id], "%s", "pseineFP" );
    sprintf ( bm->fisheryNAME[trapBMS_id], "%s", "trapBMS" );
    sprintf ( bm->fisheryNAME[trapFD_id], "%s", "trapFD" );
    sprintf ( bm->fisheryNAME[dtrawlBMS_id], "%s", "dtrawlBMS" );
    sprintf ( bm->fisheryNAME[dtrawlCEP_id], "%s", "dtrawlCEP" );
    sprintf ( bm->fisheryNAME[dtrawlFD_id], "%s", "dtrawlFD" );
    sprintf ( bm->fisheryNAME[dtrawlFDB_id], "%s", "dtrawlFDB" );
    sprintf ( bm->fisheryNAME[dtrawlFDO_id], "%s", "dtrawlFDO" );
    sprintf ( bm->fisheryNAME[midwcFD_id], "%s", "midwcFD" );
    sprintf ( bm->fisheryNAME[dseineFDB_id], "%s", "dseineFDB" );
    sprintf ( bm->fisheryNAME[dlineFD_id], "%s", "dlineFD" );
    sprintf ( bm->fisheryNAME[dlineFVS_id], "%s", "dlineFVS" );
    sprintf ( bm->fisheryNAME[dlineSH_id], "%s", "dlineSH" );
    sprintf ( bm->fisheryNAME[diveBG_id], "%s", "diveBG" );
    sprintf ( bm->fisheryNAME[pseineFVS_id], "%s", "pseineFVS" );
    sprintf ( bm->fisheryNAME[cullPIN_id], "%s", "cullPIN" );
    sprintf ( bm->fisheryNAME[recfish_id], "%s", "recfish" );
    sprintf ( bm->fisheryNAME[ptrawlPWN_id], "%s", "ptrawlPWN" );
    sprintf ( bm->fisheryNAME[dtrawlFBP_id], "%s", "dtrawlFBP" );
    sprintf ( bm->fisheryNAME[midwcZL_id], "%s", "midwcZL" );
    sprintf ( bm->fisheryNAME[trapFDE_id], "%s", "trapFDE" );
    sprintf ( bm->fisheryNAME[dlineFDE_id], "%s", "dlineFDE" );
    sprintf ( bm->fisheryNAME[netFDE_id], "%s", "netFDE" );
    sprintf ( bm->fisheryNAME[midwcPWN_id], "%s", "midwcPWN" );
    sprintf ( bm->fisheryNAME[mowMA_id], "%s", "mowMA" );

    return;
}

void setSPid ( MSEBoxModel *bm )
/* This populates the TAC index identification array */
{
    /* Pair up species and SPid */
    bm->SPid[FPLcat_id] = FPL_id;
    bm->SPid[FPScat_id] = FPS_id;
    bm->SPid[FPOcat_id] = FPO_id;
    bm->SPid[FVDcat_id] = FVD_id;
    bm->SPid[FVVcat_id] = FVV_id;
    bm->SPid[FVScat_id] = FVS_id;
    bm->SPid[FVTcat_id] = FVT_id;
    bm->SPid[FVOcat_id] = FVO_id;
    bm->SPid[FVBcat_id] = FVB_id;
    bm->SPid[FMMcat_id] = FMM_id;
    bm->SPid[FMNcat_id] = FMN_id;
    bm->SPid[FBPcat_id] = FBP_id;
    bm->SPid[FDDcat_id] = FDD_id;
    bm->SPid[FDScat_id] = FDS_id;
    bm->SPid[FDBcat_id] = FDB_id;
    bm->SPid[FDCcat_id] = FDC_id;
    bm->SPid[FDOcat_id] = FDO_id;
    bm->SPid[FDEcat_id] = FDE_id;
    bm->SPid[FDFcat_id] = FDF_id;
    bm->SPid[FDPcat_id] = FDP_id;
    bm->SPid[FDMcat_id] = FDM_id;
    bm->SPid[SHBcat_id] = SHB_id;
    bm->SPid[SHRcat_id] = SHR_id;
    bm->SPid[SHDcat_id] = SHD_id;
    bm->SPid[SHCcat_id] = SHC_id;
    bm->SPid[SHPcat_id] = SHP_id;
    bm->SPid[SSKcat_id] = SSK_id;
    bm->SPid[PINcat_id] = PIN_id;
    bm->SPid[WDGcat_id] = WDG_id;
    bm->SPid[REPcat_id] = REP_id;
    bm->SPid[SBcat_id] = SB_id;
    bm->SPid[SPcat_id] = SP_id;
    bm->SPid[WHBcat_id] = WHB_id;
    bm->SPid[WHTcat_id] = WHT_id;
    bm->SPid[WHScat_id] = WHS_id;
    bm->SPid[CEPcat_id] = CEPguild_id;
    bm->SPid[BGcat_id] = BGguild_id;
    bm->SPid[BFScat_id] = BFSguild_id;
    bm->SPid[BFDcat_id] = BFDguild_id;
    bm->SPid[BFFcat_id] = BFFguild_id;
    bm->SPid[BMScat_id] = BMSguild_id;
    bm->SPid[BMDcat_id] = BMDguild_id;
    bm->SPid[BMLcat_id] = BMLguild_id;
    bm->SPid[PWNcat_id] = PWNguild_id;
    bm->SPid[ZLcat_id] = ZLguild_id;
    bm->SPid[BDcat_id] = BDguild_id;
    bm->SPid[MAcat_id] = MAguild_id;
    bm->SPid[MBcat_id] = MBguild_id;
    bm->SPid[SGcat_id] = SGguild_id;
    bm->SPid[BCcat_id] = BCguild_id;
    bm->SPid[ZGcat_id] = ZGguild_id;

    /* Matching cat_ids to basic species (guild ids) */
    bm->SPtoCATid[FPL_id] = FPLcat_id;
    bm->SPtoCATid[FPS_id] = FPScat_id;
    bm->SPtoCATid[FPO_id] = FPOcat_id;
    bm->SPtoCATid[FVD_id] = FVDcat_id;
    bm->SPtoCATid[FVV_id] = FVVcat_id;
    bm->SPtoCATid[FVS_id] = FVScat_id;
    bm->SPtoCATid[FVT_id] = FVTcat_id;
    bm->SPtoCATid[FVO_id] = FVOcat_id;
    bm->SPtoCATid[FVB_id] = FVBcat_id;
    bm->SPtoCATid[FMM_id] = FMMcat_id;
    bm->SPtoCATid[FMN_id] = FMNcat_id;
    bm->SPtoCATid[FBP_id] = FBPcat_id;
    bm->SPtoCATid[FDD_id] = FDDcat_id;
    bm->SPtoCATid[FDS_id] = FDScat_id;
    bm->SPtoCATid[FDB_id] = FDBcat_id;
    bm->SPtoCATid[FDC_id] = FDCcat_id;
    bm->SPtoCATid[FDO_id] = FDOcat_id;
    bm->SPtoCATid[FDE_id] = FDEcat_id;
    bm->SPtoCATid[FDF_id] = FDFcat_id;
    bm->SPtoCATid[FDP_id] = FDPcat_id;
    bm->SPtoCATid[FDM_id] = FDMcat_id;
    bm->SPtoCATid[SHB_id] = SHBcat_id;
    bm->SPtoCATid[SHR_id] = SHRcat_id;
    bm->SPtoCATid[SHD_id] = SHDcat_id;
    bm->SPtoCATid[SHC_id] = SHCcat_id;
    bm->SPtoCATid[SHP_id] = SHPcat_id;
    bm->SPtoCATid[SSK_id] = SSKcat_id;
    bm->SPtoCATid[PIN_id] = PINcat_id;
    bm->SPtoCATid[WDG_id] = WDGcat_id;
    bm->SPtoCATid[REP_id] = REPcat_id;
    bm->SPtoCATid[SB_id] = SBcat_id;
    bm->SPtoCATid[SP_id] = SPcat_id;
    bm->SPtoCATid[WHB_id] = WHBcat_id;
    bm->SPtoCATid[WHT_id] = WHTcat_id;
    bm->SPtoCATid[WHS_id] = WHScat_id;
    bm->SPtoCATid[CEPguild_id] = CEPcat_id;
    bm->SPtoCATid[BGguild_id] = BGcat_id;
    bm->SPtoCATid[BFSguild_id] = BFScat_id;
    bm->SPtoCATid[BFDguild_id] = BFDcat_id;
    bm->SPtoCATid[BFFguild_id] = BFFcat_id;
    bm->SPtoCATid[BMSguild_id] = BMScat_id;
    bm->SPtoCATid[BMDguild_id] = BMDcat_id;
    bm->SPtoCATid[BMLguild_id] = BMLcat_id;
    bm->SPtoCATid[PWNguild_id] = PWNcat_id;
    bm->SPtoCATid[ZLguild_id] = ZLcat_id;
    bm->SPtoCATid[BDguild_id] = BDcat_id;
    bm->SPtoCATid[MAguild_id] = MAcat_id;
    bm->SPtoCATid[SGguild_id] = SGcat_id;
    bm->SPtoCATid[ZGguild_id] = ZGcat_id;
    bm->SPtoCATid[BCguild_id] = BCcat_id;
    bm->SPtoCATid[MBguild_id] = MBcat_id;

    /* Match guild and prey IDs for use in fake fisheries data generation */
    bm->SPtoGUILD[PL_id] = PLguild_id;
    bm->SPtoGUILD[PS_id] = PSguild_id;
    bm->SPtoGUILD[DF_id] = DFguild_id;
    bm->SPtoGUILD[ZG_id] = ZGguild_id;
    bm->SPtoGUILD[ZL_id] = ZLguild_id;
    bm->SPtoGUILD[ZM_id] = ZMguild_id;
    bm->SPtoGUILD[ZS_id] = ZSguild_id;
    bm->SPtoGUILD[aCEP_id] = CEPguild_id;
    bm->SPtoGUILD[jCEP_id] = CEPguild_id;
    bm->SPtoGUILD[aPWN_id] = PWNguild_id;
    bm->SPtoGUILD[jPWN_id] = PWNguild_id;
    bm->SPtoGUILD[BO_id] = BOguild_id;
    bm->SPtoGUILD[BD_id] = BDguild_id;
    bm->SPtoGUILD[BC_id] = BCguild_id;
    bm->SPtoGUILD[MB_id] = MBguild_id;
    bm->SPtoGUILD[BG_id] = BGguild_id;
    bm->SPtoGUILD[BFS_id] = BFSguild_id;
    bm->SPtoGUILD[BFF_id] = BFFguild_id;
    bm->SPtoGUILD[BFD_id] = BFDguild_id;
    bm->SPtoGUILD[BMS_id] = BMSguild_id;
    bm->SPtoGUILD[BML_id] = BMLguild_id;
    bm->SPtoGUILD[BMD_id] = BMDguild_id;
    bm->SPtoGUILD[SG_id] = SGguild_id;
    bm->SPtoGUILD[MA_id] = MAguild_id;
    bm->SPtoGUILD[DC_id] = DCguild_id;
    bm->SPtoGUILD[DL_id] = DLguild_id;
    bm->SPtoGUILD[DR_id] = DRguild_id;
    bm->SPtoGUILD[PB_id] = PBguild_id;
    bm->SPtoGUILD[BB_id] = BBguild_id;

    /* Match prey and guild IDs for use in fake fisheries data generation */
    bm->GUILDtoSP[PLguild_id] = PL_id;
    bm->GUILDtoSP[PSguild_id] = PS_id;
    bm->GUILDtoSP[DFguild_id] = DF_id;
    bm->GUILDtoSP[ZGguild_id] = ZG_id;
    bm->GUILDtoSP[ZLguild_id] = ZL_id;
    bm->GUILDtoSP[ZMguild_id] = ZM_id;
    bm->GUILDtoSP[ZSguild_id] = ZS_id;
    bm->GUILDtoSP[CEPguild_id] = aCEP_id;
    bm->GUILDtoSP[jCEPguild_id] = jCEP_id;
    bm->GUILDtoSP[PWNguild_id] = aPWN_id;
    bm->GUILDtoSP[jPWNguild_id] = jPWN_id;
    bm->GUILDtoSP[BOguild_id] = BO_id;
    bm->GUILDtoSP[BDguild_id] = BD_id;
    bm->GUILDtoSP[BCguild_id] = BC_id;
    bm->GUILDtoSP[MBguild_id] = MB_id;
    bm->GUILDtoSP[BGguild_id] = BG_id;
    bm->GUILDtoSP[BFSguild_id] = BFS_id;
    bm->GUILDtoSP[BFFguild_id] = BFF_id;
    bm->GUILDtoSP[BFDguild_id] = BFD_id;
    bm->GUILDtoSP[BMSguild_id] = BMS_id;
    bm->GUILDtoSP[BMLguild_id] = BML_id;
    bm->GUILDtoSP[BMDguild_id] = BMD_id;
    bm->GUILDtoSP[SGguild_id] = SG_id;
    bm->GUILDtoSP[MAguild_id] = MA_id;
    bm->GUILDtoSP[DCguild_id] = DC_id;
    bm->GUILDtoSP[DLguild_id] = DL_id;
    bm->GUILDtoSP[DRguild_id] = DR_id;
    bm->GUILDtoSP[PBguild_id] = PB_id;
    bm->GUILDtoSP[BBguild_id] = BB_id;

    return;
}


/* Index determination routines **********************************************************
The routine setCatchIndex(MSEBoxModel *pbm) is called by initManage.
**/

void getCatchIndex ( MSEBoxModel *bm )
/* This sets up arrays of fish info and fish prey indices
 * to speed up fish movement and averaging process
 */
{

    /* Get tracer indices for commerical fisheries */
    catchind[BDcat_id][BDdredge_id] = BD_Catch_FC4_i;
    catchind[BDcat_id][BDdive_id] = BD_Catch_FC22_i;
    catchind[BFScat_id][BFSdredge_id] = BFS_Catch_FC4_i;
    catchind[BFFcat_id][BFFdredge_id] = BFF_Catch_FC4_i;
    catchind[BFFcat_id][BFFdive_id] = BFF_Catch_FC22_i;
    catchind[BGcat_id][BGdredge_id] = BG_Catch_FC4_i;
    catchind[BGcat_id][BGdive_id] = BG_Catch_FC22_i;
    catchind[BMScat_id][BMStrap_id] = BMS_Catch_FC10_i;
    catchind[BMScat_id][BMStrawl_id] = BMS_Catch_FC12_i;
    catchind[BMScat_id][BMSdive_id] = BMS_Catch_FC22_i;
    catchind[BMScat_id][BMSptrawl_id] = BMS_Catch_FC26_i;
    catchind[BMLcat_id][BMLtrap_id] = BML_Catch_FC10_i;
    catchind[BMLcat_id][BMLdive_id] = BML_Catch_FC22_i;
    catchind[BMLcat_id][BMLptrawl_id] = BML_Catch_FC26_i;
    catchind[CEPcat_id][CEPmidwc_id] = CEP_Catch_FC1_i;
    catchind[CEPcat_id][CEPjig_id] = CEP_Catch_FC2_i;
    catchind[CEPcat_id][CEPtrawl_id] = CEP_Catch_FC13_i;
    catchind[MAcat_id][MAmow_id] = MA_Catch_FC32_i;
    catchind[PWNcat_id][PWNtrap_id] = PWN_Catch_FC10_i;
    catchind[PWNcat_id][PWNmidwc_id] = PWN_Catch_FC25_i;
    catchind[PWNcat_id][PWNptrawl_id] = PWN_Catch_FC26_i;
    catchind[ZLcat_id][ZLmidwc_id] = ZL_Catch_FC28_i;
    catchind[FPLcat_id][FPLmidwc_id] = FPL_Catch_FC3_i;
    catchind[FPLcat_id][FPLpseine_id] = FPL_Catch_FC9_i;
    catchind[FPLcat_id][FPLmidwc4_id] = FPL_Catch_FC17_i;
    catchind[FPLcat_id][FPLtrawl_id] = FPL_Catch_FC27_i;
    catchind[FPScat_id][FPSmidwc_id] = FPS_Catch_FC3_i;
    catchind[FPScat_id][FPSpseine_id] = FPS_Catch_FC9_i;
    catchind[FPLcat_id][FPSmidwc4_id] = FPS_Catch_FC17_i;
    catchind[FPScat_id][FPStrawl_id] = FPS_Catch_FC27_i;
    catchind[FPOcat_id][FPOmidwc_id] = FPO_Catch_FC3_i;
    catchind[FPOcat_id][FPOpseine_id] = FPO_Catch_FC9_i;
    catchind[FPOcat_id][FPOtrawl3_id] = FPO_Catch_FC14_i;
    catchind[FPOcat_id][FPOtrawl4_id] = FPO_Catch_FC15_i;
    catchind[FPOcat_id][FPOdseine_id] = FPO_Catch_FC18_i;
    catchind[FPOcat_id][FPOpseine_id] = FPO_Catch_FC23_i;
    catchind[FPOcat_id][FPOtrawl_id] = FPO_Catch_FC27_i;
    catchind[FPOcat_id][FPOtrap_id] = FPO_Catch_FC29_i;
    catchind[FPOcat_id][FPOdline_id] = FPO_Catch_FC30_i;
    catchind[FPOcat_id][FPOnet_id] = FPO_Catch_FC31_i;
    catchind[FDDcat_id][FDDnet_id] = FDD_Catch_FC5_i;
    catchind[FDDcat_id][FDDtrap_id] = FDD_Catch_FC11_i;
    catchind[FDDcat_id][FDDtrawl_id] = FDD_Catch_FC14_i;
    catchind[FDDcat_id][FDDmidwc_id] = FDD_Catch_FC17_i;
    catchind[FDDcat_id][FDDdline_id] = FDD_Catch_FC19_i;
    catchind[FDDcat_id][FDDtrap2_id] = FDD_Catch_FC29_i;
    catchind[FDDcat_id][FDDnet2_id] = FDD_Catch_FC31_i;
    catchind[FDScat_id][FDSmidwc_id] = FDS_Catch_FC1_i;
    catchind[FDScat_id][FDSnet_id] = FDS_Catch_FC5_i;
    catchind[FDScat_id][FDStrawl2_id] = FDS_Catch_FC14_i;
    catchind[FDScat_id][FDStrawl_id] = FDS_Catch_FC15_i;
    catchind[FDScat_id][FDStrawl3_id] = FDS_Catch_FC16_i;
    catchind[FDScat_id][FDSmidwc2_id] = FDS_Catch_FC17_i;
    catchind[FDScat_id][FDSdseine_id] = FDS_Catch_FC18_i;
    catchind[FDScat_id][FDSline_id] = FDS_Catch_FC19_i;
    catchind[FDScat_id][FDSpseine_id] = FDS_Catch_FC23_i;
    catchind[FDScat_id][FDStrap3_id] = FDS_Catch_FC29_i;
    catchind[FDScat_id][FDSline3_id] = FDS_Catch_FC30_i;
    catchind[FDScat_id][FDSnet2_id] = FDS_Catch_FC31_i;
    catchind[FDBcat_id][FDBtrawl2_id] = FDB_Catch_FC14_i;
    catchind[FDBcat_id][FDBtrawl_id] = FDB_Catch_FC15_i;
    catchind[FDBcat_id][FDBdseine_id] = FDB_Catch_FC18_i;
    catchind[FDBcat_id][FDBpseine_id] = FDB_Catch_FC23_i;
    catchind[FDBcat_id][FDBtrap_id] = FDB_Catch_FC29_i;
    catchind[FDBcat_id][FDBdline_id] = FDB_Catch_FC30_i;
    catchind[FDBcat_id][FDBnet_id] = FDB_Catch_FC31_i;
    catchind[FDCcat_id][FDCnet_id] = FDC_Catch_FC5_i;
    catchind[FDCcat_id][FDCtrap_id] = FDC_Catch_FC11_i;
    catchind[FDCcat_id][FDCtrawl_id] = FDC_Catch_FC14_i;
    catchind[FDCcat_id][FDCtrawl4_id] = FDC_Catch_FC19_i;
    catchind[FDOcat_id][FDOtrawl2_id] = FDO_Catch_FC14_i;
    catchind[FDOcat_id][FDOtrawl_id] = FDO_Catch_FC16_i;
    catchind[FDEcat_id][FDEmidwc_id] = FDE_Catch_FC3_i;
    catchind[FDEcat_id][FDEseine_id] = FDE_Catch_FC9_i;
    catchind[FDEcat_id][FDEtrawl3_id] = FDE_Catch_FC14_i;
    catchind[FDEcat_id][FDEtrawl_id] = FDE_Catch_FC15_i;
    catchind[FDEcat_id][FDEmidwc2_id] = FDE_Catch_FC17_i;
    catchind[FDEcat_id][FDEtrawl2_id] = FDE_Catch_FC27_i;
    catchind[FDEcat_id][FDEtrap_id] = FDE_Catch_FC29_i;
    catchind[FDEcat_id][FDEline_id] = FDE_Catch_FC30_i;
    catchind[FDEcat_id][FDEnet_id] = FDE_Catch_FC31_i;
    catchind[FDFcat_id][FDFnet_id] = FDF_Catch_FC5_i;
    catchind[FDFcat_id][FDFtrawl_id] = FDF_Catch_FC14_i;
    catchind[FDFcat_id][FDFline_id] = FDF_Catch_FC19_i;
    catchind[FDFcat_id][FDFline3_id] = FDF_Catch_FC30_i;
    catchind[FDMcat_id][FDMtrawl_id] = FDM_Catch_FC14_i;
    catchind[FDMcat_id][FDMtrawl3_id] = FDM_Catch_FC15_i;
    catchind[FDMcat_id][FDMdseine_id] = FDM_Catch_FC18_i;
    catchind[FDMcat_id][FDMpseine_id] = FDM_Catch_FC23_i;
    catchind[FDMcat_id][FDMtrap2_id] = FDM_Catch_FC29_i;
    catchind[FDMcat_id][FDMdline_id] = FDM_Catch_FC30_i;
    catchind[FDMcat_id][FDMnet_id] = FDM_Catch_FC31_i;
    catchind[FDPcat_id][FDPmidwc_id] = FDP_Catch_FC1_i;
    catchind[FDPcat_id][FDPnet_id] = FDP_Catch_FC6_i;
    catchind[FDPcat_id][FDPtrap_id] = FDP_Catch_FC10_i;
    catchind[FDPcat_id][FDPtrap2_id] = FDP_Catch_FC11_i;
    catchind[FDPcat_id][FDPtrawl_id] = FDP_Catch_FC14_i;
    catchind[FDPcat_id][FDPtrawl2_id] = FDP_Catch_FC15_i;
    catchind[FDPcat_id][FDPtrawl3_id] = FDP_Catch_FC16_i;
    catchind[FDPcat_id][FDPmidwc2_id] = FDP_Catch_FC17_i;
    catchind[FDPcat_id][FDPline_id] = FDP_Catch_FC20_i;
    catchind[FDPcat_id][FDPpseine_id] = FDP_Catch_FC23_i;
    catchind[FDPcat_id][FDPptrawl_id] = FDP_Catch_FC26_i;
    catchind[FDPcat_id][FDPtrap3_id] = FDP_Catch_FC29_i;
    catchind[FDPcat_id][FDPline2_id] = FDP_Catch_FC30_i;
    catchind[FMMcat_id][FMMmidwc2_id] = FMM_Catch_FC1_i;
    catchind[FMMcat_id][FMMtrawl_id] = FMM_Catch_FC14_i;
    catchind[FMMcat_id][FMMtrawl3_id] = FMM_Catch_FC16_i;
    catchind[FMMcat_id][FMMmidwc_id] = FMM_Catch_FC17_i;
    catchind[FMMcat_id][FMMtrap_id] = FMM_Catch_FC29_i;
    catchind[FMNcat_id][FMNtrap_id] = FMN_Catch_FC11_i;
    catchind[FMNcat_id][FMNtrawl_id] = FMN_Catch_FC14_i;
    catchind[FMNcat_id][FMNtrawl3_id] = FMN_Catch_FC16_i;
    catchind[FMNcat_id][FMNline_id] = FMN_Catch_FC30_i;
    catchind[FBPcat_id][FBPmidwc_id] = FBP_Catch_FC3_i;
    catchind[FBPcat_id][FBPpseine_id] = FBP_Catch_FC9_i;
    catchind[FBPcat_id][FBPmidwc4_id] = FBP_Catch_FC17_i;
    catchind[FBPcat_id][FBPtrawl_id] = FBP_Catch_FC27_i;
    catchind[FVOcat_id][FVOnet_id] = FVO_Catch_FC6_i;
    catchind[FVOcat_id][FVOpline_id] = FVO_Catch_FC7_i;
    catchind[FVOcat_id][FVOpseine_id] = FVO_Catch_FC8_i;
    catchind[FVOcat_id][FVOtrawl_id] = FVO_Catch_FC12_i;
    catchind[FVOcat_id][FVOtrawl2_id] = FVO_Catch_FC15_i;
    catchind[FVOcat_id][FVOnet3_id] = FVO_Catch_FC31_i;
    catchind[FVDcat_id][FVDtrawl_id] = FVD_Catch_FC14_i;
    catchind[FVDcat_id][FVDtrawl3_id] = FVD_Catch_FC15_i;
    catchind[FVDcat_id][FVDtrawl4_id] = FVD_Catch_FC16_i;
    catchind[FVDcat_id][FVDmidwc_id] = FVD_Catch_FC17_i;
    catchind[FVDcat_id][FVDdline_id] = FVD_Catch_FC19_i;
    catchind[FVDcat_id][FVDdline2_id] = FVD_Catch_FC20_i;
    catchind[FVDcat_id][FVDtrap_id] = FVD_Catch_FC29_i;
    catchind[FVVcat_id][FVVtrawl_id] = FVV_Catch_FC14_i;
    catchind[FVVcat_id][FVVtrawl2_id] = FVV_Catch_FC15_i;
    catchind[FVVcat_id][FVVtrawl3_id] = FVV_Catch_FC16_i;
    catchind[FVVcat_id][FVVdline_id] = FVV_Catch_FC19_i;
    catchind[FVVcat_id][FVVdline2_id] = FVV_Catch_FC20_i;
    catchind[FVScat_id][FVStrawl_id] = FVS_Catch_FC14_i;
    catchind[FVScat_id][FVStrawl3_id] = FVS_Catch_FC16_i;
    catchind[FVScat_id][FVSdline_id] = FVS_Catch_FC20_i;
    catchind[FVScat_id][FVSpseine_id] = FVS_Catch_FC23_i;
    catchind[FVScat_id][FVSdline2_id] = FVS_Catch_FC30_i;
    catchind[FVBcat_id][FVBmidwc_id] = FVB_Catch_FC3_i;
    catchind[FVBcat_id][FVBseine2_id] = FVB_Catch_FC8_i;
    catchind[FVBcat_id][FVBseine3_id] = FVB_Catch_FC9_i;
    catchind[FVBcat_id][FVBtrawl_id] = FVB_Catch_FC14_i;
    catchind[FVBcat_id][FVBline_id] = FVB_Catch_FC20_i;
    catchind[FVBcat_id][FVBseine_id] = FVB_Catch_FC23_i;
    catchind[FVBcat_id][FVBtrawl6_id] = FVB_Catch_FC27_i;
    catchind[FVBcat_id][FVBtrap_id] = FVB_Catch_FC29_i;
    catchind[FVBcat_id][FVBnet_id] = FVB_Catch_FC31_i;
    catchind[FVTcat_id][FVTpline_id] = FVT_Catch_FC7_i;
    catchind[FVTcat_id][FVTpseine_id] = FVT_Catch_FC8_i;
    catchind[FVTcat_id][FVTtrawl_id] = FVT_Catch_FC12_i;
    catchind[FVTcat_id][FVTpseine2_id] = FVT_Catch_FC23_i;
    catchind[PINcat_id][PINcull_id] = PIN_Catch_FC24_i;
    catchind[SPcat_id][SPmidwc2_id] = SP_Catch_FC3_i;
    catchind[SPcat_id][SPseine2_id] = SP_Catch_FC9_i;
    catchind[SPcat_id][SPtrawl3_id] = SP_Catch_FC27_i;
    catchind[SHBcat_id][SHBnet_id] = SHB_Catch_FC6_i;
    catchind[SHBcat_id][SHBtrawl_id] = SHB_Catch_FC15_i;
    catchind[SHBcat_id][SHBmidwc2_id] = SHB_Catch_FC17_i;
    catchind[SHBcat_id][SHBdline_id] = SHB_Catch_FC21_i;
    catchind[SHCcat_id][SHCnet_id] = SHC_Catch_FC6_i;
    catchind[SHCcat_id][SHCdline_id] = SHC_Catch_FC21_i;
    catchind[SHCcat_id][SHCdline3_id] = SHC_Catch_FC30_i;
    catchind[SHDcat_id][SHDnet_id] = SHD_Catch_FC6_i;
    catchind[SHDcat_id][SHDpline_id] = SHD_Catch_FC7_i;
    catchind[SHDcat_id][SHDseine_id] = SHD_Catch_FC8_i;
    catchind[SHDcat_id][SHDdline_id] = SHD_Catch_FC21_i;
    catchind[SHPcat_id][SHPnet2_id] = SHP_Catch_FC5_i;
    catchind[SHPcat_id][SHPnet_id] = SHP_Catch_FC7_i;
    catchind[SHPcat_id][SHPline2_id] = SHP_Catch_FC19_i;
    catchind[SHPcat_id][SHPline3_id] = SHP_Catch_FC21_i;
    catchind[SHPcat_id][SHPseine_id] = SHP_Catch_FC23_i;
    catchind[SHRcat_id][SHRnet_id] = SHR_Catch_FC6_i;
    catchind[SHRcat_id][SHRtrawl_id] = SHR_Catch_FC14_i;
    catchind[SHRcat_id][SHRtrawl3_id] = SHR_Catch_FC16_i;
    catchind[SHRcat_id][SHRline_id] = SHR_Catch_FC21_i;
    catchind[SHRcat_id][SHRseine_id] = SHR_Catch_FC23_i;
    catchind[SHRcat_id][SHRnet2_id] = SHR_Catch_FC31_i;
    catchind[SSKcat_id][SSKtrawl_id] = SSK_Catch_FC14_i;
    catchind[WHBcat_id][WHBcull_id] = WHB_Catch_FC24_i;
    catchind[WHTcat_id][WHTcull_id] = WHT_Catch_FC24_i;

    /* Get tracer indices for recreational fisheries */
    catchind[BDcat_id][BDrec_id] = Tot_BD_RecCatch_i;
    catchind[BFScat_id][BFSrec_id] = Tot_BFS_RecCatch_i;
    catchind[BFFcat_id][BFFrec_id] = Tot_BFF_RecCatch_i;
    catchind[BGcat_id][BGrec_id] = Tot_BG_RecCatch_i;
    catchind[BMScat_id][BMSrec_id] = Tot_BMS_RecCatch_i;
    catchind[BMLcat_id][BMLrec_id] = Tot_BML_RecCatch_i;
    catchind[CEPcat_id][CEPrec_id] = Tot_CEP_RecCatch_i;
    catchind[MAcat_id][MArec_id] = Tot_MA_RecCatch_i;
    catchind[PWNcat_id][PWNrec_id] = Tot_PWN_RecCatch_i;
    catchind[ZLcat_id][ZLrec_id] = Tot_ZL_RecCatch_i;
    catchind[FPLcat_id][FPLrec_id] = Tot_FPL_RecCatch_i;
    catchind[FPScat_id][FPSrec_id] = Tot_FPS_RecCatch_i;
    catchind[FPOcat_id][FPOrec_id] = Tot_FPO_RecCatch_i;
    catchind[FVDcat_id][FVDrec_id] = Tot_FVD_RecCatch_i;
    catchind[FVVcat_id][FVVrec_id] = Tot_FVV_RecCatch_i;
    catchind[FVScat_id][FVSrec_id] = Tot_FVS_RecCatch_i;
    catchind[FVBcat_id][FVBrec_id] = Tot_FVB_RecCatch_i;
    catchind[FVTcat_id][FVTrec_id] = Tot_FVT_RecCatch_i;
    catchind[FVOcat_id][FVOrec_id] = Tot_FVO_RecCatch_i;
    catchind[FMMcat_id][FMMrec_id] = Tot_FMM_RecCatch_i;
    catchind[FMNcat_id][FMNrec_id] = Tot_FMN_RecCatch_i;
    catchind[FBPcat_id][FBPrec_id] = Tot_FBP_RecCatch_i;
    catchind[FDDcat_id][FDDrec_id] = Tot_FDD_RecCatch_i;
    catchind[FDScat_id][FDSrec_id] = Tot_FDS_RecCatch_i;
    catchind[FDBcat_id][FDBrec_id] = Tot_FDB_RecCatch_i;
    catchind[FDCcat_id][FDCrec_id] = Tot_FDC_RecCatch_i;
    catchind[FDEcat_id][FDErec_id] = Tot_FDE_RecCatch_i;
    catchind[FDFcat_id][FDFrec_id] = Tot_FDF_RecCatch_i;
    catchind[FDMcat_id][FDMrec_id] = Tot_FDM_RecCatch_i;
    catchind[FDOcat_id][FDOrec_id] = Tot_FDO_RecCatch_i;
    catchind[FDPcat_id][FDPrec_id] = Tot_FDP_RecCatch_i;
    catchind[SHBcat_id][SHBrec_id] = Tot_SHB_RecCatch_i;
    catchind[SHDcat_id][SHDrec_id] = Tot_SHD_RecCatch_i;
    catchind[SHCcat_id][SHCrec_id] = Tot_SHC_RecCatch_i;
    catchind[SHPcat_id][SHPrec_id] = Tot_SHP_RecCatch_i;
    catchind[SHRcat_id][SHRrec_id] = Tot_SHR_RecCatch_i;
    catchind[SSKcat_id][SSKrec_id] = Tot_SSK_RecCatch_i;
    catchind[SBcat_id][SBrec_id] = Tot_SB_RecCatch_i;
    catchind[SPcat_id][SPrec_id] = Tot_SP_RecCatch_i;
    catchind[REPcat_id][REPrec_id] = Tot_REP_RecCatch_i;
    catchind[PINcat_id][PINrec_id] = Tot_PIN_RecCatch_i;
    catchind[WDGcat_id][WDGrec_id] = Tot_WDG_RecCatch_i;
    catchind[WHBcat_id][WHBrec_id] = Tot_WHB_RecCatch_i;
    catchind[WHTcat_id][WHTrec_id] = Tot_WHT_RecCatch_i;
    catchind[WHScat_id][WHSrec_id] = Tot_WHS_RecCatch_i;

    return;

}

void managePreLoadArrayAllocation ( MSEBoxModel *bm )
{
    int nimpactsp = bm->K_num_impacted_sp;
    int ncells = bm->nbox;
    int nfleets = bm->K_num_fisheries;


    mEff = AllocInit2DArrayDouble ( 4, nfleets, 0.0 );
    k_cover = AllocInit2DArrayDouble ( ncells, nfleets, 0.0 );
    origEffort_vdistrib = AllocInit2DArrayDouble ( nfleets, bm->wcnz, 0.0 );
    gear_conflict = AllocInit2DArrayDouble ( nfleets, nfleets, 0.0 );
    bm->BiTAC_sp = AllocInit4DArrayDouble ( 2, bm->K_num_impacted_sp, totalreg_id+1, 6, 0.0 );
    FC_case = AllocInit2DArrayDouble ( bm->K_num_fisheries, bm->K_num_tot_sp, 0.0 );
    selectivity = AllocInit3DArrayDouble ( 2, nfleets, nimpactsp, 0.0 );

}

void managePostLoadArrayAllocation ( MSEBoxModel *bm )
{
    int nimpactsp = bm->K_num_impacted_sp;
    int ncells = bm->nbox;
    int nfleets = bm->K_num_fisheries;
	int nbasket = bm->K_num_basket;
	int nfishedtacsp = bm->K_num_fishedtac_sp;
	int nfishedsp = bm->K_num_fished_sp;
	int nports = bm->K_num_ports;

    /* Create basket quota management arrays */
    bm->sp_basket = AllocInit2DArrayInt( nbasket,nimpactsp, Not_fished_id );
    bm->BiTACamt = AllocInit4DArrayDouble ( 6, 2, nfleets, nfishedtacsp , 0.0);
    //bm->BiTAC_sp = (double ****)d_alloc4d(2, bm->K_num_impacted_sp, totalreg_id+1, 6);
    bm->TACamt = AllocInit3DArrayDouble ( 2, nfleets, nfishedtacsp, 0.0 );
    bm->TAC_over = AllocInit3DArrayInt( nbasket, nfleets, nfishedtacsp, 0);
    bm->TripCatch = AllocInit2DArrayDouble( nfleets, bm->K_num_fishedtac_sp, 0.0 );
    bm->TotCumRecCatch = AllocInit1DArrayDouble( bm->K_num_fishedtac_sp, 0.0 );
    bm->TotCumCatch = AllocInit2DArrayDouble( nfleets, bm->K_num_fishedtac_sp, 0.0 );
    bm->TotOldCumCatch = AllocInit2DArrayDouble( nfleets, bm->K_num_fishedtac_sp, 0.0 );
    bm->TotCumBiCatch = AllocInit2DArrayDouble( nfleets, bm->K_num_fishedtac_sp, 0.0 );
	bm->TotCumDiscards = AllocInit2DArrayDouble( nfleets, bm->K_num_fishedtac_sp, 0.0 );
	bm->TotOldCumDiscards = AllocInit2DArrayDouble( nfleets, bm->K_num_fishedtac_sp, 0.0 );

	BoxKeyMap = ( int ** ) i_alloc2d ( 2, ncells );

	CAPchange = AllocInit3DArrayDouble ( 4, CAP_max_num_changes, nfleets, 0.0 );
	catchind = AllocInit2DArrayInt( nfleets, nfishedsp, 0);
    CatchSum = AllocInit2DArrayDouble ( 3, nimpactsp , 0.0);
    checkedbox = ( int * ) i_alloc1d ( bm->nbox );

	DistPeak = AllocInit1DArrayDouble(nfleets, 0.0);
	DISCRDchange = AllocInit4DArrayDouble ( 4, DISCRD_max_num_changes, nfleets, nimpactsp, 0.0 );

	EFFORTchange = AllocInit3DArrayDouble ( 4, Effort_max_num_changes, nfleets, 0.0 );
	effort_scale = AllocInit2DArrayDouble( 4, nfleets, 0.0 );
	Effort_vdistrib = AllocInit3DArrayDouble(nfleets, bm->wcnz, bm->nbox , 0.0);

	flagdropeffort = AllocInit1DArrayInt(nfleets, 0);
    FC_hdistrib = AllocInit2DArrayDouble ( nfleets, ncells, 0.0 );

	bm->inQuota = AllocInit2DArrayInt(bm->K_num_impacted_sp, nfleets, 0);

    mFCchange =  AllocInit4DArrayDouble ( 3, mFC_max_num_changes, nfleets, nimpactsp, 0.0 );
	oldFishEndDay = AllocInit1DArrayDouble( nfleets, 0.0);
    OldCatchSum = AllocInit2DArrayDouble ( 3, nimpactsp , 0.0);

	bm->POPchange = ( double *** ) d_alloc3d ( 3, POP_max_num_changes, nports );
	Pchange = AllocInit3DArrayDouble ( 4, P_max_num_changes, nfleets, 0.0 );
	p_fishi = AllocInit3DArrayDouble( nfleets, 2, nimpactsp, 0.0 );
    p_fish_origi = AllocInit4DArrayDouble(nfleets, 2, nimpactsp, ncells, 0.0);
    bm->phased_out = AllocInit2DArrayDouble( nfleets, bm->K_num_fishedtac_sp, 1.0 );

	prev_mult = AllocInit1DArrayDouble(nfleets, 1.0);

	Qchange = AllocInit4DArrayDouble ( 3, Q_max_num_changes, nfleets, nimpactsp, 0.0 );
	bm->reg_season = ( int * ) i_alloc1d ( bm->K_num_reg );

	scale_effort = AllocInit1DArrayDouble(nfleets, 0.0);
    SEASONAL = AllocInit2DArrayDouble(2, nfleets, 0.0 );
    SELchange = AllocInit3DArrayDouble ( 4, SEL_max_num_changes, nfleets, 0.0 );
	SWEPTchange = AllocInit3DArrayDouble( 4, SWEPT_max_num_changes, nfleets, 0.0);

    TACchange = AllocInit4DArrayDouble ( 3, TAC_max_num_changes, nfleets, nimpactsp, 0.0 );

}


/* Array initialisation ********************************************************************/
void InitialiseFCArrays ( MSEBoxModel *bm )
/* Initialise parameter arrays */
{
    int sp, i;

    for ( sp=0; sp<bm->K_num_fisheries; sp++ )
    {
        for ( i=0; i<2; i++ )
        {
            effort_scale[sp][i] = 1;
            effort_scale[sp][i+2] = 0;
		}
    }
    return;
}

/* Memory rationalisation ************************************************************/
void FreeFCParamArrays ( MSEBoxModel *bm )
/* Free memory for those parameter arrays no longer needed (as allocated
to species/time/cohort specific entries of larger arrays in the main setup code) */
{
	d_free1d ( FrefAi );
	d_free1d ( LeverUsei );
    d_free1d ( SP_of_Concernini );
    d_free1d ( RegSeasoni );
    d_free1d ( whichrefi );

    return;
}


/**
 * \brief Check the string is all numbers.
 *
 */
int checkStringIsZero(char *str){

	int i;
	int n = strlen(str);

	for(i = 0; i < n; i++){
		if(str[i] != '.' && !isdigit(str[i]))
			return -1;

	}
	return 0;
}
/* Parameter reading **********************************************************************/

double  readFCValue ( int localecotest, FILE *infile, int entry_type, char *valueName )
/*  This routine reads a parameter value of harvest and management models and
    modelling process according to its name, by searching from
    the begining of the file.

    Inputs: FILE  *infile:  handle of input file,
	 	    char  *valueName: parameter name.
    Output: returned value of the parameter, or 0.0 if it's not found.
 */
{
    double	value, base, diff;
    char	ch,  buf[200], seps[] = " ,\t\n";
    char	*varstr, *valuestr;
    int		buflen = 200;

    /* Loop for all lines */
    fseek ( infile, 0L, 0 );
    while ( fgets ( buf, buflen, infile ) != NULL )
    {
        ch = buf[0];
        if ( ( ch != '#' ) && ( ch != ' ' ) &&
                ( ch != '\n' ) && ( ch != '\t' ) )
        {
            /* it's a parameter line */

            varstr = strtok ( buf, seps );

            if ( strcmp ( varstr, valueName ) == 0 )
            {
                valuestr = strtok ( NULL, seps );
                if ( localecotest > 2 )
                    printf ( "Fisheries parameter: %s = %s\n", varstr, valuestr );
                value = ( double ) atof ( valuestr );

                /* Add in check to see if we have got the right values */
                if(value == 0){
					if(checkStringIsZero(valuestr) < 0){
                		warn ( "Error: Parameter %s with an invalid value: %s. A zero value will be used.\n",varstr, valuestr );
                	}
                }
                if ( value < 0.0 )
                    quit ( "Error: Parameter %s with an invalid value: %e\n",varstr, value );
                switch ( entry_type )
                {
                    case no_checking:
                        /* No check necessary */
                        break;
                    case binary_check:
                        /* flag value so either 1 or 0 */
                        if ( value != 0.0 && value != 1.0 )
                            quit ( "Error: flag %s must be either 1 or 0\n", valueName );
                        break;
                    case proportion_check:
                        /* value must be between 0 and 1 */
                        if ( value < 0.0 && value > 1.0 )
                            quit ( "Error: flag %s must be between 0 and 1 (currently %f)\n", valueName, value );
                        break;
                    case integer_check:
                        /* value must be an integer */
                        base = floor ( value );
                        diff = fabs ( base - value );
                        if ( diff > 0 )
                            quit ( "Error: %s must be an integer value (currently %f)\n", valueName, value );
                        break;
                    default:
                        quit ( "Error: entry_value must be set to 0, 1, 2, or 4, but current set to %d for %s (entry type 3 only makes sense for arrays as it is a sum check, no use for single values)\n", entry_type, valueName );
                        break;
                }

                return value;
            }
        }
    }
    quit ( "Error: Cannot find harvest or management parameter %s.\n", valueName );
    return 0.0;
}

int readFCTargetValue ( MSEBoxModel *bm, int localecotest, FILE *infile, char *valueName )
/*  This routine reads a parameter string value (target species code) according
	 to parameter's name, by searching from the begining of the file.

    Inputs: FILE  *infile:  handle of input file,
	 	    char  *valueName: parameter name.
    Output: returned id of the target species or failed_id if not found
 */
{

    int		value;
    char	ch,  buf[200], seps[] = " ,\t\n";
    char	*varstr, *valuestr;
    int		buflen = 200;
    int		idnum, matched;
    int		totsp = bm->K_num_tot_sp;

    /* Loop for all lines */
    fseek ( infile, 0L, 0 );
    while ( fgets ( buf, buflen, infile ) != NULL )
    {
        ch = buf[0];
        if ( ( ch != '#' ) && ( ch != ' ' ) &&
                ( ch != '\n' ) && ( ch != '\t' ) )
        {
            /* it's a parameter line */

            varstr = strtok ( buf, seps );

            if ( strcmp ( varstr, valueName ) == 0 )
            {
                valuestr = strtok ( NULL, seps );
                if ( localecotest > 2 )
                    printf ( "Fisheries parameter: %s = %s\n", varstr, valuestr );

                matched = 0;
                for ( idnum=0; idnum<totsp; idnum++ )
                {
                    if ( !strcmp ( valuestr,bm->spNAME[idnum] ) )
                    {
                        value = bm->SPtoCATid[idnum];
                        matched = 1;
                        break;
                    }
                }

                if ( matched )
                    return value;

                if ( !matched && !strcmp ( valuestr, "NONE" ) )
                    return Not_fished_id;
            }
        }
    }
    quit ( "Error: Cannot find matching target group info for\n", valueName );
    return failed_id;
}

void setupFisheryPrmStrings(MSEBoxModel *bm)
{
	int i;
	fisheryPrmStrings = (char **)c_alloc2d(25, tot_fisheries_prms);

	for(i = 0; i < tot_fisheries_prms; i++)
	{
		sprintf(fisheryPrmStrings[i], "%s", "");
	}

	sprintf(fisheryPrmStrings[flagdempelfishery_id], "%s", "_flagdempelfishery");
	sprintf(fisheryPrmStrings[tStart_id], "%s", "_tStart");
	sprintf(fisheryPrmStrings[tEnd_id], "%s", "_tEnd");
	sprintf(fisheryPrmStrings[start_manage_id], "%s", "_start_manage");
	sprintf(fisheryPrmStrings[end_manage_id], "%s", "_end_manage");
	sprintf(fisheryPrmStrings[flageffortmodel_id], "%s", "_effortmodel");
	sprintf(fisheryPrmStrings[flagexplore_id], "%s", "_explore");
	sprintf(fisheryPrmStrings[flagdropEFF_id], "%s", "_effortdrop");
	sprintf(fisheryPrmStrings[selcurve_id], "%s", "_selcurve");
	sprintf(fisheryPrmStrings[flagmanage_id], "%s", "_flagmanage");
	sprintf(fisheryPrmStrings[flagTACpartipcate_id], "%s", "flagTACparticipate_");

	sprintf(fisheryPrmStrings[flagcap_id], "%s", "_flagcap");
	sprintf(fisheryPrmStrings[flagcap_peak_id], "%s", "_flagcap_peak");
	sprintf(fisheryPrmStrings[flaguseall_id], "%s", "_flaguseall");
	sprintf(fisheryPrmStrings[flagseasonal_id], "%s", "_flagseasonal");
	sprintf(fisheryPrmStrings[flagmpa_id], "%s", "_flagmpa");
	sprintf(fisheryPrmStrings[flagchangeSEL_id], "%s", "_changeSEL");

	sprintf(fisheryPrmStrings[flagchangeP_id], "%s", "_changeP");
	sprintf(fisheryPrmStrings[flagchangeSWEPT_id], "%s", "_changeSWEPT");
	sprintf(fisheryPrmStrings[flagchangeEFF_id], "%s", "_changeEFF");
	sprintf(fisheryPrmStrings[flagchangeseason_id], "%s", "_changeseason");
	sprintf(fisheryPrmStrings[TACchange_id], "%s", "_TACchange");
	sprintf(fisheryPrmStrings[minFCdepth_id], "%s", "_mindepth");
	sprintf(fisheryPrmStrings[maxFCdepth_id], "%s", "_maxdepth");
	sprintf(fisheryPrmStrings[sel_b_id], "%s", "sel_b");

	sprintf(fisheryPrmStrings[sel_lsm_id], "%s", "sel_lsm");
	sprintf(fisheryPrmStrings[sel_normsigma_id], "%s", "sel_normsigma");
	sprintf(fisheryPrmStrings[sel_normlsm_id], "%s", "sel_normlsm");
	sprintf(fisheryPrmStrings[sel_gammasigma_id], "%s", "sel_gammasigma");
	sprintf(fisheryPrmStrings[sel_gammalsm_id], "%s", "sel_gammalsm");
	sprintf(fisheryPrmStrings[sel_bisigma_id], "%s", "sel_bisigma");

	sprintf(fisheryPrmStrings[sel_bilsm1_id], "%s", "sel_bilsm1");
	sprintf(fisheryPrmStrings[sel_bilsm2_id], "%s", "sel_bilsm2");
	sprintf(fisheryPrmStrings[swept_area_id], "%s", "_sweptarea");
	sprintf(fisheryPrmStrings[maxsaleprice_id], "%s", "_maxsaleprice");
	sprintf(fisheryPrmStrings[mEff_max_id], "%s", "_mEff_max");
	sprintf(fisheryPrmStrings[mEff_a_id], "%s", "_mEff_a");
	sprintf(fisheryPrmStrings[mEff_offset_id], "%s", "_mEff_offset");
	sprintf(fisheryPrmStrings[mEff_testfish_id], "%s", "_mEff_testfish");

	sprintf(fisheryPrmStrings[mEff_thresh_id], "%s", "_mEff_thresh");
	sprintf(fisheryPrmStrings[mEff_thresh_top_id], "%s", "_mEff_thresh_top");
	sprintf(fisheryPrmStrings[mEff_shift_id], "%s", "_mEff_shift");
	sprintf(fisheryPrmStrings[mFCscale_id], "%s", "_mFCscale");
	sprintf(fisheryPrmStrings[EffortLevel_id], "%s", "_Effort");
	sprintf(fisheryPrmStrings[CPUE_effort_thresh_id], "%s", "CPUEthresh");
	sprintf(fisheryPrmStrings[CPUE_effort_scale_id], "%s", "CPUEscale");
	sprintf(fisheryPrmStrings[cap_id], "%s", "_cap");
	sprintf(fisheryPrmStrings[seasonopen_id], "%s", "_seasonopen");
	sprintf(fisheryPrmStrings[seasonclose_id], "%s", "_seasonclose");
	sprintf(fisheryPrmStrings[mFCpeak_id], "%s", "_mFCpeak");

	sprintf(fisheryPrmStrings[use_min_lever_id], "%s", "_use_min_lever");
	sprintf(fisheryPrmStrings[landallTAC_sp_id], "%s", "_landallTAC_sp");
	sprintf(fisheryPrmStrings[max_num_sp_id], "%s", "_max_num_sp");
	sprintf(fisheryPrmStrings[infringe_id], "%s", "_infringe");
	sprintf(fisheryPrmStrings[FC_restrict_id], "%s", "_FC_restrict");
	sprintf(fisheryPrmStrings[FC_period_id], "%s", "_FC_period");
	sprintf(fisheryPrmStrings[FC_period2_id], "%s", "_FC_period2");

	sprintf(fisheryPrmStrings[FC_restrict_endangered_id], "%s", "_FC_restrict_endangered");
	sprintf(fisheryPrmStrings[FC_endanger_period_id], "%s", "_FC_endanger_period");
	sprintf(fisheryPrmStrings[EFF_num_changes_id], "%s", "_num_changes");
	sprintf(fisheryPrmStrings[CAP_num_changes_id], "%s", "_cap_changes");
	sprintf(fisheryPrmStrings[SEL_num_changes_id], "%s", "_sel_changes");
	sprintf(fisheryPrmStrings[SWEPT_num_changes_id], "%s", "_swept_changes");

	sprintf(fisheryPrmStrings[P_num_changes_id], "%s", "_p_changes");
	sprintf(fisheryPrmStrings[fisheriesflagactive_id], "%s", "flag");

}

/**
 *
 * @param bm
 * @param filename
 * @param paramID
 * @return
 */
int readFISHERYprmsData ( MSEBoxModel *bm, FILE *infile, int paramID )
{
    char str[100];
    int fisheryIndex;
    int checkValue = 0;
    char fishStr[50];
	double mult = 1.0;
	double  numsec = 86400.0;		/* number of seconds in a day */

    for ( fisheryIndex = 0; fisheryIndex < bm->K_num_fisheries; fisheryIndex++ )
    {
         if(fisheryIndex == recfish_id)
            strcpy(fishStr, "REC");
        else
            sprintf(fishStr, "%s", bm->fisheryNAME[fisheryIndex] );

        switch ( paramID )
		{

            case fisheriesflagactive_id:	//Period of activity for fisheries
                //bm->FISHERYprms[midwcCEP_id][fisheriesflagactive_id] = readFCValue ( bm->ecotest, infile, integer_check, "flagmidwcCEPday" );
                sprintf ( str, "flag%sday", fishStr );
                checkValue = integer_check;
                break;

            case flagdempelfishery_id:	/* This sets the flag for each group and fishery to show whether it is benthic or pelagic.
											0 = pelagic, 1 = demersal */
                // bm->FISHERYprms[midwcCEP_id][flagdempelfishery_id] = readFCValue ( bm->ecotest, infile, binary_check, "midwcCEP_flagdempelfishery" );
                sprintf ( str, "%s%s", fishStr, fisheryPrmStrings[paramID]);
                checkValue = binary_check;
                break;

			case flagTACpartipcate_id:	//Whether fishery particpating in common pool TAC
				sprintf ( str, "%s%s", fisheryPrmStrings[paramID], fishStr);
                checkValue = integer_check;
                break;

            case flageffortmodel_id:
			case flagexplore_id:
			case flagdropEFF_id:
			case selcurve_id:
			case flagmanage_id:
			case flagcap_id:
			case flagseasonal_id:
			case flagmpa_id:
			case flagchangeSEL_id:		//Scenario specification flags
			case flagchangeP_id:
			case flagchangeSWEPT_id:
			case flagchangeEFF_id:
			case flagchangeseason_id:
			case TACchange_id:
			case maxFCdepth_id:			//Depth restrictions
			case minFCdepth_id:			//Depth restrictions
			case landallTAC_sp_id:
			case max_num_sp_id:
			case FC_period_id:
			case FC_period2_id:
			case FC_endanger_period_id:
			case EFF_num_changes_id:	//Changes in fishing pressure
			case CAP_num_changes_id:	//Fishing effort cap changes
			case SEL_num_changes_id:	//Selectivity curve changes
			case P_num_changes_id:		//Fishing coverage changes
			case SWEPT_num_changes_id:
            case flagcap_peak_id:		// Spatial effort caps being used
			case flaguseall_id:			// Whether all species CPUE used in aggregate CPUE for directing effort model
			case use_min_lever_id:		// Whether to use min or average management rescalar if using MSY-based management
			    //bm->FISHERYprms[midwcCEP_id][flageffortmodel_id] = readFCValue ( bm->ecotest, infile, integer_check, "midwcCEP_effortmodel" );
                sprintf ( str, "%s%s", fishStr, fisheryPrmStrings[paramID]);
                checkValue = integer_check;
                break;

			case sel_b_id:				//Selectivity curve parameters
			case sel_lsm_id:
			case sel_normsigma_id:
			case sel_normlsm_id:
			case sel_gammasigma_id:
			case sel_gammalsm_id:
			case sel_bisigma_id:
			case sel_bilsm1_id:
			case sel_bilsm2_id:
			case swept_area_id:			//Swept area parameters
			case maxsaleprice_id:		//Initialising max prices per fishery
			case mEff_max_id:			//Simple effort model
			case mEff_a_id:
			case mEff_offset_id:
			case mEff_testfish_id:		//Exploratory fishing effort
			case mEff_thresh_id:		//Effort threshold for reducing effort
			case mEff_thresh_top_id:	//Effort threshold for increasing effort
			case mEff_shift_id:		    //Effort shift once outside CPUE band
			case mFCscale_id:			//Fuel cost penalty
			case EffortLevel_id:		//Starting effort levels to go with effort spatial vectors
			case CPUE_effort_thresh_id:	//CPUE threshold for effort shifts
			case CPUE_effort_scale_id:	//CPUE scalar for effort shifts
			case tStart_id:				//Start of fishery (e.g. if reproducing history and sequential start of some fisheries)
			case tEnd_id:				//End of fishery (e.g. if closing an international fishery)
			case start_manage_id:		//Start of fishery management (so things won't necessarily change immediately)
			case end_manage_id:			//End of fishery management (so have complete control)
			case seasonopen_id:			//Seasonal fishery parameter
			case seasonclose_id:
			case infringe_id:			//Spatial management
			case FC_restrict_id:
			case FC_restrict_endangered_id:
			case mFCpeak_id:			// Magnitude of relative effort cap
				sprintf ( str, "%s%s", fishStr, fisheryPrmStrings[paramID]);
                checkValue = no_checking;
                break;

			case cap_id:				//Effort caps
				sprintf ( str, "%s%s", fishStr, fisheryPrmStrings[paramID]);
                checkValue = integer_check;
				mult = numsec;
                break;
			default:
				quit("paramID = %d not found.\n", paramID);

        }
        bm->FISHERYprms[fisheryIndex][paramID] = readFCValue ( bm->ecotest, infile, checkValue, str);
		if(mult != 1.0)
		{
			bm->FISHERYprms[fisheryIndex][paramID]*=mult;

		}
    }
	return 1;

}

/**
 *
 * \brief This routine reads all parameters of the fisheries models
 *
 *  Input:  char *filename: pointer to constant filename
 *
 */
int readModelFCParameter ( MSEBoxModel *bm, char *filename, FILE *llogfp )
{
    int index, b;
    FILE	*infile;
    double  numsechr = 3600.0;		/* number of seconds in a hour */
    int  counter;					/* spare counter for use when reading in arrays */
    int  i, do_fish_prm,  nf, change2oneQ, change2oneF, change2oneD;
    int  nreg = bm->K_num_reg;
	int ncells = bm->nbox;
	int paramID;
	int fisheryIndex;
	char str[50];
	int bulk_possible = 0;
	int sp;

    if ( ( infile = fopen ( filename, "rt" ) ) == NULL ){
        fprintf ( stderr, "Cannot open fisheries input file. \n" );
        return FALSE;
    }

    printf("filename = %s\n", filename);

    max_co_sp = ( int ) ( readFCValue ( bm->ecotest, infile, integer_check, "max_co_sp" ) );

    /* Note: time dependent parameters adjusted from /d to /s */

	manage_setUpTagStruct();

	/* Read the rest of the input parameters */
	at_readParams
		(
			bm,
			infile,
			0,
			numFirstPassParams,
			ManageParamStructArray,
			&manageArrayStrings,
			&manageArrayHashSize,
			"atManageSetup"
			);

	for(index = 0; index < NUM_TAGS; index++)
	{
		manage_readGroupParams(bm, infile, index);
	}


    /* Flags and switches */
    /* Those determining set-up and recording */
    printf ( "Fisheries parameter file loading\n" );
    printf ( "0                                 100\n" );
    printf ( "***" );
    fflush ( stdout );

    /* General harvest related flags */
    bm->flagincidmort = ( int ) ( readFCValue ( bm->ecotest, infile, binary_check, "flagincidmort" ) );
    bm->flaghighgrading = ( int ) ( readFCValue ( bm->ecotest, infile, binary_check, "flaghighgrading" ) );
    bm->flagmarketdiscard = ( int ) ( readFCValue ( bm->ecotest, infile, binary_check, "flagmarketdiscard" ) );

    bm->UpdateMaxSalePrice = ( int ) ( readFCValue ( bm->ecotest, infile, binary_check, "UpdateMaxSalePrice" ) );

    /* General management related flags */
    bm->flagendangered = ( int ) ( readFCValue ( bm->ecotest, infile, binary_check, "flagendangered" ) );
    bm->flagmpa = ( int ) ( readFCValue ( bm->ecotest, infile, binary_check, "flagmpa" ) );
    bm->flaginfringe = ( int ) ( readFCValue ( bm->ecotest, infile, binary_check, "flaginfringe" ) );
    bm->flagdisplace = ( int ) ( readFCValue ( bm->ecotest, infile, binary_check, "flagdisplace" ) );
    bm->flagreinitpop = ( int ) ( readFCValue ( bm->ecotest, infile, binary_check, "flagreinitpop" ) );
    bm->pseudo_assess = ( int ) ( readFCValue ( bm->ecotest, infile, binary_check, "pseudo_assess" ) );

    /* Scenario painting switches */
    bm->flagbuffereffort = ( int ) ( readFCValue ( bm->ecotest, infile, binary_check, "flagbuffereffort" ) );
    bm->flagchangeeffort = ( int ) ( readFCValue ( bm->ecotest, infile, binary_check, "flagchangeeffort" ) );
    bm->flagchangediscard = ( int ) ( readFCValue ( bm->ecotest, infile, binary_check, "flagchangediscrd" ) );
    bm->flagchangesel = ( int ) ( readFCValue ( bm->ecotest, infile, binary_check, "flagchangesel" ) );
    bm->flagchangeF = ( int ) ( readFCValue ( bm->ecotest, infile, binary_check, "flagchangeF" ) );
    bm->flagchangeq = ( int ) ( readFCValue ( bm->ecotest, infile, binary_check, "flagchangeq" ) );
    bm->flagchangep = ( int ) ( readFCValue ( bm->ecotest, infile, binary_check, "flagchangep" ) );
    bm->flagchangecap = ( int ) ( readFCValue ( bm->ecotest, infile, binary_check, "flagchangecap" ) );
    bm->flagchangeswept = ( int ) ( readFCValue ( bm->ecotest, infile, binary_check, "flagchangeswept" ) );
    bm->flagnewport = ( int ) ( readFCValue ( bm->ecotest, infile, binary_check, "flagnewport" ) );
    bm->flagchangepop = ( int ) ( readFCValue ( bm->ecotest, infile, binary_check, "flagchangepop" ) );

    bm->flag_sel_with_mFC = ( int ) ( readFCValue ( bm->ecotest, infile, binary_check, "flag_sel_with_mFC" ) );

    /** Fisheries flags **/
	bm->DynDAS = ( int ) ( readFCValue ( bm->ecotest, infile, binary_check, "dynDAS" ) );

	for(paramID = 0; paramID < tot_fisheries_prms; paramID++){
		if(strcmp(fisheryPrmStrings[paramID], "") != 0){
			readFISHERYprmsData(bm, infile, paramID);
		}
	}

    /* Groups specific fishing related flags */
    bm->SP_prms[FPL_id][flagfish_id] = readFCValue ( bm->ecotest, infile, binary_check, "flagfishFPL" );
    bm->SP_prms[FPS_id][flagfish_id] = readFCValue ( bm->ecotest, infile, binary_check, "flagfishFPS" );
    bm->SP_prms[FPO_id][flagfish_id] = readFCValue ( bm->ecotest, infile, binary_check, "flagfishFPO" );
    bm->SP_prms[FVD_id][flagfish_id] = readFCValue ( bm->ecotest, infile, binary_check, "flagfishFVD" );
    bm->SP_prms[FVV_id][flagfish_id] = readFCValue ( bm->ecotest, infile, binary_check, "flagfishFVV" );
    bm->SP_prms[FVS_id][flagfish_id] = readFCValue ( bm->ecotest, infile, binary_check, "flagfishFVS" );
    bm->SP_prms[FVT_id][flagfish_id] = readFCValue ( bm->ecotest, infile, binary_check, "flagfishFVT" );
    bm->SP_prms[FVO_id][flagfish_id] = readFCValue ( bm->ecotest, infile, binary_check, "flagfishFVO" );
    bm->SP_prms[FVB_id][flagfish_id] = readFCValue ( bm->ecotest, infile, binary_check, "flagfishFVB" );
    bm->SP_prms[FMM_id][flagfish_id] = readFCValue ( bm->ecotest, infile, binary_check, "flagfishFMM" );
    bm->SP_prms[FMN_id][flagfish_id] = readFCValue ( bm->ecotest, infile, binary_check, "flagfishFMN" );
    bm->SP_prms[FBP_id][flagfish_id] = readFCValue ( bm->ecotest, infile, binary_check, "flagfishFBP" );
    bm->SP_prms[FDD_id][flagfish_id] = readFCValue ( bm->ecotest, infile, binary_check, "flagfishFDD" );
    bm->SP_prms[FDS_id][flagfish_id] = readFCValue ( bm->ecotest, infile, binary_check, "flagfishFDS" );
    bm->SP_prms[FDB_id][flagfish_id] = readFCValue ( bm->ecotest, infile, binary_check, "flagfishFDB" );
    bm->SP_prms[FDC_id][flagfish_id] = readFCValue ( bm->ecotest, infile, binary_check, "flagfishFDC" );
    bm->SP_prms[FDO_id][flagfish_id] = readFCValue ( bm->ecotest, infile, binary_check, "flagfishFDO" );
    bm->SP_prms[FDE_id][flagfish_id] = readFCValue ( bm->ecotest, infile, binary_check, "flagfishFDE" );
    bm->SP_prms[FDF_id][flagfish_id] = readFCValue ( bm->ecotest, infile, binary_check, "flagfishFDF" );
    bm->SP_prms[FDP_id][flagfish_id] = readFCValue ( bm->ecotest, infile, binary_check, "flagfishFDP" );
    bm->SP_prms[FDM_id][flagfish_id] = readFCValue ( bm->ecotest, infile, binary_check, "flagfishFDM" );
    bm->SP_prms[SHB_id][flagfish_id] = readFCValue ( bm->ecotest, infile, binary_check, "flagfishSHB" );
    bm->SP_prms[SHD_id][flagfish_id] = readFCValue ( bm->ecotest, infile, binary_check, "flagfishSHD" );
    bm->SP_prms[SHC_id][flagfish_id] = readFCValue ( bm->ecotest, infile, binary_check, "flagfishSHC" );
    bm->SP_prms[SHP_id][flagfish_id] = readFCValue ( bm->ecotest, infile, binary_check, "flagfishSHP" );
    bm->SP_prms[SHR_id][flagfish_id] = readFCValue ( bm->ecotest, infile, binary_check, "flagfishSHR" );
    bm->SP_prms[SSK_id][flagfish_id] = readFCValue ( bm->ecotest, infile, binary_check, "flagfishSSK" );
    bm->SP_prms[SB_id][flagfish_id] = readFCValue ( bm->ecotest, infile, binary_check, "flagfishSB" );
    bm->SP_prms[SP_id][flagfish_id] = readFCValue ( bm->ecotest, infile, binary_check, "flagfishSP" );
    bm->SP_prms[REP_id][flagfish_id] = readFCValue ( bm->ecotest, infile, binary_check, "flagfishREP" );
    bm->SP_prms[WDG_id][flagfish_id] = readFCValue ( bm->ecotest, infile, binary_check, "flagfishWDG" );
    bm->SP_prms[PIN_id][flagfish_id] = readFCValue ( bm->ecotest, infile, binary_check, "flagfishPIN" );
    bm->SP_prms[WHB_id][flagfish_id] = readFCValue ( bm->ecotest, infile, binary_check, "flagfishWHB" );
    bm->SP_prms[WHS_id][flagfish_id] = readFCValue ( bm->ecotest, infile, binary_check, "flagfishWHS" );
    bm->SP_prms[WHT_id][flagfish_id] = readFCValue ( bm->ecotest, infile, binary_check, "flagfishWHT" );
    bm->SP_prms[ZLguild_id][flagfish_id] = readFCValue ( bm->ecotest, infile, binary_check, "flagfishZL" );
    bm->SP_prms[ZGguild_id][flagfish_id] = readFCValue ( bm->ecotest, infile, binary_check, "flagfishZG" );
    bm->SP_prms[BFSguild_id][flagfish_id] = readFCValue ( bm->ecotest, infile, binary_check, "flagfishBFS" );
    bm->SP_prms[BFDguild_id][flagfish_id] = readFCValue ( bm->ecotest, infile, binary_check, "flagfishBFD" );
    bm->SP_prms[BFFguild_id][flagfish_id] = readFCValue ( bm->ecotest, infile, binary_check, "flagfishBFF" );
    bm->SP_prms[BGguild_id][flagfish_id] = readFCValue ( bm->ecotest, infile, binary_check, "flagfishBG" );
    bm->SP_prms[BMSguild_id][flagfish_id] = readFCValue ( bm->ecotest, infile, binary_check, "flagfishBMS" );
    bm->SP_prms[BMDguild_id][flagfish_id] = readFCValue ( bm->ecotest, infile, binary_check, "flagfishBMD" );
    bm->SP_prms[BMLguild_id][flagfish_id] = readFCValue ( bm->ecotest, infile, binary_check, "flagfishBML" );
    bm->SP_prms[CEPguild_id][flagfish_id] = readFCValue ( bm->ecotest, infile, binary_check, "flagfishCEP" );
    bm->SP_prms[PWNguild_id][flagfish_id] = readFCValue ( bm->ecotest, infile, binary_check, "flagfishPWN" );

    /* Set flagfinfish and check it matches the flagfish settings above */
    bm->flagfinfish = ( int ) ( readFCValue ( bm->ecotest, infile, binary_check, "flagfinfish" ) );

    do_fish_prm = 0;
    bm->flag_fisheries_on = 0;
    for ( i=0; i<bm->K_num_vert_sp; i++ ){
        if ( bm->SP_prms[i][flagfish_id] ){
            do_fish_prm = 1;
            bm->flag_fisheries_on = 1;
        }
    }

    if ( do_fish_prm != bm->flagfinfish )
        quit ( "flagfinfish and flagfish mismatch. If fishing any vertebrates (flagfish set to 1 above) then set flagfinfish = 1 otherwise set = 0\n" );

    for ( i=bm->K_num_vert_sp; i<bm->K_num_tot_sp; i++ ){
        if ( bm->SP_prms[i][flagfish_id] ){
            bm->flag_fisheries_on = 1;
        }
    }

    printf ( "*****" );
    fflush ( stdout );

    bm->dynanyway = ( int ) ( readFCValue ( bm->ecotest, infile, integer_check, "dynanyway" ) );

    knife_curve = 0;
    for ( i=0; i<bm->K_num_fisheries; i++ ){
        if ( bm->FISHERYprms[i][selcurve_id] == q_knife_id ){
            knife_curve++;
            break;
        }
    }

    /* Access identifier - whether a species can be accessed throughout	the water column
    	regardless of respective vertical distributions (1=yes, 0=no) */
    bm->SP_prms[FPL_id][access_thru_wc_id] = readFCValue ( bm->ecotest, infile, integer_check, "flag_access_thru_wc_FPL" );
    bm->SP_prms[FPS_id][access_thru_wc_id] = readFCValue ( bm->ecotest, infile, integer_check, "flag_access_thru_wc_FPS" );
    bm->SP_prms[FPO_id][access_thru_wc_id] = readFCValue ( bm->ecotest, infile, integer_check, "flag_access_thru_wc_FPO" );
    bm->SP_prms[FVD_id][access_thru_wc_id] = readFCValue ( bm->ecotest, infile, integer_check, "flag_access_thru_wc_FVD" );
    bm->SP_prms[FVV_id][access_thru_wc_id] = readFCValue ( bm->ecotest, infile, integer_check, "flag_access_thru_wc_FVV" );
    bm->SP_prms[FVS_id][access_thru_wc_id] = readFCValue ( bm->ecotest, infile, integer_check, "flag_access_thru_wc_FVS" );
    bm->SP_prms[FVT_id][access_thru_wc_id] = readFCValue ( bm->ecotest, infile, integer_check, "flag_access_thru_wc_FVT" );
    bm->SP_prms[FVB_id][access_thru_wc_id] = readFCValue ( bm->ecotest, infile, integer_check, "flag_access_thru_wc_FVB" );
    bm->SP_prms[FVO_id][access_thru_wc_id] = readFCValue ( bm->ecotest, infile, integer_check, "flag_access_thru_wc_FVO" );
    bm->SP_prms[FMM_id][access_thru_wc_id] = readFCValue ( bm->ecotest, infile, integer_check, "flag_access_thru_wc_FMM" );
    bm->SP_prms[FMN_id][access_thru_wc_id] = readFCValue ( bm->ecotest, infile, integer_check, "flag_access_thru_wc_FMN" );
    bm->SP_prms[FBP_id][access_thru_wc_id] = readFCValue ( bm->ecotest, infile, integer_check, "flag_access_thru_wc_FBP" );
    bm->SP_prms[FDD_id][access_thru_wc_id] = readFCValue ( bm->ecotest, infile, integer_check, "flag_access_thru_wc_FDD" );
    bm->SP_prms[FDS_id][access_thru_wc_id] = readFCValue ( bm->ecotest, infile, integer_check, "flag_access_thru_wc_FDS" );
    bm->SP_prms[FDB_id][access_thru_wc_id] = readFCValue ( bm->ecotest, infile, integer_check, "flag_access_thru_wc_FDB" );
    bm->SP_prms[FDC_id][access_thru_wc_id] = readFCValue ( bm->ecotest, infile, integer_check, "flag_access_thru_wc_FDC" );
    bm->SP_prms[FDO_id][access_thru_wc_id] = readFCValue ( bm->ecotest, infile, integer_check, "flag_access_thru_wc_FDO" );
    bm->SP_prms[FDE_id][access_thru_wc_id] = readFCValue ( bm->ecotest, infile, integer_check, "flag_access_thru_wc_FDE" );
    bm->SP_prms[FDF_id][access_thru_wc_id] = readFCValue ( bm->ecotest, infile, integer_check, "flag_access_thru_wc_FDF" );
    bm->SP_prms[FDM_id][access_thru_wc_id] = readFCValue ( bm->ecotest, infile, integer_check, "flag_access_thru_wc_FDM" );
    bm->SP_prms[FDP_id][access_thru_wc_id] = readFCValue ( bm->ecotest, infile, integer_check, "flag_access_thru_wc_FDP" );
    bm->SP_prms[SHD_id][access_thru_wc_id] = readFCValue ( bm->ecotest, infile, integer_check, "flag_access_thru_wc_SHD" );
    bm->SP_prms[SHP_id][access_thru_wc_id] = readFCValue ( bm->ecotest, infile, integer_check, "flag_access_thru_wc_SHP" );
    bm->SP_prms[SHB_id][access_thru_wc_id] = readFCValue ( bm->ecotest, infile, integer_check, "flag_access_thru_wc_SHB" );
    bm->SP_prms[SHC_id][access_thru_wc_id] = readFCValue ( bm->ecotest, infile, integer_check, "flag_access_thru_wc_SHC" );
    bm->SP_prms[SHR_id][access_thru_wc_id] = readFCValue ( bm->ecotest, infile, integer_check, "flag_access_thru_wc_SHR" );
    bm->SP_prms[SSK_id][access_thru_wc_id] = readFCValue ( bm->ecotest, infile, integer_check, "flag_access_thru_wc_SSK" );
    bm->SP_prms[SB_id][access_thru_wc_id] = readFCValue ( bm->ecotest, infile, integer_check, "flag_access_thru_wc_SB" );
    bm->SP_prms[SP_id][access_thru_wc_id] = readFCValue ( bm->ecotest, infile, integer_check, "flag_access_thru_wc_SP" );
    bm->SP_prms[REP_id][access_thru_wc_id] = readFCValue ( bm->ecotest, infile, integer_check, "flag_access_thru_wc_REP" );
    bm->SP_prms[PIN_id][access_thru_wc_id] = readFCValue ( bm->ecotest, infile, integer_check, "flag_access_thru_wc_PIN" );
    bm->SP_prms[WDG_id][access_thru_wc_id] = readFCValue ( bm->ecotest, infile, integer_check, "flag_access_thru_wc_WDG" );
    bm->SP_prms[WHB_id][access_thru_wc_id] = readFCValue ( bm->ecotest, infile, integer_check, "flag_access_thru_wc_WHB" );
    bm->SP_prms[WHS_id][access_thru_wc_id] = readFCValue ( bm->ecotest, infile, integer_check, "flag_access_thru_wc_WHS" );
    bm->SP_prms[WHT_id][access_thru_wc_id] = readFCValue ( bm->ecotest, infile, integer_check, "flag_access_thru_wc_WHT" );
    bm->SP_prms[ZLguild_id][access_thru_wc_id] = readFCValue ( bm->ecotest, infile, integer_check, "flag_access_thru_wc_ZL" );
    bm->SP_prms[ZGguild_id][access_thru_wc_id] = readFCValue ( bm->ecotest, infile, integer_check, "flag_access_thru_wc_ZG" );
    bm->SP_prms[BFSguild_id][access_thru_wc_id] = readFCValue ( bm->ecotest, infile, integer_check, "flag_access_thru_wc_BFS" );
    bm->SP_prms[BFDguild_id][access_thru_wc_id] = readFCValue ( bm->ecotest, infile, integer_check, "flag_access_thru_wc_BFD" );
    bm->SP_prms[BFFguild_id][access_thru_wc_id] = readFCValue ( bm->ecotest, infile, integer_check, "flag_access_thru_wc_BFF" );
    bm->SP_prms[BGguild_id][access_thru_wc_id] = readFCValue ( bm->ecotest, infile, integer_check, "flag_access_thru_wc_BG" );
    bm->SP_prms[BMSguild_id][access_thru_wc_id] = readFCValue ( bm->ecotest, infile, integer_check, "flag_access_thru_wc_BMS" );
    bm->SP_prms[BMDguild_id][access_thru_wc_id] = readFCValue ( bm->ecotest, infile, integer_check, "flag_access_thru_wc_BMD" );
    bm->SP_prms[BMLguild_id][access_thru_wc_id] = readFCValue ( bm->ecotest, infile, integer_check, "flag_access_thru_wc_BML" );
    bm->SP_prms[CEPguild_id][access_thru_wc_id] = readFCValue ( bm->ecotest, infile, integer_check, "flag_access_thru_wc_CEP" );
    bm->SP_prms[PWNguild_id][access_thru_wc_id] = readFCValue ( bm->ecotest, infile, integer_check, "flag_access_thru_wc_PWN" );

    printf ( "*****" );
    fflush ( stdout );

    /** Management flags **/
    bm->flagTACincludeDiscard = ( int ) ( readFCValue ( bm->ecotest, infile, binary_check, "flagTACincludeDiscard" ) );
    bm->flagdyn_coupdate = ( int ) ( readFCValue ( bm->ecotest, infile, binary_check, "flagdyn_coupdate" ) );
    bm->flagTradeTACvsMPA = ( int ) ( readFCValue ( bm->ecotest, infile, binary_check, "flagTradeTACvsMPA" ) );
	bm->flagQuotaBound = ( int ) ( readFCValue ( bm->ecotest, infile, integer_check, "flagQuotaBound") );

    for ( nf=0; nf<bm->K_num_fisheries; nf++ )
    {
        if ( bm->FISHERYprms[nf][flagchangeSEL_id] && !bm->flagchangesel )
        {
            warn ( "As flagchangeSEL > 0 for a fishery then setting general flagchangesel = 1\n" );
            bm->flagchangesel = 1;
        }

        if ( bm->FISHERYprms[nf][flagchangeP_id] && !bm->flagchangep )
        {
            warn ( "As flagchangeP > 0 for a fishery then setting general flagchangep = 1\n" );
            bm->flagchangep = 1;
        }

        if ( bm->FISHERYprms[nf][flagchangeSWEPT_id] && !bm->flagchangeswept )
        {
            warn ( "As flagchangeSWEPT > 0 for a fishery then setting general flagchangeswept = 1\n" );
            bm->flagchangeswept = 1;
        }

        if ( bm->FISHERYprms[nf][flagchangeEFF_id] && !bm->flagchangeeffort )
        {
            warn ( "As flagchangeEFF > 0 for a fishery then setting general flagchangeeffort = 1\n" );
            bm->flagchangeeffort = 1;
        }
    }

    printf ( "*****" );
    fflush ( stdout );

    /** Fisheries parameters **/
    /* Reduction in effectiveness of gear due to mismatch in watercolumn of
    gear and vertebrates */
    k_mismatch = readFCValue ( bm->ecotest, infile, no_checking, "k_mismatch" );

    /* Vessel characteristics */
    bm->Speed_boat = readFCValue ( bm->ecotest, infile, no_checking, "Speed_boat" ) /numsechr;
    bm->Speed_recboat = readFCValue ( bm->ecotest, infile, no_checking, "Speed_recboat" ) /numsechr;
    bm->KDEP_fishery = readFCValue ( bm->ecotest, infile, no_checking, "KDEP_fishery" );

    /* Depth restrictions */
    bm->highgrade_thresh = readFCValue ( bm->ecotest, infile, no_checking, "highgrade_thresh" );

    /* Discarding parameters */
    bm->prop_within = readFCValue ( bm->ecotest, infile, no_checking, "prop_within" );
    bm->salethresh = readFCValue ( bm->ecotest, infile, no_checking, "salethresh" );

    /* Habitat patchiness parameters for trawl mortality */
    k_pattern = readFCValue ( bm->ecotest, infile, no_checking, "k_pattern" );
    k_patches = readFCValue ( bm->ecotest, infile, no_checking, "k_patches" );

    bm->invert_incidmort = readFCValue ( bm->ecotest, infile, no_checking, "invert_incidmort" );

    /** Port information **/
    /* Fishery ports */
    counter = bm->K_num_ports;

    k_proprecfish = readFCValue ( bm->ecotest, infile, no_checking, "k_proprecfish" );

    for ( nf=0; nf<bm->K_num_ports; nf++ )
    {
        //if(ports_start[nf] > 0){
        if ( bm->Port_info[nf][port_start_id] > 0 )
        {
            bm->flagnewport = 1;
        }
    }

    /** Management parameters **/
    /* General management reference points */
    bm->targ_refA = readFCValue ( bm->ecotest, infile, proportion_check, "targ_refA" );
    bm->targ_refB = readFCValue ( bm->ecotest, infile, proportion_check, "targ_refB" );
    bm->targ_refC = readFCValue ( bm->ecotest, infile, proportion_check, "targ_refC" );
    bm->targ_refD = readFCValue ( bm->ecotest, infile, proportion_check, "targ_refD" );
    bm->lim_ref = readFCValue ( bm->ecotest, infile, proportion_check, "lim_ref" );
    bm->forage_refA = readFCValue ( bm->ecotest, infile, proportion_check, "forage_refA" );
    bm->forage_refB = readFCValue ( bm->ecotest, infile, proportion_check, "forage_refB" );
    bm->forage_refC = readFCValue ( bm->ecotest, infile, proportion_check, "forage_refC" );
    bm->forage_refD = readFCValue ( bm->ecotest, infile, proportion_check, "forage_refD" );
    bm->forage_lim_ref = readFCValue ( bm->ecotest, infile, proportion_check, "forage_lim_ref" );
    counter = bm->K_num_fished_sp;
    readkeyprm_darray_checked ( infile, binary_check, whichref, &whichrefi, &counter, bm->K_num_fished_sp );

    bm->TAC_multiyr = readFCValue ( bm->ecotest, infile, no_checking, "TAC_multiyr" );
    bm->critCPUE = readFCValue ( bm->ecotest, infile, no_checking, "critCPUE" );
    bm->TACbound = readFCValue ( bm->ecotest, infile, no_checking, "TACbound" );
    bm->prop_incTAC = readFCValue ( bm->ecotest, infile, no_checking, "prop_incTAC" );
    bm->prop_decTAC = readFCValue ( bm->ecotest, infile, no_checking, "prop_decTAC" );
    bm->RBCalpha = readFCValue ( bm->ecotest, infile, no_checking, "RBCalpha" );
    bm->TAC_crit_change = readFCValue ( bm->ecotest, infile, no_checking, "TAC_crit_change" );
    counter = bm->K_num_fished_sp;
    readkeyprm_darray_checked ( infile, no_checking, estVirginBiom, &bm->estBo, &counter, bm->K_num_fished_sp );
	readkeyprm_darray_checked ( infile, no_checking, refF_level, &FrefAi, &counter, bm->K_num_fished_sp );
	readkeyprm_darray_checked ( infile, integer_check, lever_to_use, &LeverUsei, &counter, bm->K_num_fished_sp );

    /* Harvest management assessment tire */
    bm->SP_prms[FPS_id][tier_id] = readFCValue ( bm->ecotest, infile, integer_check, "tierFPS" );
    bm->SP_prms[FPL_id][tier_id] = readFCValue ( bm->ecotest, infile, integer_check, "tierFPL" );
    bm->SP_prms[FPO_id][tier_id] = readFCValue ( bm->ecotest, infile, integer_check, "tierFPO" );
    bm->SP_prms[FVS_id][tier_id] = readFCValue ( bm->ecotest, infile, integer_check, "tierFVS" );
    bm->SP_prms[FVD_id][tier_id] = readFCValue ( bm->ecotest, infile, integer_check, "tierFVD" );
    bm->SP_prms[FVV_id][tier_id] = readFCValue ( bm->ecotest, infile, integer_check, "tierFVV" );
    bm->SP_prms[FVT_id][tier_id] = readFCValue ( bm->ecotest, infile, integer_check, "tierFVT" );
    bm->SP_prms[FVO_id][tier_id] = readFCValue ( bm->ecotest, infile, integer_check, "tierFVO" );
    bm->SP_prms[FVB_id][tier_id] = readFCValue ( bm->ecotest, infile, integer_check, "tierFVB" );
    bm->SP_prms[FMM_id][tier_id] = readFCValue ( bm->ecotest, infile, integer_check, "tierFMM" );
    bm->SP_prms[FMN_id][tier_id] = readFCValue ( bm->ecotest, infile, integer_check, "tierFMN" );
    bm->SP_prms[FBP_id][tier_id] = readFCValue ( bm->ecotest, infile, integer_check, "tierFBP" );
    bm->SP_prms[FDD_id][tier_id] = readFCValue ( bm->ecotest, infile, integer_check, "tierFDD" );
    bm->SP_prms[FDS_id][tier_id] = readFCValue ( bm->ecotest, infile, integer_check, "tierFDS" );
    bm->SP_prms[FDB_id][tier_id] = readFCValue ( bm->ecotest, infile, integer_check, "tierFDB" );
    bm->SP_prms[FDC_id][tier_id] = readFCValue ( bm->ecotest, infile, integer_check, "tierFDC" );
    bm->SP_prms[FDO_id][tier_id] = readFCValue ( bm->ecotest, infile, integer_check, "tierFDO" );
    bm->SP_prms[FDE_id][tier_id] = readFCValue ( bm->ecotest, infile, integer_check, "tierFDE" );
    bm->SP_prms[FDF_id][tier_id] = readFCValue ( bm->ecotest, infile, integer_check, "tierFDF" );
    bm->SP_prms[FDP_id][tier_id] = readFCValue ( bm->ecotest, infile, integer_check, "tierFDP" );
    bm->SP_prms[FDM_id][tier_id] = readFCValue ( bm->ecotest, infile, integer_check, "tierFDM" );
    bm->SP_prms[SHD_id][tier_id] = readFCValue ( bm->ecotest, infile, integer_check, "tierSHD" );
    bm->SP_prms[SHC_id][tier_id] = readFCValue ( bm->ecotest, infile, integer_check, "tierSHC" );
    bm->SP_prms[SHP_id][tier_id] = readFCValue ( bm->ecotest, infile, integer_check, "tierSHP" );
    bm->SP_prms[SHB_id][tier_id] = readFCValue ( bm->ecotest, infile, integer_check, "tierSHB" );
    bm->SP_prms[SHR_id][tier_id] = readFCValue ( bm->ecotest, infile, integer_check, "tierSHR" );
    bm->SP_prms[SSK_id][tier_id] = readFCValue ( bm->ecotest, infile, integer_check, "tierSSK" );
    bm->SP_prms[SB_id][tier_id] = readFCValue ( bm->ecotest, infile, integer_check, "tierSB" );
    bm->SP_prms[SP_id][tier_id] = readFCValue ( bm->ecotest, infile, integer_check, "tierSP" );
    bm->SP_prms[REP_id][tier_id] = readFCValue ( bm->ecotest, infile, integer_check, "tierREP" );
    bm->SP_prms[PIN_id][tier_id] = readFCValue ( bm->ecotest, infile, integer_check, "tierPIN" );
    bm->SP_prms[WDG_id][tier_id] = readFCValue ( bm->ecotest, infile, integer_check, "tierWDG" );
    bm->SP_prms[WHB_id][tier_id] = readFCValue ( bm->ecotest, infile, integer_check, "tierWHB" );
    bm->SP_prms[WHT_id][tier_id] = readFCValue ( bm->ecotest, infile, integer_check, "tierWHT" );
    bm->SP_prms[WHS_id][tier_id] = readFCValue ( bm->ecotest, infile, integer_check, "tierWHS" );
    bm->SP_prms[BDguild_id][tier_id] = readFCValue ( bm->ecotest, infile, integer_check, "tierBD" );
    bm->SP_prms[BFSguild_id][tier_id] = readFCValue ( bm->ecotest, infile, integer_check, "tierBFS" );
    bm->SP_prms[BFDguild_id][tier_id] = readFCValue ( bm->ecotest, infile, integer_check, "tierBFD" );
    bm->SP_prms[BFFguild_id][tier_id] = readFCValue ( bm->ecotest, infile, integer_check, "tierBFF" );
    bm->SP_prms[BGguild_id][tier_id] = readFCValue ( bm->ecotest, infile, integer_check, "tierBG" );
    bm->SP_prms[BMSguild_id][tier_id] = readFCValue ( bm->ecotest, infile, integer_check, "tierBMS" );
    bm->SP_prms[BMLguild_id][tier_id] = readFCValue ( bm->ecotest, infile, integer_check, "tierBML" );
    bm->SP_prms[BMDguild_id][tier_id] = readFCValue ( bm->ecotest, infile, integer_check, "tierBMD" );
    bm->SP_prms[CEPguild_id][tier_id] = readFCValue ( bm->ecotest, infile, integer_check, "tierCEP" );
    bm->SP_prms[PWNguild_id][tier_id] = readFCValue ( bm->ecotest, infile, integer_check, "tierPWN" );
    bm->SP_prms[MAguild_id][tier_id] = readFCValue ( bm->ecotest, infile, integer_check, "tierMA" );
    bm->SP_prms[ZLguild_id][tier_id] = readFCValue ( bm->ecotest, infile, integer_check, "tierZL" );

    /* Seasonal fishery parameters */
    readkeyprm_darray_checked ( infile, integer_check, RegSeason, &RegSeasoni, &nreg, bm->K_num_reg );

    /* Flag to indicate whether a regional quota member */
    bm->SP_prms[FPL_id][regionalSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "regionalSPFPL" );
    bm->SP_prms[FPS_id][regionalSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "regionalSPFPS" );
    bm->SP_prms[FPO_id][regionalSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "regionalSPFPO" );
    bm->SP_prms[FVD_id][regionalSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "regionalSPFVD" );
    bm->SP_prms[FVV_id][regionalSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "regionalSPFVV" );
    bm->SP_prms[FVS_id][regionalSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "regionalSPFVS" );
    bm->SP_prms[FVT_id][regionalSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "regionalSPFVT" );
    bm->SP_prms[FVO_id][regionalSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "regionalSPFVO" );
    bm->SP_prms[FVB_id][regionalSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "regionalSPFVB" );
    bm->SP_prms[FMM_id][regionalSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "regionalSPFMM" );
    bm->SP_prms[FMN_id][regionalSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "regionalSPFMN" );
    bm->SP_prms[FBP_id][regionalSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "regionalSPFBP" );
    bm->SP_prms[FDD_id][regionalSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "regionalSPFDD" );
    bm->SP_prms[FDS_id][regionalSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "regionalSPFDS" );
    bm->SP_prms[FDB_id][regionalSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "regionalSPFDB" );
    bm->SP_prms[FDC_id][regionalSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "regionalSPFDC" );
    bm->SP_prms[FDO_id][regionalSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "regionalSPFDO" );
    bm->SP_prms[FDE_id][regionalSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "regionalSPFDE" );
    bm->SP_prms[FDF_id][regionalSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "regionalSPFDF" );
    bm->SP_prms[FDP_id][regionalSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "regionalSPFDP" );
    bm->SP_prms[FDM_id][regionalSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "regionalSPFDM" );
    bm->SP_prms[SHB_id][regionalSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "regionalSPSHB" );
    bm->SP_prms[SHD_id][regionalSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "regionalSPSHD" );
    bm->SP_prms[SHC_id][regionalSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "regionalSPSHC" );
    bm->SP_prms[SHP_id][regionalSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "regionalSPSHP" );
    bm->SP_prms[SHR_id][regionalSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "regionalSPSHR" );
    bm->SP_prms[SSK_id][regionalSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "regionalSPSSK" );
    bm->SP_prms[SB_id][regionalSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "regionalSPSB" );
    bm->SP_prms[SP_id][regionalSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "regionalSPSP" );
    bm->SP_prms[REP_id][regionalSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "regionalSPREP" );
    bm->SP_prms[WDG_id][regionalSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "regionalSPWDG" );
    bm->SP_prms[PIN_id][regionalSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "regionalSPPIN" );
    bm->SP_prms[WHB_id][regionalSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "regionalSPWHB" );
    bm->SP_prms[WHS_id][regionalSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "regionalSPWHS" );
    bm->SP_prms[WHT_id][regionalSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "regionalSPWHT" );
    bm->SP_prms[ZLguild_id][regionalSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "regionalSPZL" );
    bm->SP_prms[BFSguild_id][regionalSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "regionalSPBFS" );
    bm->SP_prms[BFDguild_id][regionalSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "regionalSPBFD" );
    bm->SP_prms[BFFguild_id][regionalSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "regionalSPBFF" );
    bm->SP_prms[BGguild_id][regionalSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "regionalSPBG" );
    bm->SP_prms[BMSguild_id][regionalSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "regionalSPBMS" );
    bm->SP_prms[BMDguild_id][regionalSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "regionalSPBMD" );
    bm->SP_prms[BMLguild_id][regionalSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "regionalSPBML" );
    bm->SP_prms[CEPguild_id][regionalSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "regionalSPCEP" );
    bm->SP_prms[PWNguild_id][regionalSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "regionalSPPWN" );

    bm->manage_reg = ( int ) ( readFCValue ( bm->ecotest, infile, binary_check, "manage_reg" ) );

    /* Flag to indicate whether a basket quota member */
    bm->SP_prms[FPL_id][basketSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "basketSPFPL" );
    bm->SP_prms[FPS_id][basketSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "basketSPFPS" );
    bm->SP_prms[FPO_id][basketSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "basketSPFPO" );
    bm->SP_prms[FVD_id][basketSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "basketSPFVD" );
    bm->SP_prms[FVV_id][basketSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "basketSPFVV" );
    bm->SP_prms[FVS_id][basketSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "basketSPFVS" );
    bm->SP_prms[FVT_id][basketSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "basketSPFVT" );
    bm->SP_prms[FVO_id][basketSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "basketSPFVO" );
    bm->SP_prms[FVB_id][basketSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "basketSPFVB" );
    bm->SP_prms[FMM_id][basketSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "basketSPFMM" );
    bm->SP_prms[FMN_id][basketSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "basketSPFMN" );
    bm->SP_prms[FBP_id][basketSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "basketSPFBP" );
    bm->SP_prms[FDD_id][basketSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "basketSPFDD" );
    bm->SP_prms[FDS_id][basketSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "basketSPFDS" );
    bm->SP_prms[FDB_id][basketSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "basketSPFDB" );
    bm->SP_prms[FDC_id][basketSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "basketSPFDC" );
    bm->SP_prms[FDO_id][basketSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "basketSPFDO" );
    bm->SP_prms[FDE_id][basketSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "basketSPFDE" );
    bm->SP_prms[FDF_id][basketSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "basketSPFDF" );
    bm->SP_prms[FDP_id][basketSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "basketSPFDP" );
    bm->SP_prms[FDM_id][basketSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "basketSPFDM" );
    bm->SP_prms[SHB_id][basketSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "basketSPSHB" );
    bm->SP_prms[SHD_id][basketSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "basketSPSHD" );
    bm->SP_prms[SHC_id][basketSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "basketSPSHC" );
    bm->SP_prms[SHP_id][basketSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "basketSPSHP" );
    bm->SP_prms[SHR_id][basketSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "basketSPSHR" );
    bm->SP_prms[SSK_id][basketSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "basketSPSSK" );
    bm->SP_prms[SB_id][basketSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "basketSPSB" );
    bm->SP_prms[SP_id][basketSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "basketSPSP" );
    bm->SP_prms[REP_id][basketSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "basketSPREP" );
    bm->SP_prms[WDG_id][basketSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "basketSPWDG" );
    bm->SP_prms[PIN_id][basketSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "basketSPPIN" );
    bm->SP_prms[WHB_id][basketSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "basketSPWHB" );
    bm->SP_prms[WHS_id][basketSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "basketSPWHS" );
    bm->SP_prms[WHT_id][basketSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "basketSPWHT" );
    bm->SP_prms[ZLguild_id][basketSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "basketSPZL" );
    bm->SP_prms[BFSguild_id][basketSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "basketSPBFS" );
    bm->SP_prms[BFDguild_id][basketSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "basketSPBFD" );
    bm->SP_prms[BFFguild_id][basketSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "basketSPBFF" );
    bm->SP_prms[BGguild_id][basketSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "basketSPBG" );
    bm->SP_prms[BMSguild_id][basketSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "basketSPBMS" );
    bm->SP_prms[BMDguild_id][basketSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "basketSPBMD" );
    bm->SP_prms[BMLguild_id][basketSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "basketSPBML" );
    bm->SP_prms[CEPguild_id][basketSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "basketSPCEP" );
    bm->SP_prms[PWNguild_id][basketSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "basketSPPWN" );

    /* Basket quotas - FIX these may need to be SP_FISHERYprms not SP_prms */
    bm->SP_prms[FPL_id][basket_size_id] = readFCValue ( bm->ecotest, infile, integer_check, "basket_sizeFPL" );
    bm->SP_prms[FPS_id][basket_size_id] = readFCValue ( bm->ecotest, infile, integer_check, "basket_sizeFPS" );
    bm->SP_prms[FPO_id][basket_size_id] = readFCValue ( bm->ecotest, infile, integer_check, "basket_sizeFPO" );
    bm->SP_prms[FVV_id][basket_size_id] = readFCValue ( bm->ecotest, infile, integer_check, "basket_sizeFVV" );
    bm->SP_prms[FVS_id][basket_size_id] = readFCValue ( bm->ecotest, infile, integer_check, "basket_sizeFVS" );
    bm->SP_prms[FVT_id][basket_size_id] = readFCValue ( bm->ecotest, infile, integer_check, "basket_sizeFVT" );
    bm->SP_prms[FVO_id][basket_size_id] = readFCValue ( bm->ecotest, infile, integer_check, "basket_sizeFVO" );
    bm->SP_prms[FVB_id][basket_size_id] = readFCValue ( bm->ecotest, infile, integer_check, "basket_sizeFVB" );
    bm->SP_prms[FMM_id][basket_size_id] = readFCValue ( bm->ecotest, infile, integer_check, "basket_sizeFMM" );
    bm->SP_prms[FMN_id][basket_size_id] = readFCValue ( bm->ecotest, infile, integer_check, "basket_sizeFMN" );
    bm->SP_prms[FBP_id][basket_size_id] = readFCValue ( bm->ecotest, infile, integer_check, "basket_sizeFBP" );
    bm->SP_prms[FDD_id][basket_size_id] = readFCValue ( bm->ecotest, infile, integer_check, "basket_sizeFDD" );
    bm->SP_prms[FDS_id][basket_size_id] = readFCValue ( bm->ecotest, infile, integer_check, "basket_sizeFDS" );
    bm->SP_prms[FDB_id][basket_size_id] = readFCValue ( bm->ecotest, infile, integer_check, "basket_sizeFDB" );
    bm->SP_prms[FDC_id][basket_size_id] = readFCValue ( bm->ecotest, infile, integer_check, "basket_sizeFDC" );
    bm->SP_prms[FDO_id][basket_size_id] = readFCValue ( bm->ecotest, infile, integer_check, "basket_sizeFDO" );
    bm->SP_prms[FDE_id][basket_size_id] = readFCValue ( bm->ecotest, infile, integer_check, "basket_sizeFDE" );
    bm->SP_prms[FDF_id][basket_size_id] = readFCValue ( bm->ecotest, infile, integer_check, "basket_sizeFDF" );
    bm->SP_prms[FDP_id][basket_size_id] = readFCValue ( bm->ecotest, infile, integer_check, "basket_sizeFDP" );
    bm->SP_prms[FDM_id][basket_size_id] = readFCValue ( bm->ecotest, infile, integer_check, "basket_sizeFDM" );
    bm->SP_prms[SHD_id][basket_size_id] = readFCValue ( bm->ecotest, infile, integer_check, "basket_sizeSHD" );
    bm->SP_prms[SHC_id][basket_size_id] = readFCValue ( bm->ecotest, infile, integer_check, "basket_sizeSHC" );
    bm->SP_prms[SHB_id][basket_size_id] = readFCValue ( bm->ecotest, infile, integer_check, "basket_sizeSHB" );
    bm->SP_prms[SHP_id][basket_size_id] = readFCValue ( bm->ecotest, infile, integer_check, "basket_sizeSHP" );
    bm->SP_prms[SHR_id][basket_size_id] = readFCValue ( bm->ecotest, infile, integer_check, "basket_sizeSHR" );
    bm->SP_prms[SSK_id][basket_size_id] = readFCValue ( bm->ecotest, infile, integer_check, "basket_sizeSSK" );
    bm->SP_prms[SB_id][basket_size_id] = readFCValue ( bm->ecotest, infile, integer_check, "basket_sizeSB" );
    bm->SP_prms[SP_id][basket_size_id] = readFCValue ( bm->ecotest, infile, integer_check, "basket_sizeSP" );
    bm->SP_prms[REP_id][basket_size_id] = readFCValue ( bm->ecotest, infile, integer_check, "basket_sizeREP" );
    bm->SP_prms[WDG_id][basket_size_id] = readFCValue ( bm->ecotest, infile, integer_check, "basket_sizeWDG" );
    bm->SP_prms[PIN_id][basket_size_id] = readFCValue ( bm->ecotest, infile, integer_check, "basket_sizePIN" );
    bm->SP_prms[WHB_id][basket_size_id] = readFCValue ( bm->ecotest, infile, integer_check, "basket_sizeWHB" );
    bm->SP_prms[WHS_id][basket_size_id] = readFCValue ( bm->ecotest, infile, integer_check, "basket_sizeWHS" );
    bm->SP_prms[WHT_id][basket_size_id] = readFCValue ( bm->ecotest, infile, integer_check, "basket_sizeWHT" );
    bm->SP_prms[ZLguild_id][basket_size_id] = readFCValue ( bm->ecotest, infile, integer_check, "basket_sizeZL" );
    bm->SP_prms[BFSguild_id][basket_size_id] = readFCValue ( bm->ecotest, infile, integer_check, "basket_sizeBFS" );
    bm->SP_prms[BFDguild_id][basket_size_id] = readFCValue ( bm->ecotest, infile, integer_check, "basket_sizeBFD" );
    bm->SP_prms[BFFguild_id][basket_size_id] = readFCValue ( bm->ecotest, infile, integer_check, "basket_sizeBFF" );
    bm->SP_prms[BGguild_id][basket_size_id] = readFCValue ( bm->ecotest, infile, integer_check, "basket_sizeBG" );
    bm->SP_prms[BMSguild_id][basket_size_id] = readFCValue ( bm->ecotest, infile, integer_check, "basket_sizeBMS" );
    bm->SP_prms[BMDguild_id][basket_size_id] = readFCValue ( bm->ecotest, infile, integer_check, "basket_sizeBMD" );
    bm->SP_prms[BMLguild_id][basket_size_id] = readFCValue ( bm->ecotest, infile, integer_check, "basket_sizeBML" );
    bm->SP_prms[CEPguild_id][basket_size_id] = readFCValue ( bm->ecotest, infile, integer_check, "basket_sizeCEP" );
    bm->SP_prms[PWNguild_id][basket_size_id] = readFCValue ( bm->ecotest, infile, integer_check, "basket_sizePWN" );
    bm->SP_prms[BDguild_id][basket_size_id] = readFCValue ( bm->ecotest, infile, integer_check, "basket_sizeBD" );
    bm->SP_prms[MAguild_id][basket_size_id] = readFCValue ( bm->ecotest, infile, integer_check, "basket_sizeMA" );

    bm->K_num_basket = 1;
    for ( i=0; i<bm->K_num_impacted_sp; i++ )
    {

        if ( bm->SP_prms[i][basket_size_id] > bm->K_num_basket )
            bm->K_num_basket = ( int ) ( bm->SP_prms[i][basket_size_id] );
    }

    bm->SP_prms[FPL_id][coType_id] = readFCValue ( bm->ecotest, infile, integer_check, "coType_FPL" );
    bm->SP_prms[FPS_id][coType_id] = readFCValue ( bm->ecotest, infile, integer_check, "coType_FPS" );
    bm->SP_prms[FPO_id][coType_id] = readFCValue ( bm->ecotest, infile, integer_check, "coType_FPO" );
    bm->SP_prms[FVV_id][coType_id] = readFCValue ( bm->ecotest, infile, integer_check, "coType_FVV" );
    bm->SP_prms[FVS_id][coType_id] = readFCValue ( bm->ecotest, infile, integer_check, "coType_FVS" );
    bm->SP_prms[FVT_id][coType_id] = readFCValue ( bm->ecotest, infile, integer_check, "coType_FVT" );
    bm->SP_prms[FVO_id][coType_id] = readFCValue ( bm->ecotest, infile, integer_check, "coType_FVO" );
    bm->SP_prms[FVB_id][coType_id] = readFCValue ( bm->ecotest, infile, integer_check, "coType_FVB" );
    bm->SP_prms[FMM_id][coType_id] = readFCValue ( bm->ecotest, infile, integer_check, "coType_FMM" );
    bm->SP_prms[FMN_id][coType_id] = readFCValue ( bm->ecotest, infile, integer_check, "coType_FMN" );
    bm->SP_prms[FBP_id][coType_id] = readFCValue ( bm->ecotest, infile, integer_check, "coType_FBP" );
    bm->SP_prms[FDD_id][coType_id] = readFCValue ( bm->ecotest, infile, integer_check, "coType_FDD" );
    bm->SP_prms[FDS_id][coType_id] = readFCValue ( bm->ecotest, infile, integer_check, "coType_FDS" );
    bm->SP_prms[FDB_id][coType_id] = readFCValue ( bm->ecotest, infile, integer_check, "coType_FDB" );
    bm->SP_prms[FDC_id][coType_id] = readFCValue ( bm->ecotest, infile, integer_check, "coType_FDC" );
    bm->SP_prms[FDO_id][coType_id] = readFCValue ( bm->ecotest, infile, integer_check, "coType_FDO" );
    bm->SP_prms[FDE_id][coType_id] = readFCValue ( bm->ecotest, infile, integer_check, "coType_FDE" );
    bm->SP_prms[FDF_id][coType_id] = readFCValue ( bm->ecotest, infile, integer_check, "coType_FDF" );
    bm->SP_prms[FDP_id][coType_id] = readFCValue ( bm->ecotest, infile, integer_check, "coType_FDP" );
    bm->SP_prms[FDM_id][coType_id] = readFCValue ( bm->ecotest, infile, integer_check, "coType_FDM" );
    bm->SP_prms[SHD_id][coType_id] = readFCValue ( bm->ecotest, infile, integer_check, "coType_SHD" );
    bm->SP_prms[SHC_id][coType_id] = readFCValue ( bm->ecotest, infile, integer_check, "coType_SHC" );
    bm->SP_prms[SHB_id][coType_id] = readFCValue ( bm->ecotest, infile, integer_check, "coType_SHB" );
    bm->SP_prms[SHP_id][coType_id] = readFCValue ( bm->ecotest, infile, integer_check, "coType_SHP" );
    bm->SP_prms[SHR_id][coType_id] = readFCValue ( bm->ecotest, infile, integer_check, "coType_SHR" );
    bm->SP_prms[SSK_id][coType_id] = readFCValue ( bm->ecotest, infile, integer_check, "coType_SSK" );
    bm->SP_prms[SB_id][coType_id] = readFCValue ( bm->ecotest, infile, integer_check, "coType_SB" );
    bm->SP_prms[SP_id][coType_id] = readFCValue ( bm->ecotest, infile, integer_check, "coType_SP" );
    bm->SP_prms[REP_id][coType_id] = readFCValue ( bm->ecotest, infile, integer_check, "coType_REP" );
    bm->SP_prms[WDG_id][coType_id] = readFCValue ( bm->ecotest, infile, integer_check, "coType_WDG" );
    bm->SP_prms[PIN_id][coType_id] = readFCValue ( bm->ecotest, infile, integer_check, "coType_PIN" );
    bm->SP_prms[WHB_id][coType_id] = readFCValue ( bm->ecotest, infile, integer_check, "coType_WHB" );
    bm->SP_prms[WHS_id][coType_id] = readFCValue ( bm->ecotest, infile, integer_check, "coType_WHS" );
    bm->SP_prms[WHT_id][coType_id] = readFCValue ( bm->ecotest, infile, integer_check, "coType_WHT" );
    bm->SP_prms[ZLguild_id][coType_id] = readFCValue ( bm->ecotest, infile, integer_check, "coType_ZL" );
    bm->SP_prms[BFSguild_id][coType_id] = readFCValue ( bm->ecotest, infile, integer_check, "coType_BFS" );
    bm->SP_prms[BFDguild_id][coType_id] = readFCValue ( bm->ecotest, infile, integer_check, "coType_BFD" );
    bm->SP_prms[BFFguild_id][coType_id] = readFCValue ( bm->ecotest, infile, integer_check, "coType_BFF" );
    bm->SP_prms[BGguild_id][coType_id] = readFCValue ( bm->ecotest, infile, integer_check, "coType_BG" );
    bm->SP_prms[BMSguild_id][coType_id] = readFCValue ( bm->ecotest, infile, integer_check, "coType_BMS" );
    bm->SP_prms[BMDguild_id][coType_id] = readFCValue ( bm->ecotest, infile, integer_check, "coType_BMD" );
    bm->SP_prms[BMLguild_id][coType_id] = readFCValue ( bm->ecotest, infile, integer_check, "coType_BML" );
    bm->SP_prms[CEPguild_id][coType_id] = readFCValue ( bm->ecotest, infile, integer_check, "coType_CEP" );
    bm->SP_prms[PWNguild_id][coType_id] = readFCValue ( bm->ecotest, infile, integer_check, "coType_PWN" );
    bm->SP_prms[BDguild_id][coType_id] = readFCValue ( bm->ecotest, infile, integer_check, "coType_BD" );
    bm->SP_prms[MAguild_id][coType_id] = readFCValue ( bm->ecotest, infile, integer_check, "coType_MA" );

    /* Multi-year TAC - time (in years between resets) */
    bm->bulkTAC = readFCValue ( bm->ecotest, infile, integer_check, "bulkTAC" );

    bm->SP_prms[FPL_id][tac_resetperiod_id] = readFCValue ( bm->ecotest, infile, integer_check, "tac_resetperiodFPL" );
    bm->SP_prms[FPS_id][tac_resetperiod_id] = readFCValue ( bm->ecotest, infile, integer_check, "tac_resetperiodFPS" );
    bm->SP_prms[FPO_id][tac_resetperiod_id] = readFCValue ( bm->ecotest, infile, integer_check, "tac_resetperiodFPO" );
    bm->SP_prms[FVV_id][tac_resetperiod_id] = readFCValue ( bm->ecotest, infile, integer_check, "tac_resetperiodFVV" );
    bm->SP_prms[FVS_id][tac_resetperiod_id] = readFCValue ( bm->ecotest, infile, integer_check, "tac_resetperiodFVS" );
    bm->SP_prms[FVT_id][tac_resetperiod_id] = readFCValue ( bm->ecotest, infile, integer_check, "tac_resetperiodFVT" );
    bm->SP_prms[FVO_id][tac_resetperiod_id] = readFCValue ( bm->ecotest, infile, integer_check, "tac_resetperiodFVO" );
    bm->SP_prms[FVB_id][tac_resetperiod_id] = readFCValue ( bm->ecotest, infile, integer_check, "tac_resetperiodFVB" );
    bm->SP_prms[FMM_id][tac_resetperiod_id] = readFCValue ( bm->ecotest, infile, integer_check, "tac_resetperiodFMM" );
    bm->SP_prms[FMN_id][tac_resetperiod_id] = readFCValue ( bm->ecotest, infile, integer_check, "tac_resetperiodFMN" );
    bm->SP_prms[FBP_id][tac_resetperiod_id] = readFCValue ( bm->ecotest, infile, integer_check, "tac_resetperiodFBP" );
    bm->SP_prms[FDD_id][tac_resetperiod_id] = readFCValue ( bm->ecotest, infile, integer_check, "tac_resetperiodFDD" );
    bm->SP_prms[FDS_id][tac_resetperiod_id] = readFCValue ( bm->ecotest, infile, integer_check, "tac_resetperiodFDS" );
    bm->SP_prms[FDB_id][tac_resetperiod_id] = readFCValue ( bm->ecotest, infile, integer_check, "tac_resetperiodFDB" );
    bm->SP_prms[FDC_id][tac_resetperiod_id] = readFCValue ( bm->ecotest, infile, integer_check, "tac_resetperiodFDC" );
    bm->SP_prms[FDO_id][tac_resetperiod_id] = readFCValue ( bm->ecotest, infile, integer_check, "tac_resetperiodFDO" );
    bm->SP_prms[FDE_id][tac_resetperiod_id] = readFCValue ( bm->ecotest, infile, integer_check, "tac_resetperiodFDE" );
    bm->SP_prms[FDF_id][tac_resetperiod_id] = readFCValue ( bm->ecotest, infile, integer_check, "tac_resetperiodFDF" );
    bm->SP_prms[FDP_id][tac_resetperiod_id] = readFCValue ( bm->ecotest, infile, integer_check, "tac_resetperiodFDP" );
    bm->SP_prms[FDM_id][tac_resetperiod_id] = readFCValue ( bm->ecotest, infile, integer_check, "tac_resetperiodFDM" );
    bm->SP_prms[SHD_id][tac_resetperiod_id] = readFCValue ( bm->ecotest, infile, integer_check, "tac_resetperiodSHD" );
    bm->SP_prms[SHC_id][tac_resetperiod_id] = readFCValue ( bm->ecotest, infile, integer_check, "tac_resetperiodSHC" );
    bm->SP_prms[SHB_id][tac_resetperiod_id] = readFCValue ( bm->ecotest, infile, integer_check, "tac_resetperiodSHB" );
    bm->SP_prms[SHP_id][tac_resetperiod_id] = readFCValue ( bm->ecotest, infile, integer_check, "tac_resetperiodSHP" );
    bm->SP_prms[SHR_id][tac_resetperiod_id] = readFCValue ( bm->ecotest, infile, integer_check, "tac_resetperiodSHR" );
    bm->SP_prms[SSK_id][tac_resetperiod_id] = readFCValue ( bm->ecotest, infile, integer_check, "tac_resetperiodSSK" );
    bm->SP_prms[SB_id][tac_resetperiod_id] = readFCValue ( bm->ecotest, infile, integer_check, "tac_resetperiodSB" );
    bm->SP_prms[SP_id][tac_resetperiod_id] = readFCValue ( bm->ecotest, infile, integer_check, "tac_resetperiodSP" );
    bm->SP_prms[REP_id][tac_resetperiod_id] = readFCValue ( bm->ecotest, infile, integer_check, "tac_resetperiodREP" );
    bm->SP_prms[WDG_id][tac_resetperiod_id] = readFCValue ( bm->ecotest, infile, integer_check, "tac_resetperiodWDG" );
    bm->SP_prms[PIN_id][tac_resetperiod_id] = readFCValue ( bm->ecotest, infile, integer_check, "tac_resetperiodPIN" );
    bm->SP_prms[WHB_id][tac_resetperiod_id] = readFCValue ( bm->ecotest, infile, integer_check, "tac_resetperiodWHB" );
    bm->SP_prms[WHS_id][tac_resetperiod_id] = readFCValue ( bm->ecotest, infile, integer_check, "tac_resetperiodWHS" );
    bm->SP_prms[WHT_id][tac_resetperiod_id] = readFCValue ( bm->ecotest, infile, integer_check, "tac_resetperiodWHT" );
    bm->SP_prms[ZLguild_id][tac_resetperiod_id] = readFCValue ( bm->ecotest, infile, integer_check, "tac_resetperiodZL" );
    bm->SP_prms[BFSguild_id][tac_resetperiod_id] = readFCValue ( bm->ecotest, infile, integer_check, "tac_resetperiodBFS" );
    bm->SP_prms[BFDguild_id][tac_resetperiod_id] = readFCValue ( bm->ecotest, infile, integer_check, "tac_resetperiodBFD" );
    bm->SP_prms[BFFguild_id][tac_resetperiod_id] = readFCValue ( bm->ecotest, infile, integer_check, "tac_resetperiodBFF" );
    bm->SP_prms[BGguild_id][tac_resetperiod_id] = readFCValue ( bm->ecotest, infile, integer_check, "tac_resetperiodBG" );
    bm->SP_prms[BMSguild_id][tac_resetperiod_id] = readFCValue ( bm->ecotest, infile, integer_check, "tac_resetperiodBMS" );
    bm->SP_prms[BMDguild_id][tac_resetperiod_id] = readFCValue ( bm->ecotest, infile, integer_check, "tac_resetperiodBMD" );
    bm->SP_prms[BMLguild_id][tac_resetperiod_id] = readFCValue ( bm->ecotest, infile, integer_check, "tac_resetperiodBML" );
    bm->SP_prms[CEPguild_id][tac_resetperiod_id] = readFCValue ( bm->ecotest, infile, integer_check, "tac_resetperiodCEP" );
    bm->SP_prms[PWNguild_id][tac_resetperiod_id] = readFCValue ( bm->ecotest, infile, integer_check, "tac_resetperiodPWN" );
    bm->SP_prms[BDguild_id][tac_resetperiod_id] = readFCValue ( bm->ecotest, infile, integer_check, "tac_resetperiodBD" );
    bm->SP_prms[MAguild_id][tac_resetperiod_id] = readFCValue ( bm->ecotest, infile, integer_check, "tac_resetperiodMA" );

    
    for(sp = 0; sp<bm->K_num_impacted_sp; sp++){
    	// So have a minimum of 1.0 year so when do rescaling for
    	// quota period in Make_Mgmt_Decisions() don't accidently reset to zero;
    	if(bm->SP_prms[sp][tac_resetperiod_id] < 1.0)
    		bm->SP_prms[sp][tac_resetperiod_id] = 1.0;
    	bm->SP_prms[sp][tac_resetcount_id] = 1.0; // So will go off in the first year if annual quotas
    	if(bm->SP_prms[sp][tac_resetperiod_id] > 1.0){
    		bulk_possible = 1;
    	}
    }
    if(!bulk_possible)
    	bm->bulkTAC = 0;

    /* Identification of species of concern */
    counter = bm->K_num_impacted_sp;
    readkeyprm_darray_checked ( infile, binary_check, SP_Concern, &SP_of_Concernini, &counter, bm->K_num_impacted_sp );

    /* Spatial management */
    printf ( "****" );
    fflush ( stdout );

    bm->reinit_pop_day = readFCValue ( bm->ecotest, infile, no_checking, "reinit_pop_day" );

    /* Fishing coverage changes */
    /* Changes in human population size for each port */
    counter = bm->K_num_ports;
    //readkeyprm_darray_checked ( infile, no_checking, ports_popchange, &ports_popchangei, &counter, bm->K_num_ports );
   // readkeyprm_darray_checked ( infile, integer_check, ports_popnumchange, &ports_popnumchangei, &counter, bm->K_num_ports );

    printf ( "****" );
    fflush ( stdout );

    /* Performance Measure coefficients */
    bm->enforce_coefft = readFCValue ( bm->ecotest, infile, no_checking, "enforce_coefft" );
    bm->habcoefft = readFCValue ( bm->ecotest, infile, no_checking, "habcoefft" );
    bm->tepcoefft = readFCValue ( bm->ecotest, infile, no_checking, "tepcoefft" );
    bm->sharkcoefft = readFCValue ( bm->ecotest, infile, no_checking, "sharkcoefft" );

	/* Load fisheries specific effort penalties */
	for(fisheryIndex = 0; fisheryIndex < bm->K_num_fisheries; fisheryIndex++)
	{
		double *values = 0;
		sprintf(str, "EffortPenalty%s", getFisheryName(bm, fisheryIndex));
		readkeyprm_darray_checked(infile, no_checking, str, &values, &ncells, bm->nbox);

		printf("str = %s\n", str);
		for(b=0; b<bm->nbox; b++){
			bm->EffortPenalty[b][fisheryIndex] = values[b];
		}
		free(values);
	}



    printf ( "****** done \n" );

    for ( nf=0; nf<bm->K_num_fisheries; nf++ ){
        change2oneQ = 0;
        change2oneF = 0;
        change2oneD = 0;

        /* Don't do the loop unless check is necessary */
        if ( bm->flagchangep && bm->flagchangeF && bm->flagchangediscard )
            break;

        if ( !bm->flagchangeq ){
            for ( index = 0; index < bm->K_num_tot_sp; index++ ){
                if ( bm->SP_FISHERYprms[index][nf][flagQchange_id] )
                    change2oneQ = 1;
            }
            if ( change2oneQ ){
                warn ( "As flagQchange > 0 for %s then setting general flagchangeq = 1\n", bm->fisheryNAME[nf] );
                bm->flagchangeq = 1;
                break;
            }
        }

        /* Forced F changes */
        if ( !bm->flagchangeF ){
            for ( index = 0; index < bm->K_num_tot_sp; index++ ){
                if ( bm->SP_FISHERYprms[index][nf][flagFchange_id] )
                    change2oneF = 1;
            }

            if ( change2oneF ){
                warn ( "As flagFchange > 0 for %s then setting general flagchangeF = 1\n", bm->fisheryNAME[nf] );
                bm->flagchangeF = 1;
                break;
            }
        }

        /* Check discard changes */
        if ( !bm->flagchangediscard ){
            for ( index = 0; index < bm->K_num_tot_sp; index++ ){
                if ( bm->SP_FISHERYprms[index][nf][flagchangeDISCRD_id] )
                    change2oneD = 1;
            }

            if ( change2oneD ){
                warn ( "As flagchangeDISCRD > 0 for %s then setting general flagchangediscard = 1\n", bm->fisheryNAME[nf] );
                bm->flagchangediscard = 1;
                break;
            }
        }
    }

    /* Read-in and populate MPA changes matrix, including changes in zoning for each box per fishery */
    printf ( "Loading MPA lists\n" );

    Setup_MPA_Lists ( bm, infile, llogfp );

    fclose ( infile );
    return TRUE;
}


/********************************************************************************
 Free fishery arrays
*/
void freeFishery ( MSEBoxModel *bm )
{
	i_free1d ( bm->SPtoGUILD );
    i_free1d ( bm->GUILDtoSP );
    d_free2d(bm->TripCatch);
    c_free2d(fisheryPrmStrings);
    i_free1d ( bm->reg_season );


    if ( !bm->flag_fisheries_on )
    {
        /* If not using fishing don't bother with any of these arrays */

    	/* Free the management module */
    	freeManageStruct(bm);

        return;
    }

    printf ( "Freeing fishery specific arrays\n" );

    i_free2d ( BoxKeyMap );
    i_free1d ( MPAKeyMap );
    d_free3d (CAPchange);
    i_free2d ( catchind );
    d_free2d ( CatchSum );
    d_free1d ( DistPeak );
	d_free4d ( DISCRDchange );
    d_free4d ( mFCchange );
    d_free2d ( effort_scale );
    d_free3d ( Effort_vdistrib );
    d_free3d ( EFFORTchange );
    i_free1d ( flagdropeffort );
    d_free2d ( FC_hdistrib );
    d_free2d ( gear_conflict );
    d_free2d ( k_cover );
    d_free2d ( mEff );
    d_free1d ( oldFishEndDay );
    d_free2d ( OldCatchSum );
    d_free3d ( p_fishi );
    d_free4d ( p_fish_origi );
    d_free3d ( Pchange );
    d_free1d ( prev_mult );
    d_free4d ( Qchange );
    d_free1d ( scale_effort );
    d_free2d ( SEASONAL );
    d_free3d ( SELchange );
    d_free3d ( selectivity );
    d_free3d ( SWEPTchange );
    d_free4d ( TACchange );
    i_free1d ( checkedbox );


    d_free2d ( FC_case );

    /** Free the fisheries time series memory */
    tsFisheryTSFree(bm->tsResid, bm->ntsResid);

    /* Free the management module */
    freeManageStruct(bm);
    return;
}

/**
 *	This function sets a raneg of values. These can't be set until after the
 *	bm->SP_FISHERYprms values have been loaded.
 *
 */

void postLoadFISHERYParams ( MSEBoxModel *bm, int guild, int i )
{
    int bim;

    if ( bm->SP_FISHERYprms[guild][i][p_escape_id] > 1 )
        warn ( "initBiology: p_escape is > 1 (it's %e) for species or group with id number %d\n", bm->SP_FISHERYprms[guild][i][p_escape_id], bm->spNAME[guild] );

    if (
        guild != ZGcat_id  && guild != BCcat_id  &&
        guild != SGcat_id  && guild != MBcat_id
    )
    {
        bm->TACamt[guild][i][now_id] = bm->SP_FISHERYprms[guild][i][TAC_id];

		if(bm->SP_FISHERYprms[guild][i][TAC_id] < no_quota){
	        for ( bim=0; bim<6; bim++ )
		        bm->BiTACamt[bim][guild][i][now_id] = bm->BiTAC_sp[bim][totalreg_id][guild][old_id] * bm->TACamt[guild][i][now_id];
		} else {
	        for ( bim=0; bim<6; bim++ )
		        bm->BiTACamt[bim][guild][i][now_id] = no_quota;
		}
    }
    else
    {
        bm->SP_FISHERYprms[guild][i][TAC_id] = MAXDOUBLE;
        bm->TACamt[guild][i][now_id] = no_quota;
    }

    bm->SP_FISHERYprms[guild][i][catch_allowed] = bm->SP_FISHERYprms[guild][i][TAC_id];
    bm->SP_FISHERYprms[guild][i][mFC_scale_id] = 1.0;

    if ( bm->SP_FISHERYprms[guild][i][TAC_id] < no_quota )
        bm->SP_FISHERYprms[guild][i][flagquota_id] = 1;

    if ( bm->FISHERYprms[i][flagmanage_id] < 2 )
        bm->SP_FISHERYprms[guild][i][catch_allowed] = no_quota;

    if (
        guild != ZGguild_id  && guild != BCguild_id  &&
        guild != SGguild_id  && guild != MBguild_id
    )
    {
        if ( bm->SP_FISHERYprms[guild][i][catch_allowed] > bm->SP_FISHERYprms[guild][i][trip_lim_id] )
            bm->SP_FISHERYprms[guild][i][catch_allowed] = bm->SP_FISHERYprms[guild][i][trip_lim_id];
    }

}

/**
 *	Find the maximum bm->FISHERYprms value for the given parameter.
 *	The value returned will be the maximum of 1 and the max value + 1.
 *
 */
int getMaxFISHERYParmValue ( MSEBoxModel *bm, int paramIndex )
{
    int i;
    int maxValue = 1;

    for ( i=0; i<bm->K_num_fisheries; i++ )
    {
        if ( bm->FISHERYprms[i][paramIndex] > maxValue )
            maxValue = ( int ) ( bm->FISHERYprms[i][paramIndex] + 1 );
    }
    return maxValue;

}
/**
 *	Find the maximum bm->SP_FISHERYprms value for the given parameter.
 *	The value returned will be the maximum of 1 and the max value + 1.
 *
 */
int getMaxSP_FISHERYParmValue ( MSEBoxModel *bm, int paramIndex )
{
	int maxValue, sp, i;

	maxValue = 1;
	for ( sp=0; sp<bm->K_num_tot_sp; sp++ ){
        for ( i=0; i<bm->K_num_fisheries; i++ ){
            maxValue = max ( maxValue, ( int ) bm->SP_FISHERYprms[sp][i][paramIndex] );
        }
    }
    return maxValue;
}
