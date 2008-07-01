/*********************************************************************************//**
\file
\brief C file for running the setup of mangement modelsin south east.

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

			14-04-2008 Beth Fulton
				Added Kreg check so RegionalData array doesn't overflow if lots of regions.
				Also corrected bim to bm->BiM.

				26-05-2008 Bec Gorton
				Changed all references from bm->VERTind to the tracer arrays associated with
				each functional group.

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
#include <malloc.h>
#include <sjwlib.h>
#include <attime.h>
#include <atlog.h>
#include "atmanage.h"
#include "atmanagesetup.h"
#include "hash.h"
#include "regex.h"
#include "regExUtil.h"
#include "atlantisutil.h"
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
		step1 = 0, step2 = 0, sel1 = 0, sel2 = 0, totTAC = 0, sumnz1 = 0, sumnz2 = 0, vertdistrib = 0;
	int fishery_id = 0, guild = 0, nreg = 0, flagimposecatch = 0, flagimposeeffort = 0, nid = 0,
		nummigsp = 0, sp = 0, b = 0, i = 0, flagrecruit_sp = 0, flagimposediscard = 0, need_discard = 0, nf = 0,
		nbasket = 0, count_it = 0, ij = 0, age50 = 0, age95 = 0, chrt = 0, sn = 0, rn = 0, sel_curve = 0, age_mat = 0,
		stage = 0, spid = 0, flag_sp = 0, flagspeffortmodel = 0, nimp = 0, maximp = 0, bim = 0, maxdeep = 0,
		totaldeep = 0, diffdeep = 0, layerk = 0, k = 0, in_quota = 0, Kreg = 0;
	int nfleets = bm->K_num_fisheries;
	int nfishedtacsp = bm->K_num_fishedtac_sp;
	int nimpactsp = bm->K_num_impacted_sp;
	FILE *infile;


    sec_in_tsz = bm->dt;
    first_data_done = 0;
    bm->flagimposeglobal = 0;

    printf ( "Initialise fisheries\n" );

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
        bm->TotCumCatch = AllocInit2DArrayDouble( nfleets, bm->K_num_fishedtac_sp, 0.0 );
        bm->TotCumBiCatch = AllocInit2DArrayDouble(nfleets, bm->K_num_fishedtac_sp, 0.0 );
		bm->inQuota = AllocInit2DArrayInt(bm->K_num_impacted_sp, nfleets, 0);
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


 //   /* Arrays - listed in alphabetical order for ease of access */
 //   BoxKeyMap = ( int ** ) i_alloc2d ( 2, ncells );
 //   //CAPchange = (double ***)d_alloc3d(4, CAP_max_num_changes, nfleets);
 //   catchind = AllocInit2DArrayInt( nfleets, nfishedsp, 0);
 //   CatchSum = AllocInit2DArrayDouble ( 3, nimpactsp , 0.0);
 //   checkedbox = ( int * ) i_alloc1d ( bm->nbox );


 //   //effort_scale = ( double ** ) d_alloc2d ( 4, nfleets );
 //   //Effort_vdistrib = ( double *** ) d_alloc3d ( nfleets, bm->wcnz, bm->nbox );
 //   //EFFORTchange = (double ***)d_alloc3d(4, Effort_max_num_changes, nfleets);

 //   flagdropeffort = AllocInit1DArrayInt(nfleets, 0);
 //   FC_hdistrib = AllocInit2DArrayDouble ( nfleets, ncells, 0.0 );
 //   //FFCDR = ( double *** ) d_alloc3d ( ncohorts, nfleets, nimpactsp );

 //   //gear_conflict = (double **)d_alloc2d(nfleets, nfleets);

	///* Initialise and allocate impose_classes */
 //   impose_classes = AllocInit1DArrayInt(K_num_impose_classes, 0 );
	//bm->inQuota = AllocInit2DArrayInt(bm->K_num_impacted_sp, nfleets, 0);

 //   //k_cover = (double **)d_alloc2d(ncells, nfleets);

 //   //mEff = (double **)d_alloc2d(4, nfleets);
 //   //mFCchange = (double ****)d_alloc4d(3, mFC_max_num_changes, nfleets, nimpactsp);

 //   oldFishEndDay = AllocInit1DArrayDouble( nfleets, 0.0);
 //   //origEffort_vdistrib = (double **)d_alloc2d(nfleets, bm->wcnz);

 //   p_fishi = AllocInit3DArrayDouble( nfleets, 2, nimpactsp, 0.0 );
 //   p_fish_origi = AllocInit4DArrayDouble(nfleets, 2, nimpactsp, ncells, 0.0);
 //   bm->phased_out = AllocInit2DArrayDouble( nfleets, bm->K_num_fishedtac_sp, 1.0 );
 //   //Pchange = (double ***)d_alloc3d(4, P_max_num_changes, nfleets);
 //   bm->POPchange = ( double *** ) d_alloc3d ( 3, POP_max_num_changes, nports );
 //   prev_mult = AllocInit1DArrayDouble(nfleets, 1.0);


 //   bm->reg_season = ( int * ) i_alloc1d ( bm->K_num_reg );

 //   scale_effort = AllocInit1DArrayDouble(nfleets, 0.0);
 //   SEASONAL = AllocInit2DArrayDouble(2, nfleets, 0.0 );
 //   //SELchange = (double ***)d_alloc3d(4, SEL_max_num_changes, nfleets);
 //   //selectivity = (double ***)d_alloc3d(2, nfleets, nimpactsp);
 //   SP_of_Concerni = ( int * ) i_alloc1d ( nimpactsp );
 //   SWEPTchange = AllocInit3DArrayDouble( 4, SWEPT_max_num_changes, nfleets, 0.0);

 //   TACchange = ( double **** ) d_alloc4d ( 3, TAC_max_num_changes, nfleets, nimpactsp );

 //   /* Create basket quota management arrays */
 //   bm->sp_basket = AllocInit2DArrayInt( nbasket,nimpactsp, Not_fished_id );
 //   bm->BiTACamt = AllocInit4DArrayDouble ( 6, 2, nfleets, nfishedtacsp , 0.0);
 //   //bm->BiTAC_sp = (double ****)d_alloc4d(2, bm->K_num_impacted_sp, totalreg_id+1, 6);
 //   bm->TACamt = AllocInit3DArrayDouble ( 2, nfleets, nfishedtacsp, 0.0 );
 //   bm->TAC_over = AllocInit3DArrayInt( nbasket, nfleets, nfishedtacsp, 0);
 //   bm->TripCatch = AllocInit2DArrayDouble( nfleets, bm->K_num_fishedtac_sp, 0.0 );
 //   bm->TotCumCatch = AllocInit2DArrayDouble( nfleets, bm->K_num_fishedtac_sp, 0.0 );
 //   bm->TotCumBiCatch = AllocInit2DArrayDouble( nfleets, bm->K_num_fishedtac_sp, 0.0 );

    /* Set indices of all tracers and variables */
    InitialiseFCArrays ( bm );
    getCatchIndex ( bm );
    setFisheriesIDMatches ( bm, llogfp );


    printf ( "Populate fisheries arrays\n" );

    /* Populate arrays ***********************************************************/
    /* Set vertebrate array values (i.e. populate the array with values, which are
    actual parameter values read in previously or defaults to be used if no
    parameters exist) */
    for ( b=0; b<bm->K_num_impacted_sp; b++ )
    {
        SP_of_Concerni[b] = ( int ) ( SP_of_Concernini[b] );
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
		if(bm->K_num_reg > 2)
			Kreg = 2;
		else
			Kreg = bm->K_num_reg;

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
						bm->RegionalData[sp][nreg][reg_tac_id] = bm->BiTAC_sp[bim][nreg][sp][now_id] / (bm->BiTAC_sp[bim][totalreg_id][sp][now_id] + small);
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

            /* If at MAXDOUBLE already don't rescale */
            if ( bm->SP_FISHERYprms[spid][i][TAC_id] < MAXDOUBLE )
            {
                bm->SP_FISHERYprms[spid][i][TAC_id] *= 1000.0;
                bm->TACamt[guild][i][now_id] *= 1000.0;
                for ( bim=0; bim<6; bim++ )
                {
                    bm->BiTACamt[bim][spid][i][now_id] *= 1000.0;
                }
            }

            /* Convert catch_allowed from tonnes to mg */
            if ( bm->SP_FISHERYprms[guild][i][catch_allowed] < 1000000000000.0 )
            {
                bm->SP_FISHERYprms[guild][i][catch_allowed] *= ( t_2_mg / bm->X_CN );
                /* Identify fisheries participating in quotas (catch allowed set to TAC so use catch allowed here) */
				bm->inQuota[i][guild] = 1;
		   }

            /* Find out what setting of flagimpose global should be */
            for ( nimp=0; nimp <K_num_impose_classes; nimp++ )
            {
                if ( bm->SP_FISHERYprms[guild][i][flagimposecatch_id] > 0 )
                    impose_classes[nimp] += 1;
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
            if ( bm->FISHERYtarget[i][sp] )
                count_it++;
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
        bm->reg_season[i] = RegSeason[i];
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
    else
        bm->tsCatch = NULL;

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
    else
        bm->tsDiscard = NULL;

    /* Initialise effort timeseries */
    if ( flagimposeeffort )
    {
        readFisheriesTimeSeries ( bm->forceIfname, "Effort", bm->t_units, &bm->tsEffort, &bm->ntsEffort, &bm->tsEfforttype );

        if ( bm->ntsEffort )
        {
            FisheryTimeSeries *this_ts = &bm->tsCatch[0];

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
        li_b = 1.0 / ( bm->SP_prms[sp][li_b_id] + small );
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
            w_on_a = wi / ( li_a + small );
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
                        step2 = - ( step1 * step1 ) / ( 2.0 * sel_sigma * sel_sigma + small );
                        sel = exp ( step2 );
                        break;
                    case q_lognorm_id:	/* Dynamic so selectivity based on size, lognormal */
                        sel_lsm = bm->FISHERYprms[nf][sel_lognormlsm_id];
                        sel_sigma = bm->FISHERYprms[nf][sel_lognormsigma_id];
                        sel = lognorm_distrib ( sel_lsm, sel_sigma, li );
                        break;
                    case q_gamma_id:	/* Dynamic so selectivity based on size, gamma */
                        sel_lsm = bm->FISHERYprms[nf][sel_gammalsm_id] + small;
                        sel_sigma = bm->FISHERYprms[nf][sel_gammasigma_id];
                        step1 = sel_lsm * sel_lsm + 4.0 * sel_sigma * sel_sigma;
                        step2 = ( sqrt ( step1 ) - sel_lsm ) / 2.0 + small;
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
                        step2 = - ( step1 * step1 ) / ( 2.0 * sel_sigma * sel_sigma + small );
                        sel1 = exp ( step2 );
                        sel_lsm = bm->FISHERYprms[nf][sel_bilsm2_id];
                        step1 = li - sel_lsm;
                        step2 = - ( step1 * step1 ) / ( 2.0 * sel_sigma * sel_sigma + small );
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

                //fprintf(llogfp, "For %s-%d in %s get sel = %e\n",
                //	bm->spNAME[sp], chrt, bm->fisheryNAME[nf], sel);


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


    /* Check to see what recreational fishing model is im use - important for population updating */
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

void setFisheriesIDMatches ( MSEBoxModel *bm, FILE *llogfp )
/* This populates some of the parameter and index identification arrays */
{
    /* Pair up fisheries ids and group-fishery ids in bm->Fisheries_Indices array */
    bm->Fisheries_Indices[FPL_id][FPLmidwc_id] = midwcFP_id;
    bm->Fisheries_Indices[FPL_id][FPLpseine_id] = pseineFP_id;
    bm->Fisheries_Indices[FPL_id][FPLtrawl_id] = dtrawlFBP_id;
    bm->Fisheries_Indices[FPL_id][FPLrec_id] = recfish_id;
    bm->Fisheries_Indices[FPL_id][FPLtrawl2_id] = dtrawlFDB_id;
    bm->Fisheries_Indices[FPL_id][FPLdseine_id] = dseineFDB_id;
    bm->Fisheries_Indices[FPL_id][FPLmidwc2_id] = midwcCEP_id;
    bm->Fisheries_Indices[FPL_id][FPLtrawl3_id] = dtrawlFD_id;
    bm->Fisheries_Indices[FPL_id][FPLmidwc3_id] = midwcPWN_id;
    bm->Fisheries_Indices[FPL_id][FPLjig_id] = jigCEP_id;
    bm->Fisheries_Indices[FPL_id][FPLpseine2_id] = pseineFVO_id;
    bm->Fisheries_Indices[FPL_id][FPLtrawl4_id] = dtrawlBMS_id;
    bm->Fisheries_Indices[FPL_id][FPLmidwc4_id] = midwcFD_id;
    bm->Fisheries_Indices[FPL_id][tot_target_id] = 4;
    bm->Fisheries_Indices[FPL_id][max_num_fc_id] = 13;

    bm->Fisheries_Indices[FPS_id][FPSmidwc_id] = midwcFP_id;
    bm->Fisheries_Indices[FPS_id][FPSpseine_id] = pseineFP_id;
    bm->Fisheries_Indices[FPS_id][FPStrawl_id] = dtrawlFBP_id;
    bm->Fisheries_Indices[FPS_id][FPSrec_id] = recfish_id;
    bm->Fisheries_Indices[FPS_id][FPStrawl2_id] = dtrawlBMS_id;
    bm->Fisheries_Indices[FPS_id][FPSptrawl_id] = ptrawlPWN_id;
    bm->Fisheries_Indices[FPS_id][FPSmidwc2_id] = midwcCEP_id;
    bm->Fisheries_Indices[FPS_id][FPStrawl3_id] = dtrawlFD_id;
    bm->Fisheries_Indices[FPS_id][FPSmidwc3_id] = midwcPWN_id;
    bm->Fisheries_Indices[FPS_id][FPSjig_id] = jigCEP_id;
    bm->Fisheries_Indices[FPS_id][FPStrawl4_id] = dtrawlFDB_id;
    bm->Fisheries_Indices[FPS_id][FPSmidwc4_id] = midwcFD_id;
    bm->Fisheries_Indices[FPS_id][tot_target_id] = 4;
    bm->Fisheries_Indices[FPS_id][max_num_fc_id] = 12;

    bm->Fisheries_Indices[FPO_id][FPOmidwc_id] = midwcFP_id;
    bm->Fisheries_Indices[FPO_id][FPOpseine_id] = pseineFP_id;
    bm->Fisheries_Indices[FPO_id][FPOtrawl_id] = dtrawlFBP_id;
    bm->Fisheries_Indices[FPO_id][FPOtrawl3_id] = dtrawlFD_id;
    bm->Fisheries_Indices[FPO_id][FPOtrawl4_id] = dtrawlFDB_id;
    bm->Fisheries_Indices[FPO_id][FPOdseine_id] = dseineFDB_id;
    bm->Fisheries_Indices[FPO_id][FPOpseine2_id] = pseineFVS_id;
    bm->Fisheries_Indices[FPO_id][FPOtrap_id] = trapFDE_id;
    bm->Fisheries_Indices[FPO_id][FPOdline_id] = dlineFDE_id;
    bm->Fisheries_Indices[FPO_id][FPOnet_id] = netFDE_id;
    bm->Fisheries_Indices[FPO_id][FPOrec_id] = recfish_id;
    bm->Fisheries_Indices[FPO_id][FPOtrawl2_id] = dtrawlBMS_id;
    bm->Fisheries_Indices[FPO_id][FPOptrawl_id] = ptrawlPWN_id;
    bm->Fisheries_Indices[FPO_id][FPOmidwc2_id] = midwcCEP_id;
    bm->Fisheries_Indices[FPO_id][FPOmidwc3_id] = midwcPWN_id;
    bm->Fisheries_Indices[FPO_id][FPOjig_id] = jigCEP_id;
    bm->Fisheries_Indices[FPO_id][FPOmidwc4_id] = midwcFD_id;
    bm->Fisheries_Indices[FPO_id][tot_target_id] = 11;
    bm->Fisheries_Indices[FPO_id][max_num_fc_id] = 17;

    bm->Fisheries_Indices[FVD_id][FVDtrawl_id] = dtrawlFD_id;
    bm->Fisheries_Indices[FVD_id][FVDmidwc_id] = midwcFD_id;
    bm->Fisheries_Indices[FVD_id][FVDdline_id] = dlineFD_id;
    bm->Fisheries_Indices[FVD_id][FVDtrap_id] = trapFDE_id;
    bm->Fisheries_Indices[FVD_id][FVDrec_id] = recfish_id;
    bm->Fisheries_Indices[FVD_id][FVDnet_id] = netFD_id;
    bm->Fisheries_Indices[FVD_id][FVDtrawl2_id] = dtrawlCEP_id;
    bm->Fisheries_Indices[FVD_id][FVDptrawl_id] = ptrawlPWN_id;
    bm->Fisheries_Indices[FVD_id][FVDtrawl3_id] = dtrawlFDB_id;
    bm->Fisheries_Indices[FVD_id][FVDtrawl4_id] = dtrawlFDO_id;
    bm->Fisheries_Indices[FVD_id][FVDdline2_id] = dlineFVS_id;
    bm->Fisheries_Indices[FVD_id][FVDmow_id] = mowMA_id;
    bm->Fisheries_Indices[FVD_id][FVDdline3_id] = dlineFDE_id;
    bm->Fisheries_Indices[FVD_id][tot_target_id] = 5;
    bm->Fisheries_Indices[FVD_id][max_num_fc_id] = 13;

    bm->Fisheries_Indices[FVV_id][FVVtrawl_id] = dtrawlFD_id;
    bm->Fisheries_Indices[FVV_id][FVVtrawl2_id] = dtrawlFDB_id;
    bm->Fisheries_Indices[FVV_id][FVVtrawl3_id] = dtrawlFDO_id;
    bm->Fisheries_Indices[FVV_id][FVVdline_id] = dlineFD_id;
    bm->Fisheries_Indices[FVV_id][FVVdline2_id] = dlineFVS_id;
    bm->Fisheries_Indices[FVV_id][FVVrec_id] = recfish_id;
    bm->Fisheries_Indices[FVV_id][FVVtrawl4_id] = dtrawlCEP_id;
    bm->Fisheries_Indices[FVV_id][FVVptrawl_id] = ptrawlPWN_id;
    bm->Fisheries_Indices[FVV_id][tot_target_id] = 5;
    bm->Fisheries_Indices[FVV_id][max_num_fc_id] = 8;

    bm->Fisheries_Indices[FVS_id][FVSdline_id] = dlineFVS_id;
    bm->Fisheries_Indices[FVS_id][FVSpseine_id] = pseineFVS_id;
    bm->Fisheries_Indices[FVS_id][FVStrawl_id] = dtrawlFD_id;
    bm->Fisheries_Indices[FVS_id][FVSdline2_id] = dlineFDE_id;
    bm->Fisheries_Indices[FVS_id][FVStrawl3_id] = dtrawlFDO_id;
    bm->Fisheries_Indices[FVS_id][FVStrawl2_id] = dtrawlFDB_id;
    bm->Fisheries_Indices[FVS_id][FVSrec_id] = recfish_id;
    bm->Fisheries_Indices[FVS_id][FVSdseine_id] = dseineFDB_id;
    bm->Fisheries_Indices[FVS_id][FVSptrawl_id] = ptrawlPWN_id;
    bm->Fisheries_Indices[FVS_id][FVSnet_id] = netFDE_id;
    bm->Fisheries_Indices[FVS_id][FVSseine_id] = pseineFP_id;
    bm->Fisheries_Indices[FVS_id][FVStrawl4_id] = dtrawlFBP_id;
    bm->Fisheries_Indices[FVS_id][FVSmidwc_id] = midwcFP_id;
    bm->Fisheries_Indices[FVS_id][FVSnet2_id] = netSH_id;
    bm->Fisheries_Indices[FVS_id][FVStrap_id] = trapFD_id;
    bm->Fisheries_Indices[FVS_id][FVStrap2_id] = trapFDE_id;
    bm->Fisheries_Indices[FVS_id][tot_target_id] = 6;
    bm->Fisheries_Indices[FVS_id][max_num_fc_id] = 16;

    bm->Fisheries_Indices[FVT_id][FVTpline_id] = plineFVO_id;
    bm->Fisheries_Indices[FVT_id][FVTpseine_id] = pseineFVO_id;
    bm->Fisheries_Indices[FVT_id][FVTtrawl_id] = dtrawlBMS_id;
    bm->Fisheries_Indices[FVT_id][FVTpseine2_id] = pseineFVS_id;
    bm->Fisheries_Indices[FVT_id][FVTrec_id] = recfish_id;
    bm->Fisheries_Indices[FVT_id][FVTmidwc_id] = midwcFP_id;
    bm->Fisheries_Indices[FVT_id][FVTnet_id] = netFD_id;
    bm->Fisheries_Indices[FVT_id][FVTdline_id] = dlineFD_id;
    bm->Fisheries_Indices[FVT_id][FVTtrawl2_id] = dtrawlFBP_id;
    bm->Fisheries_Indices[FVT_id][FVTtrap_id] = trapFDE_id;
    bm->Fisheries_Indices[FVT_id][tot_target_id] = 5;
    bm->Fisheries_Indices[FVT_id][max_num_fc_id] = 10;

    bm->Fisheries_Indices[FVO_id][FVOpline_id] = plineFVO_id;
    bm->Fisheries_Indices[FVO_id][FVOpseine_id] = pseineFVO_id;
    bm->Fisheries_Indices[FVO_id][FVOnet_id] = netSH_id;
    bm->Fisheries_Indices[FVO_id][FVOtrawl2_id] = dtrawlFDB_id;
    bm->Fisheries_Indices[FVO_id][FVOnet3_id] = netFDE_id;
    bm->Fisheries_Indices[FVO_id][FVOdseine_id] = dseineFDB_id;
    bm->Fisheries_Indices[FVO_id][FVOrec_id] = recfish_id;
    bm->Fisheries_Indices[FVO_id][FVOmidwc_id] = midwcFP_id;
    bm->Fisheries_Indices[FVO_id][FVOtrawl_id] = dtrawlBMS_id;
    bm->Fisheries_Indices[FVO_id][FVOpseine2_id] = pseineFVS_id;
    bm->Fisheries_Indices[FVO_id][FVOtrap_id] = trapFDE_id;
    bm->Fisheries_Indices[FVO_id][FVOnet2_id] = netFD_id;
    bm->Fisheries_Indices[FVO_id][tot_target_id] = 7;
    bm->Fisheries_Indices[FVO_id][max_num_fc_id] = 12;

    bm->Fisheries_Indices[FVB_id][FVBline_id] = dlineFVS_id;
    bm->Fisheries_Indices[FVB_id][FVBseine_id] = pseineFVS_id;
    bm->Fisheries_Indices[FVB_id][FVBtrap_id] = trapFDE_id;
    bm->Fisheries_Indices[FVB_id][FVBnet_id] = netFDE_id;
    bm->Fisheries_Indices[FVB_id][FVBtrawl_id] = dtrawlFD_id;
    bm->Fisheries_Indices[FVB_id][FVBmidwc_id] = midwcFP_id;
    bm->Fisheries_Indices[FVB_id][FVBseine2_id] = pseineFVO_id;
    bm->Fisheries_Indices[FVB_id][FVBtrawl6_id] = dtrawlFBP_id;
    bm->Fisheries_Indices[FVB_id][FVBseine3_id] = pseineFP_id;
    bm->Fisheries_Indices[FVB_id][FVBmidwc3_id] = midwcFD_id;
    bm->Fisheries_Indices[FVB_id][FVBrec_id] = recfish_id;
    bm->Fisheries_Indices[FVB_id][FVBptrawl_id] = ptrawlPWN_id;
    bm->Fisheries_Indices[FVB_id][FVBtrawl2_id] = dtrawlFDB_id;
    bm->Fisheries_Indices[FVB_id][FVBdredge_id] = dredgeBFS_id;
    bm->Fisheries_Indices[FVB_id][FVBnet2_id] = netFD_id;
    bm->Fisheries_Indices[FVB_id][FVBtrawl3_id] = dtrawlCEP_id;
    bm->Fisheries_Indices[FVB_id][FVBline2_id] = dlineFD_id;
    bm->Fisheries_Indices[FVB_id][FVBmidwc2_id] = midwcCEP_id;
    bm->Fisheries_Indices[FVB_id][FVBtrawl4_id] = dtrawlBMS_id;
    bm->Fisheries_Indices[FVB_id][FVBtrawl5_id] = dtrawlCEP_id;
    bm->Fisheries_Indices[FVB_id][FVBjig_id] = jigCEP_id;
    bm->Fisheries_Indices[FVB_id][tot_target_id] = 11;
    bm->Fisheries_Indices[FVB_id][max_num_fc_id] = 21;

    bm->Fisheries_Indices[FMM_id][FMMtrawl_id] = dtrawlFD_id;
    bm->Fisheries_Indices[FMM_id][FMMmidwc_id] = midwcFD_id;
    bm->Fisheries_Indices[FMM_id][FMMmidwc2_id] = midwcCEP_id;
    bm->Fisheries_Indices[FMM_id][FMMtrawl3_id] = dtrawlFDO_id;
    bm->Fisheries_Indices[FMM_id][FMMtrap_id] = trapFDE_id;
    bm->Fisheries_Indices[FMM_id][FMMrec_id] = recfish_id;
    bm->Fisheries_Indices[FMM_id][FMMmidwc3_id] = midwcFP_id;
    bm->Fisheries_Indices[FMM_id][FMMseine_id] = pseineFP_id;
    bm->Fisheries_Indices[FMM_id][FMMtrawl2_id] = dtrawlCEP_id;
    bm->Fisheries_Indices[FMM_id][FMMptrawl_id] = ptrawlPWN_id;
    bm->Fisheries_Indices[FMM_id][FMMtrap2_id] = trapBMS_id;
    bm->Fisheries_Indices[FMM_id][FMMtrap3_id] = trapFD_id;
    bm->Fisheries_Indices[FMM_id][tot_target_id] = 6;
    bm->Fisheries_Indices[FMM_id][max_num_fc_id] = 12;

    bm->Fisheries_Indices[FMN_id][FMNtrawl_id] = dtrawlFD_id;
    bm->Fisheries_Indices[FMN_id][FMNtrawl3_id] = dtrawlFDO_id;
    bm->Fisheries_Indices[FMN_id][FMNline_id] = dlineFDE_id;
    bm->Fisheries_Indices[FMN_id][FMNtrap_id] = trapFD_id;
    bm->Fisheries_Indices[FMN_id][FMNrec_id] = recfish_id;
    bm->Fisheries_Indices[FMN_id][FMNmidwc_id] = midwcFD_id;
    bm->Fisheries_Indices[FMN_id][FMNmidwc2_id] = midwcCEP_id;
    bm->Fisheries_Indices[FMN_id][FMNtrap2_id] = trapBMS_id;
    bm->Fisheries_Indices[FMN_id][FMNtrawl2_id] = dtrawlFDB_id;
    bm->Fisheries_Indices[FMN_id][FMNline2_id] = dlineFVS_id;
    bm->Fisheries_Indices[FMN_id][FMNptrawl_id] = ptrawlPWN_id;
    bm->Fisheries_Indices[FMN_id][FMNtrap3_id] = trapFDE_id;
    bm->Fisheries_Indices[FMN_id][tot_target_id] = 5;
    bm->Fisheries_Indices[FMN_id][max_num_fc_id] = 12;

    bm->Fisheries_Indices[FBP_id][FBPtrawl_id] = dtrawlFBP_id;
    bm->Fisheries_Indices[FBP_id][FBPpseine_id] = pseineFP_id;
    bm->Fisheries_Indices[FBP_id][FBPmidwc_id] = midwcFP_id;
    bm->Fisheries_Indices[FBP_id][FBPmidwc4_id] = midwcFD_id;
    bm->Fisheries_Indices[FBP_id][FBPrec_id] = recfish_id;
    bm->Fisheries_Indices[FBP_id][FBPptrawl_id] = ptrawlPWN_id;
    bm->Fisheries_Indices[FBP_id][FBPmidwc2_id] = midwcCEP_id;
    bm->Fisheries_Indices[FBP_id][FBPnet_id] = netFD_id;
    bm->Fisheries_Indices[FBP_id][FBPtrawl2_id] = dtrawlCEP_id;
    bm->Fisheries_Indices[FBP_id][FBPtrawl3_id] = dtrawlFD_id;
    bm->Fisheries_Indices[FBP_id][FBPmidwc3_id] = midwcPWN_id;
    bm->Fisheries_Indices[FBP_id][FBPtrawl4_id] = dtrawlFDO_id;
    bm->Fisheries_Indices[FBP_id][tot_target_id] = 5;
    bm->Fisheries_Indices[FBP_id][max_num_fc_id] = 12;

    bm->Fisheries_Indices[FDD_id][FDDtrawl_id] = dtrawlFD_id;
    bm->Fisheries_Indices[FDD_id][FDDmidwc_id] = midwcFD_id;
    bm->Fisheries_Indices[FDD_id][FDDnet_id] = netFD_id;
    bm->Fisheries_Indices[FDD_id][FDDdline_id] = dlineFD_id;
    bm->Fisheries_Indices[FDD_id][FDDnet2_id] = netFDE_id;
    bm->Fisheries_Indices[FDD_id][FDDtrap_id] = trapFD_id;
    bm->Fisheries_Indices[FDD_id][FDDtrap2_id] = trapFDE_id;
    bm->Fisheries_Indices[FDD_id][FDDrec_id] = recfish_id;
    bm->Fisheries_Indices[FDD_id][FDDtrawl2_id] = dtrawlCEP_id;
    bm->Fisheries_Indices[FDD_id][FDDtrap3_id] = trapBMS_id;
    bm->Fisheries_Indices[FDD_id][FDDtrawl3_id] = dtrawlFDO_id;
    bm->Fisheries_Indices[FDD_id][FDDptrawl_id] = ptrawlPWN_id;
    bm->Fisheries_Indices[FDD_id][FDDdline2_id] = dlineFDE_id;
    bm->Fisheries_Indices[FDD_id][tot_target_id] = 8;
    bm->Fisheries_Indices[FDD_id][max_num_fc_id] = 13;

    bm->Fisheries_Indices[FDS_id][FDStrawl_id] = dtrawlFDB_id;
    bm->Fisheries_Indices[FDS_id][FDSdseine_id] = dseineFDB_id;
    bm->Fisheries_Indices[FDS_id][FDSnet_id] = netFD_id;
    bm->Fisheries_Indices[FDS_id][FDSnet2_id] = netFDE_id;
    bm->Fisheries_Indices[FDS_id][FDStrawl2_id] = dtrawlFD_id;
    bm->Fisheries_Indices[FDS_id][FDStrawl3_id] = dtrawlFDO_id;
    bm->Fisheries_Indices[FDS_id][FDSline_id] = dlineFD_id;
    bm->Fisheries_Indices[FDS_id][FDSmidwc_id] = midwcCEP_id;
    bm->Fisheries_Indices[FDS_id][FDSmidwc2_id] = midwcFD_id;
    bm->Fisheries_Indices[FDS_id][FDSpseine_id] = pseineFVS_id;
    bm->Fisheries_Indices[FDS_id][FDStrap3_id] = trapFDE_id;
    bm->Fisheries_Indices[FDS_id][FDSline3_id] = dlineFDE_id;
    bm->Fisheries_Indices[FDS_id][FDSrec_id] = recfish_id;
    bm->Fisheries_Indices[FDS_id][FDStrawl4_id] = dtrawlBMS_id;
    bm->Fisheries_Indices[FDS_id][FDSptrawl_id] = ptrawlPWN_id;
    bm->Fisheries_Indices[FDS_id][FDStrawl5_id] = dtrawlCEP_id;
    bm->Fisheries_Indices[FDS_id][FDSnet3_id] = netSH_id;
    bm->Fisheries_Indices[FDS_id][FDStrap_id] = trapBMS_id;
    bm->Fisheries_Indices[FDS_id][FDStrap2_id] = trapFD_id;
    bm->Fisheries_Indices[FDS_id][FDSline2_id] = dlineFVS_id;
    bm->Fisheries_Indices[FDS_id][FDSmow_id] = mowMA_id;
    bm->Fisheries_Indices[FDS_id][tot_target_id] = 13;
    bm->Fisheries_Indices[FDS_id][max_num_fc_id] = 21;

    bm->Fisheries_Indices[FDB_id][FDBtrawl_id] = dtrawlFDB_id;
    bm->Fisheries_Indices[FDB_id][FDBdseine_id] = dseineFDB_id;
    bm->Fisheries_Indices[FDB_id][FDBtrap_id] = trapFDE_id;
    bm->Fisheries_Indices[FDB_id][FDBdline_id] = dlineFDE_id;
    bm->Fisheries_Indices[FDB_id][FDBnet_id] = netFDE_id;
    bm->Fisheries_Indices[FDB_id][FDBtrawl2_id] = dtrawlFD_id;
    bm->Fisheries_Indices[FDB_id][FDBpseine_id] = pseineFVS_id;
    bm->Fisheries_Indices[FDB_id][FDBrec_id] = recfish_id;
    bm->Fisheries_Indices[FDB_id][FDBptrawl_id] = ptrawlPWN_id;
    bm->Fisheries_Indices[FDB_id][FDBmidwc_id] = midwcFP_id;
    bm->Fisheries_Indices[FDB_id][FDBtrawl3_id] = dtrawlCEP_id;
    bm->Fisheries_Indices[FDB_id][FDBtrawl4_id] = dtrawlFDO_id;
    bm->Fisheries_Indices[FDB_id][FDBmidwc2_id] = midwcPWN_id;
    bm->Fisheries_Indices[FDB_id][FDBtrawl5_id] = dtrawlFBP_id;
    bm->Fisheries_Indices[FDB_id][FDBmidwc3_id] = midwcCEP_id;
    bm->Fisheries_Indices[FDB_id][FDBmidwc4_id] = midwcFD_id;
    bm->Fisheries_Indices[FDB_id][FDBdline2_id] = dlineFVS_id;
    bm->Fisheries_Indices[FDB_id][FDBmow_id] = mowMA_id;
    bm->Fisheries_Indices[FDB_id][tot_target_id] = 8;
    bm->Fisheries_Indices[FDB_id][max_num_fc_id] = 18;

    bm->Fisheries_Indices[FDC_id][FDCtrawl_id] = dtrawlFD_id;
    bm->Fisheries_Indices[FDC_id][FDCnet_id] = netFD_id;
    bm->Fisheries_Indices[FDC_id][FDCdline_id] = dlineFD_id;
    bm->Fisheries_Indices[FDC_id][FDCtrap_id] = trapFD_id;
    bm->Fisheries_Indices[FDC_id][FDCrec_id] = recfish_id;
    bm->Fisheries_Indices[FDC_id][FDCtrawl2_id] = dtrawlFBP_id;
    bm->Fisheries_Indices[FDC_id][FDCdredge_id] = dredgeBFS_id;
    bm->Fisheries_Indices[FDC_id][FDCtrawl3_id] = dtrawlCEP_id;
    bm->Fisheries_Indices[FDC_id][FDCtrawl4_id] = dtrawlFDO_id;
    bm->Fisheries_Indices[FDC_id][FDCptrawl_id] = ptrawlPWN_id;
    bm->Fisheries_Indices[FDC_id][FDCtrap2_id] = trapBMS_id;
    bm->Fisheries_Indices[FDC_id][FDCmow_id] = mowMA_id;
    bm->Fisheries_Indices[FDC_id][FDCtrap3_id] = trapFDE_id;
    bm->Fisheries_Indices[FDC_id][FDCtrawl5_id] = dtrawlFDB_id;
    bm->Fisheries_Indices[FDC_id][tot_target_id] = 5;
    bm->Fisheries_Indices[FDC_id][max_num_fc_id] = 14;

    bm->Fisheries_Indices[FDO_id][FDOtrawl_id] = dtrawlFDO_id;
    bm->Fisheries_Indices[FDO_id][FDOtrawl2_id] = dtrawlFD_id;
    bm->Fisheries_Indices[FDO_id][FDOrec_id] = recfish_id;
    bm->Fisheries_Indices[FDO_id][FDOnet_id] = netFD_id;
    bm->Fisheries_Indices[FDO_id][FDOptrawl_id] = ptrawlPWN_id;
    bm->Fisheries_Indices[FDO_id][FDOtrap_id] = trapFDE_id;
    bm->Fisheries_Indices[FDO_id][tot_target_id] = 3;
    bm->Fisheries_Indices[FDO_id][max_num_fc_id] = 6;

    bm->Fisheries_Indices[FDE_id][FDEtrap_id] = trapFDE_id;
    bm->Fisheries_Indices[FDE_id][FDEline_id] = dlineFDE_id;
    bm->Fisheries_Indices[FDE_id][FDEnet_id] = netFDE_id;
    bm->Fisheries_Indices[FDE_id][FDEtrawl_id] = dtrawlFDB_id;
    bm->Fisheries_Indices[FDE_id][FDEmidwc_id] = midwcFP_id;
    bm->Fisheries_Indices[FDE_id][FDEseine_id] = pseineFP_id;
    bm->Fisheries_Indices[FDE_id][FDEtrawl2_id] = dtrawlFBP_id;
    bm->Fisheries_Indices[FDE_id][FDEtrawl3_id] = dtrawlFD_id;
    bm->Fisheries_Indices[FDE_id][FDEmidwc2_id] = midwcFD_id;
    bm->Fisheries_Indices[FDE_id][FDErec_id] = recfish_id;
    bm->Fisheries_Indices[FDE_id][FDEptrawl_id] = ptrawlPWN_id;
    bm->Fisheries_Indices[FDE_id][FDEdseine_id] = dseineFDB_id;
    bm->Fisheries_Indices[FDE_id][FDEmidwc3_id] = midwcPWN_id;
    bm->Fisheries_Indices[FDE_id][FDEmidwc4_id] = midwcCEP_id;
    bm->Fisheries_Indices[FDE_id][FDEmow_id] = mowMA_id;
    bm->Fisheries_Indices[FDE_id][tot_target_id] = 10;
    bm->Fisheries_Indices[FDE_id][max_num_fc_id] = 15;

    bm->Fisheries_Indices[FDF_id][FDFnet_id] = netFD_id;
    bm->Fisheries_Indices[FDF_id][FDFtrawl_id] = dtrawlFD_id;
    bm->Fisheries_Indices[FDF_id][FDFline_id] = dlineFD_id;
    bm->Fisheries_Indices[FDF_id][FDFtrawl3_id] = dtrawlFDB_id;
    bm->Fisheries_Indices[FDF_id][FDFline3_id] = dlineFDE_id;
    bm->Fisheries_Indices[FDF_id][FDFrec_id] = recfish_id;
    bm->Fisheries_Indices[FDF_id][FDFdredge_id] = dredgeBFS_id;
    bm->Fisheries_Indices[FDF_id][FDFtrawl2_id] = dtrawlCEP_id;
    bm->Fisheries_Indices[FDF_id][FDFptrawl_id] = ptrawlPWN_id;
    bm->Fisheries_Indices[FDF_id][FDFnet2_id] = netSH_id;
    bm->Fisheries_Indices[FDF_id][FDFtrap_id] = trapBMS_id;
    bm->Fisheries_Indices[FDF_id][FDFtrap2_id] = trapFD_id;
    bm->Fisheries_Indices[FDF_id][FDFtrawl4_id] = dtrawlFDO_id;
    bm->Fisheries_Indices[FDF_id][FDFline2_id] = dlineFVS_id;
    bm->Fisheries_Indices[FDF_id][FDFtrap3_id] = trapFDE_id;
    bm->Fisheries_Indices[FDF_id][FDFmow_id] = mowMA_id;
    bm->Fisheries_Indices[FDF_id][tot_target_id] = 6;
    bm->Fisheries_Indices[FDF_id][max_num_fc_id] = 16;

    bm->Fisheries_Indices[FDM_id][FDMtrawl_id] = dtrawlFD_id;
    bm->Fisheries_Indices[FDM_id][FDMtrawl3_id] = dtrawlFDB_id;
    bm->Fisheries_Indices[FDM_id][FDMdseine_id] = dseineFDB_id;
    bm->Fisheries_Indices[FDM_id][FDMpseine_id] = pseineFVS_id;
    bm->Fisheries_Indices[FDM_id][FDMtrap2_id] = trapFDE_id;
    bm->Fisheries_Indices[FDM_id][FDMdline_id] = dlineFDE_id;
    bm->Fisheries_Indices[FDM_id][FDMnet_id] = netFDE_id;
    bm->Fisheries_Indices[FDM_id][FDMrec_id] = recfish_id;
    bm->Fisheries_Indices[FDM_id][FDMtrap_id] = trapFDE_id;
    bm->Fisheries_Indices[FDM_id][FDMtrawl2_id] = dtrawlFDO_id;
    bm->Fisheries_Indices[FDM_id][tot_target_id] = 7;
    bm->Fisheries_Indices[FDM_id][max_num_fc_id] = 10;

    bm->Fisheries_Indices[FDP_id][FDPmidwc_id] = midwcCEP_id;
    bm->Fisheries_Indices[FDP_id][FDPnet_id] = netSH_id;
    bm->Fisheries_Indices[FDP_id][FDPtrap_id] = trapBMS_id;
    bm->Fisheries_Indices[FDP_id][FDPtrap2_id] = trapFD_id;
    bm->Fisheries_Indices[FDP_id][FDPtrawl_id] = dtrawlFD_id;
    bm->Fisheries_Indices[FDP_id][FDPtrawl2_id] = dtrawlFDB_id;
    bm->Fisheries_Indices[FDP_id][FDPtrawl3_id] = dtrawlFDO_id;
    bm->Fisheries_Indices[FDP_id][FDPmidwc2_id] = midwcFD_id;
    bm->Fisheries_Indices[FDP_id][FDPline_id] = dlineFVS_id;
    bm->Fisheries_Indices[FDP_id][FDPpseine_id] = pseineFVS_id;
    bm->Fisheries_Indices[FDP_id][FDPptrawl_id] = ptrawlPWN_id;
    bm->Fisheries_Indices[FDP_id][FDPtrap3_id] =trapFDE_id ;
    bm->Fisheries_Indices[FDP_id][FDPline2_id] = dlineFDE_id;
    bm->Fisheries_Indices[FDP_id][FDPrec_id] = recfish_id;
    bm->Fisheries_Indices[FDP_id][tot_target_id] = 14;
    bm->Fisheries_Indices[FDP_id][max_num_fc_id] = 14;

    bm->Fisheries_Indices[SHB_id][SHBnet_id] = netSH_id;
    bm->Fisheries_Indices[SHB_id][SHBdline_id] = dlineSH_id;
    bm->Fisheries_Indices[SHB_id][SHBtrawl_id] = dtrawlFDB_id;
    bm->Fisheries_Indices[SHB_id][SHBrec_id] = recfish_id;
    bm->Fisheries_Indices[SHB_id][SHBdseine_id] = dseineFDB_id;
    bm->Fisheries_Indices[SHB_id][SHBtrawl2_id] = dtrawlFD_id;
    bm->Fisheries_Indices[SHB_id][SHBptrawl_id] = ptrawlPWN_id;
    bm->Fisheries_Indices[SHB_id][SHBtrawl3_id] = dtrawlFBP_id;
    bm->Fisheries_Indices[SHB_id][SHBmidwc_id] = midwcFP_id;
    bm->Fisheries_Indices[SHB_id][SHBnet2_id] = netFD_id;
    bm->Fisheries_Indices[SHB_id][SHBtrawl4_id] = dtrawlCEP_id;
    bm->Fisheries_Indices[SHB_id][SHBtrawl5_id] = dtrawlFDO_id;
    bm->Fisheries_Indices[SHB_id][SHBdline2_id] = dlineFD_id;
    bm->Fisheries_Indices[SHB_id][SHBtrap_id] = trapBMS_id;
    bm->Fisheries_Indices[SHB_id][SHBtrap2_id] = trapFD_id;
    bm->Fisheries_Indices[SHB_id][SHBdline3_id] = dlineFVS_id;
    bm->Fisheries_Indices[SHB_id][SHBdline4_id] = dlineFDE_id;
    bm->Fisheries_Indices[SHB_id][SHBtrap3_id] = trapFDE_id;
    bm->Fisheries_Indices[SHB_id][SHBmidwc2_id] = midwcFD_id;
    bm->Fisheries_Indices[SHB_id][tot_target_id] = 4;
    bm->Fisheries_Indices[SHB_id][max_num_fc_id] = 19;

    bm->Fisheries_Indices[SHD_id][SHDnet_id] = netSH_id;
    bm->Fisheries_Indices[SHD_id][SHDdline_id] = dlineSH_id;
    bm->Fisheries_Indices[SHD_id][SHDpline_id] = plineFVO_id;
    bm->Fisheries_Indices[SHD_id][SHDseine_id] = pseineFVO_id;
    bm->Fisheries_Indices[SHD_id][SHDtrawl_id] = dtrawlFD_id;
    bm->Fisheries_Indices[SHD_id][SHDrec_id] = recfish_id;
    bm->Fisheries_Indices[SHD_id][SHDtrawl2_id] = dtrawlFDB_id;
    bm->Fisheries_Indices[SHD_id][SHDtrawl3_id] = dtrawlBMS_id;
    bm->Fisheries_Indices[SHD_id][SHDptrawl_id] = ptrawlPWN_id;
    bm->Fisheries_Indices[SHD_id][SHDnet2_id] = netFD_id;
    bm->Fisheries_Indices[SHD_id][SHDtrawl4_id] = dtrawlFDO_id;
    bm->Fisheries_Indices[SHD_id][SHDtrawl5_id] = dtrawlFBP_id;
    bm->Fisheries_Indices[SHD_id][SHDdline2_id] = dlineFD_id;
    bm->Fisheries_Indices[SHD_id][SHDtrawl6_id] = dtrawlFDB_id;
    bm->Fisheries_Indices[SHD_id][SHDdline3_id] = dlineFVS_id;
    bm->Fisheries_Indices[SHD_id][SHDtrap_id] = trapFDE_id;
    bm->Fisheries_Indices[SHD_id][SHDdline4_id] = dlineFDE_id;
    bm->Fisheries_Indices[SHD_id][tot_target_id] = 6;
    bm->Fisheries_Indices[SHD_id][max_num_fc_id] = 17;

    bm->Fisheries_Indices[SHC_id][SHCnet_id] = netSH_id;
    bm->Fisheries_Indices[SHC_id][SHCdline_id] = dlineSH_id;
    bm->Fisheries_Indices[SHC_id][SHCdline3_id] = dlineFDE_id;
    bm->Fisheries_Indices[SHC_id][SHCrec_id] = recfish_id;
    bm->Fisheries_Indices[SHC_id][SHCtrawl_id] = dtrawlFD_id;
    bm->Fisheries_Indices[SHC_id][SHCtrawl2_id] = dtrawlFDB_id;
    bm->Fisheries_Indices[SHC_id][SHCtrawl3_id] = dtrawlBMS_id;
    bm->Fisheries_Indices[SHC_id][SHCtrawl4_id] = dtrawlFDO_id;
    bm->Fisheries_Indices[SHC_id][SHCtrawl5_id] = dtrawlFBP_id;
    bm->Fisheries_Indices[SHC_id][SHCnet2_id] = netFD_id;
    bm->Fisheries_Indices[SHC_id][SHCdline2_id] = dlineFD_id;
    bm->Fisheries_Indices[SHC_id][tot_target_id] = 4;
    bm->Fisheries_Indices[SHC_id][max_num_fc_id] = 11;

    bm->Fisheries_Indices[SSK_id][SSKtrawl_id] = dtrawlFD_id;
    bm->Fisheries_Indices[SSK_id][SSKrec_id] = recfish_id;
    bm->Fisheries_Indices[SSK_id][SSKtrawl2_id] = dtrawlFDB_id;
    bm->Fisheries_Indices[SSK_id][SSKptrawl_id] = ptrawlPWN_id;
    bm->Fisheries_Indices[SSK_id][SSKseine_id] = dseineFDB_id;
    bm->Fisheries_Indices[SSK_id][SSKtrawl3_id] = dtrawlFBP_id;
    bm->Fisheries_Indices[SSK_id][SSKtrawl4_id] = dtrawlBMS_id;
    bm->Fisheries_Indices[SSK_id][SSKnet_id] = netFD_id;
    bm->Fisheries_Indices[SSK_id][SSKtrawl5_id] = dtrawlCEP_id;
    bm->Fisheries_Indices[SSK_id][SSKdline_id] = dlineFD_id;
    bm->Fisheries_Indices[SSK_id][SSKdline2_id] = dlineFVS_id;
    bm->Fisheries_Indices[SSK_id][SSKdline3_id] = dlineFDE_id;
    bm->Fisheries_Indices[SSK_id][SSKnet2_id] = netSH_id;
    bm->Fisheries_Indices[SSK_id][SSKtrap_id] = trapBMS_id;
    bm->Fisheries_Indices[SSK_id][SSKtrap2_id] = trapFD_id;
    bm->Fisheries_Indices[SSK_id][SSKtrap3_id] = trapFDE_id;
    bm->Fisheries_Indices[SSK_id][SSKtrawl6_id] = dtrawlFDO_id;
    bm->Fisheries_Indices[SSK_id][SSKseine2_id] = pseineFVS_id;
    bm->Fisheries_Indices[SSK_id][tot_target_id] = 2;
    bm->Fisheries_Indices[SSK_id][max_num_fc_id] = 18;

    bm->Fisheries_Indices[SHP_id][SHPline_id] = plineFVO_id;
    bm->Fisheries_Indices[SHP_id][SHPline2_id] = dlineFD_id;
    bm->Fisheries_Indices[SHP_id][SHPline3_id] = dlineSH_id;
    bm->Fisheries_Indices[SHP_id][SHPnet2_id] = netFD_id;
    bm->Fisheries_Indices[SHP_id][SHPseine_id] = pseineFVS_id;
    bm->Fisheries_Indices[SHP_id][SHPrec_id] = recfish_id;
    bm->Fisheries_Indices[SHP_id][SHPnet_id] = netSH_id;
    bm->Fisheries_Indices[SHP_id][SHPptrawl_id] = ptrawlPWN_id;
    bm->Fisheries_Indices[SHP_id][SHPtrawl_id] = dtrawlFBP_id;
    bm->Fisheries_Indices[SHP_id][SHPtrawl2_id] = dtrawlBMS_id;
    bm->Fisheries_Indices[SHP_id][SHPmidwc_id] = midwcFP_id;
    bm->Fisheries_Indices[SHP_id][tot_target_id] = 6;
    bm->Fisheries_Indices[SHP_id][max_num_fc_id] = 11;

    bm->Fisheries_Indices[SHR_id][SHRtrawl_id] = dtrawlFD_id;
    bm->Fisheries_Indices[SHR_id][SHRtrawl3_id] = dtrawlFDO_id;
    bm->Fisheries_Indices[SHR_id][SHRseine_id] = pseineFVS_id;
    bm->Fisheries_Indices[SHR_id][SHRnet_id] = netSH_id;
    bm->Fisheries_Indices[SHR_id][SHRnet2_id] = netFDE_id;
    bm->Fisheries_Indices[SHR_id][SHRline_id] = dlineSH_id;
    bm->Fisheries_Indices[SHR_id][SHRrec_id] = recfish_id;
    bm->Fisheries_Indices[SHR_id][SHRline2_id] = dlineFVS_id;
    bm->Fisheries_Indices[SHR_id][SHRtrawl2_id] = dtrawlFDB_id;
    bm->Fisheries_Indices[SHR_id][SHRtrawl4_id] = dtrawlFBP_id;
    bm->Fisheries_Indices[SHR_id][SHRtrap_id] = trapFDE_id;
    bm->Fisheries_Indices[SHR_id][SHRmidwc_id] = midwcCEP_id;
    bm->Fisheries_Indices[SHR_id][SHRmidwc2_id] = midwcFD_id;
    bm->Fisheries_Indices[SHR_id][SHRmow_id] = mowMA_id;
    bm->Fisheries_Indices[SHR_id][tot_target_id] = 7;
    bm->Fisheries_Indices[SHR_id][max_num_fc_id] = 14;

    bm->Fisheries_Indices[SB_id][SBrec_id] = recfish_id;
    bm->Fisheries_Indices[SB_id][SBline_id] = plineFVO_id;
    bm->Fisheries_Indices[SB_id][SBline2_id] = dlineFD_id;
    bm->Fisheries_Indices[SB_id][SBline3_id] = dlineSH_id;
    bm->Fisheries_Indices[SB_id][SBline4_id] = dlineFVS_id;
    bm->Fisheries_Indices[SB_id][SBline5_id] = dlineFDE_id;
    bm->Fisheries_Indices[SB_id][SBnet_id] = netFD_id;
    bm->Fisheries_Indices[SB_id][SBtrawl_id] = dtrawlFBP_id;
    bm->Fisheries_Indices[SB_id][SBmidwc_id] = midwcFP_id;
    bm->Fisheries_Indices[SB_id][SBseine_id] = pseineFVO_id;
    bm->Fisheries_Indices[SB_id][SBtrawl2_id] = dtrawlBMS_id;
    bm->Fisheries_Indices[SB_id][SBseine2_id] = pseineFVS_id;
    bm->Fisheries_Indices[SB_id][SBtrap_id] = trapFDE_id;
    bm->Fisheries_Indices[SB_id][tot_target_id] = 1;
    bm->Fisheries_Indices[SB_id][max_num_fc_id] = 13;

    bm->Fisheries_Indices[SP_id][SPmidwc2_id] = midwcFP_id;
    bm->Fisheries_Indices[SP_id][SPseine2_id] = pseineFP_id;
    bm->Fisheries_Indices[SP_id][SPtrawl3_id] = dtrawlFBP_id;
    bm->Fisheries_Indices[SP_id][SPnet_id] = netFD_id;
    bm->Fisheries_Indices[SP_id][SPtrawl4_id] = dtrawlFD_id;
    bm->Fisheries_Indices[SP_id][SPtrawl5_id] = dtrawlFDB_id;
    bm->Fisheries_Indices[SP_id][SPrec_id] = recfish_id;
    bm->Fisheries_Indices[SP_id][SPnet2_id] = netSH_id;
    bm->Fisheries_Indices[SP_id][SPnet3_id] = netFDE_id;
    bm->Fisheries_Indices[SP_id][SPmidwc_id] = midwcCEP_id;
    bm->Fisheries_Indices[SP_id][SPjig_id] = jigCEP_id;
    bm->Fisheries_Indices[SP_id][SPseine_id] = pseineFVO_id;
    bm->Fisheries_Indices[SP_id][SPtrawl_id] = dtrawlBMS_id;
    bm->Fisheries_Indices[SP_id][SPtrawl2_id] = dtrawlFDO_id;
    bm->Fisheries_Indices[SP_id][SPmidwc3_id] = midwcFD_id;
    bm->Fisheries_Indices[SP_id][SPseine3_id] = pseineFVS_id;
    bm->Fisheries_Indices[SP_id][SPtrap_id] = trapFDE_id;
    bm->Fisheries_Indices[SP_id][tot_target_id] = 7;
    bm->Fisheries_Indices[SP_id][max_num_fc_id] = 17;

    bm->Fisheries_Indices[REP_id][REPtrawl2_id] = dtrawlFD_id;
    bm->Fisheries_Indices[REP_id][REPline4_id] = dlineFD_id;
    bm->Fisheries_Indices[REP_id][REPrec_id] = recfish_id;
    bm->Fisheries_Indices[REP_id][REPline_id] = dlineFDE_id;
    bm->Fisheries_Indices[REP_id][REPptrawl_id] = ptrawlPWN_id;
    bm->Fisheries_Indices[REP_id][REPline2_id] = dlineSH_id;
    bm->Fisheries_Indices[REP_id][REPline3_id] = dlineFVS_id;
    bm->Fisheries_Indices[REP_id][REPtrawl_id] = dtrawlFDB_id;
    bm->Fisheries_Indices[REP_id][REPnet_id] = netFD_id;
    bm->Fisheries_Indices[REP_id][REPnet2_id] = netSH_id;
    bm->Fisheries_Indices[REP_id][REPtrap_id] = trapFDE_id;
    bm->Fisheries_Indices[REP_id][tot_target_id] = 3;
    bm->Fisheries_Indices[REP_id][max_num_fc_id] = 11;

    bm->Fisheries_Indices[PIN_id][PINcull_id] = cullPIN_id;
    bm->Fisheries_Indices[PIN_id][PINrec_id] = recfish_id;
    bm->Fisheries_Indices[PIN_id][PINtrawl_id] = dtrawlFDB_id;
    bm->Fisheries_Indices[PIN_id][PINmidwc_id] = midwcFP_id;
    bm->Fisheries_Indices[PIN_id][PINnet_id] = netFD_id;
    bm->Fisheries_Indices[PIN_id][PINtrawl2_id] = dtrawlCEP_id;
    bm->Fisheries_Indices[PIN_id][PINtrawl3_id] = dtrawlFD_id;
    bm->Fisheries_Indices[PIN_id][PINtrawl4_id] = dtrawlFBP_id;
    bm->Fisheries_Indices[PIN_id][PINptrawl_id] = ptrawlPWN_id;
    bm->Fisheries_Indices[PIN_id][tot_target_id] = 2;
    bm->Fisheries_Indices[PIN_id][max_num_fc_id] = 9;

    bm->Fisheries_Indices[WDG_id][WDGrec_id] = recfish_id;
    bm->Fisheries_Indices[WDG_id][WDGptrawl_id] = ptrawlPWN_id;
    bm->Fisheries_Indices[WDG_id][WDGnet_id] = netSH_id;
    bm->Fisheries_Indices[WDG_id][WDGnet2_id] = netFD_id;
    bm->Fisheries_Indices[WDG_id][WDGtrap_id] = trapBMS_id;
    bm->Fisheries_Indices[WDG_id][tot_target_id] = 1;
    bm->Fisheries_Indices[WDG_id][max_num_fc_id] = 5;

    bm->Fisheries_Indices[WHB_id][WHBcull_id] = cullPIN_id;
    bm->Fisheries_Indices[WHB_id][WHBrec_id] = recfish_id;
    bm->Fisheries_Indices[WHB_id][WHBnet_id] = netSH_id;
    bm->Fisheries_Indices[WHB_id][WHBnet2_id] = netFD_id;
    bm->Fisheries_Indices[WHB_id][WHBline_id] = plineFVO_id;
    bm->Fisheries_Indices[WHB_id][WHBtrap_id] = trapBMS_id;
    bm->Fisheries_Indices[WHB_id][WHBtrawl_id] = dtrawlFD_id;
    bm->Fisheries_Indices[WHB_id][WHBline2_id] = dlineFD_id;
    bm->Fisheries_Indices[WHB_id][WHBtrawl2_id] = dtrawlFBP_id;
    bm->Fisheries_Indices[WHB_id][WHBtrap2_id] = trapFDE_id;
    bm->Fisheries_Indices[WHB_id][tot_target_id] = 2;
    bm->Fisheries_Indices[WHB_id][max_num_fc_id] = 10;

    bm->Fisheries_Indices[WHT_id][WHTcull_id] = cullPIN_id;
    bm->Fisheries_Indices[WHT_id][WHTrec_id] = recfish_id;
    bm->Fisheries_Indices[WHT_id][WHTpseine_id] = pseineFP_id;
    bm->Fisheries_Indices[WHT_id][WHTnet_id] = netSH_id;
    bm->Fisheries_Indices[WHT_id][WHTptrawl_id] = ptrawlPWN_id;
    bm->Fisheries_Indices[WHT_id][WHTpseine2_id] = pseineFVO_id;
    bm->Fisheries_Indices[WHT_id][WHTnet2_id] = netFD_id;
    bm->Fisheries_Indices[WHT_id][WHTtrap_id] = trapFDE_id;
    bm->Fisheries_Indices[WHT_id][tot_target_id] = 2;
    bm->Fisheries_Indices[WHT_id][max_num_fc_id] = 8;

    bm->Fisheries_Indices[WHS_id][WHSrec_id] = recfish_id;
    bm->Fisheries_Indices[WHS_id][WHSnet_id] = netFD_id;
    bm->Fisheries_Indices[WHS_id][WHSnet2_id] = netSH_id;
    bm->Fisheries_Indices[WHS_id][WHStrap_id] = trapFDE_id;
    bm->Fisheries_Indices[WHS_id][WHSpseine_id] = pseineFP_id;
    bm->Fisheries_Indices[WHS_id][WHSpseine2_id] = pseineFVO_id;
    bm->Fisheries_Indices[WHS_id][tot_target_id] = 1;
    bm->Fisheries_Indices[WHS_id][max_num_fc_id] = 6;

    bm->Fisheries_Indices[CEPcat_id][CEPtrawl_id] = dtrawlCEP_id;
    bm->Fisheries_Indices[CEPcat_id][CEPmidwc_id] = midwcCEP_id;
    bm->Fisheries_Indices[CEPcat_id][CEPjig_id] = jigCEP_id;
    bm->Fisheries_Indices[CEPcat_id][CEPrec_id] = recfish_id;
    bm->Fisheries_Indices[CEPcat_id][CEPtrawl2_id] = dtrawlFDB_id;
    bm->Fisheries_Indices[CEPcat_id][CEPmidwc2_id] = midwcFP_id;
    bm->Fisheries_Indices[CEPcat_id][CEPdredge_id] = dredgeBFS_id;
    bm->Fisheries_Indices[CEPcat_id][CEPseine_id] = pseineFP_id;
    bm->Fisheries_Indices[CEPcat_id][CEPtrap_id] = trapBMS_id;
    bm->Fisheries_Indices[CEPcat_id][CEPtrawl3_id] = dtrawlBMS_id;
    bm->Fisheries_Indices[CEPcat_id][CEPtrawl4_id] = dtrawlFD_id;
    bm->Fisheries_Indices[CEPcat_id][CEPmidwc3_id] = midwcPWN_id;
    bm->Fisheries_Indices[CEPcat_id][CEPtrawl5_id] = dtrawlFD_id;
    bm->Fisheries_Indices[CEPcat_id][CEPmidwc4_id] = midwcFD_id;
    bm->Fisheries_Indices[CEPcat_id][CEPptrawl_id] = ptrawlPWN_id;
    bm->Fisheries_Indices[CEPcat_id][CEPtrap2_id] = trapFDE_id;
    bm->Fisheries_Indices[CEPcat_id][CEPmow_id] = mowMA_id;
    bm->Fisheries_Indices[CEPcat_id][tot_target_id] = 4;
    bm->Fisheries_Indices[CEPcat_id][max_num_fc_id] = 17;

    bm->Fisheries_Indices[PWNcat_id][PWNptrawl_id] = ptrawlPWN_id;
    bm->Fisheries_Indices[PWNcat_id][PWNmidwc_id] = midwcPWN_id;
    bm->Fisheries_Indices[PWNcat_id][PWNtrap_id] = trapBMS_id;
    bm->Fisheries_Indices[PWNcat_id][PWNrec_id] = recfish_id;
    bm->Fisheries_Indices[PWNcat_id][PWNmidwc2_id] = midwcCEP_id;
    bm->Fisheries_Indices[PWNcat_id][PWNmidwc3_id] = midwcFP_id;
    bm->Fisheries_Indices[PWNcat_id][PWNdredge_id] = dredgeBFS_id;
    bm->Fisheries_Indices[PWNcat_id][PWNtrawl_id] = dtrawlCEP_id;
    bm->Fisheries_Indices[PWNcat_id][PWNtrawl2_id] = dtrawlFD_id;
    bm->Fisheries_Indices[PWNcat_id][PWNtrawl3_id] = dtrawlFDB_id;
    bm->Fisheries_Indices[PWNcat_id][PWNtrawl4_id] = dtrawlFDO_id;
    bm->Fisheries_Indices[PWNcat_id][PWNmidwc4_id] = midwcFD_id;
    bm->Fisheries_Indices[PWNcat_id][PWNtrap2_id] = trapFDE_id;
    bm->Fisheries_Indices[PWNcat_id][PWNmow_id] = mowMA_id;
    bm->Fisheries_Indices[PWNcat_id][tot_target_id] = 4;
    bm->Fisheries_Indices[PWNcat_id][max_num_fc_id] = 14;

    bm->Fisheries_Indices[BFScat_id][BFSdredge_id] = dredgeBFS_id;
    bm->Fisheries_Indices[BFScat_id][BFSrec_id] = recfish_id;
    bm->Fisheries_Indices[BFScat_id][BFStrawl_id] = dtrawlFDB_id;
    bm->Fisheries_Indices[BFScat_id][BFSptrawl_id] = ptrawlPWN_id;
    bm->Fisheries_Indices[BFScat_id][BFStrawl2_id] = dtrawlFBP_id;
    bm->Fisheries_Indices[BFScat_id][BFStrawl3_id] = dtrawlBMS_id;
    bm->Fisheries_Indices[BFScat_id][BFStrawl4_id] = dtrawlCEP_id;
    bm->Fisheries_Indices[BFScat_id][BFStrawl5_id] = dtrawlFD_id;
    bm->Fisheries_Indices[BFScat_id][BFStrawl6_id] = dtrawlFDO_id;
    bm->Fisheries_Indices[BFScat_id][BFStrap_id] = trapFDE_id;
    bm->Fisheries_Indices[BFScat_id][tot_target_id] = 2;
    bm->Fisheries_Indices[BFScat_id][max_num_fc_id] = 10;

    bm->Fisheries_Indices[BFFcat_id][BFFdredge_id] = dredgeBFS_id;
    bm->Fisheries_Indices[BFFcat_id][BFFdive_id] = diveBG_id;
    bm->Fisheries_Indices[BFFcat_id][BFFrec_id] = recfish_id;
    bm->Fisheries_Indices[BFFcat_id][BFFtrawl_id] = dtrawlFDB_id;
    bm->Fisheries_Indices[BFFcat_id][BFFptrawl_id] = ptrawlPWN_id;
    bm->Fisheries_Indices[BFFcat_id][BFFtrawl2_id] = dtrawlFBP_id;
    bm->Fisheries_Indices[BFFcat_id][BFFtrawl3_id] = dtrawlBMS_id;
    bm->Fisheries_Indices[BFFcat_id][BFFtrawl4_id] = dtrawlCEP_id;
    bm->Fisheries_Indices[BFFcat_id][BFFtrawl5_id] = dtrawlFD_id;
    bm->Fisheries_Indices[BFFcat_id][BFFtrawl6_id] = dtrawlFDO_id;
    bm->Fisheries_Indices[BFFcat_id][BFFtrap_id] = trapFDE_id;
    bm->Fisheries_Indices[BFFcat_id][BFFmow_id] = mowMA_id;
    bm->Fisheries_Indices[BFFcat_id][tot_target_id] = 3;
    bm->Fisheries_Indices[BFFcat_id][max_num_fc_id] = 12;

    bm->Fisheries_Indices[BFDcat_id][BFDrec_id] = recfish_id;
    bm->Fisheries_Indices[BFDcat_id][BFDtrawl_id] = dtrawlFD_id;
    bm->Fisheries_Indices[BFDcat_id][BFDtrawl2_id] = dtrawlFDO_id;
    bm->Fisheries_Indices[BFDcat_id][BFDdredge_id] = dredgeBFS_id;
    bm->Fisheries_Indices[BFDcat_id][BFDtrawl3_id] = dtrawlBMS_id;
    bm->Fisheries_Indices[BFDcat_id][BFDtrawl4_id] = dtrawlCEP_id;
    bm->Fisheries_Indices[BFDcat_id][BFDptrawl_id] = ptrawlPWN_id;
    bm->Fisheries_Indices[BFDcat_id][BFDtrawl5_id] = dtrawlFBP_id;
    bm->Fisheries_Indices[BFDcat_id][BFDtrawl6_id] = dtrawlFDB_id;
    bm->Fisheries_Indices[BFDcat_id][BFDtrap_id] = trapFDE_id;
    bm->Fisheries_Indices[BFDcat_id][tot_target_id] = 1;
    bm->Fisheries_Indices[BFDcat_id][max_num_fc_id] = 10;

    bm->Fisheries_Indices[BGcat_id][BGdive_id] = diveBG_id;
    bm->Fisheries_Indices[BGcat_id][BGdredge_id] = dredgeBFS_id;
    bm->Fisheries_Indices[BGcat_id][BGrec_id] = recfish_id;
    bm->Fisheries_Indices[BGcat_id][BGtrawl_id] = dtrawlBMS_id;
    bm->Fisheries_Indices[BGcat_id][BGtrawl2_id] = dtrawlCEP_id;
    bm->Fisheries_Indices[BGcat_id][BGtrawl3_id] = dtrawlFD_id;
    bm->Fisheries_Indices[BGcat_id][BGtrap_id] = trapBMS_id;
    bm->Fisheries_Indices[BGcat_id][BGptrawl_id] = ptrawlPWN_id;
    bm->Fisheries_Indices[BGcat_id][BGtrawl4_id] = dtrawlFDB_id;
    bm->Fisheries_Indices[BGcat_id][BGtrawl5_id] = dtrawlFDO_id;
    bm->Fisheries_Indices[BGcat_id][BGtrap2_id] = trapFDE_id;
    bm->Fisheries_Indices[BGcat_id][tot_target_id] = 3;
    bm->Fisheries_Indices[BGcat_id][max_num_fc_id] = 11;

    bm->Fisheries_Indices[BMScat_id][BMStrawl_id] = dtrawlBMS_id;
    bm->Fisheries_Indices[BMScat_id][BMStrap_id] = trapBMS_id;
    bm->Fisheries_Indices[BMScat_id][BMSptrawl_id] = ptrawlPWN_id;
    bm->Fisheries_Indices[BMScat_id][BMSdive_id] = diveBG_id;
    bm->Fisheries_Indices[BMScat_id][BMSrec_id] = recfish_id;
    bm->Fisheries_Indices[BMScat_id][BMStrawl2_id] = dtrawlFDB_id;
    bm->Fisheries_Indices[BMScat_id][BMStrawl3_id] = dtrawlFD_id;
    bm->Fisheries_Indices[BMScat_id][BMStrap2_id] = trapFDE_id;
    bm->Fisheries_Indices[BMScat_id][BMSdredge_id] = dredgeBFS_id;
    bm->Fisheries_Indices[BMScat_id][BMStrawl4_id] = dtrawlCEP_id;
    bm->Fisheries_Indices[BMScat_id][BMStrawl5_id] = dtrawlFBP_id;
    bm->Fisheries_Indices[BMScat_id][BMStrawl6_id] = dtrawlFDO_id;
    bm->Fisheries_Indices[BMScat_id][BMStrap3_id] = trapFD_id;
    bm->Fisheries_Indices[BMScat_id][tot_target_id] = 5;
    bm->Fisheries_Indices[BMScat_id][max_num_fc_id] = 13;

    bm->Fisheries_Indices[BMLcat_id][BMLtrap_id] = trapBMS_id;
    bm->Fisheries_Indices[BMLcat_id][BMLdive_id] = diveBG_id;
    bm->Fisheries_Indices[BMLcat_id][BMLptrawl_id] = ptrawlPWN_id;
    bm->Fisheries_Indices[BMLcat_id][BMLrec_id] = recfish_id;
    bm->Fisheries_Indices[BMLcat_id][BMLdredge_id] = dredgeBFS_id;
    bm->Fisheries_Indices[BMLcat_id][BMLtrap2_id] = ptrawlPWN_id;
    bm->Fisheries_Indices[BMLcat_id][BMLtrawl_id] = dtrawlBMS_id;
    bm->Fisheries_Indices[BMLcat_id][BMLtrawl2_id] = dtrawlCEP_id;
    bm->Fisheries_Indices[BMLcat_id][BMLtrawl3_id] = dtrawlFD_id;
    bm->Fisheries_Indices[BMLcat_id][BMLtrawl4_id] = dtrawlFDB_id;
    bm->Fisheries_Indices[BMLcat_id][BMLtrawl5_id] = dtrawlFDO_id;
    bm->Fisheries_Indices[BMLcat_id][BMLtrap3_id] = trapFDE_id;
    bm->Fisheries_Indices[BMLcat_id][BMLmow_id] = mowMA_id;
    bm->Fisheries_Indices[BMLcat_id][tot_target_id] = 4;
    bm->Fisheries_Indices[BMLcat_id][max_num_fc_id] = 13;

    bm->Fisheries_Indices[BMDcat_id][BMDrec_id] = recfish_id;
    bm->Fisheries_Indices[BMDcat_id][BMDtrawl_id] = dtrawlFD_id;
    bm->Fisheries_Indices[BMDcat_id][BMDdredge_id] = dredgeBFS_id;
    bm->Fisheries_Indices[BMDcat_id][BMDtrawl2_id] = dtrawlCEP_id;
    bm->Fisheries_Indices[BMDcat_id][BMDtrawl3_id] = dtrawlBMS_id;
    bm->Fisheries_Indices[BMDcat_id][BMDtrap_id] = trapBMS_id;
    bm->Fisheries_Indices[BMDcat_id][BMDptrawl_id] = ptrawlPWN_id;
    bm->Fisheries_Indices[BMDcat_id][BMDtrawl4_id] = dtrawlFDB_id;
    bm->Fisheries_Indices[BMDcat_id][BMDtrawl5_id] = dtrawlFDO_id;
    bm->Fisheries_Indices[BMDcat_id][BMDtrap2_id] = trapFD_id;
    bm->Fisheries_Indices[BMDcat_id][BMDtrap3_id] = trapFDE_id;
    bm->Fisheries_Indices[BMDcat_id][tot_target_id] = 1;
    bm->Fisheries_Indices[BMDcat_id][max_num_fc_id] = 11;

    bm->Fisheries_Indices[BCcat_id][BCrec_id] = recfish_id;
    bm->Fisheries_Indices[BCcat_id][BCtrawl_id] = dtrawlFDB_id;
    bm->Fisheries_Indices[BCcat_id][BCtrawl2_id] = dtrawlFD_id;
    bm->Fisheries_Indices[BCcat_id][BCtrawl3_id] = dtrawlFDO_id;
    bm->Fisheries_Indices[BCcat_id][BCtrawl4_id] = dtrawlBMS_id;
    bm->Fisheries_Indices[BCcat_id][BCptrawl_id] = ptrawlPWN_id;
    bm->Fisheries_Indices[BCcat_id][BCtrawl5_id] = dtrawlFBP_id;
    bm->Fisheries_Indices[BCcat_id][BCtrap_id] = trapFDE_id;
    bm->Fisheries_Indices[BCcat_id][tot_target_id] = 1;
    bm->Fisheries_Indices[BCcat_id][max_num_fc_id] = 8;

    bm->Fisheries_Indices[MAcat_id][MAmow_id] = mowMA_id;
    bm->Fisheries_Indices[MAcat_id][MArec_id] = recfish_id;
    bm->Fisheries_Indices[MAcat_id][MAtrawl_id] = dtrawlFDB_id;
    bm->Fisheries_Indices[MAcat_id][MAdredge_id] = dredgeBFS_id;
    bm->Fisheries_Indices[MAcat_id][MAtrawl2_id] = dtrawlBMS_id;
    bm->Fisheries_Indices[MAcat_id][MAptrawl_id] = ptrawlPWN_id;
    bm->Fisheries_Indices[MAcat_id][MAtrawl3_id] = dtrawlFD_id;
    bm->Fisheries_Indices[MAcat_id][MAtrawl4_id] = dtrawlFDO_id;
    bm->Fisheries_Indices[MAcat_id][MAtrap_id] = trapFDE_id;
    bm->Fisheries_Indices[MAcat_id][tot_target_id] = 2;
    bm->Fisheries_Indices[MAcat_id][max_num_fc_id] = 9;

    bm->Fisheries_Indices[SGcat_id][SGrec_id] = recfish_id;
    bm->Fisheries_Indices[SGcat_id][SGtrawl_id] = dtrawlFDB_id;
    bm->Fisheries_Indices[SGcat_id][SGdredge_id] = dredgeBFS_id;
    bm->Fisheries_Indices[SGcat_id][SGtrawl2_id] = dtrawlBMS_id;
    bm->Fisheries_Indices[SGcat_id][SGptrawl_id] = ptrawlPWN_id;
    bm->Fisheries_Indices[SGcat_id][SGtrawl3_id] = dtrawlFBP_id;
    bm->Fisheries_Indices[SGcat_id][SGtrawl4_id] = dtrawlFD_id;
    bm->Fisheries_Indices[SGcat_id][SGtrawl5_id] = dtrawlFDO_id;
    bm->Fisheries_Indices[SGcat_id][SGtrap_id] = trapFDE_id;
    bm->Fisheries_Indices[SGcat_id][tot_target_id] = 1;
    bm->Fisheries_Indices[SGcat_id][max_num_fc_id] = 9;

    bm->Fisheries_Indices[BDcat_id][BDdredge_id] = dredgeBFS_id;
    bm->Fisheries_Indices[BDcat_id][BDdive_id] = diveBG_id;
    bm->Fisheries_Indices[BDcat_id][BDrec_id] = recfish_id;
    bm->Fisheries_Indices[BDcat_id][BDtrawl_id] = dtrawlFDB_id;
    bm->Fisheries_Indices[BDcat_id][BDtrawl2_id] = dtrawlFD_id;
    bm->Fisheries_Indices[BDcat_id][BDtrawl3_id] = dtrawlFDO_id;
    bm->Fisheries_Indices[BDcat_id][BDtrawl4_id] = dtrawlBMS_id;
    bm->Fisheries_Indices[BDcat_id][BDptrawl_id] = ptrawlPWN_id;
    bm->Fisheries_Indices[BDcat_id][BDtrawl5_id] = dtrawlFBP_id;
    bm->Fisheries_Indices[BDcat_id][BDtrap_id] = trapBMS_id;
    bm->Fisheries_Indices[BDcat_id][BDtrawl6_id] = dtrawlCEP_id;
    bm->Fisheries_Indices[BDcat_id][BDtrap2_id] = trapFDE_id;
    bm->Fisheries_Indices[BDcat_id][BDmow_id] = mowMA_id;
    bm->Fisheries_Indices[BDcat_id][tot_target_id] = 3;
    bm->Fisheries_Indices[BDcat_id][max_num_fc_id] = 13;

    bm->Fisheries_Indices[ZGcat_id][ZGrec_id] = recfish_id;
    bm->Fisheries_Indices[ZGcat_id][ZGtrawl_id] = dtrawlFDB_id;
    bm->Fisheries_Indices[ZGcat_id][ZGtrawl2_id] = dtrawlBMS_id;
    bm->Fisheries_Indices[ZGcat_id][ZGtrawl3_id] = dtrawlFD_id;
    bm->Fisheries_Indices[ZGcat_id][ZGptrawl_id] = ptrawlPWN_id;
    bm->Fisheries_Indices[ZGcat_id][ZGmidwc_id] = midwcCEP_id;
    bm->Fisheries_Indices[ZGcat_id][ZGjig_id] = jigCEP_id;
    bm->Fisheries_Indices[ZGcat_id][ZGseine_id] = pseineFP_id;
    bm->Fisheries_Indices[ZGcat_id][ZGtrawl4_id] = dtrawlFDO_id;
    bm->Fisheries_Indices[ZGcat_id][ZGmidwc2_id] = midwcFD_id;
    bm->Fisheries_Indices[ZGcat_id][ZGtrap_id] = trapFDE_id;
    bm->Fisheries_Indices[ZGcat_id][ZGmow_id] = mowMA_id;
    bm->Fisheries_Indices[ZGcat_id][tot_target_id] = 1;
    bm->Fisheries_Indices[ZGcat_id][max_num_fc_id] = 12;

    bm->Fisheries_Indices[ZLcat_id][ZLmidwc_id] = midwcZL_id;
    bm->Fisheries_Indices[ZLcat_id][ZLrec_id] = recfish_id;
    bm->Fisheries_Indices[ZLcat_id][ZLmidwc2_id] = midwcCEP_id;
    bm->Fisheries_Indices[ZLcat_id][ZLmidwc3_id] = midwcFP_id;
    bm->Fisheries_Indices[ZLcat_id][ZLdredge_id] = dredgeBFS_id;
    bm->Fisheries_Indices[ZLcat_id][ZLmidwc4_id] = midwcPWN_id;
    bm->Fisheries_Indices[ZLcat_id][ZLptrawl_id] = ptrawlPWN_id;
    bm->Fisheries_Indices[ZLcat_id][ZLjig_id] = jigCEP_id;
    bm->Fisheries_Indices[ZLcat_id][ZLseine_id] = pseineFP_id;
    bm->Fisheries_Indices[ZLcat_id][ZLtrawl_id] = dtrawlFD_id;
    bm->Fisheries_Indices[ZLcat_id][ZLtrawl2_id] = dtrawlFDB_id;
    bm->Fisheries_Indices[ZLcat_id][ZLtrawl3_id] = dtrawlFDO_id;
    bm->Fisheries_Indices[ZLcat_id][ZLmidwc5_id] = midwcFD_id;
    bm->Fisheries_Indices[ZLcat_id][ZLtrap_id] = trapFDE_id;
    bm->Fisheries_Indices[ZLcat_id][ZLmow_id] = mowMA_id;
    bm->Fisheries_Indices[ZLcat_id][tot_target_id] = 2;
    bm->Fisheries_Indices[ZLcat_id][max_num_fc_id] = 15;

    bm->Fisheries_Indices[MBcat_id][MBrec_id] = recfish_id;
    bm->Fisheries_Indices[MBcat_id][MBtrawl_id] = dtrawlFDB_id;
    bm->Fisheries_Indices[MBcat_id][MBtrawl2_id] = dtrawlFD_id;
    bm->Fisheries_Indices[MBcat_id][MBtrawl3_id] = dtrawlFDO_id;
    bm->Fisheries_Indices[MBcat_id][MBtrawl4_id] = dtrawlBMS_id;
    bm->Fisheries_Indices[MBcat_id][MBptrawl_id] = ptrawlPWN_id;
    bm->Fisheries_Indices[MBcat_id][MBtrawl5_id] = dtrawlFBP_id;
    bm->Fisheries_Indices[MBcat_id][MBtrap_id] = trapFDE_id;
    bm->Fisheries_Indices[MBcat_id][tot_target_id] = 1;
    bm->Fisheries_Indices[MBcat_id][max_num_fc_id] = 8;

    /* Identify matchup of complete fisheries list with fisheries targeting each
    group - used in parameter readin and then freed */
    bm->FisheriesID[FPL_id][midwcCEP_id] = FPLmidwc2_id;
    bm->FisheriesID[FPL_id][jigCEP_id] = FPLjig_id;
    bm->FisheriesID[FPL_id][midwcFP_id] = FPLmidwc_id;
    bm->FisheriesID[FPL_id][pseineFVO_id] = FPLpseine2_id;
    bm->FisheriesID[FPL_id][pseineFP_id] = FPLpseine_id;
    bm->FisheriesID[FPL_id][dtrawlBMS_id] = FPLtrawl4_id;
    bm->FisheriesID[FPL_id][dtrawlFD_id] = FPLtrawl3_id;
    bm->FisheriesID[FPL_id][dtrawlFDB_id] = FPLtrawl2_id;
    bm->FisheriesID[FPL_id][midwcFD_id] = FPLmidwc4_id;
    bm->FisheriesID[FPL_id][dseineFDB_id] = FPLdseine_id;
    bm->FisheriesID[FPL_id][dtrawlFBP_id] = FPLtrawl_id;
    bm->FisheriesID[FPL_id][midwcPWN_id] = FPLmidwc3_id;
    bm->FisheriesID[FPL_id][recfish_id] = FPLrec_id;

    bm->FisheriesID[FPS_id][midwcCEP_id] = FPSmidwc2_id;
    bm->FisheriesID[FPS_id][jigCEP_id] = FPSjig_id;
    bm->FisheriesID[FPS_id][midwcFP_id] = FPSmidwc_id;
    bm->FisheriesID[FPS_id][pseineFP_id] = FPSpseine_id;
    bm->FisheriesID[FPL_id][dtrawlBMS_id] = FPStrawl2_id;
    bm->FisheriesID[FPS_id][dtrawlFD_id] = FPStrawl3_id;
    bm->FisheriesID[FPS_id][dtrawlFDB_id] = FPStrawl4_id;
    bm->FisheriesID[FPS_id][midwcFD_id] = FPSmidwc4_id;
    bm->FisheriesID[FPS_id][ptrawlPWN_id] = FPSptrawl_id;
    bm->FisheriesID[FPS_id][dtrawlFBP_id] = FPStrawl_id;
    bm->FisheriesID[FPS_id][midwcPWN_id] = FPSmidwc3_id;
    bm->FisheriesID[FPS_id][recfish_id] = FPSrec_id;

    bm->FisheriesID[FPO_id][midwcCEP_id] = FPOmidwc2_id;
    bm->FisheriesID[FPO_id][jigCEP_id] = FPOjig_id;
    bm->FisheriesID[FPO_id][midwcFP_id] = FPOmidwc_id;
    bm->FisheriesID[FPO_id][pseineFP_id] = FPOpseine_id;
    bm->FisheriesID[FPL_id][dtrawlBMS_id] = FPOtrawl2_id;
    bm->FisheriesID[FPO_id][dtrawlFD_id] = FPOtrawl3_id;
    bm->FisheriesID[FPO_id][dtrawlFDB_id] = FPOtrawl4_id;
    bm->FisheriesID[FPO_id][dseineFDB_id] = FPOdseine_id;
    bm->FisheriesID[FPO_id][pseineFVS_id] = FPOpseine2_id;
    bm->FisheriesID[FPO_id][midwcFD_id] = FPOmidwc4_id;
    bm->FisheriesID[FPO_id][ptrawlPWN_id] = FPOptrawl_id;
    bm->FisheriesID[FPO_id][dtrawlFBP_id] = FPOtrawl_id;
    bm->FisheriesID[FPO_id][midwcPWN_id] = FPOmidwc3_id;
    bm->FisheriesID[FPO_id][trapFDE_id] = FPOtrap_id;
    bm->FisheriesID[FPO_id][dlineFDE_id] = FPOdline_id;
    bm->FisheriesID[FPO_id][netFDE_id] = FPOnet_id;
    bm->FisheriesID[FPO_id][recfish_id] = FPOrec_id;

    bm->FisheriesID[FVD_id][netFD_id] = FVDnet_id;
    bm->FisheriesID[FVD_id][dtrawlCEP_id] = FVDtrawl2_id;
    bm->FisheriesID[FVD_id][dtrawlFD_id] = FVDtrawl_id;
    bm->FisheriesID[FVD_id][dtrawlFDB_id] = FVDtrawl3_id;
    bm->FisheriesID[FVD_id][dtrawlFDO_id] = FVDtrawl4_id;
    bm->FisheriesID[FVD_id][midwcFD_id] = FVDmidwc_id;
    bm->FisheriesID[FVD_id][dlineFD_id] = FVDdline_id;
    bm->FisheriesID[FVD_id][dlineFVS_id] = FVDdline2_id;
    bm->FisheriesID[FVD_id][ptrawlPWN_id] = FVDptrawl_id;
    bm->FisheriesID[FVD_id][trapFDE_id] = FVDtrap_id;
    bm->FisheriesID[FVD_id][dlineFDE_id] = FVDdline3_id;
    bm->FisheriesID[FVD_id][mowMA_id] = FVDmow_id;
    bm->FisheriesID[FVD_id][recfish_id] = FVDrec_id;

    bm->FisheriesID[FVV_id][dtrawlCEP_id] = FVVtrawl4_id;
    bm->FisheriesID[FVV_id][dtrawlFD_id] = FVVtrawl_id;
    bm->FisheriesID[FVV_id][dtrawlFDB_id] = FVVtrawl2_id;
    bm->FisheriesID[FVV_id][dtrawlFDO_id] = FVVtrawl3_id;
    bm->FisheriesID[FVV_id][dlineFD_id] = FVVdline_id;
    bm->FisheriesID[FVV_id][dlineFVS_id] = FVVdline2_id;
    bm->FisheriesID[FVV_id][ptrawlPWN_id] = FVVptrawl_id;
    bm->FisheriesID[FVV_id][recfish_id] = FVVrec_id;

    bm->FisheriesID[FVS_id][midwcFP_id] = FVSmidwc_id;
    bm->FisheriesID[FVS_id][netSH_id] = FVSnet2_id;
    bm->FisheriesID[FVS_id][pseineFP_id] = FVSseine_id;
    bm->FisheriesID[FVS_id][trapFD_id] = FVStrap_id;
    bm->FisheriesID[FVS_id][dtrawlFD_id] = FVStrawl_id;
    bm->FisheriesID[FVS_id][dtrawlFDB_id] = FVStrawl2_id;
    bm->FisheriesID[FVS_id][dtrawlFDO_id] = FVStrawl3_id;
    bm->FisheriesID[FVS_id][dseineFDB_id] = FVSdseine_id;
    bm->FisheriesID[FVS_id][dlineFVS_id] = FVSdline_id;
    bm->FisheriesID[FVS_id][pseineFVS_id] = FVSpseine_id;
    bm->FisheriesID[FVS_id][ptrawlPWN_id] = FVSptrawl_id;
    bm->FisheriesID[FVS_id][dtrawlFBP_id] = FVStrawl4_id;
    bm->FisheriesID[FVS_id][trapFDE_id] = FVStrap2_id;
    bm->FisheriesID[FVS_id][dlineFDE_id] = FVSdline2_id;
    bm->FisheriesID[FVS_id][netFDE_id] = FVSnet_id;
    bm->FisheriesID[FVS_id][recfish_id] = FVSrec_id;

    bm->FisheriesID[FVT_id][midwcFP_id] = FVTmidwc_id;
    bm->FisheriesID[FVT_id][netFD_id] = FVTnet_id;
    bm->FisheriesID[FVT_id][plineFVO_id] = FVTpline_id;
    bm->FisheriesID[FVT_id][pseineFVO_id] = FVTpseine_id;
    bm->FisheriesID[FVT_id][dtrawlBMS_id] = FVTtrawl_id;
    bm->FisheriesID[FVT_id][dlineFD_id] = FVTdline_id;
    bm->FisheriesID[FVT_id][pseineFVS_id] = FVTpseine2_id;
    bm->FisheriesID[FVT_id][dtrawlFBP_id] = FVTtrawl2_id;
    bm->FisheriesID[FVT_id][trapFDE_id] = FVTtrap_id;
    bm->FisheriesID[FVT_id][recfish_id] = FVTrec_id;

    bm->FisheriesID[FVO_id][midwcFP_id] = FVOmidwc_id;
    bm->FisheriesID[FVO_id][netFD_id] = FVOnet2_id;
    bm->FisheriesID[FVO_id][netSH_id] = FVOnet_id;
    bm->FisheriesID[FVO_id][plineFVO_id] = FVOpline_id;
    bm->FisheriesID[FVO_id][pseineFVO_id] = FVOpseine_id;
    bm->FisheriesID[FVO_id][dtrawlFDB_id] = FVOtrawl2_id;
    bm->FisheriesID[FVO_id][dtrawlBMS_id] = FVOtrawl_id;
    bm->FisheriesID[FVO_id][dseineFDB_id] = FVOdseine_id;
    bm->FisheriesID[FVO_id][pseineFVS_id] = FVOpseine2_id;
    bm->FisheriesID[FVO_id][trapFDE_id] = FVOtrap_id;
    bm->FisheriesID[FVO_id][netFDE_id] = FVOnet3_id;
    bm->FisheriesID[FVO_id][recfish_id] = FVOrec_id;

    bm->FisheriesID[FVB_id][midwcCEP_id] = FVBmidwc2_id;
    bm->FisheriesID[FVB_id][jigCEP_id] = FVBjig_id;
    bm->FisheriesID[FVB_id][midwcFP_id] = FVBmidwc_id;
    bm->FisheriesID[FVB_id][dredgeBFS_id] = FVBdredge_id;
    bm->FisheriesID[FVB_id][netFD_id] = FVBnet2_id;
    bm->FisheriesID[FVB_id][pseineFVO_id] = FVBseine2_id;
    bm->FisheriesID[FVB_id][pseineFP_id] = FVBseine3_id;
    bm->FisheriesID[FVB_id][dtrawlBMS_id] = FVBtrawl4_id;
    bm->FisheriesID[FVB_id][dtrawlCEP_id] = FVBtrawl3_id;
    bm->FisheriesID[FVB_id][dtrawlFD_id] = FVBtrawl_id;
    bm->FisheriesID[FVB_id][dtrawlFDB_id] = FVBtrawl2_id;
    bm->FisheriesID[FVB_id][dtrawlFDO_id] = FVBtrawl5_id;
    bm->FisheriesID[FVB_id][midwcFD_id] = FVBmidwc3_id;
    bm->FisheriesID[FVB_id][dlineFD_id] = FVBline2_id;
    bm->FisheriesID[FVB_id][dlineFVS_id] = FVBline_id;
    bm->FisheriesID[FVB_id][pseineFVS_id] = FVBseine_id;
    bm->FisheriesID[FVB_id][ptrawlPWN_id] = FVBptrawl_id;
    bm->FisheriesID[FVB_id][dtrawlFBP_id] = FVBtrawl6_id;
    bm->FisheriesID[FVB_id][trapFDE_id] = FVBtrap_id;
    bm->FisheriesID[FVB_id][netFDE_id] = FVBnet_id;
    bm->FisheriesID[FVB_id][recfish_id] = FVBrec_id;

    bm->FisheriesID[FMM_id][midwcCEP_id] = FMMmidwc2_id;
    bm->FisheriesID[FMM_id][midwcFP_id] = FMMmidwc3_id;
    bm->FisheriesID[FMM_id][pseineFP_id] = FMMseine_id;
    bm->FisheriesID[FMM_id][trapBMS_id] = FMMtrap2_id;
    bm->FisheriesID[FMM_id][trapFD_id] = FMMtrap3_id;
    bm->FisheriesID[FMM_id][dtrawlCEP_id] = FMMtrawl2_id;
    bm->FisheriesID[FMM_id][dtrawlFD_id] = FMMtrawl_id;
    bm->FisheriesID[FMM_id][dtrawlFDO_id] = FMMtrawl3_id;
    bm->FisheriesID[FMM_id][midwcFD_id] = FMMmidwc_id;
    bm->FisheriesID[FMM_id][ptrawlPWN_id] = FMMptrawl_id;
    bm->FisheriesID[FMM_id][trapFDE_id] = FMMtrap_id;
    bm->FisheriesID[FMM_id][recfish_id] = FMMrec_id;

    bm->FisheriesID[FMN_id][midwcCEP_id] = FMNmidwc2_id;
    bm->FisheriesID[FMN_id][trapBMS_id] = FMNtrap2_id;
    bm->FisheriesID[FMN_id][trapFD_id] = FMNtrap_id;
    bm->FisheriesID[FMN_id][dtrawlFD_id] = FMNtrawl_id;
    bm->FisheriesID[FMN_id][dtrawlFDB_id] = FMNtrawl2_id;
    bm->FisheriesID[FMN_id][dtrawlFDO_id] = FMNtrawl3_id;
    bm->FisheriesID[FMN_id][midwcFD_id] = FMNmidwc_id;
    bm->FisheriesID[FMN_id][dlineFVS_id] = FMNline2_id;
    bm->FisheriesID[FMN_id][ptrawlPWN_id] = FMNptrawl_id;
    bm->FisheriesID[FMN_id][trapFDE_id] = FMNtrap3_id;
    bm->FisheriesID[FMN_id][dlineFDE_id] = FMNline_id;
    bm->FisheriesID[FMN_id][recfish_id] = FMNrec_id;

    bm->FisheriesID[FBP_id][midwcCEP_id] = FBPmidwc2_id;
    bm->FisheriesID[FBP_id][midwcFP_id] = FBPmidwc_id;
    bm->FisheriesID[FBP_id][netFD_id] = FBPnet_id;
    bm->FisheriesID[FBP_id][pseineFP_id] = FBPpseine_id;
    bm->FisheriesID[FBP_id][dtrawlCEP_id] = FBPtrawl2_id;
    bm->FisheriesID[FBP_id][dtrawlFD_id] = FBPtrawl3_id;
    bm->FisheriesID[FBP_id][dtrawlFDO_id] = FBPtrawl4_id;
    bm->FisheriesID[FBP_id][midwcFD_id] = FBPmidwc4_id;
    bm->FisheriesID[FBP_id][midwcPWN_id] = FBPmidwc3_id;
    bm->FisheriesID[FBP_id][ptrawlPWN_id] = FBPptrawl_id;
    bm->FisheriesID[FBP_id][dtrawlFBP_id] = FBPtrawl_id;
    bm->FisheriesID[FBP_id][recfish_id] = FBPrec_id;

    bm->FisheriesID[FDD_id][netFD_id] = FDDnet_id;
    bm->FisheriesID[FDD_id][trapBMS_id] = FDDtrap3_id;
    bm->FisheriesID[FDD_id][trapFD_id] = FDDtrap_id;
    bm->FisheriesID[FDD_id][dtrawlCEP_id] = FDDtrawl2_id;
    bm->FisheriesID[FDD_id][dtrawlFD_id] = FDDtrawl_id;
    bm->FisheriesID[FDD_id][dtrawlFDO_id] = FDDtrawl3_id;
    bm->FisheriesID[FDD_id][midwcFD_id] = FDDmidwc_id;
    bm->FisheriesID[FDD_id][dlineFD_id] = FDDdline_id;
    bm->FisheriesID[FDD_id][ptrawlPWN_id] = FDDptrawl_id;
    bm->FisheriesID[FDD_id][dlineFDE_id] = FDDdline2_id;
    bm->FisheriesID[FDD_id][netFDE_id] = FDDnet2_id;
    bm->FisheriesID[FDD_id][trapFDE_id] = FDDtrap2_id;
    bm->FisheriesID[FDD_id][recfish_id] = FDDrec_id;

    bm->FisheriesID[FDS_id][midwcCEP_id] = FDSmidwc_id;
    bm->FisheriesID[FDS_id][netFD_id] = FDSnet_id;
    bm->FisheriesID[FDS_id][netSH_id] = FDSnet3_id;
    bm->FisheriesID[FDS_id][trapBMS_id] = FDStrap_id;
    bm->FisheriesID[FDS_id][trapFD_id] = FDStrap2_id;
    bm->FisheriesID[FDS_id][dtrawlBMS_id] = FDStrawl4_id;
    bm->FisheriesID[FDS_id][dtrawlCEP_id] = FDStrawl5_id;
    bm->FisheriesID[FDS_id][dtrawlFD_id] = FDStrawl2_id;
    bm->FisheriesID[FDS_id][dtrawlFDB_id] = FDStrawl_id;
    bm->FisheriesID[FDS_id][dtrawlFDO_id] = FDStrawl3_id;
    bm->FisheriesID[FDS_id][midwcFD_id] = FDSmidwc2_id;
    bm->FisheriesID[FDS_id][dseineFDB_id] = FDSdseine_id;
    bm->FisheriesID[FDS_id][dlineFD_id] = FDSline_id;
    bm->FisheriesID[FDS_id][dlineFVS_id] = FDSline2_id;
    bm->FisheriesID[FDS_id][pseineFVS_id] = FDSpseine_id;
    bm->FisheriesID[FDS_id][ptrawlPWN_id] = FDSptrawl_id;
    bm->FisheriesID[FDS_id][trapFDE_id] = FDStrap3_id;
    bm->FisheriesID[FDS_id][dlineFDE_id] = FDSline3_id;
    bm->FisheriesID[FDS_id][netFDE_id] = FDSnet2_id;
    bm->FisheriesID[FDS_id][mowMA_id] = FDSmow_id;
    bm->FisheriesID[FDS_id][recfish_id] = FDSrec_id;

    bm->FisheriesID[FDE_id][midwcCEP_id] = FDEmidwc4_id;
    bm->FisheriesID[FDE_id][midwcFP_id] = FDEmidwc_id;
    bm->FisheriesID[FDE_id][pseineFP_id] = FDEseine_id;
    bm->FisheriesID[FDE_id][dtrawlFD_id] = FDEtrawl3_id;
    bm->FisheriesID[FDE_id][dtrawlFDB_id] = FDEtrawl_id;
    bm->FisheriesID[FDE_id][dseineFDB_id] = FDEdseine_id;
    bm->FisheriesID[FDE_id][midwcFD_id] = FDEmidwc2_id;
    bm->FisheriesID[FDE_id][midwcPWN_id] = FDEmidwc3_id;
    bm->FisheriesID[FDE_id][ptrawlPWN_id] = FDEptrawl_id;
    bm->FisheriesID[FDE_id][dtrawlFBP_id] = FDEtrawl2_id;
    bm->FisheriesID[FDE_id][trapFDE_id] = FDEtrap_id;
    bm->FisheriesID[FDE_id][dlineFDE_id] = FDEline_id;
    bm->FisheriesID[FDE_id][netFDE_id] = FDEnet_id;
    bm->FisheriesID[FDE_id][mowMA_id] = FDEmow_id;
    bm->FisheriesID[FDE_id][recfish_id] = FDErec_id;

    bm->FisheriesID[FDF_id][dredgeBFS_id] = FDFdredge_id;
    bm->FisheriesID[FDF_id][netFD_id] = FDFnet_id;
    bm->FisheriesID[FDF_id][netSH_id] = FDFnet2_id;
    bm->FisheriesID[FDF_id][trapBMS_id] = FDFtrap_id;
    bm->FisheriesID[FDF_id][trapFD_id] = FDFtrap2_id;
    bm->FisheriesID[FDF_id][dtrawlCEP_id] = FDFtrawl2_id;
    bm->FisheriesID[FDF_id][dtrawlFD_id] = FDFtrawl_id;
    bm->FisheriesID[FDF_id][dtrawlFDB_id] = FDFtrawl3_id;
    bm->FisheriesID[FDF_id][dtrawlFDO_id] = FDFtrawl4_id;
    bm->FisheriesID[FDF_id][dlineFD_id] = FDFline_id;
    bm->FisheriesID[FDF_id][dlineFVS_id] = FDFline2_id;
    bm->FisheriesID[FDF_id][ptrawlPWN_id] = FDFptrawl_id;
    bm->FisheriesID[FDF_id][trapFDE_id] = FDFtrap3_id;
    bm->FisheriesID[FDF_id][dlineFDE_id] = FDFline3_id;
    bm->FisheriesID[FDF_id][mowMA_id] = FDFmow_id;
    bm->FisheriesID[FDF_id][recfish_id] = FDFrec_id;

    bm->FisheriesID[FDM_id][trapBMS_id] = FDMtrap_id;
    bm->FisheriesID[FDM_id][dtrawlFD_id] = FDMtrawl_id;
    bm->FisheriesID[FDM_id][dtrawlFDO_id] = FDMtrawl2_id;
    bm->FisheriesID[FDM_id][dtrawlFDB_id] = FDMtrawl3_id;
    bm->FisheriesID[FDM_id][dseineFDB_id] = FDMdseine_id;
    bm->FisheriesID[FDM_id][pseineFVS_id] = FDMpseine_id;
    bm->FisheriesID[FDM_id][trapFDE_id] = FDMtrap2_id;
    bm->FisheriesID[FDM_id][dlineFDE_id] = FDMdline_id;
    bm->FisheriesID[FDM_id][netFDE_id] = FDMnet_id;
    bm->FisheriesID[FDM_id][recfish_id] = FDMrec_id;

    bm->FisheriesID[FDP_id][midwcCEP_id] = FDPmidwc_id;
    bm->FisheriesID[FDP_id][netSH_id] = FDPnet_id;
    bm->FisheriesID[FDP_id][trapBMS_id] = FDPtrap_id;
    bm->FisheriesID[FDP_id][trapFD_id] = FDPtrap2_id;
    bm->FisheriesID[FDP_id][dtrawlFD_id] = FDPtrawl_id;
    bm->FisheriesID[FDP_id][dtrawlFDB_id] = FDPtrawl2_id;
    bm->FisheriesID[FDP_id][dtrawlFDO_id] = FDPtrawl3_id;
    bm->FisheriesID[FDP_id][midwcFD_id] = FDPmidwc2_id;
    bm->FisheriesID[FDP_id][dlineFVS_id] = FDPline_id;
    bm->FisheriesID[FDP_id][pseineFVS_id] = FDPpseine_id;
    bm->FisheriesID[FDP_id][ptrawlPWN_id] = FDPptrawl_id;
    bm->FisheriesID[FDP_id][trapFDE_id] = FDPtrap3_id;
    bm->FisheriesID[FDP_id][dlineFDE_id] = FDPline2_id;
    bm->FisheriesID[FDP_id][recfish_id] = FDPrec_id;

    bm->FisheriesID[FDB_id][midwcCEP_id] = FDBmidwc3_id;
    bm->FisheriesID[FDB_id][midwcFP_id] = FDBmidwc_id;
    bm->FisheriesID[FDB_id][dtrawlCEP_id] = FDBtrawl3_id;
    bm->FisheriesID[FDB_id][dtrawlFD_id] = FDBtrawl2_id;
    bm->FisheriesID[FDB_id][dtrawlFDB_id] = FDBtrawl_id;
    bm->FisheriesID[FDB_id][dtrawlFDO_id] = FDBtrawl4_id;
    bm->FisheriesID[FDB_id][midwcFD_id] = FDBmidwc4_id;
    bm->FisheriesID[FDB_id][dseineFDB_id] = FDBdseine_id;
    bm->FisheriesID[FDB_id][dlineFVS_id] = FDBdline2_id;
    bm->FisheriesID[FDB_id][pseineFVS_id] = FDBpseine_id;
    bm->FisheriesID[FDB_id][midwcPWN_id] = FDBmidwc2_id;
    bm->FisheriesID[FDB_id][ptrawlPWN_id] = FDBptrawl_id;
    bm->FisheriesID[FDB_id][dtrawlFBP_id] = FDBtrawl5_id;
    bm->FisheriesID[FDB_id][trapFDE_id] = FDBtrap_id;
    bm->FisheriesID[FDB_id][dlineFDE_id] = FDBdline_id;
    bm->FisheriesID[FDB_id][netFDE_id] = FDBnet_id;
    bm->FisheriesID[FDB_id][mowMA_id] = FDBmow_id;
    bm->FisheriesID[FDB_id][recfish_id] = FDBrec_id;

    bm->FisheriesID[FDC_id][dredgeBFS_id] = FDCdredge_id;
    bm->FisheriesID[FDC_id][netFD_id] = FDCnet_id;
    bm->FisheriesID[FDC_id][trapBMS_id] = FDCtrap2_id;
    bm->FisheriesID[FDC_id][trapFD_id] = FDCtrap_id;
    bm->FisheriesID[FDC_id][dtrawlCEP_id] = FDCtrawl3_id;
    bm->FisheriesID[FDC_id][dtrawlFD_id] = FDCtrawl_id;
    bm->FisheriesID[FDC_id][dtrawlFDB_id] = FDCtrawl5_id;
    bm->FisheriesID[FDC_id][dtrawlFDO_id] = FDCtrawl4_id;
    bm->FisheriesID[FDC_id][dlineFD_id] = FDCdline_id;
    bm->FisheriesID[FDC_id][ptrawlPWN_id] = FDCptrawl_id;
    bm->FisheriesID[FDC_id][dtrawlFBP_id] = FDCtrawl2_id;
    bm->FisheriesID[FDC_id][trapFDE_id] = FDCtrap3_id;
    bm->FisheriesID[FDC_id][mowMA_id] = FDCmow_id;
    bm->FisheriesID[FDC_id][recfish_id] = FDCrec_id;

    bm->FisheriesID[FDO_id][netFD_id] = FDOnet_id;
    bm->FisheriesID[FDO_id][dtrawlFD_id] = FDOtrawl2_id;
    bm->FisheriesID[FDO_id][dtrawlFDO_id] = FDOtrawl_id;
    bm->FisheriesID[FDO_id][ptrawlPWN_id] = FDOptrawl_id;
    bm->FisheriesID[FDO_id][trapFDE_id] = FDOtrap_id;
    bm->FisheriesID[FDO_id][recfish_id] = FDOrec_id;

    bm->FisheriesID[SHB_id][midwcFP_id] = SHBmidwc_id;
    bm->FisheriesID[SHB_id][netFD_id] = SHBnet2_id;
    bm->FisheriesID[SHB_id][netSH_id] = SHBnet_id;
    bm->FisheriesID[SHB_id][trapBMS_id] = SHBtrap_id;
    bm->FisheriesID[SHB_id][trapFD_id] = SHBtrap2_id;
    bm->FisheriesID[SHB_id][dtrawlCEP_id] = SHBtrawl4_id;
    bm->FisheriesID[SHB_id][dtrawlFD_id] = SHBtrawl2_id;
    bm->FisheriesID[SHB_id][dtrawlFDB_id] = SHBtrawl_id;
    bm->FisheriesID[SHB_id][dtrawlFDO_id] = SHBtrawl5_id;
    bm->FisheriesID[SHB_id][dseineFDB_id] = SHBdseine_id;
    bm->FisheriesID[SHB_id][midwcFD_id] = SHBmidwc2_id;
    bm->FisheriesID[SHB_id][dlineFD_id] = SHBdline2_id;
    bm->FisheriesID[SHB_id][dlineFVS_id] = SHBdline3_id;
    bm->FisheriesID[SHB_id][dlineSH_id] = SHBdline_id;
    bm->FisheriesID[SHB_id][ptrawlPWN_id] = SHBptrawl_id;
    bm->FisheriesID[SHB_id][dtrawlFBP_id] = SHBtrawl3_id;
    bm->FisheriesID[SHB_id][trapFDE_id] = SHBtrap3_id;
    bm->FisheriesID[SHB_id][dlineFDE_id] = SHBdline4_id;
    bm->FisheriesID[SHB_id][recfish_id] = SHBrec_id;

    bm->FisheriesID[SHD_id][netFD_id] = SHDnet2_id;
    bm->FisheriesID[SHD_id][netSH_id] = SHDnet_id;
    bm->FisheriesID[SHD_id][plineFVO_id] = SHDpline_id;
    bm->FisheriesID[SHD_id][pseineFVO_id] = SHDseine_id;
    bm->FisheriesID[SHD_id][dtrawlBMS_id] = SHDtrawl3_id;
    bm->FisheriesID[SHD_id][dtrawlFD_id] = SHDtrawl_id;
    bm->FisheriesID[SHD_id][dtrawlFDB_id] = SHDtrawl6_id;
    bm->FisheriesID[SHD_id][dtrawlFDO_id] = SHDtrawl4_id;
    bm->FisheriesID[SHD_id][dlineFD_id] = SHDdline2_id;
    bm->FisheriesID[SHD_id][dlineFVS_id] = SHDdline3_id;
    bm->FisheriesID[SHD_id][dlineSH_id] = SHDdline_id;
    bm->FisheriesID[SHD_id][ptrawlPWN_id] = SHDptrawl_id;
    bm->FisheriesID[SHD_id][dtrawlFBP_id] = SHDtrawl5_id;
    bm->FisheriesID[SHD_id][trapFDE_id] = SHDtrap_id;
    bm->FisheriesID[SHD_id][dlineFDE_id] = SHDdline4_id;
    bm->FisheriesID[SHD_id][recfish_id] = SHDrec_id;

    bm->FisheriesID[SHC_id][netFD_id] = SHCnet2_id;
    bm->FisheriesID[SHC_id][netSH_id] = SHCnet_id;
    bm->FisheriesID[SHC_id][dtrawlBMS_id] = SHCtrawl3_id;
    bm->FisheriesID[SHC_id][dtrawlFD_id] = SHCtrawl_id;
    bm->FisheriesID[SHC_id][dtrawlFDB_id] = SHCtrawl2_id;
    bm->FisheriesID[SHC_id][dtrawlFDO_id] = SHCtrawl4_id;
    bm->FisheriesID[SHC_id][dlineFD_id] = SHCdline2_id;
    bm->FisheriesID[SHC_id][dlineSH_id] = SHCdline_id;
    bm->FisheriesID[SHC_id][dtrawlFBP_id] = SHCtrawl5_id;
    bm->FisheriesID[SHC_id][dlineFDE_id] = SHCdline3_id;
    bm->FisheriesID[SHC_id][recfish_id] = SHCrec_id;

    bm->FisheriesID[SHP_id][midwcFP_id] = SHPmidwc_id;
    bm->FisheriesID[SHP_id][netFD_id] = SHPnet2_id;
    bm->FisheriesID[SHP_id][netSH_id] = SHPnet_id;
    bm->FisheriesID[SHP_id][plineFVO_id] = SHPline_id;
    bm->FisheriesID[SHP_id][dtrawlBMS_id] = SHPtrawl2_id;
    bm->FisheriesID[SHP_id][dlineFD_id] = SHPline2_id;
    bm->FisheriesID[SHP_id][dlineSH_id] = SHPline3_id;
    bm->FisheriesID[SHP_id][pseineFVS_id] = SHPseine_id;
    bm->FisheriesID[SHP_id][ptrawlPWN_id] = SHPptrawl_id;
    bm->FisheriesID[SHP_id][dtrawlFBP_id] = SHPtrawl_id;
    bm->FisheriesID[SHP_id][recfish_id] = SHPrec_id;

    bm->FisheriesID[SSK_id][netFD_id] = SSKnet_id;
    bm->FisheriesID[SSK_id][netSH_id] = SSKnet2_id;
    bm->FisheriesID[SSK_id][trapBMS_id] = SSKtrap_id;
    bm->FisheriesID[SSK_id][trapFD_id] = SSKtrap2_id;
    bm->FisheriesID[SSK_id][dtrawlBMS_id] = SSKtrawl4_id;
    bm->FisheriesID[SSK_id][dtrawlCEP_id] = SSKtrawl5_id;
    bm->FisheriesID[SSK_id][dtrawlFD_id] = SSKtrawl_id;
    bm->FisheriesID[SSK_id][dtrawlFDB_id] = SSKtrawl2_id;
    bm->FisheriesID[SSK_id][dtrawlFDO_id] = SSKtrawl6_id;
    bm->FisheriesID[SSK_id][dseineFDB_id] = SSKseine_id;
    bm->FisheriesID[SSK_id][dlineFD_id] = SSKdline_id;
    bm->FisheriesID[SSK_id][dlineFVS_id] = SSKdline2_id;
    bm->FisheriesID[SSK_id][pseineFVS_id] = SSKseine2_id;
    bm->FisheriesID[SSK_id][ptrawlPWN_id] = SSKptrawl_id;
    bm->FisheriesID[SSK_id][dtrawlFBP_id] = SSKtrawl3_id;
    bm->FisheriesID[SSK_id][trapFDE_id] = SSKtrap3_id;
    bm->FisheriesID[SSK_id][dlineFDE_id] = SSKdline3_id;
    bm->FisheriesID[SSK_id][recfish_id] = SSKrec_id;

    bm->FisheriesID[SHR_id][midwcCEP_id] = SHRmidwc_id;
    bm->FisheriesID[SHR_id][netSH_id] = SHRnet_id;
    bm->FisheriesID[SHR_id][dtrawlFD_id] = SHRtrawl_id;
    bm->FisheriesID[SHR_id][dtrawlFDB_id] = SHRtrawl2_id;
    bm->FisheriesID[SHR_id][dtrawlFDO_id] = SHRtrawl3_id;
    bm->FisheriesID[SHR_id][midwcFD_id] = SHRmidwc2_id;
    bm->FisheriesID[SHR_id][dlineFVS_id] = SHRline2_id;
    bm->FisheriesID[SHR_id][dlineSH_id] = SHRline_id;
    bm->FisheriesID[SHR_id][pseineFVS_id] = SHRseine_id;
    bm->FisheriesID[SHR_id][dtrawlFBP_id] = SHRtrawl4_id;
    bm->FisheriesID[SHR_id][trapFDE_id] = SHRtrap_id;
    bm->FisheriesID[SHR_id][netFDE_id] = SHRnet2_id;
    bm->FisheriesID[SHR_id][mowMA_id] = SHRmow_id;
    bm->FisheriesID[SHR_id][recfish_id] = SHRrec_id;

    bm->FisheriesID[SB_id][midwcFP_id] = SBmidwc_id;
    bm->FisheriesID[SB_id][netFD_id] = SBnet_id;
    bm->FisheriesID[SB_id][plineFVO_id] = SBline_id;
    bm->FisheriesID[SB_id][pseineFVO_id] = SBseine_id;
    bm->FisheriesID[SB_id][dtrawlBMS_id] = SBtrawl2_id;
    bm->FisheriesID[SB_id][dlineFD_id] = SBline2_id;
    bm->FisheriesID[SB_id][dlineFVS_id] = SBline4_id;
    bm->FisheriesID[SB_id][dlineSH_id] = SBline3_id;
    bm->FisheriesID[SB_id][pseineFVS_id] = SBseine2_id;
    bm->FisheriesID[SB_id][dtrawlFBP_id] = SBtrawl_id;
    bm->FisheriesID[SB_id][trapFDE_id] = SBtrap_id;
    bm->FisheriesID[SB_id][dlineFDE_id] = SBline5_id;
    bm->FisheriesID[SB_id][recfish_id] = SBrec_id;

    bm->FisheriesID[SP_id][midwcCEP_id] = SPmidwc_id;
    bm->FisheriesID[SP_id][jigCEP_id] = SPjig_id;
    bm->FisheriesID[SP_id][midwcFP_id] = SPmidwc2_id;
    bm->FisheriesID[SP_id][netFD_id] = SPnet_id;
    bm->FisheriesID[SP_id][netSH_id] = SPnet2_id;
    bm->FisheriesID[SP_id][pseineFVO_id] = SPseine_id;
    bm->FisheriesID[SP_id][pseineFP_id] = SPseine2_id;
    bm->FisheriesID[SP_id][dtrawlBMS_id] = SPtrawl_id;
    bm->FisheriesID[SP_id][dtrawlFD_id] = SPtrawl4_id;
    bm->FisheriesID[SP_id][dtrawlFDB_id] = SPtrawl5_id;
    bm->FisheriesID[SP_id][dtrawlFDO_id] = SPtrawl2_id;
    bm->FisheriesID[SP_id][midwcFD_id] = SPmidwc3_id;
    bm->FisheriesID[SP_id][pseineFVS_id] = SPseine3_id;
    bm->FisheriesID[SP_id][dtrawlFBP_id] = SPtrawl3_id;
    bm->FisheriesID[SP_id][trapFDE_id] = SPtrap_id;
    bm->FisheriesID[SP_id][netFDE_id] = SPnet3_id;
    bm->FisheriesID[SP_id][recfish_id] = SPrec_id;

    bm->FisheriesID[REP_id][netFD_id] = REPnet_id;
    bm->FisheriesID[REP_id][netSH_id] = REPnet2_id;
    bm->FisheriesID[REP_id][dtrawlFD_id] = REPtrawl2_id;
    bm->FisheriesID[REP_id][dtrawlFDB_id] = REPtrawl_id;
    bm->FisheriesID[REP_id][dlineFD_id] = REPline4_id;
    bm->FisheriesID[REP_id][dlineFVS_id] = REPline3_id;
    bm->FisheriesID[REP_id][dlineSH_id] = REPline2_id;
    bm->FisheriesID[REP_id][ptrawlPWN_id] = REPptrawl_id;
    bm->FisheriesID[REP_id][dlineFDE_id] = REPline_id;
    bm->FisheriesID[REP_id][trapFDE_id] = REPtrap_id;
    bm->FisheriesID[REP_id][recfish_id] = REPrec_id;

    bm->FisheriesID[PIN_id][midwcFP_id] = PINmidwc_id;
    bm->FisheriesID[PIN_id][netFD_id] = PINnet_id;
    bm->FisheriesID[PIN_id][dtrawlCEP_id] = PINtrawl2_id;
    bm->FisheriesID[PIN_id][dtrawlFD_id] = PINtrawl3_id;
    bm->FisheriesID[PIN_id][dtrawlFDB_id] = PINtrawl_id;
    bm->FisheriesID[PIN_id][cullPIN_id] = PINcull_id;
    bm->FisheriesID[PIN_id][ptrawlPWN_id] = PINptrawl_id;
    bm->FisheriesID[PIN_id][dtrawlFBP_id] = PINtrawl4_id;
    bm->FisheriesID[PIN_id][recfish_id] = PINrec_id;

    bm->FisheriesID[WDG_id][netFD_id] = WDGnet2_id;
    bm->FisheriesID[WDG_id][netSH_id] = WDGnet_id;
    bm->FisheriesID[WDG_id][trapBMS_id] = WDGtrap_id;
    bm->FisheriesID[WDG_id][ptrawlPWN_id] = WDGptrawl_id;
    bm->FisheriesID[WDG_id][recfish_id] = WDGrec_id;

    bm->FisheriesID[WHB_id][netFD_id] = WHBnet2_id;
    bm->FisheriesID[WHB_id][netSH_id] = WHBnet_id;
    bm->FisheriesID[WHB_id][plineFVO_id] = WHBline_id;
    bm->FisheriesID[WHB_id][trapBMS_id] = WHBtrap_id;
    bm->FisheriesID[WHB_id][dtrawlFD_id] = WHBtrawl_id;
    bm->FisheriesID[WHB_id][dlineFD_id] = WHBline2_id;
    bm->FisheriesID[WHB_id][cullPIN_id] = WHBcull_id;
    bm->FisheriesID[WHB_id][dtrawlFBP_id] = WHBtrawl2_id;
    bm->FisheriesID[WHB_id][trapFDE_id] = WHBtrap2_id;
    bm->FisheriesID[WHB_id][recfish_id] = WHBrec_id;

    bm->FisheriesID[WHT_id][netFD_id] = WHTnet2_id;
    bm->FisheriesID[WHT_id][netSH_id] = WHTnet_id;
    bm->FisheriesID[WHT_id][pseineFVO_id] = WHTpseine2_id;
    bm->FisheriesID[WHT_id][pseineFP_id] = WHTpseine_id;
    bm->FisheriesID[WHT_id][cullPIN_id] = WHTcull_id;
    bm->FisheriesID[WHT_id][trapFDE_id] = WHTtrap_id;
    bm->FisheriesID[WHT_id][ptrawlPWN_id] = WHTptrawl_id;
    bm->FisheriesID[WHT_id][recfish_id] = WHTrec_id;

    bm->FisheriesID[WHS_id][netFD_id] = WHSnet_id;
    bm->FisheriesID[WHS_id][netSH_id] = WHSnet2_id;
    bm->FisheriesID[WHS_id][pseineFVO_id] = WHSpseine_id;
    bm->FisheriesID[WHS_id][pseineFP_id] = WHSpseine2_id;
    bm->FisheriesID[WHS_id][trapFDE_id] = WHStrap_id;
    bm->FisheriesID[WHS_id][recfish_id] = WHSrec_id;

    /* Note the use of guild_ID not cat_id here is OK as is
    what's needed elsewhere (its also what cat_ids were
    reset to match guild_ids)
    */
    bm->FisheriesID[CEPguild_id][midwcCEP_id] = CEPmidwc_id;
    bm->FisheriesID[CEPguild_id][jigCEP_id] = CEPjig_id;
    bm->FisheriesID[CEPguild_id][midwcFP_id] = CEPmidwc2_id;
    bm->FisheriesID[CEPguild_id][dredgeBFS_id] = CEPdredge_id;
    bm->FisheriesID[CEPguild_id][pseineFP_id] = CEPseine_id;
    bm->FisheriesID[CEPguild_id][trapBMS_id] = CEPtrap_id;
    bm->FisheriesID[CEPguild_id][dtrawlBMS_id] = CEPtrawl3_id;
    bm->FisheriesID[CEPguild_id][dtrawlCEP_id] = CEPtrawl_id;
    bm->FisheriesID[CEPguild_id][dtrawlFD_id] = CEPtrawl4_id;
    bm->FisheriesID[CEPguild_id][dtrawlFDB_id] = CEPtrawl5_id;
    bm->FisheriesID[CEPguild_id][dtrawlFDO_id] = CEPmidwc2_id;
    bm->FisheriesID[CEPguild_id][midwcFD_id] = CEPmidwc4_id;
    bm->FisheriesID[CEPguild_id][midwcPWN_id] = CEPmidwc3_id;
    bm->FisheriesID[CEPguild_id][trapFDE_id] = CEPtrap2_id;
    bm->FisheriesID[CEPguild_id][recfish_id] = CEPrec_id;

    bm->FisheriesID[PWNguild_id][midwcCEP_id] = PWNmidwc2_id;
    bm->FisheriesID[PWNguild_id][midwcFP_id] = PWNmidwc3_id;
    bm->FisheriesID[PWNguild_id][dredgeBFS_id] = PWNdredge_id;
    bm->FisheriesID[PWNguild_id][trapBMS_id] = PWNtrap_id;
    bm->FisheriesID[PWNguild_id][dtrawlCEP_id] = PWNtrawl_id;
    bm->FisheriesID[PWNguild_id][dtrawlFD_id] = PWNtrawl2_id;
    bm->FisheriesID[PWNguild_id][dtrawlFDB_id] = PWNtrawl3_id;
    bm->FisheriesID[PWNguild_id][dtrawlFDO_id] = PWNtrawl4_id;
    bm->FisheriesID[PWNguild_id][midwcFD_id] = PWNmidwc4_id;
    bm->FisheriesID[PWNguild_id][midwcPWN_id] = PWNmidwc_id;
    bm->FisheriesID[PWNguild_id][ptrawlPWN_id] = PWNptrawl_id;
    bm->FisheriesID[PWNguild_id][trapFDE_id] = PWNtrap2_id;
    bm->FisheriesID[PWNguild_id][mowMA_id] = PWNmow_id;
    bm->FisheriesID[PWNguild_id][recfish_id] = PWNrec_id;

    bm->FisheriesID[BFSguild_id][dredgeBFS_id] = BFSdredge_id;
    bm->FisheriesID[BFSguild_id][dtrawlBMS_id] = BFStrawl3_id;
    bm->FisheriesID[BFSguild_id][dtrawlCEP_id] = BFStrawl4_id;
    bm->FisheriesID[BFSguild_id][dtrawlFD_id] = BFStrawl5_id;
    bm->FisheriesID[BFSguild_id][dtrawlFDB_id] = BFStrawl_id;
    bm->FisheriesID[BFSguild_id][dtrawlFDO_id] = BFStrawl6_id;
    bm->FisheriesID[BFSguild_id][ptrawlPWN_id] = BFSptrawl_id;
    bm->FisheriesID[BFSguild_id][dtrawlFBP_id] = BFStrawl2_id;
    bm->FisheriesID[BFSguild_id][trapFDE_id] = BFStrap_id;
    bm->FisheriesID[BFSguild_id][recfish_id] = BFSrec_id;

    bm->FisheriesID[BFFguild_id][dredgeBFS_id] = BFFdredge_id;
    bm->FisheriesID[BFFguild_id][dtrawlBMS_id] = BFFtrawl3_id;
    bm->FisheriesID[BFFguild_id][dtrawlCEP_id] = BFFtrawl4_id;
    bm->FisheriesID[BFFguild_id][dtrawlFD_id] = BFFtrawl5_id;
    bm->FisheriesID[BFFguild_id][dtrawlFDB_id] = BFFtrawl_id;
    bm->FisheriesID[BFFguild_id][dtrawlFDO_id] = BFFtrawl6_id;
    bm->FisheriesID[BFFguild_id][diveBG_id] = BFFdive_id;
    bm->FisheriesID[BFFguild_id][ptrawlPWN_id] = BFFptrawl_id;
    bm->FisheriesID[BFFguild_id][dtrawlFBP_id] = BFFtrawl2_id;
    bm->FisheriesID[BFFguild_id][trapFDE_id] = BFFtrap_id;
    bm->FisheriesID[BFFguild_id][mowMA_id] = BFFmow_id;
    bm->FisheriesID[BFFguild_id][recfish_id] = BFFrec_id;

    bm->FisheriesID[BFDguild_id][dredgeBFS_id] = BFDdredge_id;
    bm->FisheriesID[BFDguild_id][dtrawlBMS_id] = BFDtrawl3_id;
    bm->FisheriesID[BFDguild_id][dtrawlCEP_id] = BFDtrawl4_id;
    bm->FisheriesID[BFDguild_id][dtrawlFD_id] = BFDtrawl_id;
    bm->FisheriesID[BFDguild_id][dtrawlFDB_id] = BFDtrawl6_id;
    bm->FisheriesID[BFDguild_id][dtrawlFDO_id] = BFDtrawl2_id;
    bm->FisheriesID[BFDguild_id][ptrawlPWN_id] = BFDptrawl_id;
    bm->FisheriesID[BFDguild_id][dtrawlFBP_id] = BFDtrawl5_id;
    bm->FisheriesID[BFDguild_id][trapFDE_id] = BFDtrap_id;
    bm->FisheriesID[BFDguild_id][recfish_id] = BFDrec_id;

    bm->FisheriesID[BGguild_id][dredgeBFS_id] = BGdredge_id;
    bm->FisheriesID[BGguild_id][trapBMS_id] = BGtrap_id;
    bm->FisheriesID[BGguild_id][dtrawlBMS_id] = BGtrawl_id;
    bm->FisheriesID[BGguild_id][dtrawlCEP_id] = BGtrawl2_id;
    bm->FisheriesID[BGguild_id][dtrawlFD_id] = BGtrawl3_id;
    bm->FisheriesID[BGguild_id][dtrawlFDB_id] = BGtrawl4_id;
    bm->FisheriesID[BGguild_id][dtrawlFDO_id] = BGtrawl5_id;
    bm->FisheriesID[BGguild_id][diveBG_id] = BGdive_id;
    bm->FisheriesID[BGguild_id][ptrawlPWN_id] = BGptrawl_id;
    bm->FisheriesID[BGguild_id][trapFDE_id] = BGtrap2_id;
    bm->FisheriesID[BGguild_id][recfish_id] = BGrec_id;

    bm->FisheriesID[BMSguild_id][dredgeBFS_id] = BMSdredge_id;
    bm->FisheriesID[BMSguild_id][trapBMS_id] = BMStrap_id;
    bm->FisheriesID[BMSguild_id][trapFD_id] = BMStrap3_id;
    bm->FisheriesID[BMSguild_id][dtrawlBMS_id] = BMStrawl_id;
    bm->FisheriesID[BMSguild_id][dtrawlCEP_id] = BMStrawl4_id;
    bm->FisheriesID[BMSguild_id][dtrawlFD_id] = BMStrawl3_id;
    bm->FisheriesID[BMSguild_id][dtrawlFDB_id] = BMStrawl2_id;
    bm->FisheriesID[BMSguild_id][dtrawlFDO_id] = BMStrawl6_id;
    bm->FisheriesID[BMSguild_id][diveBG_id] = BMSdive_id;
    bm->FisheriesID[BMSguild_id][ptrawlPWN_id] = BMSptrawl_id;
    bm->FisheriesID[BMSguild_id][dtrawlFBP_id] = BMStrawl5_id;
    bm->FisheriesID[BMSguild_id][trapFDE_id] = BMStrap2_id;
    bm->FisheriesID[BMSguild_id][recfish_id] = BMSrec_id;

    bm->FisheriesID[BMLguild_id][dredgeBFS_id] = BMLdredge_id;
    bm->FisheriesID[BMLguild_id][trapBMS_id] = BMLtrap_id;
    bm->FisheriesID[BMLguild_id][trapFD_id] = BMLtrap2_id;
    bm->FisheriesID[BMLguild_id][dtrawlBMS_id] = BMLtrawl_id;
    bm->FisheriesID[BMLguild_id][dtrawlCEP_id] = BMLtrawl2_id;
    bm->FisheriesID[BMLguild_id][dtrawlFD_id] = BMLtrawl3_id;
    bm->FisheriesID[BMLguild_id][dtrawlFDB_id] = BMLtrawl4_id;
    bm->FisheriesID[BMLguild_id][dtrawlFDO_id] = BMLtrawl5_id;
    bm->FisheriesID[BMLguild_id][diveBG_id] = BMLdive_id;
    bm->FisheriesID[BMLguild_id][ptrawlPWN_id] = BMLptrawl_id;
    bm->FisheriesID[BMLguild_id][trapFDE_id] = BMLtrap3_id;
    bm->FisheriesID[BMLguild_id][mowMA_id] = BMLmow_id;
    bm->FisheriesID[BMLguild_id][recfish_id] = BMLrec_id;

    bm->FisheriesID[BMDguild_id][dredgeBFS_id] = BMDdredge_id;
    bm->FisheriesID[BMDguild_id][trapBMS_id] = BMDtrap_id;
    bm->FisheriesID[BMDguild_id][trapFD_id] = BMDtrap2_id;
    bm->FisheriesID[BMDguild_id][dtrawlBMS_id] = BMDtrawl3_id;
    bm->FisheriesID[BMDguild_id][dtrawlCEP_id] = BMDtrawl2_id;
    bm->FisheriesID[BMDguild_id][dtrawlFD_id] = BMDtrawl_id;
    bm->FisheriesID[BMDguild_id][dtrawlFDB_id] = BMDtrawl4_id;
    bm->FisheriesID[BMDguild_id][dtrawlFDO_id] = BMDtrawl5_id;
    bm->FisheriesID[BMDguild_id][ptrawlPWN_id] = BMDptrawl_id;
    bm->FisheriesID[BMDguild_id][trapFDE_id] = BMDtrap3_id;
    bm->FisheriesID[BMDguild_id][recfish_id] = BMDrec_id;

    bm->FisheriesID[BCguild_id][dtrawlBMS_id] = BCtrawl4_id;
    bm->FisheriesID[BCguild_id][dtrawlFD_id] = BCtrawl2_id;
    bm->FisheriesID[BCguild_id][dtrawlFDB_id] = BCtrawl_id;
    bm->FisheriesID[BCguild_id][dtrawlFDO_id] = BCtrawl3_id;
    bm->FisheriesID[BCguild_id][ptrawlPWN_id] = BCptrawl_id;
    bm->FisheriesID[BCguild_id][dtrawlFBP_id] = BCtrawl5_id;
    bm->FisheriesID[BCguild_id][trapFDE_id] = BCtrap_id;
    bm->FisheriesID[BCguild_id][recfish_id] = BCrec_id;

    bm->FisheriesID[MAguild_id][dredgeBFS_id] = MAdredge_id;
    bm->FisheriesID[MAguild_id][dtrawlBMS_id] = MAtrawl2_id;
    bm->FisheriesID[MAguild_id][dtrawlFD_id] = MAtrawl3_id;
    bm->FisheriesID[MAguild_id][dtrawlFDB_id] = MAtrawl_id;
    bm->FisheriesID[MAguild_id][dtrawlFDO_id] = MAtrawl4_id;
    bm->FisheriesID[MAguild_id][ptrawlPWN_id] = MAptrawl_id;
    bm->FisheriesID[MAguild_id][trapFDE_id] = MAtrap_id;
    bm->FisheriesID[MAguild_id][mowMA_id] = MAmow_id;
    bm->FisheriesID[MAguild_id][recfish_id] = MArec_id;

    bm->FisheriesID[SGguild_id][dredgeBFS_id] = SGdredge_id;
    bm->FisheriesID[SGguild_id][dtrawlBMS_id] = SGtrawl2_id;
    bm->FisheriesID[SGguild_id][dtrawlFD_id] = SGtrawl4_id;
    bm->FisheriesID[SGguild_id][dtrawlFDB_id] = SGtrawl_id;
    bm->FisheriesID[SGguild_id][dtrawlFDO_id] = SGtrawl5_id;
    bm->FisheriesID[SGguild_id][ptrawlPWN_id] = SGptrawl_id;
    bm->FisheriesID[SGguild_id][dtrawlFBP_id] = SGtrawl3_id;
    bm->FisheriesID[SGguild_id][trapFDE_id] = SGtrap_id;
    bm->FisheriesID[SGguild_id][recfish_id] = SGrec_id;

    bm->FisheriesID[BDguild_id][dredgeBFS_id] = BDdredge_id;
    bm->FisheriesID[BDguild_id][trapBMS_id] = BDtrap_id;
    bm->FisheriesID[BDguild_id][dtrawlBMS_id] = BDtrawl4_id;
    bm->FisheriesID[BDguild_id][dtrawlCEP_id] = BDtrawl6_id;
    bm->FisheriesID[BDguild_id][dtrawlFD_id] = BDtrawl2_id;
    bm->FisheriesID[BDguild_id][dtrawlFDB_id] = BDtrawl_id;
    bm->FisheriesID[BDguild_id][dtrawlFDO_id] = BDtrawl3_id;
    bm->FisheriesID[BDguild_id][diveBG_id] = BDdive_id;
    bm->FisheriesID[BDguild_id][ptrawlPWN_id] = BDptrawl_id;
    bm->FisheriesID[BDguild_id][dtrawlFBP_id] = BDtrawl5_id;
    bm->FisheriesID[BDguild_id][trapFDE_id] = BDtrap2_id;
    bm->FisheriesID[BDguild_id][mowMA_id] = BDmow_id;
    bm->FisheriesID[BDguild_id][recfish_id] = BDrec_id;

    bm->FisheriesID[ZGguild_id][midwcCEP_id] = ZGmidwc_id;
    bm->FisheriesID[ZGguild_id][jigCEP_id] = ZGjig_id;
    bm->FisheriesID[ZGguild_id][pseineFP_id] = ZGseine_id;
    bm->FisheriesID[ZGguild_id][dtrawlBMS_id] = ZGtrawl2_id;
    bm->FisheriesID[ZGguild_id][dtrawlFD_id] = ZGtrawl3_id;
    bm->FisheriesID[ZGguild_id][dtrawlFDB_id] = ZGtrawl_id;
    bm->FisheriesID[ZGguild_id][dtrawlFDO_id] = ZGtrawl4_id;
    bm->FisheriesID[ZGguild_id][midwcFD_id] = ZGmidwc2_id;
    bm->FisheriesID[ZGguild_id][ptrawlPWN_id] = ZGptrawl_id;
    bm->FisheriesID[ZGguild_id][trapFDE_id] = ZGtrap_id;
    bm->FisheriesID[ZGguild_id][mowMA_id] = ZGmow_id;
    bm->FisheriesID[ZGguild_id][recfish_id] = ZGrec_id;

    bm->FisheriesID[ZLguild_id][midwcCEP_id] = ZLmidwc2_id;
    bm->FisheriesID[ZLguild_id][jigCEP_id] = ZLjig_id;
    bm->FisheriesID[ZLguild_id][midwcFP_id] = ZLmidwc3_id;
    bm->FisheriesID[ZLguild_id][dredgeBFS_id] = ZLdredge_id;
    bm->FisheriesID[ZLguild_id][pseineFP_id] = ZLseine_id;
    bm->FisheriesID[ZLguild_id][dtrawlFD_id] = ZLtrawl_id;
    bm->FisheriesID[ZLguild_id][dtrawlFDB_id] = ZLtrawl2_id;
    bm->FisheriesID[ZLguild_id][dtrawlFDO_id] = ZLtrawl3_id;
    bm->FisheriesID[ZLguild_id][midwcFD_id] = ZLmidwc5_id;
    bm->FisheriesID[ZLguild_id][midwcPWN_id] = ZLmidwc4_id;
    bm->FisheriesID[ZLguild_id][ptrawlPWN_id] = ZLptrawl_id;
    bm->FisheriesID[ZLguild_id][midwcZL_id] = ZLmidwc_id;
    bm->FisheriesID[ZLguild_id][trapFDE_id] = ZLtrap_id;
    bm->FisheriesID[ZLguild_id][mowMA_id] = ZLmow_id;
    bm->FisheriesID[ZLguild_id][recfish_id] = ZLrec_id;

    bm->FisheriesID[MBguild_id][dtrawlBMS_id] = MBtrawl4_id;
    bm->FisheriesID[MBguild_id][dtrawlFD_id] = MBtrawl2_id;
    bm->FisheriesID[MBguild_id][dtrawlFDB_id] = MBtrawl_id;
    bm->FisheriesID[MBguild_id][dtrawlFDO_id] = MBtrawl3_id;
    bm->FisheriesID[MBguild_id][ptrawlPWN_id] = MBptrawl_id;
    bm->FisheriesID[MBguild_id][dtrawlFBP_id] = MBtrawl5_id;
    bm->FisheriesID[MBguild_id][trapFDE_id] = MBtrap_id;
    bm->FisheriesID[MBguild_id][recfish_id] = MBrec_id;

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
    int ncohorts = bm->K_num_cohorts;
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
    bm->TotCumCatch = AllocInit2DArrayDouble( nfleets, bm->K_num_fishedtac_sp, 0.0 );
    bm->TotCumBiCatch = AllocInit2DArrayDouble( nfleets, bm->K_num_fishedtac_sp, 0.0 );

	BoxKeyMap = ( int ** ) i_alloc2d ( 2, ncells );

	CAPchange = AllocInit3DArrayDouble ( 4, CAP_max_num_changes, nfleets, 0.0 );
	catchind = AllocInit2DArrayInt( nfleets, nfishedsp, 0);
    CatchSum = AllocInit2DArrayDouble ( 3, nimpactsp , 0.0);
    checkedbox = ( int * ) i_alloc1d ( bm->nbox );


	DISCRDchange = AllocInit4DArrayDouble ( 4, DISCRD_max_num_changes, nfleets, nimpactsp, 0.0 );
    EFFORTchange = AllocInit3DArrayDouble ( 4, Effort_max_num_changes, nfleets, 0.0 );
	effort_scale = AllocInit2DArrayDouble( 4, nfleets, 0.0 );
	Effort_vdistrib = AllocInit3DArrayDouble(nfleets, bm->wcnz, bm->nbox , 0.0);

	FFCDR = AllocInit3DArrayDouble ( ncohorts, nfleets, nimpactsp, 0.0 );
	flagdropeffort = AllocInit1DArrayInt(nfleets, 0);
    FC_hdistrib = AllocInit2DArrayDouble ( nfleets, ncells, 0.0 );

	bm->inQuota = AllocInit2DArrayInt(bm->K_num_impacted_sp, nfleets, 0);



    mFCchange =  AllocInit4DArrayDouble ( 3, mFC_max_num_changes, nfleets, nimpactsp, 0.0 );
	oldFishEndDay = AllocInit1DArrayDouble( nfleets, 0.0);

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
	 SP_of_Concerni = ( int * ) i_alloc1d ( nimpactsp );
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

    d_free1d ( SP_of_Concernini );
    d_free1d ( RegSeasoni );
    d_free1d ( whichrefi );

    return;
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
		//EconIndicatorInputNames[i] = "";
		sprintf(fisheryPrmStrings[i], "%s", "");
	}

	sprintf(fisheryPrmStrings[flagdempelfishery_id], "%s", "_flagdempelfishery");
	sprintf(fisheryPrmStrings[flageffortmodel_id], "%s", "_effortmodel");
	sprintf(fisheryPrmStrings[flagexplore_id], "%s", "_explore");
	sprintf(fisheryPrmStrings[flagdropEFF_id], "%s", "_effortdrop");
	sprintf(fisheryPrmStrings[selcurve_id], "%s", "_selcurve");
	sprintf(fisheryPrmStrings[flagmanage_id], "%s", "_flagmanage");
	sprintf(fisheryPrmStrings[flagTACpartipcate_id], "%s", "flagTACparticipate_");

	sprintf(fisheryPrmStrings[flagcap_id], "%s", "_flagcap");
	sprintf(fisheryPrmStrings[flagseasonal_id], "%s", "_flagseasonal");
	sprintf(fisheryPrmStrings[flagmpa_id], "%s", "_flagmpa");
	sprintf(fisheryPrmStrings[flagchangeSEL_id], "%s", "_changeSEL");

	sprintf(fisheryPrmStrings[flagchangeP_id], "%s", "_changeP");
	sprintf(fisheryPrmStrings[flagchangeSWEPT_id], "%s", "_changeSWEPT");
	sprintf(fisheryPrmStrings[flagchangeEFF_id], "%s", "_changeEFF");
	sprintf(fisheryPrmStrings[flagchangeseason_id], "%s", "_changeseason");
	sprintf(fisheryPrmStrings[TACchange_id], "%s", "_TACchange");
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
	sprintf(fisheryPrmStrings[mFCscale_id], "%s", "_mFCscale");
	sprintf(fisheryPrmStrings[EffortLevel_id], "%s", "_Effort");
	sprintf(fisheryPrmStrings[CPUE_effort_thresh_id], "%s", "CPUEthresh");
	sprintf(fisheryPrmStrings[CPUE_effort_scale_id], "%s", "CPUEscale");
	sprintf(fisheryPrmStrings[cap_id], "%s", "_cap");
	sprintf(fisheryPrmStrings[seasonopen_id], "%s", "_seasonopen");
	sprintf(fisheryPrmStrings[seasonclose_id], "%s", "_seasonclose");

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
			case mEff_thresh_id:		//Effort displacemen
			case mFCscale_id:			//Fuel cost penalty
			case EffortLevel_id:		//Starting effort levels to go with effort spatial vectors
			case CPUE_effort_thresh_id:	//CPUE threshold for effort shifts
			case CPUE_effort_scale_id:	//CPUE scalar for effort shifts
			case seasonopen_id:			//Seasonal fishery parameter
			case seasonclose_id:
			case infringe_id:			//Spatial management
			case FC_restrict_id:
			case FC_restrict_endangered_id:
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

int readModelFCParameter ( MSEBoxModel *bm, char *filename, FILE *llogfp )
/*  This routine reads all parameters of the fisheries models
 *
 *  Input:  char *filename: pointer to constant filename
 *
 */
{
    int index;
    FILE	*infile;
    double  numsechr = 3600.0;		/* number of seconds in a hour */
    int  counter;					/* spare counter for use when reading in arrays */
    int  i, do_fish_prm,  nf, change2oneQ, change2oneF, change2oneD;
    int  nreg = bm->K_num_reg;
	int paramID;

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
    printf ( "*" );
    fflush ( stdout );

    /* General harvest related flags */
    bm->flagincidmort = ( int ) ( readFCValue ( bm->ecotest, infile, binary_check, "flagincidmort" ) );
    bm->flaghighgrading = ( int ) ( readFCValue ( bm->ecotest, infile, binary_check, "flaghighgrading" ) );
    bm->flagmarketdiscard = ( int ) ( readFCValue ( bm->ecotest, infile, binary_check, "flagmarketdiscard" ) );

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

    /** Fisheries flags **/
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
    bm->SP_prms[PIN_id][flagfish_id] = readFCValue ( bm->ecotest, infile, binary_check, "flagcullPIN" );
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

    printf ( "**" );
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

    printf ( "**" );
    fflush ( stdout );

    /** Management flags **/
    bm->flagTACincludeDiscard = ( int ) ( readFCValue ( bm->ecotest, infile, binary_check, "flagTACincludeDiscard" ) );
    bm->flagdyn_coupdate = ( int ) ( readFCValue ( bm->ecotest, infile, binary_check, "flagdyn_coupdate" ) );
    bm->flagTradeTACvsMPA = ( int ) ( readFCValue ( bm->ecotest, infile, binary_check, "flagTradeTACvsMPA" ) );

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

    printf ( "**" );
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
    counter = bm->K_num_vert_sp;
    readkeyprm_darray_checked ( infile, no_checking, estVirginBiom, &bm->estBo, &counter, bm->K_num_vert_sp );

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
    bm->SP_prms[PIN_id][regionalSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "flagcullPIN" );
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
    bm->SP_prms[PIN_id][basketSP_id] = readFCValue ( bm->ecotest, infile, binary_check, "flagcullPIN" );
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


    /* Identification of species of concern */
    counter = bm->K_num_impacted_sp;
    readkeyprm_darray_checked ( infile, binary_check, SP_Concern, &SP_of_Concernini, &counter, bm->K_num_impacted_sp );

    /* Spatial management */
    printf ( "**" );
    fflush ( stdout );

    bm->reinit_pop_day = readFCValue ( bm->ecotest, infile, no_checking, "reinit_pop_day" );

    /* Fishing coverage changes */
    /* Changes in human population size for each port */
    counter = bm->K_num_ports;
    readkeyprm_darray_checked ( infile, no_checking, ports_popchange, &ports_popchangei, &counter, bm->K_num_ports );
    readkeyprm_darray_checked ( infile, integer_check, ports_popnumchange, &ports_popnumchangei, &counter, bm->K_num_ports );

    printf ( "**" );

    fflush ( stdout );

    /* Performance Measure coefficients */
    bm->enforce_coefft = readFCValue ( bm->ecotest, infile, no_checking, "enforce_coefft" );
    bm->habcoefft = readFCValue ( bm->ecotest, infile, no_checking, "habcoefft" );
    bm->tepcoefft = readFCValue ( bm->ecotest, infile, no_checking, "tepcoefft" );
    bm->sharkcoefft = readFCValue ( bm->ecotest, infile, no_checking, "sharkcoefft" );

    printf ( "* done \n" );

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
    if ( !bm->flag_fisheries_on )
    {
        /* If not using fishing don't bother with any of theese arrays */
        return;
    }

    printf ( "Freeing fishery specific arrays\n" );

    i_free2d ( BoxKeyMap );
    i_free1d ( MPAKeyMap );
    i_free2d ( catchind );
    d_free2d ( CatchSum );
    d_free4d ( DISCRDchange );
    d_free4d ( mFCchange );
    d_free2d ( effort_scale );
    d_free3d ( Effort_vdistrib );
    d_free3d ( EFFORTchange );
    i_free1d ( flagdropeffort );
    d_free2d ( FC_hdistrib );
    d_free3d ( FFCDR );
    d_free2d ( gear_conflict );
    d_free2d ( k_cover );
    d_free2d ( mEff );
    d_free1d ( oldFishEndDay );
    d_free3d ( p_fishi );
    d_free4d ( p_fish_origi );
    d_free3d ( Pchange );
    d_free1d ( prev_mult );
    d_free4d ( Qchange );
    d_free1d ( scale_effort );
    d_free2d ( SEASONAL );
    d_free3d ( SELchange );
    d_free3d ( selectivity );
    i_free1d ( SP_of_Concerni );
    d_free3d ( SWEPTchange );
    d_free4d ( TACchange );
    i_free1d ( checkedbox );
    i_free1d ( bm->SPtoGUILD );
    i_free1d ( bm->GUILDtoSP );
    i_free1d ( bm->reg_season );
    d_free2d ( FC_case );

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
        guild != ZGguild_id  && guild != BCguild_id  &&
        guild != SGguild_id  && guild != MBguild_id
    )
    {

        bm->TACamt[guild][i][now_id] = bm->SP_FISHERYprms[guild][i][TAC_id];

        for ( bim=0; bim<6; bim++ )
            bm->BiTACamt[bim][guild][i][now_id] = bm->BiTAC_sp[bim][totalreg_id][guild][old_id]
                                                  * bm->TACamt[guild][i][now_id];
    }
    else
    {
        bm->SP_FISHERYprms[guild][i][TAC_id] = MAXDOUBLE;
        bm->TACamt[guild][i][now_id] = 1000000000000.0;
    }

    bm->SP_FISHERYprms[guild][i][catch_allowed] = bm->SP_FISHERYprms[guild][i][TAC_id];

    if ( bm->SP_FISHERYprms[guild][i][TAC_id] < 1000000000000.0 )
        bm->SP_FISHERYprms[guild][i][flagquota_id] = 1;

    if ( bm->FISHERYprms[i][flagmanage_id] < 2 )
        bm->SP_FISHERYprms[guild][i][catch_allowed] = 1000000000000.0;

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
