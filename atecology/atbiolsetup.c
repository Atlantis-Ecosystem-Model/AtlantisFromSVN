/************************************************************************************
    File:		atbiolsetup.c 
	Created:	21/9/2004
	Author:		Beth Fulton,   CSIRO Marine Laboratories,  2004
				Based on work by Ouyang and Fulton for Port Phillip Bay
	Purpose:	C file for running the setup of ecological models
				in south east.
 
    Note: 
 	1. Some names of variables or subroutines are self-explaining.
 	2. In the names or comments, WC means Water Column, Sm Sediment.
 
    Revisions: 8/8/2004 Created msebiolsetup.c from the sebiolsetup.c file

			   15/8/2004 Cut-back to only contain parameters and arrays relevant
			      to biological and ecological processes (except for general
				  arrays now stored in MSEBoxModel structure, which are created
				  and initialised in msebm.c)

			   17/8/2004 Many species specific parameter arrays (especially for
			      vertebrate groups) moved to bm->SP_prms

			   21/9/2004 Created atbiolsetup.c from msebiolsetup.c. And renamed
 				   FSL, FSO, FSF, FST and FSG to generic names so apply to
 				   other models/generic case.
 				   FSL -> FDC  (Ling -> Demersal_DC_Fish)
 				   FSO -> FDO  (Orange_Roughy -> Demersal_O_Fish)
 				   FSF -> FDB  (Flathead -> Demersal_B_Fish)
 				   FST -> FVO  (Bluefin_Tuna -> Pisciv_O_Fish)
 				   FSG -> SHB  (Gummy_Shark -> Shark_B)

				22/9/2004 Replaced numbers in switch statements with id
					guild numbers. Also added age parameter calls for 
					aging and reproduction of invertebrates

				30/9/2004 Added read-in of extra trophic link parameters for exiting
				    groups so they match the generic diet matrix (see comments
					in atprocess.c) 

				15/10/2004 Added BML and BFF.
			   
			    19/10/2004 Added Prawns

			    24/10/2004 Added soft sediments

			    26/10/2004 Added FBP, FVB, SP, FDE, FDF, SHR, SSK, REP, WDG. Also
				    removed juvenileCEP as now handled explicitly via cephalopod
					aging and migration

				14/11/2004 Put all feeding preferences into arrays rather than 
				    individual parameters

				15/11/2004 Put in flagseperate so CEP and PWN can be individual 
				    groups without size structure

				6/12/2004 Mapped KMIGa to Migration so same call can always be used

				6/12/2004 Corrected typo in getVertIndex (assigning WHB values to WHT)

				19/1/2005 Added Microphytobenthos (MB) and corrected feeding id
					match-up so differentiates between detritus in water column ans
					sediments.

				2/2/2005 Added Microphytobenthos as cover type and took out limit on number
					of groups that can migrate out. 

				28/3/2005 Added bm->do_availflag, BioFlag[] and ActiveFlag[] so that 
					can check if only want active groups advected (so rounding errors
					don't add up to non-negligible flows in backwaters).

				29/3/2005 Added bm->DIN_id so can track "stock size" of DIN. Increased
				   totbiom, totfishpop, totinitpop from bm->K_num_vert_sp + K_num_prey
				   entries to bm->K_num_tot_sp to allow for the DIN entry.

				9/4/2005 Added parameters needed for new generalised form of invertebrate
				   equations (using Invert_Activities())

				13/7/2005 Added readkeyprm_darray_checked() and extended readValue() so
					that knows what data is expected so that can check on readin for
					obvious parameter errors

				16/8/2005 Replaced numbers in readValue() and readkeyprm_darray_checked()
					calls with read-in type id numbers (no_checking, binary_check, 
					proportion_check, probability_check, integer_check). Also put
					in default case for all switch statements

				1/9/2005 Added multiple stock structure (horizontal and vertical)

				2/9/2005 Moved KDENR to array to accomodate recruitment to multiple stocks

				4/10/2005 Added boundary_check() routine and recruit_hdistrib check in
					initPopulations() routine to avoid some of the typical movement model
					errors associated with mistakes in configuration and parameter files

				1/12/2005 Corrected omission of Kcov_SHB parameters.

				24/2/2006 Added flagrandom read-in so can turn off stochastic components

				3/4/2006 Moved handling of first year carry over recruits from
					initBiology() to AnnualBiology()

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
Pinnipeds                       PIN special
Reptiles						REP special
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
#include "attime.h"
#include "atbiology.h"
#include "atbiolsetup.h"
#include "atnamelist.h"
  

/**********************************************************************
Global data 
*/

double  *local_Pool, *Netflux;

int     *Fluxflag;  /* Flag vector for diagonostic tracers, 1=yes, 0=no */ 
int		*Tolflag;	/* Flag vector for tolerance checking variables, 1=yes, 0=no*/
int		*Bioflag;   /* Flag vector for flag_id checking variables, 1=yes, 0=no*/
int		*Activeflag; /* Flag vector for active status (flag_id = 1) of variables, 1=yes, 0=no*/
int		*DiagFluxflag;  /* Diagnostics - Flag vector for diagonostic tracers, 1=yes, 0=no */ 
int		*DiagTolflag;	/* Diagnostics - Flag vector for tolerance checking variables, 1=yes, 0=no*/
int		*DiagBioflag;   /* Diagnostics - Flag vector for flag_id checking variables, 1=yes, 0=no*/
int		*DiagActiveflag; /* Diagnostics - Flag vector for active status (flag_id = 1) of variables, 1=yes, 0=no*/
 
/**********************************************************************
Initialisation.

The routine initBiology() is called once at the beginning of
the run. It carries out the following steps.

1. It checks the model time units and start time. However, currently it does
no more than this. It should allow us to convert model elapsed time to
calendar time, to drive seasonally varying fields.

2. It sets up the indices of the biological variables in the transport model
tracer arrays. In principle, the order of tracers can vary arbitrarily in
the transport model: the routines setTracerIndex(bm) and setEpibenIndex(bm)
check the names of tracers in the transport arrays, and match these to
biological variables. These routines need to be extended to produce flag
arrays to distinguish different types of tracers and variables for
subsequent model integration (see below).

3. It reads the parameter files by calling readModelBioParameter() and readModelFCParameter().

4. It allocates space for local vectors used in model integration.
*/

void initBiology(MSEBoxModel *bm, FILE *llogfp) 
/* This routine is to initialise biological global data, 
 * and is called by main() in transport module.
 */ 
{
	size_t sizevar;  /* size of space needed for variables in a cell */
	char   biologyfile[120];
	int nlayer = bm->wcnz;
	int ncells = bm->nbox;
	int ntotsp = bm->K_num_tot_sp;
	int nvertsp = bm->K_num_vert_sp;
	int ncohorts = bm->K_num_cohorts;
	int nstock = bm->K_num_stocks_per_sp;
	int nummigsp, sp, b, sp_active, i, totalNumberVars, spage, k, pid, 
		ninvmig, pred, prey, chrtstage, preyage, ninvcohort, nprey, update_popratio,
		spmig, spmigrate, age_mat, ij, totalNumberDiagVars, 
		totalNumberDynVars, check_for_ts, checkspot, done_it, done_itA;
	double sum, mstock, totsum;	
	
	sec_in_tsz = bm->dt;
	
	/* Get and test number of tracers */
	idum = -1;
	first_year = 1;
	numwcvar = bm->ntracer;

	if ( numwcvar <= 0)
		quit("No ecological variables %d ?! \n", numwcvar);
	numepivar = bm->nepi;

	numdiagvar = bm->ndiag;
	numfstatvar = bm->nfstat;

	totalNumberVars = 2*numwcvar+numepivar+numdiagvar+numfstatvar;
	totalNumberDynVars = 2*numwcvar+numepivar;
	totalNumberDiagVars = numdiagvar+numfstatvar;

	printf("Initialise biology\n");

	/* Build global vectors ******************************************************************
	Using sjwlib routines for doubles and ints but spell it out in standard c for Name case */

	/* Now those for the eco libraries */
	Fluxflag = (int *)i_alloc1d(totalNumberDynVars);
	Tolflag = (int *)i_alloc1d(totalNumberDynVars);
	Bioflag = (int *)i_alloc1d(totalNumberDynVars);
	Activeflag = (int *)i_alloc1d(totalNumberDynVars);
	DiagFluxflag = (int *)i_alloc1d(totalNumberDiagVars);
	DiagTolflag = (int *)i_alloc1d(totalNumberDiagVars);
	DiagBioflag = (int *)i_alloc1d(totalNumberDiagVars);
	DiagActiveflag = (int *)i_alloc1d(totalNumberDiagVars);
	Ylocal = (double *)d_alloc1d(totalNumberVars);
	DYlocal = (double *)d_alloc1d(totalNumberVars);
	local_Pool = (double *)d_alloc1d(totalNumberVars);
	Netflux = (double *)d_alloc1d(totalNumberVars);

	sizevar = (size_t) sizeof(Name)*(totalNumberDynVars);
	Varname =  (Name*) malloc(sizevar);
	if ( Varname == NULL )
	   quit("malloc Varname(0x%X) failed.\n", sizevar);
	sizevar = (size_t) sizeof(Name)*(totalNumberDiagVars);
	DiagVarname =  (Name*) malloc(sizevar);
	if ( DiagVarname == NULL )
	   quit("malloc DiagVarname(0x%X) failed.\n", sizevar);

	/* Read biological parameters ***************************************************/
	strcpy(biologyfile, bm->bioprmIfname);
	printf("Start reading biological parameters from %s.\n", biologyfile);
	if (readModelBioParameter(bm, biologyfile) == FALSE){
		fprintf(llogfp, "Error in biological parameter file !! \n");
		quit("Error in biological parameter file !! \n");
	}

	if( verbose > 1)
		printf("Determine maximum biological settings\n");

	bm->need_pops = 0;
	if(bm->flagtrackpops)
		bm->need_pops = 1;

	/* Determine maximum vertebrate ageclass size */
	maxspage = 0;
	for(sp=0; sp<bm->K_num_vert_sp; sp++){
		spage = (int) (bm->SP_prms[sp][AgeClassSize_id]);
		if(spage > maxspage)
			maxspage = spage;
	}

	/* Check recruitment matches assumptions behind reproduction model */
	for(sp=0; sp<nvertsp; sp++){
		if(bm->SP_prms[sp][Recruit_Time_id] < 2)
			bm->SP_prms[sp][Recruit_Time_id] = 2;
	}

	/* Check which is largest number of habitat degradations */
	BEDchange_max_num = 0;
	if(REEFchange_max_num > BEDchange_max_num)
		BEDchange_max_num = REEFchange_max_num;
	if(FLATchange_max_num > BEDchange_max_num)
		BEDchange_max_num = FLATchange_max_num;
	if(SOFTchange_max_num > BEDchange_max_num)
		BEDchange_max_num = SOFTchange_max_num;


	/* Setup memory for arrays ***********************************************************/
	printf("Create biological arrays\n");

	/* Indices needed to define array size */
	i = 2*bm->K_num_vert_sp + K_num_prey;
	ninvmig = bm->K_num_invmig;
	ninvcohort = bm->K_num_invcohorts;
	nummigsp = bm->K_num_vert_sp + K_num_migrating_inverts;
	nprey = nprey_id;   // Number of Invertebrate prey + detritus and availfish

	/* Allocate memory for vertebrate parameter arrays */
	/* Setup all arrays for vertebrate processes */
	VERTabund_check = (double **)d_alloc2d(ncohorts, nvertsp);
	VERTdead = (double **)d_alloc2d(ncohorts, nvertsp);
	VERTembryo = (double **)d_alloc2d(nstock,nvertsp);
	VERTembryoOld = (double **)d_alloc2d(nstock,nvertsp);
	VERTfoodAnim = (double **)d_alloc2d(ncohorts, ncells);
	VERTfoodPlant = (double **)d_alloc2d(ncohorts, ncells);
	VERTfoodDead = (double **)d_alloc2d(ncohorts, ncells);
	VERTgrazeLive = (double **)d_alloc2d(ncohorts, nvertsp);
	VERTgrow = (double ***)d_alloc3d(2, ncohorts, nvertsp);
	VERTind = (int ***)i_alloc3d(3, ncohorts, nvertsp);
	VERTinfo = (double ***)d_alloc3d(3, ncohorts, nvertsp);
	
	/* Set up arrays for migration out of model domain; total system state;
	other vertebrate state info, processes, and reproduction parameters.
	*/
	
	/* Arrays - listed in alphabetical order for ease of access */
	adults_spawning = (double *)d_alloc1d(nstock);
	Age_Now = (int *)i_alloc1d(nvertsp);
	AGEnewden = (double ****)d_alloc4d(ncells, nlayer, ncohorts, nvertsp);
	AGE_stock_struct_prop = (double ***)d_alloc3d(nstock, ncohorts, nvertsp);
	bm->agingVERT = (double ****)d_alloc4d(3, nstock, ncohorts, nvertsp);
	bm->agingMIG = (double **)d_alloc2d(ncohorts, nvertsp);
		
	BEDchange = (double ***)d_alloc3d(3, BEDchange_max_num, K_num_sed_type);
	BED_scale = (double *)d_alloc1d(K_num_sed_type);
	boxden = (double **)d_alloc2d(ncohorts, ncells);
	boxVERTpopratio = (double *****)d_alloc5d(maxspage,ncohorts,nvertsp, nlayer, ncells);
		
	COVERid = (int *)i_alloc1d(K_num_cover_sp);
	currentden = (double ****)d_alloc4d(ncells, nlayer, ncohorts, nvertsp);

	DIET_check = (int **)i_alloc2d(ntotsp, ntotsp);
	distribVERT = (double ****)d_alloc4d(nvertsp, 2, 4, ncells);
	distribVERT_VERTICAL = (double ****)d_alloc4d(nvertsp, 2, bm->wcnz, 2);
	distribINVERT = (double ***)d_alloc3d(ninvmig, 4, ncells);
	distribINVERT_VERTICAL = (double ***)d_alloc3d(ninvmig, bm->wcnz, 2);
	
	EndDay = (int *)i_alloc1d(nvertsp);
	EndDayOld = (int *)i_alloc1d(nvertsp);
	EATINGinfo = (double *)d_alloc1d(nprey);
	epiPREYid = (int *)i_alloc1d(K_num_epi_prey);
	epiSPnid2guild = (int *)i_alloc1d(K_num_epi_prey);

	FEEDinfo = (double *)d_alloc1d(nprey);

	GRAZEinfo = (double *)d_alloc1d(nprey);
	
	IndSpawn = (double *)d_alloc1d(ncohorts);
	init_stock_struct_prop = (double ***)d_alloc3d(nstock, ncohorts, nvertsp);
	initDATES = (int **)i_alloc2d(K_num_agecheck_id, bm->K_num_vert_sp);
	initVERTinfo = (double ***)d_alloc3d(3, ncohorts, nvertsp);
	INVpopratio = (double ***)d_alloc3d(2,ninvcohort,K_num_inv_aging);
	Inv_Spawn_Now = (int **)i_alloc2d(bm->K_num_invcohorts,K_num_inv_aging);
	Inv_Age_Now = (int **)i_alloc2d(bm->K_num_invcohorts,K_num_inv_aging);

	KDENR = (double **)d_alloc2d(bm->K_num_stocks_per_sp, nvertsp);
	KMIGa_i = (double ***)d_alloc3d(3,ncohorts,nvertsp);
	
	leftden = (double **)d_alloc2d(ncohorts,nvertsp);
	
	MigIOBox = (double ****)d_alloc4d(nummigsp, 2, 3, ncells);
	MigrateIO = (double ****)d_alloc4d(num_mig_param, 3, 2, nummigsp);
	MigrateAway =(int ***)i_alloc3d(nummigsp, 2, 3);
	MigrateBack =(int ***)i_alloc3d(nummigsp, 2, 3);
	MOVEid = (int *)i_alloc1d(K_num_inv_move);
	MIGRATEid = (int *)i_alloc1d(nummigsp);
	Migration = (double ****)d_alloc4d(3, ncohorts, 3, nummigsp);
	MIGrecruit = (double **)d_alloc2d(3, nvertsp);
	
	newden = (double ****)d_alloc4d(ncells, nlayer, ncohorts, nvertsp);
	nSTOCK = (int **)i_alloc2d(maxspage, nstock);
	num_recruits = (double ***)d_alloc3d(nvertsp, bm->wcnz, bm->nbox);
	num_recruits_old = (double ***)d_alloc3d(nvertsp, bm->wcnz, bm->nbox);
	
	preyamt = (double **)d_alloc2d(ncells, i);
	PREYid = (int *)i_alloc1d(K_num_prey);
	PREYinfo = (double *)d_alloc1d(nprey);
	prop_mig = (double ***)d_alloc3d(3,ncohorts,nvertsp);
	pSTOCK = (double ***)d_alloc3d(2, bm->K_num_stocks_per_sp, nvertsp);

	ratioA = (double *)d_alloc1d(tot_target_id);
	readytospawn = (int *)i_alloc1d(nvertsp);
	recover_help = (int **)i_alloc2d(2,nvertsp);
	recover_help_set = (double *)d_alloc1d(nvertsp);
	recruit_vdistrib = (double **)d_alloc2d(nvertsp, bm->wcnz);
	RecruitPeriod = (int *)i_alloc1d(nvertsp);
	RecruitPeriodOld = (int *)i_alloc1d(nvertsp);
	recVERTpopratio = (double ***)d_alloc3d(maxspage,nvertsp,nstock);
	roc = (double **)d_alloc2d(ncohorts, ncells);
	
	Schange = (double **)d_alloc2d(3, Schange_max_num);
	shiftVERT = (double ***)d_alloc3d(3, ncohorts, nvertsp);
	shiftVERTON = (int *)i_alloc1d(nvertsp);
	sizeMinMax = (double **)d_alloc2d(4, nvertsp);
	sp_amt = (double *)d_alloc1d(nvertsp);
	Spawn_Now = (int *)i_alloc1d(nvertsp);
	spMinMax = (int **)i_alloc2d(4, nvertsp);
	spAGE_PREYid = (int *)i_alloc1d(nprey);
	spPREYid = (int *)i_alloc1d(nprey);
	spSTOCKprop = (double **)d_alloc2d(ncohorts, nstock);
	StartDay = (int *)i_alloc1d(nvertsp);
	StartDayOld = (int *)i_alloc1d(nvertsp);
	starve_vert = (int **)i_alloc2d(ncells, nvertsp);
	stock_struct_prop = (double ***)d_alloc3d(nstock, ncohorts, nvertsp);
	stock_prop = (double **)d_alloc2d(nstock, nvertsp);
	sumSTOCK = (double **)d_alloc2d(maxspage, nstock);

	Tchange = (double **)d_alloc2d(3, Tchange_max_num);
	tempdistrib = (double **)d_alloc2d(2, bm->wcnz);
	tempINVpopratio = (double ***)d_alloc3d(invert_reprod_prm,ninvcohort,K_num_inv_aging);
	tempVERTpopratio = (double ****)d_alloc4d(maxspage,ncohorts,nvertsp,nstock);
	bm->totbiom = (double *)d_alloc1d(ntotsp+1);	// The +1 is for DIN
	totboxden = (double *)d_alloc1d(ncohorts);
	totden = (double **)d_alloc2d(ncohorts, nvertsp);
	tot_new_mat = (double *)d_alloc1d(ncohorts);
	totprop_mig = (double **)d_alloc2d(ncohorts,nvertsp);
	totrecruit = (double **)d_alloc2d(nstock,nvertsp);
	totroc = (double *)d_alloc1d(ncohorts);
	TotVERT = (double *)d_alloc1d(nvertsp);

	Vchange = (double ***)d_alloc3d(2, bm->wcnz, Vchange_max_num);

	Wrap = (int *)i_alloc1d(nvertsp);
	WrapOld = (int *)i_alloc1d(nvertsp);

	/* Set indices of all tracers and variables */
	InitialiseArrays(bm);	

	setTracerIndex(bm,llogfp);    
	setEpibenIndex(bm,llogfp);  
	setDiagnosticIndex(bm, llogfp);
	setFisheriesStatIndex(bm, llogfp);
	getVertIndex(bm);
	getInvertIndex(bm);
	setBiologyIDMatches(bm);
	setActiveFlag(bm,llogfp);

	printf("Populate biological arrays\n");

	if( verbose > 1)
		printf("Checking settings\n");
	
	/* Check to see if feeding and movement schemes match assumptions, if don't
	send out a warning */
	if((k_migslow != 0.0) && (k_migslow != 1.0)){
		fprintf(llogfp, "k_migslow: This scalar must be set to zero (all migrators leave at once) or one (migrators leave slowly) for migration to work properly\n");
		quit("k_migslow: This scalar must be set to zero (all migrators leave at once) or one (migrators leave slowly) for migration to work properly\n");
	}
	for(b=0; b<bm->K_num_vert_sp; b++){
		if((bm->SP_prms[b][ddepend_move_id] > 1) && (bm->SP_prms[b][predcase_id] > 0)){
			fprintf(llogfp, "initBiology: Density- and food-based movement assumes Holling II feeding, but a different pred_case has been selected for %s\n", bm->spNAME[b]);
			warn("initBiology: Density- and food-based movement assumes Holling II feeding, but a different pred_case has been selected for %s\n", bm->spNAME[b]);
		}
	}
	
	/* Populate arrays ***********************************************************/
	/* Set temperature change parameters */
	for(b=0; b<Tchange_max_num; b++){ 
		Tchange[b][start_id] = Tchange_starti[b];
		Tchange[b][period_id] = Tchange_periodi[b];
		Tchange[b][mult_id] = Tchange_multi[b];
	}

	/* Set salinity change parameters */
	for(b=0; b<Schange_max_num; b++){ 
		Schange[b][start_id] = Schange_starti[b];
		Schange[b][period_id] = Schange_periodi[b];
		Schange[b][mult_id] = Schange_multi[b];
	}

	/* Set up vertical differentials in effect of changing temperature and salinity */
	for(b=0; b<Tchange_max_num; b++){ 
		for(k=0; k<bm->wcnz; k++){
			checkspot = b*bm->wcnz + k;
			Vchange[b][k][tempscale_id] = vertTchange_multi[checkspot];
		}
	}
	for(b=Tchange_max_num; b<Vchange_max_num; b++){ 
		for(k=0; k<bm->wcnz; k++){
			Vchange[b][k][tempscale_id] = 1.0;
		}
	}
	for(b=0; b<Schange_max_num; b++){ 
		for(k=0; k<bm->wcnz; k++){
			checkspot = b*bm->wcnz + k;
			Vchange[b][k][saltscale_id] = vertSchange_multi[checkspot];
		}
	}
	for(b=Schange_max_num; b<Vchange_max_num; b++){ 
		for(k=0; k<bm->wcnz; k++){
			Vchange[b][k][saltscale_id] = 1.0;
		}
	}

	/* Set up habitat degradation parameters */
	for(b=0; b<BEDchange_max_num; b++){ 
		BEDchange[reef_id][b][start_id] = REEFchange_starti[b];
		BEDchange[reef_id][b][period_id] = REEFchange_periodi[b];
		BEDchange[reef_id][b][mult_id] = REEFchange_multi[b];
		BEDchange[flat_id][b][start_id] = FLATchange_starti[b];
		BEDchange[flat_id][b][period_id] = FLATchange_periodi[b];
		BEDchange[flat_id][b][mult_id] = FLATchange_multi[b];
		BEDchange[soft_id][b][start_id] = SOFTchange_starti[b];
		BEDchange[soft_id][b][period_id] = SOFTchange_periodi[b];
		BEDchange[soft_id][b][mult_id] = SOFTchange_multi[b];
	}

	/* Set vertebrate array values (i.e. populate the array with values, which are
	actual parameter values read in previously or defaults to be used if no
	parameters exist) */
	for(pred=0; pred<bm->K_num_vert_sp; pred++){
		for(prey=0; prey<bm->K_num_vert_sp; prey++){
			for(chrtstage=0; chrtstage<2; chrtstage++){
				for(preyage=0; preyage<2; preyage++){
					bm->pSPVERTeat[pred][prey][chrtstage][preyage] = 0.0;
				}
			}
		}
	}

	for(prey=0; prey<bm->K_num_tot_sp; prey++){
		/* vertebrate prey feeding preference array for small planktivorous fish */
		bm->pSPVERTeat[FPS_id][prey][0][0] = pPREY1FPS1i[prey];
		bm->pSPVERTeat[FPS_id][prey][0][1] = pPREY2FPS1i[prey];
		bm->pSPVERTeat[FPS_id][prey][1][0] = pPREY1FPS2i[prey];
		bm->pSPVERTeat[FPS_id][prey][1][1] = pPREY2FPS2i[prey];
		
		/* vertebrate prey feeding preference array for large planktivorous fish */
		bm->pSPVERTeat[FPL_id][prey][0][0] = pPREY1FPL1i[prey];
		bm->pSPVERTeat[FPL_id][prey][0][1] = pPREY2FPL1i[prey];
		bm->pSPVERTeat[FPL_id][prey][1][0] = pPREY1FPL2i[prey];
		bm->pSPVERTeat[FPL_id][prey][1][1] = pPREY2FPL2i[prey];
		
		/* vertebrate prey feeding preference array for other planktivorous fish */
		bm->pSPVERTeat[FPO_id][prey][0][0] = pPREY1FPO1i[prey];
		bm->pSPVERTeat[FPO_id][prey][0][1] = pPREY2FPO1i[prey];
		bm->pSPVERTeat[FPO_id][prey][1][0] = pPREY1FPO2i[prey];
		bm->pSPVERTeat[FPO_id][prey][1][1] = pPREY2FPO2i[prey];
		
		/* vertebrate prey feeding preference array for deep piscivorous fish */
		bm->pSPVERTeat[FVD_id][prey][0][0] = pPREY1FVD1i[prey];
		bm->pSPVERTeat[FVD_id][prey][0][1] = pPREY2FVD1i[prey];
		bm->pSPVERTeat[FVD_id][prey][1][0] = pPREY1FVD2i[prey];
		bm->pSPVERTeat[FVD_id][prey][1][1] = pPREY2FVD2i[prey];
		
		/* vertebrate prey feeding preference array for vulnerable piscivorous fish */
		bm->pSPVERTeat[FVV_id][prey][0][0] = pPREY1FVV1i[prey];
		bm->pSPVERTeat[FVV_id][prey][0][1] = pPREY2FVV1i[prey];
		bm->pSPVERTeat[FVV_id][prey][1][0] = pPREY1FVV2i[prey];
		bm->pSPVERTeat[FVV_id][prey][1][1] = pPREY2FVV2i[prey];
		
		/* vertebrate prey feeding preference array for shallow piscivorous fish */
		bm->pSPVERTeat[FVS_id][prey][0][0] = pPREY1FVS1i[prey];
		bm->pSPVERTeat[FVS_id][prey][0][1] = pPREY2FVS1i[prey];
		bm->pSPVERTeat[FVS_id][prey][1][0] = pPREY1FVS2i[prey];
		bm->pSPVERTeat[FVS_id][prey][1][1] = pPREY2FVS2i[prey];
		
		/* vertebrate prey feeding preference array for large piscivorous fish (e.g. tuna) */
		bm->pSPVERTeat[FVT_id][prey][0][0] = pPREY1FVT1i[prey];
		bm->pSPVERTeat[FVT_id][prey][0][1] = pPREY2FVT1i[prey];
		bm->pSPVERTeat[FVT_id][prey][1][0] = pPREY1FVT2i[prey];
		bm->pSPVERTeat[FVT_id][prey][1][1] = pPREY2FVT2i[prey];
		
		/* vertebrate prey feeding preference array for other tuna */
		bm->pSPVERTeat[FVO_id][prey][0][0] = pPREY1FVO1i[prey];
		bm->pSPVERTeat[FVO_id][prey][0][1] = pPREY2FVO1i[prey];
		bm->pSPVERTeat[FVO_id][prey][1][0] = pPREY1FVO2i[prey];
		bm->pSPVERTeat[FVO_id][prey][1][1] = pPREY2FVO2i[prey];

		/* vertebrate prey feeding preference array for other piscivores */
		bm->pSPVERTeat[FVB_id][prey][0][0] = pPREY1FVB1i[prey];
		bm->pSPVERTeat[FVB_id][prey][0][1] = pPREY2FVB1i[prey];
		bm->pSPVERTeat[FVB_id][prey][1][0] = pPREY1FVB2i[prey];
		bm->pSPVERTeat[FVB_id][prey][1][1] = pPREY2FVB2i[prey];

		/* vertebrate prey feeding preference array for migratory mesopelagics */
		bm->pSPVERTeat[FMM_id][prey][0][0] = pPREY1FMM1i[prey];
		bm->pSPVERTeat[FMM_id][prey][0][1] = pPREY2FMM1i[prey];
		bm->pSPVERTeat[FMM_id][prey][1][0] = pPREY1FMM2i[prey];
		bm->pSPVERTeat[FMM_id][prey][1][1] = pPREY2FMM2i[prey];
		
		/* vertebrate prey feeding preference array for non-migratory mesopelagics */
		bm->pSPVERTeat[FMN_id][prey][0][0] = pPREY1FMN1i[prey];
		bm->pSPVERTeat[FMN_id][prey][0][1] = pPREY2FMN1i[prey];
		bm->pSPVERTeat[FMN_id][prey][1][0] = pPREY1FMN2i[prey];
		bm->pSPVERTeat[FMN_id][prey][1][1] = pPREY2FMN2i[prey];
		
		/* vertebrate prey feeding preference array for benthopelagics */
		bm->pSPVERTeat[FBP_id][prey][0][0] = pPREY1FBP1i[prey];
		bm->pSPVERTeat[FBP_id][prey][0][1] = pPREY2FBP1i[prey];
		bm->pSPVERTeat[FBP_id][prey][1][0] = pPREY1FBP2i[prey];
		bm->pSPVERTeat[FBP_id][prey][1][1] = pPREY2FBP2i[prey];
	
		/* vertebrate prey feeding preference array for deep demersal fish */
		bm->pSPVERTeat[FDD_id][prey][0][0] = pPREY1FDD1i[prey];
		bm->pSPVERTeat[FDD_id][prey][0][1] = pPREY2FDD1i[prey];
		bm->pSPVERTeat[FDD_id][prey][1][0] = pPREY1FDD2i[prey];
		bm->pSPVERTeat[FDD_id][prey][1][1] = pPREY2FDD2i[prey];
		
		/* vertebrate prey feeding preference array for shallow demersal fish */
		bm->pSPVERTeat[FDS_id][prey][0][0] = pPREY1FDS1i[prey];
		bm->pSPVERTeat[FDS_id][prey][0][1] = pPREY2FDS1i[prey];
		bm->pSPVERTeat[FDS_id][prey][1][0] = pPREY1FDS2i[prey];
		bm->pSPVERTeat[FDS_id][prey][1][1] = pPREY2FDS2i[prey];
		
		/* vertebrate prey feeding preference array for other shallow demersal
		fish (e.g. flathead) */
		bm->pSPVERTeat[FDB_id][prey][0][0] = pPREY1FDB1i[prey];
		bm->pSPVERTeat[FDB_id][prey][0][1] = pPREY2FDB1i[prey];
		bm->pSPVERTeat[FDB_id][prey][1][0] = pPREY1FDB2i[prey];
		bm->pSPVERTeat[FDB_id][prey][1][1] = pPREY2FDB2i[prey];
		
		/* vertebrate prey feeding preference array for other deep demersal
		fish (e.g. ling) */
		bm->pSPVERTeat[FDC_id][prey][0][0] = pPREY1FDC1i[prey];
		bm->pSPVERTeat[FDC_id][prey][0][1] = pPREY2FDC1i[prey];
		bm->pSPVERTeat[FDC_id][prey][1][0] = pPREY1FDC2i[prey];
		bm->pSPVERTeat[FDC_id][prey][1][1] = pPREY2FDC2i[prey];
		
		/* vertebrate prey feeding preference array for long-lived deep demersal
		fish (e.g. orange roughy) */
		bm->pSPVERTeat[FDO_id][prey][0][0] = pPREY1FDO1i[prey];
		bm->pSPVERTeat[FDO_id][prey][0][1] = pPREY2FDO1i[prey];
		bm->pSPVERTeat[FDO_id][prey][1][0] = pPREY1FDO2i[prey];
		bm->pSPVERTeat[FDO_id][prey][1][1] = pPREY2FDO2i[prey];
		
		/* vertebrate prey feeding preference array for herbivorous/estuarine demersal fish */
		bm->pSPVERTeat[FDE_id][prey][0][0] = pPREY1FDE1i[prey];
		bm->pSPVERTeat[FDE_id][prey][0][1] = pPREY2FDE1i[prey];
		bm->pSPVERTeat[FDE_id][prey][1][0] = pPREY1FDE2i[prey];
		bm->pSPVERTeat[FDE_id][prey][1][1] = pPREY2FDE2i[prey];
				
		/* vertebrate prey feeding preference array for flat deep demersal fish */
		bm->pSPVERTeat[FDF_id][prey][0][0] = pPREY1FDF1i[prey];
		bm->pSPVERTeat[FDF_id][prey][0][1] = pPREY2FDF1i[prey];
		bm->pSPVERTeat[FDF_id][prey][1][0] = pPREY1FDF2i[prey];
		bm->pSPVERTeat[FDF_id][prey][1][1] = pPREY2FDF2i[prey];
				
		/* vertebrate prey feeding preference array for protected demersal fish */
		bm->pSPVERTeat[FDP_id][prey][0][0] = pPREY1FDP1i[prey];
		bm->pSPVERTeat[FDP_id][prey][0][1] = pPREY2FDP1i[prey];
		bm->pSPVERTeat[FDP_id][prey][1][0] = pPREY1FDP2i[prey];
		bm->pSPVERTeat[FDP_id][prey][1][1] = pPREY2FDP2i[prey];
				
		/* vertebrate prey feeding preference array for miscellaneous demersal fish */
		bm->pSPVERTeat[FDM_id][prey][0][0] = pPREY1FDM1i[prey];
		bm->pSPVERTeat[FDM_id][prey][0][1] = pPREY2FDM1i[prey];
		bm->pSPVERTeat[FDM_id][prey][1][0] = pPREY1FDM2i[prey];
		bm->pSPVERTeat[FDM_id][prey][1][1] = pPREY2FDM2i[prey];
				
		/* vertebrate prey feeding preference array for demersal sharks */
		bm->pSPVERTeat[SHD_id][prey][0][0] = pPREY1SHD1i[prey];
		bm->pSPVERTeat[SHD_id][prey][0][1] = pPREY2SHD1i[prey];
		bm->pSPVERTeat[SHD_id][prey][1][0] = pPREY1SHD2i[prey];
		bm->pSPVERTeat[SHD_id][prey][1][1] = pPREY2SHD2i[prey];
		
		/* vertebrate prey feeding preference array for dogfish */
		bm->pSPVERTeat[SHC_id][prey][0][0] = pPREY1SHC1i[prey];
		bm->pSPVERTeat[SHC_id][prey][0][1] = pPREY2SHC1i[prey];
		bm->pSPVERTeat[SHC_id][prey][1][0] = pPREY1SHC2i[prey];
		bm->pSPVERTeat[SHC_id][prey][1][1] = pPREY2SHC2i[prey];
		
		/* vertebrate prey feeding preference array for other demersal sharks 
		(e.g. gummy shark) */
		bm->pSPVERTeat[SHB_id][prey][0][0] = pPREY1SHB1i[prey];
		bm->pSPVERTeat[SHB_id][prey][0][1] = pPREY2SHB1i[prey];
		bm->pSPVERTeat[SHB_id][prey][1][0] = pPREY1SHB2i[prey];
		bm->pSPVERTeat[SHB_id][prey][1][1] = pPREY2SHB2i[prey];
		
		/* vertebrate prey feeding preference array for pelagic sharks */
		bm->pSPVERTeat[SHP_id][prey][0][0] = pPREY1SHP1i[prey];
		bm->pSPVERTeat[SHP_id][prey][0][1] = pPREY2SHP1i[prey];
		bm->pSPVERTeat[SHP_id][prey][1][0] = pPREY1SHP2i[prey];
		bm->pSPVERTeat[SHP_id][prey][1][1] = pPREY2SHP2i[prey];
		
		/* vertebrate prey feeding preference array for reef sharks */
		bm->pSPVERTeat[SHR_id][prey][0][0] = pPREY1SHR1i[prey];
		bm->pSPVERTeat[SHR_id][prey][0][1] = pPREY2SHR1i[prey];
		bm->pSPVERTeat[SHR_id][prey][1][0] = pPREY1SHR2i[prey];
		bm->pSPVERTeat[SHR_id][prey][1][1] = pPREY2SHR2i[prey];
		
		/* vertebrate prey feeding preference array for skates and rays */
		bm->pSPVERTeat[SSK_id][prey][0][0] = pPREY1SSK1i[prey];
		bm->pSPVERTeat[SSK_id][prey][0][1] = pPREY2SSK1i[prey];
		bm->pSPVERTeat[SSK_id][prey][1][0] = pPREY1SSK2i[prey];
		bm->pSPVERTeat[SSK_id][prey][1][1] = pPREY2SSK2i[prey];
		
		/* vertebrate prey feeding preference array for seabirds */
		bm->pSPVERTeat[SB_id][prey][0][0] = pPREY1SB1i[prey];
		bm->pSPVERTeat[SB_id][prey][0][1] = pPREY2SB1i[prey];
		bm->pSPVERTeat[SB_id][prey][1][0] = pPREY1SB2i[prey];
		bm->pSPVERTeat[SB_id][prey][1][1] = pPREY2SB2i[prey];
		
		/* vertebrate prey feeding preference array for penguins */
		bm->pSPVERTeat[SP_id][prey][0][0] = pPREY1SP1i[prey];
		bm->pSPVERTeat[SP_id][prey][0][1] = pPREY2SP1i[prey];
		bm->pSPVERTeat[SP_id][prey][1][0] = pPREY1SP2i[prey];
		bm->pSPVERTeat[SP_id][prey][1][1] = pPREY2SP2i[prey];
		
		/* vertebrate prey feeding preference array for reptiles */
		bm->pSPVERTeat[REP_id][prey][0][0] = pPREY1REP1i[prey];
		bm->pSPVERTeat[REP_id][prey][0][1] = pPREY2REP1i[prey];
		bm->pSPVERTeat[REP_id][prey][1][0] = pPREY1REP2i[prey];
		bm->pSPVERTeat[REP_id][prey][1][1] = pPREY2REP2i[prey];
		
		/* vertebrate prey feeding preference array for pinnipeds */
		bm->pSPVERTeat[PIN_id][prey][0][0] = pPREY1PIN1i[prey];
		bm->pSPVERTeat[PIN_id][prey][0][1] = pPREY2PIN1i[prey];
		bm->pSPVERTeat[PIN_id][prey][1][0] = pPREY1PIN2i[prey];
		bm->pSPVERTeat[PIN_id][prey][1][1] = pPREY2PIN2i[prey];
		
		/* vertebrate prey feeding preference array for dugongs */
		bm->pSPVERTeat[WDG_id][prey][0][0] = pPREY1WDG1i[prey];
		bm->pSPVERTeat[WDG_id][prey][0][1] = pPREY2WDG1i[prey];
		bm->pSPVERTeat[WDG_id][prey][1][0] = pPREY1WDG2i[prey];
		bm->pSPVERTeat[WDG_id][prey][1][1] = pPREY2WDG2i[prey];
		
		/* vertebrate prey feeding preference array for baleen whales */
		bm->pSPVERTeat[WHB_id][prey][0][0] = pPREY1WHB1i[prey];
		bm->pSPVERTeat[WHB_id][prey][0][1] = pPREY2WHB1i[prey];
		bm->pSPVERTeat[WHB_id][prey][1][0] = pPREY1WHB2i[prey];
		bm->pSPVERTeat[WHB_id][prey][1][1] = pPREY2WHB2i[prey];
		
		/* vertebrate prey feeding preference array for small toothed whales */
		bm->pSPVERTeat[WHS_id][prey][0][0] = pPREY1WHS1i[prey];
		bm->pSPVERTeat[WHS_id][prey][0][1] = pPREY2WHS1i[prey];
		bm->pSPVERTeat[WHS_id][prey][1][0] = pPREY1WHS2i[prey];
		bm->pSPVERTeat[WHS_id][prey][1][1] = pPREY2WHS2i[prey];

		/* vertebrate prey feeding preference array for toothed whales */
		bm->pSPVERTeat[WHT_id][prey][0][0] = pPREY1WHT1i[prey];
		bm->pSPVERTeat[WHT_id][prey][0][1] = pPREY2WHT1i[prey];
		bm->pSPVERTeat[WHT_id][prey][1][0] = pPREY1WHT2i[prey];
		bm->pSPVERTeat[WHT_id][prey][1][1] = pPREY2WHT2i[prey];

		/* vertebrate prey feeding preference array for gelatinous zooplankton */
		bm->pSPVERTeat[ZGguild_id][prey][0][0] = pPREYZGi[prey];
		bm->pSPVERTeat[ZGguild_id][prey][0][1] = pPREYZGi[prey];
		bm->pSPVERTeat[ZGguild_id][prey][1][0] = pPREYZGi[prey];
		bm->pSPVERTeat[ZGguild_id][prey][1][1] = pPREYZGi[prey];
		bm->pSPeat[ZGguild_id][prey] = pPREYZGi[prey];

		/* vertebrate prey feeding preference array for cephalopods */
		bm->pSPVERTeat[CEPguild_id][prey][0][0] = pPREYCEP1i[prey];
		bm->pSPVERTeat[CEPguild_id][prey][0][1] = pPREYCEP1i[prey];
		bm->pSPVERTeat[CEPguild_id][prey][1][0] = pPREYCEP2i[prey];
		bm->pSPVERTeat[CEPguild_id][prey][1][1] = pPREYCEP2i[prey];
		bm->pSPeat[jCEPguild_id][prey] = pPREYCEP1i[prey];
		bm->pSPeat[CEPguild_id][prey] = pPREYCEP2i[prey];

		/* vertebrate prey feeding preference array for prawns */
		bm->pSPVERTeat[PWNguild_id][prey][0][0] = pPREYPWN1i[prey];
		bm->pSPVERTeat[PWNguild_id][prey][0][1] = pPREYPWN1i[prey];
		bm->pSPVERTeat[PWNguild_id][prey][1][0] = pPREYPWN2i[prey];
		bm->pSPVERTeat[PWNguild_id][prey][1][1] = pPREYPWN2i[prey];
		bm->pSPeat[jPWNguild_id][prey] = pPREYPWN1i[prey];
		bm->pSPeat[PWNguild_id][prey] = pPREYPWN2i[prey];

		/* vertebrate prey feeding preference array for shallow macrozoobenthos */
		bm->pSPVERTeat[BMSguild_id][prey][0][0] = pPREYBMSi[prey];
		bm->pSPVERTeat[BMSguild_id][prey][0][1] = pPREYBMSi[prey];
		bm->pSPVERTeat[BMSguild_id][prey][1][0] = pPREYBMSi[prey];
		bm->pSPVERTeat[BMSguild_id][prey][1][1] = pPREYBMSi[prey];
		bm->pSPeat[BMSguild_id][prey] = pPREYBMSi[prey];

		/* vertebrate prey feeding preference array for megazoobenthos */
		bm->pSPVERTeat[BMLguild_id][prey][0][0] = pPREYBMLi[prey];
		bm->pSPVERTeat[BMLguild_id][prey][0][1] = pPREYBMLi[prey];
		bm->pSPVERTeat[BMLguild_id][prey][1][0] = pPREYBMLi[prey];
		bm->pSPVERTeat[BMLguild_id][prey][1][1] = pPREYBMLi[prey];
		bm->pSPeat[BMLguild_id][prey] = pPREYBMLi[prey];

		/* vertebrate prey feeding preference array for deep macrozoobenthos */
		bm->pSPVERTeat[BMDguild_id][prey][0][0] = pPREYBMDi[prey];
		bm->pSPVERTeat[BMDguild_id][prey][0][1] = pPREYBMDi[prey];
		bm->pSPVERTeat[BMDguild_id][prey][1][0] = pPREYBMDi[prey];
		bm->pSPVERTeat[BMDguild_id][prey][1][1] = pPREYBMDi[prey];
		bm->pSPeat[BMDguild_id][prey] = pPREYBMDi[prey];

		/* invertebrate prey feeding preferences */
		bm->pSPeat[ZLguild_id][prey] = pPREYZLi[prey];
		bm->pSPeat[ZMguild_id][prey] = pPREYZMi[prey];
		bm->pSPeat[ZSguild_id][prey] = pPREYZSi[prey];
		bm->pSPeat[BDguild_id][prey] = pPREYBDi[prey];
		bm->pSPeat[BOguild_id][prey] = pPREYBOi[prey];
		bm->pSPeat[BCguild_id][prey] = pPREYBCi[prey];
		bm->pSPeat[BFSguild_id][prey] = pPREYBFSi[prey];
		bm->pSPeat[BFFguild_id][prey] = pPREYBFFi[prey];
		bm->pSPeat[BFDguild_id][prey] = pPREYBFDi[prey];
		bm->pSPeat[BGguild_id][prey] = pPREYBGi[prey];
	}

	/* Set up diet matrix */
	for(pred=0; pred<bm->K_num_vert_sp; pred++){
		for(prey=0; prey<bm->K_num_tot_sp; prey++){
			for(chrtstage=0; chrtstage<2; chrtstage++){
				for(preyage=0; preyage<2; preyage++){
					if(!bm->pSPeat[pred][prey] && bm->pSPVERTeat[pred][prey][chrtstage][preyage] > 0)
						bm->pSPeat[pred][prey] = bm->pSPVERTeat[pred][prey][chrtstage][preyage];
				}
			}
		}
	}
	
	/* Enter diet parameters for fish catch */
	for(pred=0; pred<bm->K_num_vert_sp; pred++){
		for(prey=0; prey<bm->K_num_vert_sp; prey++){
			for(chrtstage=0; chrtstage<2; chrtstage++){
				for(preyage=0; preyage<2; preyage++){
					bm->pSPFCeat[pred][prey][chrtstage][preyage] = bm->pSPVERTeat[pred][prey][chrtstage][preyage];
				}
			}
		}
	}
	
	for(prey=0; prey<bm->K_num_vert_sp; prey++){
		for(chrtstage=0; chrtstage<2; chrtstage++){
			for(preyage=0; preyage<2; preyage++){
				/* fish catch prey feeding preference array for pinnipeds */
				bm->pSPFCeat[PIN_id][prey][chrtstage][preyage] = pFCPINi[prey];
				/* fish catch prey feeding preference array for toothed whales */
				bm->pSPFCeat[WHT_id][prey][chrtstage][preyage] = pFCWHTi[prey];
				/* fish catch prey feeding preference array for small toothed whales */
				bm->pSPFCeat[WHS_id][prey][chrtstage][preyage] = pFCWHSi[prey];
			}
		}
	}

	bm->pFLEET[PIN_id][dlineFD_id] = p_linePIN;
	bm->pFLEET[PIN_id][dlineFVS_id] = p_linePIN;
	bm->pFLEET[PIN_id][plineFVO_id] = p_linePIN;
	bm->pFLEET[PIN_id][dlineSH_id] = p_linePIN;
	bm->pFLEET[PIN_id][netFD_id] = p_netPIN;
	bm->pFLEET[PIN_id][netSH_id] = p_netPIN;
	bm->pFLEET[PIN_id][dtrawlFD_id] = p_trawlPIN;
	bm->pFLEET[PIN_id][dtrawlFDB_id] = p_trawlPIN;
	bm->pFLEET[PIN_id][midwcFP_id] = p_mtrawlPIN; 
	bm->pFLEET[PIN_id][midwcFD_id] = p_mtrawlPIN; 

	bm->pFLEET[WHT_id][dlineFD_id] = p_lineWHT;
	bm->pFLEET[WHT_id][dlineFVS_id] = p_lineWHT;
	bm->pFLEET[WHT_id][plineFVO_id] = p_lineWHT;
	bm->pFLEET[WHT_id][dlineSH_id] = p_lineWHT;

	bm->pFLEET[WHS_id][dlineFD_id] = p_lineWHS;
	bm->pFLEET[WHS_id][dlineFVS_id] = p_lineWHS;
	bm->pFLEET[WHS_id][plineFVO_id] = p_lineWHS;
	bm->pFLEET[WHS_id][dlineSH_id] = p_lineWHS;

	for(pred=0; pred<bm->K_num_tot_sp; pred++){
		for(prey=0; prey<bm->K_num_vert_sp; prey++){
			if(bm->pSPeat[pred][prey]>0)
				bm->SP_prms[pred][fisheater_id] = 1;
		}
		for(prey=0; prey<bm->K_num_fisheries; prey++){
			if(bm->pFLEET[pred][prey]>0)
				bm->SP_prms[pred][catcheater_id] = 1;
		}
	}

	/* Set up age structured feeding terms */
	for(b=0; b<bm->K_num_cohorts; b++){
		bm->pSPageeat[FVD_id][b][ZGageAGE_PREY_id] = p_ZGFVDi[b];
		bm->pSPageeat[FVD_id][b][ZLageAGE_PREY_id] = p_ZLFVDi[b];
		bm->pSPageeat[FVD_id][b][ZMageAGE_PREY_id] = p_ZMFVDi[b];
		bm->pSPageeat[FVD_id][b][BCageAGE_PREY_id] = p_BCFVDi[b];
		bm->pSPageeat[FVD_id][b][BDageAGE_PREY_id] = p_BDFVDi[b];
		bm->pSPageeat[FVD_id][b][BFageAGE_PREY_id] = p_BFFVDi[b];
		bm->pSPageeat[FVD_id][b][BFSageAGE_PREY_id] = p_BFSFVDi[b];
		bm->pSPageeat[FVD_id][b][BGageAGE_PREY_id] = p_BGFVDi[b];
		bm->pSPageeat[FVD_id][b][BMageAGE_PREY_id] = p_BMFVDi[b];
		bm->pSPageeat[FVD_id][b][BMLageAGE_PREY_id] = p_BMLFVDi[b];

		bm->pSPageeat[FVS_id][b][ZGageAGE_PREY_id] = p_ZGFVSi[b];
		bm->pSPageeat[FVS_id][b][ZLageAGE_PREY_id] = p_ZLFVSi[b];
		bm->pSPageeat[FVS_id][b][ZMageAGE_PREY_id] = p_ZMFVSi[b];
		bm->pSPageeat[FVS_id][b][BCageAGE_PREY_id] = p_BCFVSi[b];
		bm->pSPageeat[FVS_id][b][BDageAGE_PREY_id] = p_BDFVSi[b];
		bm->pSPageeat[FVS_id][b][BFageAGE_PREY_id] = p_BFFVSi[b];
		bm->pSPageeat[FVS_id][b][BFSageAGE_PREY_id] = p_BFSFVSi[b];
		bm->pSPageeat[FVS_id][b][BGageAGE_PREY_id] = p_BGFVSi[b];
		bm->pSPageeat[FVS_id][b][BMageAGE_PREY_id] = p_BMFVSi[b];
		bm->pSPageeat[FVS_id][b][BMLageAGE_PREY_id] = p_BMLFVSi[b];

		bm->pSPageeat[FVV_id][b][ZGageAGE_PREY_id] = p_ZGFVVi[b];
		bm->pSPageeat[FVV_id][b][ZLageAGE_PREY_id] = p_ZLFVVi[b];
		bm->pSPageeat[FVV_id][b][ZMageAGE_PREY_id] = p_ZMFVVi[b];
		bm->pSPageeat[FVV_id][b][BCageAGE_PREY_id] = p_BCFVVi[b];
		bm->pSPageeat[FVV_id][b][BDageAGE_PREY_id] = p_BDFVVi[b];
		bm->pSPageeat[FVV_id][b][BFageAGE_PREY_id] = p_BFFVVi[b];
		bm->pSPageeat[FVV_id][b][BFSageAGE_PREY_id] = p_BFSFVVi[b];
		bm->pSPageeat[FVV_id][b][BGageAGE_PREY_id] = p_BGFVVi[b];
		bm->pSPageeat[FVV_id][b][BMageAGE_PREY_id] = p_BMFVVi[b];
		bm->pSPageeat[FVV_id][b][BMLageAGE_PREY_id] = p_BMLFVVi[b];

		bm->pSPageeat[FVB_id][b][ZGageAGE_PREY_id] = p_ZGFVBi[b];
		bm->pSPageeat[FVB_id][b][ZLageAGE_PREY_id] = p_ZLFVBi[b];
		bm->pSPageeat[FVB_id][b][ZMageAGE_PREY_id] = p_ZMFVBi[b];
		bm->pSPageeat[FVB_id][b][BCageAGE_PREY_id] = p_BCFVBi[b];
		bm->pSPageeat[FVB_id][b][BDageAGE_PREY_id] = p_BDFVBi[b];
		bm->pSPageeat[FVB_id][b][BFageAGE_PREY_id] = p_BFFVBi[b];
		bm->pSPageeat[FVB_id][b][BFSageAGE_PREY_id] = p_BFSFVBi[b];
		bm->pSPageeat[FVB_id][b][BGageAGE_PREY_id] = p_BGFVBi[b];
		bm->pSPageeat[FVB_id][b][BMageAGE_PREY_id] = p_BMFVBi[b];
		bm->pSPageeat[FVB_id][b][BMLageAGE_PREY_id] = p_BMLFVBi[b];

		bm->pSPageeat[FVT_id][b][ZGageAGE_PREY_id] = p_ZGFVTi[b];
		bm->pSPageeat[FVT_id][b][ZLageAGE_PREY_id] = p_ZLFVTi[b];
		bm->pSPageeat[FVT_id][b][ZMageAGE_PREY_id] = p_ZMFVTi[b];
		bm->pSPageeat[FVT_id][b][BCageAGE_PREY_id] = p_BCFVTi[b];
		bm->pSPageeat[FVT_id][b][BDageAGE_PREY_id] = p_BDFVTi[b];
		bm->pSPageeat[FVT_id][b][BFageAGE_PREY_id] = p_BFFVTi[b];
		bm->pSPageeat[FVT_id][b][BFSageAGE_PREY_id] = p_BFSFVTi[b];
		bm->pSPageeat[FVT_id][b][BGageAGE_PREY_id] = p_BGFVTi[b];
		bm->pSPageeat[FVT_id][b][BMageAGE_PREY_id] = p_BMFVTi[b];
		bm->pSPageeat[FVT_id][b][BMLageAGE_PREY_id] = p_BMLFVTi[b];

		bm->pSPageeat[FVO_id][b][ZGageAGE_PREY_id] = p_ZGFVOi[b];
		bm->pSPageeat[FVO_id][b][ZLageAGE_PREY_id] = p_ZLFVOi[b];
		bm->pSPageeat[FVO_id][b][ZMageAGE_PREY_id] = p_ZMFVOi[b];
		bm->pSPageeat[FVO_id][b][BCageAGE_PREY_id] = p_BCFVOi[b];
		bm->pSPageeat[FVO_id][b][BDageAGE_PREY_id] = p_BDFVOi[b];
		bm->pSPageeat[FVO_id][b][BFageAGE_PREY_id] = p_BFFVOi[b];
		bm->pSPageeat[FVO_id][b][BFSageAGE_PREY_id] = p_BFSFVOi[b];
		bm->pSPageeat[FVO_id][b][BGageAGE_PREY_id] = p_BGFVOi[b];
		bm->pSPageeat[FVO_id][b][BMageAGE_PREY_id] = p_BMFVOi[b];
		bm->pSPageeat[FVO_id][b][BMLageAGE_PREY_id] = p_BMLFVOi[b];

		bm->pSPageeat[FMM_id][b][ZGageAGE_PREY_id] = p_ZGFMMi[b];
		bm->pSPageeat[FMM_id][b][ZLageAGE_PREY_id] = p_ZLFMMi[b];
		bm->pSPageeat[FMM_id][b][ZMageAGE_PREY_id] = p_ZMFMMi[b];
		bm->pSPageeat[FMM_id][b][BCageAGE_PREY_id] = p_BCFMMi[b];
		bm->pSPageeat[FMM_id][b][BDageAGE_PREY_id] = p_BDFMMi[b];
		bm->pSPageeat[FMM_id][b][BFageAGE_PREY_id] = p_BFFMMi[b];
		bm->pSPageeat[FMM_id][b][BFSageAGE_PREY_id] = p_BFSFMMi[b];
		bm->pSPageeat[FMM_id][b][BGageAGE_PREY_id] = p_BGFMMi[b];
		bm->pSPageeat[FMM_id][b][BMageAGE_PREY_id] = p_BMFMMi[b];
		bm->pSPageeat[FMM_id][b][BMLageAGE_PREY_id] = p_BMLFMMi[b];
		
		bm->pSPageeat[FDD_id][b][ZGageAGE_PREY_id] = p_ZGFDDi[b];
		bm->pSPageeat[FDD_id][b][ZLageAGE_PREY_id] = p_ZLFDDi[b];
		bm->pSPageeat[FDD_id][b][ZMageAGE_PREY_id] = p_ZMFDDi[b];
		bm->pSPageeat[FDD_id][b][BCageAGE_PREY_id] = p_BCFDDi[b];
		bm->pSPageeat[FDD_id][b][BDageAGE_PREY_id] = p_BDFDDi[b];
		bm->pSPageeat[FDD_id][b][BFageAGE_PREY_id] = p_BFFDDi[b];
		bm->pSPageeat[FDD_id][b][BFSageAGE_PREY_id] = p_BFSFDDi[b];
		bm->pSPageeat[FDD_id][b][BGageAGE_PREY_id] = p_BGFDDi[b];
		bm->pSPageeat[FDD_id][b][BMageAGE_PREY_id] = p_BMFDDi[b];
		bm->pSPageeat[FDD_id][b][BMLageAGE_PREY_id] = p_BMLFDDi[b];

		bm->pSPageeat[FDS_id][b][ZGageAGE_PREY_id] = p_ZGFDSi[b];
		bm->pSPageeat[FDS_id][b][ZLageAGE_PREY_id] = p_ZLFDSi[b];
		bm->pSPageeat[FDS_id][b][ZMageAGE_PREY_id] = p_ZMFDSi[b];
		bm->pSPageeat[FDS_id][b][BCageAGE_PREY_id] = p_BCFDSi[b];
		bm->pSPageeat[FDS_id][b][BDageAGE_PREY_id] = p_BDFDSi[b];
		bm->pSPageeat[FDS_id][b][BFageAGE_PREY_id] = p_BFFDSi[b];
		bm->pSPageeat[FDS_id][b][BFSageAGE_PREY_id] = p_BFSFDSi[b];
		bm->pSPageeat[FDS_id][b][BGageAGE_PREY_id] = p_BGFDSi[b];
		bm->pSPageeat[FDS_id][b][BMageAGE_PREY_id] = p_BMFDSi[b];
		bm->pSPageeat[FDS_id][b][BMLageAGE_PREY_id] = p_BMLFDSi[b];

		bm->pSPageeat[FDB_id][b][ZGageAGE_PREY_id] = p_ZGFDBi[b];
		bm->pSPageeat[FDB_id][b][ZLageAGE_PREY_id] = p_ZLFDBi[b];
		bm->pSPageeat[FDB_id][b][ZMageAGE_PREY_id] = p_ZMFDBi[b];
		bm->pSPageeat[FDB_id][b][BCageAGE_PREY_id] = p_BCFDBi[b];
		bm->pSPageeat[FDB_id][b][BDageAGE_PREY_id] = p_BDFDBi[b];
		bm->pSPageeat[FDB_id][b][BFageAGE_PREY_id] = p_BFFDBi[b];
		bm->pSPageeat[FDB_id][b][BFSageAGE_PREY_id] = p_BFSFDBi[b];
		bm->pSPageeat[FDB_id][b][BGageAGE_PREY_id] = p_BGFDBi[b];
		bm->pSPageeat[FDB_id][b][BMageAGE_PREY_id] = p_BMFDBi[b];
		bm->pSPageeat[FDB_id][b][BMLageAGE_PREY_id] = p_BMLFDBi[b];

		bm->pSPageeat[FDC_id][b][ZGageAGE_PREY_id] = p_ZGFDCi[b];
		bm->pSPageeat[FDC_id][b][ZLageAGE_PREY_id] = p_ZLFDCi[b];
		bm->pSPageeat[FDC_id][b][ZMageAGE_PREY_id] = p_ZMFDCi[b];
		bm->pSPageeat[FDC_id][b][BCageAGE_PREY_id] = p_BCFDCi[b];
		bm->pSPageeat[FDC_id][b][BDageAGE_PREY_id] = p_BDFDCi[b];
		bm->pSPageeat[FDC_id][b][BFageAGE_PREY_id] = p_BFFDCi[b];
		bm->pSPageeat[FDC_id][b][BFSageAGE_PREY_id] = p_BFSFDCi[b];
		bm->pSPageeat[FDC_id][b][BGageAGE_PREY_id] = p_BGFDCi[b];
		bm->pSPageeat[FDC_id][b][BMageAGE_PREY_id] = p_BMFDCi[b];
		bm->pSPageeat[FDC_id][b][BMLageAGE_PREY_id] = p_BMLFDCi[b];

		bm->pSPageeat[FDO_id][b][ZGageAGE_PREY_id] = p_ZGFDOi[b];
		bm->pSPageeat[FDO_id][b][ZLageAGE_PREY_id] = p_ZLFDOi[b];
		bm->pSPageeat[FDO_id][b][ZMageAGE_PREY_id] = p_ZMFDOi[b];
		bm->pSPageeat[FDO_id][b][BCageAGE_PREY_id] = p_BCFDOi[b];
		bm->pSPageeat[FDO_id][b][BDageAGE_PREY_id] = p_BDFDOi[b];
		bm->pSPageeat[FDO_id][b][BFageAGE_PREY_id] = p_BFFDOi[b];
		bm->pSPageeat[FDO_id][b][BFSageAGE_PREY_id] = p_BFSFDOi[b];
		bm->pSPageeat[FDO_id][b][BGageAGE_PREY_id] = p_BGFDOi[b];
		bm->pSPageeat[FDO_id][b][BMageAGE_PREY_id] = p_BMFDOi[b];
		bm->pSPageeat[FDO_id][b][BMLageAGE_PREY_id] = p_BMLFDOi[b];

		bm->pSPageeat[FDE_id][b][ZGageAGE_PREY_id] = p_ZGFDEi[b];
		bm->pSPageeat[FDE_id][b][ZLageAGE_PREY_id] = p_ZLFDEi[b];
		bm->pSPageeat[FDE_id][b][ZMageAGE_PREY_id] = p_ZMFDEi[b];
		bm->pSPageeat[FDE_id][b][BCageAGE_PREY_id] = p_BCFDEi[b];
		bm->pSPageeat[FDE_id][b][BDageAGE_PREY_id] = p_BDFDEi[b];
		bm->pSPageeat[FDE_id][b][BFageAGE_PREY_id] = p_BFFDEi[b];
		bm->pSPageeat[FDE_id][b][BFSageAGE_PREY_id] = p_BFSFDEi[b];
		bm->pSPageeat[FDE_id][b][BGageAGE_PREY_id] = p_BGFDEi[b];
		bm->pSPageeat[FDE_id][b][BMageAGE_PREY_id] = p_BMFDEi[b];
		bm->pSPageeat[FDE_id][b][BMLageAGE_PREY_id] = p_BMLFDEi[b];

		bm->pSPageeat[FDF_id][b][ZGageAGE_PREY_id] = p_ZGFDFi[b];
		bm->pSPageeat[FDF_id][b][ZLageAGE_PREY_id] = p_ZLFDFi[b];
		bm->pSPageeat[FDF_id][b][ZMageAGE_PREY_id] = p_ZMFDFi[b];
		bm->pSPageeat[FDF_id][b][BCageAGE_PREY_id] = p_BCFDFi[b];
		bm->pSPageeat[FDF_id][b][BDageAGE_PREY_id] = p_BDFDFi[b];
		bm->pSPageeat[FDF_id][b][BFageAGE_PREY_id] = p_BFFDFi[b];
		bm->pSPageeat[FDF_id][b][BFSageAGE_PREY_id] = p_BFSFDFi[b];
		bm->pSPageeat[FDF_id][b][BGageAGE_PREY_id] = p_BGFDFi[b];
		bm->pSPageeat[FDF_id][b][BMageAGE_PREY_id] = p_BMFDFi[b];
		bm->pSPageeat[FDF_id][b][BMLageAGE_PREY_id] = p_BMLFDFi[b];

		bm->pSPageeat[SHB_id][b][ZGageAGE_PREY_id] = p_ZGSHBi[b];
		bm->pSPageeat[SHB_id][b][ZLageAGE_PREY_id] = p_ZLSHBi[b];
		bm->pSPageeat[SHB_id][b][ZMageAGE_PREY_id] = p_ZMSHBi[b];
		bm->pSPageeat[SHB_id][b][BCageAGE_PREY_id] = p_BCSHBi[b];
		bm->pSPageeat[SHB_id][b][BDageAGE_PREY_id] = p_BDSHBi[b];
		bm->pSPageeat[SHB_id][b][BFageAGE_PREY_id] = p_BFSHBi[b];
		bm->pSPageeat[SHB_id][b][BFSageAGE_PREY_id] = p_BFSSHBi[b];
		bm->pSPageeat[SHB_id][b][BGageAGE_PREY_id] = p_BGSHBi[b];
		bm->pSPageeat[SHB_id][b][BMageAGE_PREY_id] = p_BMSHBi[b];
		bm->pSPageeat[SHB_id][b][BMLageAGE_PREY_id] = p_BMLSHBi[b];

		bm->pSPageeat[SHD_id][b][ZGageAGE_PREY_id] = p_ZGSHDi[b];
		bm->pSPageeat[SHD_id][b][ZLageAGE_PREY_id] = p_ZLSHDi[b];
		bm->pSPageeat[SHD_id][b][ZMageAGE_PREY_id] = p_ZMSHDi[b];
		bm->pSPageeat[SHD_id][b][BCageAGE_PREY_id] = p_BCSHDi[b];
		bm->pSPageeat[SHD_id][b][BDageAGE_PREY_id] = p_BDSHDi[b];
		bm->pSPageeat[SHD_id][b][BFageAGE_PREY_id] = p_BFSHDi[b];
		bm->pSPageeat[SHD_id][b][BFSageAGE_PREY_id] = p_BFSSHDi[b];
		bm->pSPageeat[SHD_id][b][BGageAGE_PREY_id] = p_BGSHDi[b];
		bm->pSPageeat[SHD_id][b][BMageAGE_PREY_id] = p_BMSHDi[b];
		bm->pSPageeat[SHD_id][b][BMLageAGE_PREY_id] = p_BMLSHDi[b];

		bm->pSPageeat[SHC_id][b][ZGageAGE_PREY_id] = p_ZGSHCi[b];
		bm->pSPageeat[SHC_id][b][ZLageAGE_PREY_id] = p_ZLSHCi[b];
		bm->pSPageeat[SHC_id][b][ZMageAGE_PREY_id] = p_ZMSHCi[b];
		bm->pSPageeat[SHC_id][b][BCageAGE_PREY_id] = p_BCSHCi[b];
		bm->pSPageeat[SHC_id][b][BDageAGE_PREY_id] = p_BDSHCi[b];
		bm->pSPageeat[SHC_id][b][BFageAGE_PREY_id] = p_BFSHCi[b];
		bm->pSPageeat[SHC_id][b][BFSageAGE_PREY_id] = p_BFSSHCi[b];
		bm->pSPageeat[SHC_id][b][BGageAGE_PREY_id] = p_BGSHCi[b];
		bm->pSPageeat[SHC_id][b][BMageAGE_PREY_id] = p_BMSHCi[b];
		bm->pSPageeat[SHC_id][b][BMLageAGE_PREY_id] = p_BMLSHCi[b];

		bm->pSPageeat[SHP_id][b][ZGageAGE_PREY_id] = p_ZGSHPi[b];
		bm->pSPageeat[SHP_id][b][ZLageAGE_PREY_id] = p_ZLSHPi[b];
		bm->pSPageeat[SHP_id][b][ZMageAGE_PREY_id] = p_ZMSHPi[b];
		bm->pSPageeat[SHP_id][b][BCageAGE_PREY_id] = p_BCSHPi[b];
		bm->pSPageeat[SHP_id][b][BDageAGE_PREY_id] = p_BDSHPi[b];
		bm->pSPageeat[SHP_id][b][BFageAGE_PREY_id] = p_BFSHPi[b];
		bm->pSPageeat[SHP_id][b][BFSageAGE_PREY_id] = p_BFSSHPi[b];
		bm->pSPageeat[SHP_id][b][BGageAGE_PREY_id] = p_BGSHPi[b];
		bm->pSPageeat[SHP_id][b][BMageAGE_PREY_id] = p_BMSHPi[b];
		bm->pSPageeat[SHP_id][b][BMLageAGE_PREY_id] = p_BMLSHPi[b];

		bm->pSPageeat[SHR_id][b][ZGageAGE_PREY_id] = p_ZGSHRi[b];
		bm->pSPageeat[SHR_id][b][ZLageAGE_PREY_id] = p_ZLSHRi[b];
		bm->pSPageeat[SHR_id][b][ZMageAGE_PREY_id] = p_ZMSHRi[b];
		bm->pSPageeat[SHR_id][b][BCageAGE_PREY_id] = p_BCSHRi[b];
		bm->pSPageeat[SHR_id][b][BDageAGE_PREY_id] = p_BDSHRi[b];
		bm->pSPageeat[SHR_id][b][BFageAGE_PREY_id] = p_BFSHRi[b];
		bm->pSPageeat[SHR_id][b][BFSageAGE_PREY_id] = p_BFSSHRi[b];
		bm->pSPageeat[SHR_id][b][BGageAGE_PREY_id] = p_BGSHRi[b];
		bm->pSPageeat[SHR_id][b][BMageAGE_PREY_id] = p_BMSHRi[b];
		bm->pSPageeat[SHR_id][b][BMLageAGE_PREY_id] = p_BMLSHRi[b];

	}
	
	for(b=0; b<ncohorts; b++){
		/* Vertebrate consumption parameters */
		bm->C_spVERT[FPL_id][b] = C_FPLi[b];
		bm->C_spVERT[FPS_id][b] = C_FPSi[b];
		bm->C_spVERT[FPO_id][b] = C_FPOi[b];
		bm->C_spVERT[FVD_id][b] = C_FVDi[b];
		bm->C_spVERT[FVV_id][b] = C_FVVi[b];
		bm->C_spVERT[FVS_id][b] = C_FVSi[b];
		bm->C_spVERT[FVT_id][b] = C_FVTi[b];
		bm->C_spVERT[FVO_id][b] = C_FVOi[b];
		bm->C_spVERT[FVB_id][b] = C_FVBi[b];
		bm->C_spVERT[FMM_id][b] = C_FMMi[b];
		bm->C_spVERT[FMN_id][b] = C_FMNi[b];
		bm->C_spVERT[FBP_id][b] = C_FBPi[b];
		bm->C_spVERT[FDD_id][b] = C_FDDi[b];
		bm->C_spVERT[FDS_id][b] = C_FDSi[b];
		bm->C_spVERT[FDB_id][b] = C_FDBi[b];
		bm->C_spVERT[FDC_id][b] = C_FDCi[b];
		bm->C_spVERT[FDO_id][b] = C_FDOi[b];
		bm->C_spVERT[FDE_id][b] = C_FDEi[b];
		bm->C_spVERT[FDF_id][b] = C_FDFi[b];
		bm->C_spVERT[FDP_id][b] = C_FDPi[b];
		bm->C_spVERT[FDM_id][b] = C_FDMi[b];
		bm->C_spVERT[SHB_id][b] = C_SHBi[b];
		bm->C_spVERT[SHD_id][b] = C_SHDi[b];
		bm->C_spVERT[SHC_id][b] = C_SHCi[b];
		bm->C_spVERT[SHP_id][b] = C_SHPi[b];
		bm->C_spVERT[SHR_id][b] = C_SHRi[b];
		bm->C_spVERT[SSK_id][b] = C_SSKi[b];
		bm->C_spVERT[SB_id][b] = C_SBi[b];
		bm->C_spVERT[SP_id][b] = C_SPi[b];
		bm->C_spVERT[REP_id][b] = C_REPi[b];
		bm->C_spVERT[PIN_id][b] = C_PINi[b];
		bm->C_spVERT[WDG_id][b] = C_WDGi[b];
		bm->C_spVERT[WHB_id][b] = C_WHBi[b];
		bm->C_spVERT[WHT_id][b] = C_WHTi[b];
		bm->C_spVERT[WHS_id][b] = C_WHSi[b];

		/* Vertebrate growth parameters */
		bm->mum_spVERT[FPL_id][b] = mum_FPLi[b];
		bm->mum_spVERT[FPS_id][b] = mum_FPSi[b];
		bm->mum_spVERT[FPO_id][b] = mum_FPOi[b];
		bm->mum_spVERT[FVD_id][b] = mum_FVDi[b];
		bm->mum_spVERT[FVV_id][b] = mum_FVVi[b];
		bm->mum_spVERT[FVS_id][b] = mum_FVSi[b];
		bm->mum_spVERT[FVT_id][b] = mum_FVTi[b];
		bm->mum_spVERT[FVO_id][b] = mum_FVOi[b];
		bm->mum_spVERT[FVB_id][b] = mum_FVBi[b];
		bm->mum_spVERT[FMM_id][b] = mum_FMMi[b];
		bm->mum_spVERT[FMN_id][b] = mum_FMNi[b];
		bm->mum_spVERT[FBP_id][b] = mum_FBPi[b];
		bm->mum_spVERT[FDD_id][b] = mum_FDDi[b];
		bm->mum_spVERT[FDS_id][b] = mum_FDSi[b];
		bm->mum_spVERT[FDB_id][b] = mum_FDBi[b];
		bm->mum_spVERT[FDC_id][b] = mum_FDCi[b];
		bm->mum_spVERT[FDO_id][b] = mum_FDOi[b];
		bm->mum_spVERT[FDE_id][b] = mum_FDEi[b];
		bm->mum_spVERT[FDF_id][b] = mum_FDFi[b];
		bm->mum_spVERT[FDP_id][b] = mum_FDPi[b];
		bm->mum_spVERT[FDM_id][b] = mum_FDMi[b];
		bm->mum_spVERT[SHB_id][b] = mum_SHBi[b];
		bm->mum_spVERT[SHD_id][b] = mum_SHDi[b];
		bm->mum_spVERT[SHC_id][b] = mum_SHCi[b];
		bm->mum_spVERT[SHP_id][b] = mum_SHPi[b];
		bm->mum_spVERT[SHR_id][b] = mum_SHRi[b];
		bm->mum_spVERT[SSK_id][b] = mum_SSKi[b];
		bm->mum_spVERT[SB_id][b] = mum_SBi[b];
		bm->mum_spVERT[SP_id][b] = mum_SPi[b];
		bm->mum_spVERT[REP_id][b] = mum_REPi[b];
		bm->mum_spVERT[PIN_id][b] = mum_PINi[b];
		bm->mum_spVERT[WDG_id][b] = mum_WDGi[b];
		bm->mum_spVERT[WHB_id][b] = mum_WHBi[b];
		bm->mum_spVERT[WHT_id][b] = mum_WHTi[b];
		bm->mum_spVERT[WHS_id][b] = mum_WHSi[b];

		/* Vertebrate spawning parameters */
		bm->FSPB[FPL_id][b] = FSPB_FPLi[b];
		bm->FSPB[FPS_id][b] = FSPB_FPSi[b];
		bm->FSPB[FPO_id][b] = FSPB_FPOi[b];
		bm->FSPB[FVD_id][b] = FSPB_FVDi[b];
		bm->FSPB[FVV_id][b] = FSPB_FVVi[b];
		bm->FSPB[FVS_id][b] = FSPB_FVSi[b];
		bm->FSPB[FVT_id][b] = FSPB_FVTi[b];
		bm->FSPB[FVO_id][b] = FSPB_FVOi[b];
		bm->FSPB[FVB_id][b] = FSPB_FVBi[b];
		bm->FSPB[FMM_id][b] = FSPB_FMMi[b];
		bm->FSPB[FMN_id][b] = FSPB_FMNi[b];
		bm->FSPB[FBP_id][b] = FSPB_FBPi[b];
		bm->FSPB[FDD_id][b] = FSPB_FDDi[b];
		bm->FSPB[FDS_id][b] = FSPB_FDSi[b];
		bm->FSPB[FDB_id][b] = FSPB_FDBi[b];
		bm->FSPB[FDC_id][b] = FSPB_FDCi[b];
		bm->FSPB[FDO_id][b] = FSPB_FDOi[b];
		bm->FSPB[FDE_id][b] = FSPB_FDEi[b];
		bm->FSPB[FDF_id][b] = FSPB_FDFi[b];
		bm->FSPB[FDP_id][b] = FSPB_FDPi[b];
		bm->FSPB[FDM_id][b] = FSPB_FDMi[b];
		bm->FSPB[SHD_id][b] = FSPB_SHDi[b];
		bm->FSPB[SHC_id][b] = FSPB_SHCi[b];
		bm->FSPB[SHP_id][b] = FSPB_SHPi[b];
		bm->FSPB[SHB_id][b] = FSPB_SHBi[b];
		bm->FSPB[SHR_id][b] = FSPB_SHRi[b];
		bm->FSPB[SSK_id][b] = FSPB_SSKi[b];
		bm->FSPB[SB_id][b] = FSPB_SBi[b];
		bm->FSPB[SP_id][b] = FSPB_SPi[b];
		bm->FSPB[REP_id][b] = FSPB_REPi[b];
		bm->FSPB[PIN_id][b] = FSPB_PINi[b];
		bm->FSPB[WDG_id][b] = FSPB_WDGi[b];
		bm->FSPB[WHB_id][b] = FSPB_WHBi[b];
		bm->FSPB[WHT_id][b] = FSPB_WHTi[b];
		bm->FSPB[WHS_id][b] = FSPB_WHSi[b];
	}

	for(b=0; b<4; b++){
		/* Implicit seabird and marine mammal induced mortality per quarter 
		(converted to per second from per day in actual mortality routine) */
		bm->mS[FPS_id][b][0] = mS_SBFPSi[b];
		bm->mS[FPL_id][b][0] = mS_SBFPLi[b];
		bm->mS[FPO_id][b][0] = mS_SBFPOi[b];
		bm->mS[FBP_id][b][0] = mS_SBFBPi[b];
		bm->mS[FVS_id][b][0] = mS_SBFVSi[b];
		bm->mS[FVT_id][b][0] = mS_SBFVTi[b];
		bm->mS[FVB_id][b][0] = mS_SBFVBi[b];
		bm->mS[FDS_id][b][0] = mS_SBFDSi[b];
		bm->mS[FDE_id][b][0] = mS_SBFDEi[b];
		bm->mS[FDB_id][b][0] = mS_SBFDBi[b];
	
		/* Implicit large fish induced mortality per quarter 
		(converted to per second from per day in actual mortality routine)*/
		bm->mS[FPS_id][b][1] = mS_FDFPSi[b];
		bm->mS[FPL_id][b][1] = mS_FDFPLi[b];
		bm->mS[FPO_id][b][1] = mS_FDFPOi[b];
		bm->mS[FVS_id][b][1] = mS_FDFVSi[b];
		bm->mS[FVD_id][b][1] = mS_FDFVDi[b];
		bm->mS[FVV_id][b][1] = mS_FDFVVi[b];
		bm->mS[FVT_id][b][1] = mS_FDFVTi[b];
		bm->mS[FVO_id][b][1] = mS_FDFVOi[b];
		bm->mS[FVB_id][b][1] = mS_FDFVBi[b];
		bm->mS[FMM_id][b][1] = mS_FDFMMi[b];
		bm->mS[FMN_id][b][1] = mS_FDFMNi[b];
		bm->mS[FBP_id][b][1] = mS_FDFBPi[b];
		bm->mS[FDS_id][b][1] = mS_FDFDSi[b];
		bm->mS[FDD_id][b][1] = mS_FDFDDi[b];
		bm->mS[FDB_id][b][1] = mS_FDFDBi[b];
		bm->mS[FDE_id][b][1] = mS_FDFDEi[b];
		bm->mS[FDF_id][b][1] = mS_FDFDFi[b];
		bm->mS[FDC_id][b][1] = mS_FDFDCi[b];
		bm->mS[FDO_id][b][1] = mS_FDFDOi[b];
		bm->mS[SHB_id][b][1] = mS_FDSHBi[b];		
	}

	for(b=0; b<bm->nbox; b++) {
		/* Populate recruitment spatial distribution array */
		bm->recruit_hdistrib[b][FPL_id] = FPL_recruit_hdistribi[b];
		bm->recruit_hdistrib[b][FPS_id] = FPS_recruit_hdistribi[b];
		bm->recruit_hdistrib[b][FPO_id] = FPO_recruit_hdistribi[b];
		bm->recruit_hdistrib[b][FVD_id] = FVD_recruit_hdistribi[b];
		bm->recruit_hdistrib[b][FVV_id] = FVV_recruit_hdistribi[b];
		bm->recruit_hdistrib[b][FVS_id] = FVS_recruit_hdistribi[b];
		bm->recruit_hdistrib[b][FVT_id] = FVT_recruit_hdistribi[b];
		bm->recruit_hdistrib[b][FVO_id] = FVO_recruit_hdistribi[b];
		bm->recruit_hdistrib[b][FVB_id] = FVB_recruit_hdistribi[b];
		bm->recruit_hdistrib[b][FMM_id] = FMM_recruit_hdistribi[b];
		bm->recruit_hdistrib[b][FMN_id] = FMN_recruit_hdistribi[b];
		bm->recruit_hdistrib[b][FBP_id] = FBP_recruit_hdistribi[b];
		bm->recruit_hdistrib[b][FDD_id] = FDD_recruit_hdistribi[b];
		bm->recruit_hdistrib[b][FDS_id] = FDS_recruit_hdistribi[b];
		bm->recruit_hdistrib[b][FDB_id] = FDB_recruit_hdistribi[b];
		bm->recruit_hdistrib[b][FDC_id] = FDC_recruit_hdistribi[b];
		bm->recruit_hdistrib[b][FDO_id] = FDO_recruit_hdistribi[b];
		bm->recruit_hdistrib[b][FDE_id] = FDE_recruit_hdistribi[b];
		bm->recruit_hdistrib[b][FDF_id] = FDF_recruit_hdistribi[b];
		bm->recruit_hdistrib[b][FDP_id] = FDP_recruit_hdistribi[b];
		bm->recruit_hdistrib[b][FDM_id] = FDM_recruit_hdistribi[b];
		bm->recruit_hdistrib[b][SHD_id] = SHD_recruit_hdistribi[b];
		bm->recruit_hdistrib[b][SHC_id] = SHC_recruit_hdistribi[b];
		bm->recruit_hdistrib[b][SHP_id] = SHP_recruit_hdistribi[b];
		bm->recruit_hdistrib[b][SHB_id] = SHB_recruit_hdistribi[b];
		bm->recruit_hdistrib[b][SHR_id] = SHR_recruit_hdistribi[b];
		bm->recruit_hdistrib[b][SSK_id] = SSK_recruit_hdistribi[b];
		bm->recruit_hdistrib[b][SB_id] = SB_recruit_hdistribi[b];
		bm->recruit_hdistrib[b][SP_id] = SP_recruit_hdistribi[b];
		bm->recruit_hdistrib[b][REP_id] = REP_recruit_hdistribi[b];
		bm->recruit_hdistrib[b][PIN_id] = PIN_recruit_hdistribi[b];
		bm->recruit_hdistrib[b][WDG_id] = WDG_recruit_hdistribi[b];
		bm->recruit_hdistrib[b][WHB_id] = WHB_recruit_hdistribi[b];
		bm->recruit_hdistrib[b][WHT_id] = WHT_recruit_hdistribi[b];
		bm->recruit_hdistrib[b][WHS_id] = WHS_recruit_hdistribi[b];

		/* Migration matrices for large planktivorous fish */
		distribVERT[b][0][1][FPL_id] = FFPL_S1i[b];
		distribVERT[b][1][1][FPL_id] = FFPL_S2i[b];
		distribVERT[b][2][1][FPL_id] = FFPL_S3i[b];
		distribVERT[b][3][1][FPL_id] = FFPL_S4i[b];
		distribVERT[b][0][0][FPL_id] = FFPL_S1juvi[b];
		distribVERT[b][1][0][FPL_id] = FFPL_S2juvi[b];
		distribVERT[b][2][0][FPL_id] = FFPL_S3juvi[b];
		distribVERT[b][3][0][FPL_id] = FFPL_S4juvi[b];
		/* Migration matrices for small planktivorous fish */
		distribVERT[b][0][1][FPS_id] = FFPS_S1i[b];
		distribVERT[b][1][1][FPS_id] = FFPS_S2i[b];
		distribVERT[b][2][1][FPS_id] = FFPS_S3i[b];
		distribVERT[b][3][1][FPS_id] = FFPS_S4i[b];
		distribVERT[b][0][0][FPS_id] = FFPS_S1juvi[b];
		distribVERT[b][1][0][FPS_id] = FFPS_S2juvi[b];
		distribVERT[b][2][0][FPS_id] = FFPS_S3juvi[b];
		distribVERT[b][3][0][FPS_id] = FFPS_S4juvi[b];
		/* Migration matrices for other planktivorous fish */
		distribVERT[b][0][1][FPO_id] = FFPO_S1i[b];
		distribVERT[b][1][1][FPO_id] = FFPO_S2i[b];
		distribVERT[b][2][1][FPO_id] = FFPO_S3i[b];
		distribVERT[b][3][1][FPO_id] = FFPO_S4i[b];
		distribVERT[b][0][0][FPO_id] = FFPO_S1juvi[b];
		distribVERT[b][1][0][FPO_id] = FFPO_S2juvi[b];
		distribVERT[b][2][0][FPO_id] = FFPO_S3juvi[b];
		distribVERT[b][3][0][FPO_id] = FFPO_S4juvi[b];
		/* Migration matrices for deep piscivorous fish */
		distribVERT[b][0][1][FVD_id] = FFVD_S1i[b];
		distribVERT[b][1][1][FVD_id] = FFVD_S2i[b];
		distribVERT[b][2][1][FVD_id] = FFVD_S3i[b];
		distribVERT[b][3][1][FVD_id] = FFVD_S4i[b];
		distribVERT[b][0][0][FVD_id] = FFVD_S1juvi[b];
		distribVERT[b][1][0][FVD_id] = FFVD_S2juvi[b];
		distribVERT[b][2][0][FVD_id] = FFVD_S3juvi[b];
		distribVERT[b][3][0][FVD_id] = FFVD_S4juvi[b];
		/* Migration matrices for vulnerable piscivorous fish */
		distribVERT[b][0][1][FVV_id] = FFVV_S1i[b];
		distribVERT[b][1][1][FVV_id] = FFVV_S2i[b];
		distribVERT[b][2][1][FVV_id] = FFVV_S3i[b];
		distribVERT[b][3][1][FVV_id] = FFVV_S4i[b];
		distribVERT[b][0][0][FVV_id] = FFVV_S1juvi[b];
		distribVERT[b][1][0][FVV_id] = FFVV_S2juvi[b];
		distribVERT[b][2][0][FVV_id] = FFVV_S3juvi[b];
		distribVERT[b][3][0][FVV_id] = FFVV_S4juvi[b];
		/* Migration matrices for shallow piscivorous fish */
		distribVERT[b][0][1][FVS_id] = FFVS_S1i[b];
		distribVERT[b][1][1][FVS_id] = FFVS_S2i[b];
		distribVERT[b][2][1][FVS_id] = FFVS_S3i[b];
		distribVERT[b][3][1][FVS_id] = FFVS_S4i[b];
		distribVERT[b][0][0][FVS_id] = FFVS_S1juvi[b];
		distribVERT[b][1][0][FVS_id] = FFVS_S2juvi[b];
		distribVERT[b][2][0][FVS_id] = FFVS_S3juvi[b];
		distribVERT[b][3][0][FVS_id] = FFVS_S4juvi[b];
		/* Migration matrices for large piscivorous fish */
		distribVERT[b][0][1][FVT_id] = FFVT_S1i[b];
		distribVERT[b][1][1][FVT_id] = FFVT_S2i[b];
		distribVERT[b][2][1][FVT_id] = FFVT_S3i[b];
		distribVERT[b][3][1][FVT_id] = FFVT_S4i[b];
		distribVERT[b][0][0][FVT_id] = FFVT_S1juvi[b];
		distribVERT[b][1][0][FVT_id] = FFVT_S2juvi[b];
		distribVERT[b][2][0][FVT_id] = FFVT_S3juvi[b];
		distribVERT[b][3][0][FVT_id] = FFVT_S4juvi[b];
		/* Migration matrices for other tuna */
		distribVERT[b][0][1][FVO_id] = FFVO_S1i[b];
		distribVERT[b][1][1][FVO_id] = FFVO_S2i[b];
		distribVERT[b][2][1][FVO_id] = FFVO_S3i[b];
		distribVERT[b][3][1][FVO_id] = FFVO_S4i[b];
		distribVERT[b][0][0][FVO_id] = FFVO_S1juvi[b];
		distribVERT[b][1][0][FVO_id] = FFVO_S2juvi[b];
		distribVERT[b][2][0][FVO_id] = FFVO_S3juvi[b];
		distribVERT[b][3][0][FVO_id] = FFVO_S4juvi[b];
		/* Migration matrices for other piscivorous fish */
		distribVERT[b][0][1][FVB_id] = FFVB_S1i[b];
		distribVERT[b][1][1][FVB_id] = FFVB_S2i[b];
		distribVERT[b][2][1][FVB_id] = FFVB_S3i[b];
		distribVERT[b][3][1][FVB_id] = FFVB_S4i[b];
		distribVERT[b][0][0][FVB_id] = FFVB_S1juvi[b];
		distribVERT[b][1][0][FVB_id] = FFVB_S2juvi[b];
		distribVERT[b][2][0][FVB_id] = FFVB_S3juvi[b];
		distribVERT[b][3][0][FVB_id] = FFVB_S4juvi[b];
		/* Migration matrices for migratory mesopelagic fish */
		distribVERT[b][0][1][FMM_id] = FFMM_S1i[b];
		distribVERT[b][1][1][FMM_id] = FFMM_S2i[b];
		distribVERT[b][2][1][FMM_id] = FFMM_S3i[b];
		distribVERT[b][3][1][FMM_id] = FFMM_S4i[b];
		distribVERT[b][0][0][FMM_id] = FFMM_S1juvi[b];
		distribVERT[b][1][0][FMM_id] = FFMM_S2juvi[b];
		distribVERT[b][2][0][FMM_id] = FFMM_S3juvi[b];
		distribVERT[b][3][0][FMM_id] = FFMM_S4juvi[b];
		/* Migration matrices for non-migratory mesopelagic fish */
		distribVERT[b][0][1][FMN_id] = FFMN_S1i[b];
		distribVERT[b][1][1][FMN_id] = FFMN_S2i[b];
		distribVERT[b][2][1][FMN_id] = FFMN_S3i[b];
		distribVERT[b][3][1][FMN_id] = FFMN_S4i[b];
		distribVERT[b][0][0][FMN_id] = FFMN_S1juvi[b];
		distribVERT[b][1][0][FMN_id] = FFMN_S2juvi[b];
		distribVERT[b][2][0][FMN_id] = FFMN_S3juvi[b];
		distribVERT[b][3][0][FMN_id] = FFMN_S4juvi[b];
		/* Migration matrices for benthopelagic fish */
		distribVERT[b][0][1][FBP_id] = FFBP_S1i[b];
		distribVERT[b][1][1][FBP_id] = FFBP_S2i[b];
		distribVERT[b][2][1][FBP_id] = FFBP_S3i[b];
		distribVERT[b][3][1][FBP_id] = FFBP_S4i[b];
		distribVERT[b][0][0][FBP_id] = FFBP_S1juvi[b];
		distribVERT[b][1][0][FBP_id] = FFBP_S2juvi[b];
		distribVERT[b][2][0][FBP_id] = FFBP_S3juvi[b];
		distribVERT[b][3][0][FBP_id] = FFBP_S4juvi[b];
		/* Migration matrices for deep demersal fish */
		distribVERT[b][0][1][FDD_id] = FFDD_S1i[b];
		distribVERT[b][1][1][FDD_id] = FFDD_S2i[b];
		distribVERT[b][2][1][FDD_id] = FFDD_S3i[b];
		distribVERT[b][3][1][FDD_id] = FFDD_S4i[b];
		distribVERT[b][0][0][FDD_id] = FFDD_S1juvi[b];
		distribVERT[b][1][0][FDD_id] = FFDD_S2juvi[b];
		distribVERT[b][2][0][FDD_id] = FFDD_S3juvi[b];
		distribVERT[b][3][0][FDD_id] = FFDD_S4juvi[b];
		/* Migration matrices for shallow demersal fish */
		distribVERT[b][0][1][FDS_id] = FFDS_S1i[b];
		distribVERT[b][1][1][FDS_id] = FFDS_S2i[b];
		distribVERT[b][2][1][FDS_id] = FFDS_S3i[b];
		distribVERT[b][3][1][FDS_id] = FFDS_S4i[b];
		distribVERT[b][0][0][FDS_id] = FFDS_S1juvi[b];
		distribVERT[b][1][0][FDS_id] = FFDS_S2juvi[b];
		distribVERT[b][2][0][FDS_id] = FFDS_S3juvi[b];
		distribVERT[b][3][0][FDS_id] = FFDS_S4juvi[b];
		/* Migration matrices for other shallow demersal fish (e.g. flathead) */
		distribVERT[b][0][1][FDB_id] = FFDB_S1i[b];
		distribVERT[b][1][1][FDB_id] = FFDB_S2i[b];
		distribVERT[b][2][1][FDB_id] = FFDB_S3i[b];
		distribVERT[b][3][1][FDB_id] = FFDB_S4i[b];
		distribVERT[b][0][0][FDB_id] = FFDB_S1juvi[b];
		distribVERT[b][1][0][FDB_id] = FFDB_S2juvi[b];
		distribVERT[b][2][0][FDB_id] = FFDB_S3juvi[b];
		distribVERT[b][3][0][FDB_id] = FFDB_S4juvi[b];
		/* Migration matrices for ther deep demersal fish
		(e.g. Australian ling) */
		distribVERT[b][0][1][FDC_id] = FFDC_S1i[b];
		distribVERT[b][1][1][FDC_id] = FFDC_S2i[b];
		distribVERT[b][2][1][FDC_id] = FFDC_S3i[b];
		distribVERT[b][3][1][FDC_id] = FFDC_S4i[b];
		distribVERT[b][0][0][FDC_id] = FFDC_S1juvi[b];
		distribVERT[b][1][0][FDC_id] = FFDC_S2juvi[b];
		distribVERT[b][2][0][FDC_id] = FFDC_S3juvi[b];
		distribVERT[b][3][0][FDC_id] = FFDC_S4juvi[b];
		/* Migration matrices for long-lived deep demersal fish
		(e.g orange roughy) */
		distribVERT[b][0][1][FDO_id] = FFDO_S1i[b];
		distribVERT[b][1][1][FDO_id] = FFDO_S2i[b];
		distribVERT[b][2][1][FDO_id] = FFDO_S3i[b];
		distribVERT[b][3][1][FDO_id] = FFDO_S4i[b];
		distribVERT[b][0][0][FDO_id] = FFDO_S1juvi[b];
		distribVERT[b][1][0][FDO_id] = FFDO_S2juvi[b];
		distribVERT[b][2][0][FDO_id] = FFDO_S3juvi[b];
		distribVERT[b][3][0][FDO_id] = FFDO_S4juvi[b];
		/* Migration matrices for herbivorous/estuarine demersal fish */
		distribVERT[b][0][1][FDE_id] = FFDE_S1i[b];
		distribVERT[b][1][1][FDE_id] = FFDE_S2i[b];
		distribVERT[b][2][1][FDE_id] = FFDE_S3i[b];
		distribVERT[b][3][1][FDE_id] = FFDE_S4i[b];
		distribVERT[b][0][0][FDE_id] = FFDE_S1juvi[b];
		distribVERT[b][1][0][FDE_id] = FFDE_S2juvi[b];
		distribVERT[b][2][0][FDE_id] = FFDE_S3juvi[b];
		distribVERT[b][3][0][FDE_id] = FFDE_S4juvi[b];
		/* Migration matrices for flat deep demersal fish */
		distribVERT[b][0][1][FDF_id] = FFDF_S1i[b];
		distribVERT[b][1][1][FDF_id] = FFDF_S2i[b];
		distribVERT[b][2][1][FDF_id] = FFDF_S3i[b];
		distribVERT[b][3][1][FDF_id] = FFDF_S4i[b];
		distribVERT[b][0][0][FDF_id] = FFDF_S1juvi[b];
		distribVERT[b][1][0][FDF_id] = FFDF_S2juvi[b];
		distribVERT[b][2][0][FDF_id] = FFDF_S3juvi[b];
		distribVERT[b][3][0][FDF_id] = FFDF_S4juvi[b];
		/* Migration matrices for protected demersal fish */
		distribVERT[b][0][1][FDP_id] = FFDP_S1i[b];
		distribVERT[b][1][1][FDP_id] = FFDP_S2i[b];
		distribVERT[b][2][1][FDP_id] = FFDP_S3i[b];
		distribVERT[b][3][1][FDP_id] = FFDP_S4i[b];
		distribVERT[b][0][0][FDP_id] = FFDP_S1juvi[b];
		distribVERT[b][1][0][FDP_id] = FFDP_S2juvi[b];
		distribVERT[b][2][0][FDP_id] = FFDP_S3juvi[b];
		distribVERT[b][3][0][FDP_id] = FFDP_S4juvi[b];
		/* Migration matrices for miscellaneous demersal fish */
		distribVERT[b][0][1][FDM_id] = FFDM_S1i[b];
		distribVERT[b][1][1][FDM_id] = FFDM_S2i[b];
		distribVERT[b][2][1][FDM_id] = FFDM_S3i[b];
		distribVERT[b][3][1][FDM_id] = FFDM_S4i[b];
		distribVERT[b][0][0][FDM_id] = FFDM_S1juvi[b];
		distribVERT[b][1][0][FDM_id] = FFDM_S2juvi[b];
		distribVERT[b][2][0][FDM_id] = FFDM_S3juvi[b];
		distribVERT[b][3][0][FDM_id] = FFDM_S4juvi[b];
		/* Migration matrices for demersal sharks */
		distribVERT[b][0][1][SHD_id] = FSHD_S1i[b];
		distribVERT[b][1][1][SHD_id] = FSHD_S2i[b];
		distribVERT[b][2][1][SHD_id] = FSHD_S3i[b];
		distribVERT[b][3][1][SHD_id] = FSHD_S4i[b];
		distribVERT[b][0][0][SHD_id] = FSHD_S1juvi[b];
		distribVERT[b][1][0][SHD_id] = FSHD_S2juvi[b];
		distribVERT[b][2][0][SHD_id] = FSHD_S3juvi[b];
		distribVERT[b][3][0][SHD_id] = FSHD_S4juvi[b];
		/* Migration matrices for dogfish */
		distribVERT[b][0][1][SHC_id] = FSHC_S1i[b];
		distribVERT[b][1][1][SHC_id] = FSHC_S2i[b];
		distribVERT[b][2][1][SHC_id] = FSHC_S3i[b];
		distribVERT[b][3][1][SHC_id] = FSHC_S4i[b];
		distribVERT[b][0][0][SHC_id] = FSHC_S1juvi[b];
		distribVERT[b][1][0][SHC_id] = FSHC_S2juvi[b];
		distribVERT[b][2][0][SHC_id] = FSHC_S3juvi[b];
		distribVERT[b][3][0][SHC_id] = FSHC_S4juvi[b];
		/* Migration matrices for other demersal sharks (e.g. gummy shark) */
		distribVERT[b][0][1][SHB_id] = FSHB_S1i[b];
		distribVERT[b][1][1][SHB_id] = FSHB_S2i[b];
		distribVERT[b][2][1][SHB_id] = FSHB_S3i[b];
		distribVERT[b][3][1][SHB_id] = FSHB_S4i[b];
		distribVERT[b][0][0][SHB_id] = FSHB_S1juvi[b];
		distribVERT[b][1][0][SHB_id] = FSHB_S2juvi[b];
		distribVERT[b][2][0][SHB_id] = FSHB_S3juvi[b];
		distribVERT[b][3][0][SHB_id] = FSHB_S4juvi[b];
		/* Migration matrices for pelagic sharks */
		distribVERT[b][0][1][SHP_id] = FSHP_S1i[b];
		distribVERT[b][1][1][SHP_id] = FSHP_S2i[b];
		distribVERT[b][2][1][SHP_id] = FSHP_S3i[b];
		distribVERT[b][3][1][SHP_id] = FSHP_S4i[b];
		distribVERT[b][0][0][SHP_id] = FSHP_S1juvi[b];
		distribVERT[b][1][0][SHP_id] = FSHP_S2juvi[b];
		distribVERT[b][2][0][SHP_id] = FSHP_S3juvi[b];
		distribVERT[b][3][0][SHP_id] = FSHP_S4juvi[b];
		/* Migration matrices for reef sharks */
		distribVERT[b][0][1][SHR_id] = FSHR_S1i[b];
		distribVERT[b][1][1][SHR_id] = FSHR_S2i[b];
		distribVERT[b][2][1][SHR_id] = FSHR_S3i[b];
		distribVERT[b][3][1][SHR_id] = FSHR_S4i[b];
		distribVERT[b][0][0][SHR_id] = FSHR_S1juvi[b];
		distribVERT[b][1][0][SHR_id] = FSHR_S2juvi[b];
		distribVERT[b][2][0][SHR_id] = FSHR_S3juvi[b];
		distribVERT[b][3][0][SHR_id] = FSHR_S4juvi[b];
		/* Migration matrices for pelagic skates and rays*/
		distribVERT[b][0][1][SSK_id] = FSSK_S1i[b];
		distribVERT[b][1][1][SSK_id] = FSSK_S2i[b];
		distribVERT[b][2][1][SSK_id] = FSSK_S3i[b];
		distribVERT[b][3][1][SSK_id] = FSSK_S4i[b];
		distribVERT[b][0][0][SSK_id] = FSSK_S1juvi[b];
		distribVERT[b][1][0][SSK_id] = FSSK_S2juvi[b];
		distribVERT[b][2][0][SSK_id] = FSSK_S3juvi[b];
		distribVERT[b][3][0][SSK_id] = FSSK_S4juvi[b];
		/* Migration matrices for seabirds */
		distribVERT[b][0][1][SB_id] = FSB_S1i[b];
		distribVERT[b][1][1][SB_id] = FSB_S2i[b];
		distribVERT[b][2][1][SB_id] = FSB_S3i[b];
		distribVERT[b][3][1][SB_id] = FSB_S4i[b];
		distribVERT[b][0][0][SB_id] = FSB_S1juvi[b];
		distribVERT[b][1][0][SB_id] = FSB_S2juvi[b];
		distribVERT[b][2][0][SB_id] = FSB_S3juvi[b];
		distribVERT[b][3][0][SB_id] = FSB_S4juvi[b];
		/* Migration matrices for penguins */
		distribVERT[b][0][1][SP_id] = FSP_S1i[b];
		distribVERT[b][1][1][SP_id] = FSP_S2i[b];
		distribVERT[b][2][1][SP_id] = FSP_S3i[b];
		distribVERT[b][3][1][SP_id] = FSP_S4i[b];
		distribVERT[b][0][0][SP_id] = FSP_S1juvi[b];
		distribVERT[b][1][0][SP_id] = FSP_S2juvi[b];
		distribVERT[b][2][0][SP_id] = FSP_S3juvi[b];
		distribVERT[b][3][0][SP_id] = FSP_S4juvi[b];
		/* Migration matrices for reptiles */
		distribVERT[b][0][1][REP_id] = FREP_S1i[b];
		distribVERT[b][1][1][REP_id] = FREP_S2i[b];
		distribVERT[b][2][1][REP_id] = FREP_S3i[b];
		distribVERT[b][3][1][REP_id] = FREP_S4i[b];
		distribVERT[b][0][0][REP_id] = FREP_S1juvi[b];
		distribVERT[b][1][0][REP_id] = FREP_S2juvi[b];
		distribVERT[b][2][0][REP_id] = FREP_S3juvi[b];
		distribVERT[b][3][0][REP_id] = FREP_S4juvi[b];
		/* Migration matrices for pinnipeds */
		distribVERT[b][0][1][PIN_id] = FPIN_S1i[b];
		distribVERT[b][1][1][PIN_id] = FPIN_S2i[b];
		distribVERT[b][2][1][PIN_id] = FPIN_S3i[b];
		distribVERT[b][3][1][PIN_id] = FPIN_S4i[b];
		distribVERT[b][0][0][PIN_id] = FPIN_S1juvi[b];
		distribVERT[b][1][0][PIN_id] = FPIN_S2juvi[b];
		distribVERT[b][2][0][PIN_id] = FPIN_S3juvi[b];
		distribVERT[b][3][0][PIN_id] = FPIN_S4juvi[b];
		/* Migration matrices for dugongs */
		distribVERT[b][0][1][WDG_id] = FWDG_S1i[b];
		distribVERT[b][1][1][WDG_id] = FWDG_S2i[b];
		distribVERT[b][2][1][WDG_id] = FWDG_S3i[b];
		distribVERT[b][3][1][WDG_id] = FWDG_S4i[b];
		distribVERT[b][0][0][WDG_id] = FWDG_S1juvi[b];
		distribVERT[b][1][0][WDG_id] = FWDG_S2juvi[b];
		distribVERT[b][2][0][WDG_id] = FWDG_S3juvi[b];
		distribVERT[b][3][0][WDG_id] = FWDG_S4juvi[b];
		/* Migration matrices for baleen whales */
		distribVERT[b][0][1][WHB_id] = FWHB_S1i[b];
		distribVERT[b][1][1][WHB_id] = FWHB_S2i[b];
		distribVERT[b][2][1][WHB_id] = FWHB_S3i[b];
		distribVERT[b][3][1][WHB_id] = FWHB_S4i[b];
		distribVERT[b][0][0][WHB_id] = FWHB_S1juvi[b];
		distribVERT[b][1][0][WHB_id] = FWHB_S2juvi[b];
		distribVERT[b][2][0][WHB_id] = FWHB_S3juvi[b];
		distribVERT[b][3][0][WHB_id] = FWHB_S4juvi[b];
		/* Migration matrices for toothed whales */
		distribVERT[b][0][1][WHT_id] = FWHT_S1i[b];
		distribVERT[b][1][1][WHT_id] = FWHT_S2i[b];
		distribVERT[b][2][1][WHT_id] = FWHT_S3i[b];
		distribVERT[b][3][1][WHT_id] = FWHT_S4i[b];
		distribVERT[b][0][0][WHT_id] = FWHT_S1juvi[b];
		distribVERT[b][1][0][WHT_id] = FWHT_S2juvi[b];
		distribVERT[b][2][0][WHT_id] = FWHT_S3juvi[b];
		distribVERT[b][3][0][WHT_id] = FWHT_S4juvi[b];
		/* Migration matrices for small toothed whales */
		distribVERT[b][0][1][WHS_id] = FWHS_S1i[b];
		distribVERT[b][1][1][WHS_id] = FWHS_S2i[b];
		distribVERT[b][2][1][WHS_id] = FWHS_S3i[b];
		distribVERT[b][3][1][WHS_id] = FWHS_S4i[b];
		distribVERT[b][0][0][WHS_id] = FWHS_S1juvi[b];
		distribVERT[b][1][0][WHS_id] = FWHS_S2juvi[b];
		distribVERT[b][2][0][WHS_id] = FWHS_S3juvi[b];
		distribVERT[b][3][0][WHS_id] = FWHS_S4juvi[b];

		/* Migration matrices for cephalopods */
		distribINVERT[b][0][aCEPmove_id] = FCEP_S1i[b];
		distribINVERT[b][1][aCEPmove_id] = FCEP_S2i[b];
		distribINVERT[b][2][aCEPmove_id] = FCEP_S3i[b];
		distribINVERT[b][3][aCEPmove_id] = FCEP_S4i[b];
		distribINVERT[b][0][jCEPmove_id] = FCEP_S1juvi[b];
		distribINVERT[b][1][jCEPmove_id] = FCEP_S2juvi[b];
		distribINVERT[b][2][jCEPmove_id] = FCEP_S3juvi[b];
		distribINVERT[b][3][jCEPmove_id] = FCEP_S4juvi[b];

		/* Migration matrices for prawns */
		distribINVERT[b][0][aPWNmove_id] = FPWN_S1i[b];
		distribINVERT[b][1][aPWNmove_id] = FPWN_S2i[b];
		distribINVERT[b][2][aPWNmove_id] = FPWN_S3i[b];
		distribINVERT[b][3][aPWNmove_id] = FPWN_S4i[b];
		distribINVERT[b][0][jPWNmove_id] = FPWN_S1juvi[b];
		distribINVERT[b][1][jPWNmove_id] = FPWN_S2juvi[b];
		distribINVERT[b][2][jPWNmove_id] = FPWN_S3juvi[b];
		distribINVERT[b][3][jPWNmove_id] = FPWN_S4juvi[b];

		/* Migration matrices for megazoobenthos */
		distribINVERT[b][0][BMLmove_id] = FBML_S1i[b];
		distribINVERT[b][1][BMLmove_id] = FBML_S2i[b];
		distribINVERT[b][2][BMLmove_id] = FBML_S3i[b];
		distribINVERT[b][3][BMLmove_id] = FBML_S4i[b];

		/* Migration matrices for large zooplankton */
		distribINVERT[b][0][ZLmove_id] = FZL_S1i[b];
		distribINVERT[b][1][ZLmove_id] = FZL_S2i[b];
		distribINVERT[b][2][ZLmove_id] = FZL_S3i[b];
		distribINVERT[b][3][ZLmove_id] = FZL_S4i[b];

		/* Migration contribution arrays for those groups that migrate
		out of the model domain */
		MigIOBox[b][0][0][ZLmigrate_id] = MigIOBox_ZLi[b];
		MigIOBox[b][0][0][BMLmigrate_id] = MigIOBox_BMLi[b];

		MigIOBox[b][0][0][FPL_id] = MigIOBox_FPLjuvi[b];
		MigIOBox[b][0][0][FPS_id] = MigIOBox_FPSjuvi[b];
		MigIOBox[b][0][0][FPO_id] = MigIOBox_FPOjuvi[b];
		MigIOBox[b][0][0][FVD_id] = MigIOBox_FVDjuvi[b];
		MigIOBox[b][0][0][FVV_id] = MigIOBox_FVVjuvi[b];
		MigIOBox[b][0][0][FVS_id] = MigIOBox_FVSjuvi[b];
		MigIOBox[b][0][0][FVB_id] = MigIOBox_FVBjuvi[b];
		MigIOBox[b][0][0][FVB_id] = MigIOBox_FVBjuv2i[b];
		MigIOBox[b][0][0][FVT_id] = MigIOBox_FVTjuvi[b];
		MigIOBox[b][1][0][FVT_id] = MigIOBox_FVTjuv2i[b];
		MigIOBox[b][0][0][FVO_id] = MigIOBox_FVOjuvi[b];
		MigIOBox[b][1][0][FVO_id] = MigIOBox_FVOjuv2i[b];
		MigIOBox[b][2][0][FVO_id] = MigIOBox_FVOjuv3i[b];
		MigIOBox[b][0][0][FMM_id] = MigIOBox_FMMjuvi[b];
		MigIOBox[b][0][0][FMN_id] = MigIOBox_FMNjuvi[b];
		MigIOBox[b][0][0][FBP_id] = MigIOBox_FBPjuvi[b];
		MigIOBox[b][0][0][FDD_id] = MigIOBox_FDDjuvi[b];
		MigIOBox[b][0][0][FDS_id] = MigIOBox_FDSjuvi[b];
		MigIOBox[b][0][0][FDB_id] = MigIOBox_FDBjuvi[b];
		MigIOBox[b][0][0][FDC_id] = MigIOBox_FDCjuvi[b];
		MigIOBox[b][0][0][FDO_id] = MigIOBox_FDOjuvi[b];
		MigIOBox[b][0][0][FDE_id] = MigIOBox_FDEjuvi[b];
		MigIOBox[b][0][0][FDF_id] = MigIOBox_FDFjuvi[b];
		MigIOBox[b][0][0][FDM_id] = MigIOBox_FDMjuvi[b];
		MigIOBox[b][0][0][FDP_id] = MigIOBox_FDPjuvi[b];
		MigIOBox[b][0][0][SHD_id] = MigIOBox_SHDjuvi[b];
		MigIOBox[b][0][0][SHC_id] = MigIOBox_SHCjuvi[b];
		MigIOBox[b][0][0][SHP_id] = MigIOBox_SHPjuvi[b];
		MigIOBox[b][1][0][SHP_id] = MigIOBox_SHPjuv2i[b];
		MigIOBox[b][0][0][SHB_id] = MigIOBox_SHBjuvi[b];
		MigIOBox[b][0][0][SHR_id] = MigIOBox_SHRjuvi[b];
		MigIOBox[b][0][0][SSK_id] = MigIOBox_SSKjuvi[b];
		MigIOBox[b][0][0][SB_id] = MigIOBox_SBjuvi[b];
		MigIOBox[b][0][0][SP_id] = MigIOBox_SPjuvi[b];
		MigIOBox[b][0][0][REP_id] = MigIOBox_REPjuvi[b];
		MigIOBox[b][1][0][REP_id] = MigIOBox_REPjuv2i[b];
		MigIOBox[b][0][0][PIN_id] = MigIOBox_PINjuvi[b];
		MigIOBox[b][0][0][PIN_id] = MigIOBox_PINjuv2i[b];
		MigIOBox[b][0][0][WDG_id] = MigIOBox_WDGjuvi[b];
		MigIOBox[b][0][0][WHB_id] = MigIOBox_WHBjuvi[b];
		MigIOBox[b][1][0][WHB_id] = MigIOBox_WHBjuv2i[b];
		MigIOBox[b][0][0][WHT_id] = MigIOBox_WHTjuvi[b];
		MigIOBox[b][1][0][WHT_id] = MigIOBox_WHTjuv2i[b];
		MigIOBox[b][0][0][WHS_id] = MigIOBox_WHSjuvi[b];
		MigIOBox[b][1][1][CEPmigrate_id] = MigIOBox_CEPjuvi[b];
		MigIOBox[b][1][1][PWNmigrate_id] = MigIOBox_PWNjuvi[b];
		
		MigIOBox[b][0][1][FPL_id] = MigIOBox_FPLadi[b];
		MigIOBox[b][0][1][FPS_id] = MigIOBox_FPSadi[b];
		MigIOBox[b][0][1][FPO_id] = MigIOBox_FPOadi[b];
		MigIOBox[b][0][1][FVD_id] = MigIOBox_FVDadi[b];
		MigIOBox[b][0][1][FVV_id] = MigIOBox_FVVadi[b];
		MigIOBox[b][0][1][FVS_id] = MigIOBox_FVSadi[b];
		MigIOBox[b][0][1][FVB_id] = MigIOBox_FVBadi[b];
		MigIOBox[b][0][1][FVB_id] = MigIOBox_FVBad2i[b];
		MigIOBox[b][0][1][FVT_id] = MigIOBox_FVTadi[b];
		MigIOBox[b][1][1][FVT_id] = MigIOBox_FVTad2i[b];
		MigIOBox[b][0][1][FVO_id] = MigIOBox_FVOadi[b];
		MigIOBox[b][1][1][FVO_id] = MigIOBox_FVOad2i[b];
		MigIOBox[b][2][1][FVO_id] = MigIOBox_FVOad3i[b];
		MigIOBox[b][0][1][FMM_id] = MigIOBox_FMMadi[b];
		MigIOBox[b][0][1][FMN_id] = MigIOBox_FMNadi[b];
		MigIOBox[b][0][1][FBP_id] = MigIOBox_FBPadi[b];
		MigIOBox[b][0][1][FDD_id] = MigIOBox_FDDadi[b];
		MigIOBox[b][0][1][FDS_id] = MigIOBox_FDSadi[b];
		MigIOBox[b][0][1][FDB_id] = MigIOBox_FDBadi[b];
		MigIOBox[b][0][1][FDC_id] = MigIOBox_FDCadi[b];
		MigIOBox[b][0][1][FDO_id] = MigIOBox_FDOadi[b];
		MigIOBox[b][0][1][FDE_id] = MigIOBox_FDEadi[b];
		MigIOBox[b][0][1][FDF_id] = MigIOBox_FDFadi[b];
		MigIOBox[b][0][1][FDP_id] = MigIOBox_FDPadi[b];
		MigIOBox[b][0][1][FDM_id] = MigIOBox_FDMadi[b];
		MigIOBox[b][0][1][SHD_id] = MigIOBox_SHDadi[b];
		MigIOBox[b][0][1][SHC_id] = MigIOBox_SHCadi[b];
		MigIOBox[b][0][1][SHP_id] = MigIOBox_SHPadi[b];
		MigIOBox[b][1][1][SHP_id] = MigIOBox_SHPad2i[b];
		MigIOBox[b][0][1][SHB_id] = MigIOBox_SHBadi[b];
		MigIOBox[b][0][1][SHR_id] = MigIOBox_SHRadi[b];
		MigIOBox[b][0][1][SSK_id] = MigIOBox_SSKadi[b];
		MigIOBox[b][0][1][SB_id] = MigIOBox_SBadi[b];
		MigIOBox[b][0][1][SP_id] = MigIOBox_SPadi[b];
		MigIOBox[b][0][1][REP_id] = MigIOBox_REPadi[b];
		MigIOBox[b][1][1][REP_id] = MigIOBox_REPad2i[b];
		MigIOBox[b][0][1][PIN_id] = MigIOBox_PINadi[b];
		MigIOBox[b][0][1][PIN_id] = MigIOBox_PINad2i[b];
		MigIOBox[b][0][1][WDG_id] = MigIOBox_WDGadi[b];
		MigIOBox[b][0][1][WHB_id] = MigIOBox_WHBadi[b];
		MigIOBox[b][1][1][WHB_id] = MigIOBox_WHBad2i[b];
		MigIOBox[b][0][1][WHT_id] = MigIOBox_WHTadi[b];
		MigIOBox[b][1][1][WHT_id] = MigIOBox_WHTad2i[b];
		MigIOBox[b][0][1][WHS_id] = MigIOBox_WHSadi[b];
		MigIOBox[b][1][1][CEPmigrate_id] = MigIOBox_CEPadi[b];
		MigIOBox[b][1][1][PWNmigrate_id] = MigIOBox_PWNadi[b];

		/* Populate stock structure distribution array */
		bm->stock_struct[b][FPL_id] = (int)(FPL_stock_structi[b]);
		bm->stock_struct[b][FPS_id] = (int)(FPS_stock_structi[b]);
		bm->stock_struct[b][FPO_id] = (int)(FPO_stock_structi[b]);
		bm->stock_struct[b][FVD_id] = (int)(FVD_stock_structi[b]);
		bm->stock_struct[b][FVV_id] = (int)(FVV_stock_structi[b]);
		bm->stock_struct[b][FVS_id] = (int)(FVS_stock_structi[b]);
		bm->stock_struct[b][FVT_id] = (int)(FVT_stock_structi[b]);
		bm->stock_struct[b][FVO_id] = (int)(FVO_stock_structi[b]);
		bm->stock_struct[b][FVB_id] = (int)(FVB_stock_structi[b]);
		bm->stock_struct[b][FMM_id] = (int)(FMM_stock_structi[b]);
		bm->stock_struct[b][FMN_id] = (int)(FMN_stock_structi[b]);
		bm->stock_struct[b][FBP_id] = (int)(FBP_stock_structi[b]);
		bm->stock_struct[b][FDD_id] = (int)(FDD_stock_structi[b]);
		bm->stock_struct[b][FDS_id] = (int)(FDS_stock_structi[b]);
		bm->stock_struct[b][FDB_id] = (int)(FDB_stock_structi[b]);
		bm->stock_struct[b][FDC_id] = (int)(FDC_stock_structi[b]);
		bm->stock_struct[b][FDO_id] = (int)(FDO_stock_structi[b]);
		bm->stock_struct[b][FDE_id] = (int)(FDE_stock_structi[b]);
		bm->stock_struct[b][FDF_id] = (int)(FDF_stock_structi[b]);
		bm->stock_struct[b][FDP_id] = (int)(FDP_stock_structi[b]);
		bm->stock_struct[b][FDM_id] = (int)(FDM_stock_structi[b]);
		bm->stock_struct[b][SHD_id] = (int)(SHD_stock_structi[b]);
		bm->stock_struct[b][SHC_id] = (int)(SHC_stock_structi[b]);
		bm->stock_struct[b][SHP_id] = (int)(SHP_stock_structi[b]);
		bm->stock_struct[b][SHB_id] = (int)(SHB_stock_structi[b]);
		bm->stock_struct[b][SHR_id] = (int)(SHR_stock_structi[b]);
		bm->stock_struct[b][SSK_id] = (int)(SSK_stock_structi[b]);
		bm->stock_struct[b][SB_id] = (int)(SB_stock_structi[b]);
		bm->stock_struct[b][SP_id] = (int)(SP_stock_structi[b]);
		bm->stock_struct[b][REP_id] = (int)(REP_stock_structi[b]);
		bm->stock_struct[b][PIN_id] = (int)(PIN_stock_structi[b]);
		bm->stock_struct[b][WDG_id] = (int)(WDG_stock_structi[b]);
		bm->stock_struct[b][WHB_id] = (int)(WHB_stock_structi[b]);
		bm->stock_struct[b][WHT_id] = (int)(WHT_stock_structi[b]);
		bm->stock_struct[b][WHS_id] = (int)(WHS_stock_structi[b]);
	}

	for(b=0; b<bm->wcnz; b++){
		/* Populate vertical stock structure distribution array */
		bm->v_stock_struct[b][FPL_id] = (int)(FPL_vert_stock_structi[b]);
		bm->v_stock_struct[b][FPS_id] = (int)(FPS_vert_stock_structi[b]);
		bm->v_stock_struct[b][FPO_id] = (int)(FPO_vert_stock_structi[b]);
		bm->v_stock_struct[b][FVD_id] = (int)(FVD_vert_stock_structi[b]);
		bm->v_stock_struct[b][FVV_id] = (int)(FVV_vert_stock_structi[b]);
		bm->v_stock_struct[b][FVS_id] = (int)(FVS_vert_stock_structi[b]);
		bm->v_stock_struct[b][FVT_id] = (int)(FVT_vert_stock_structi[b]);
		bm->v_stock_struct[b][FVO_id] = (int)(FVO_vert_stock_structi[b]);
		bm->v_stock_struct[b][FVB_id] = (int)(FVB_vert_stock_structi[b]);
		bm->v_stock_struct[b][FMM_id] = (int)(FMM_vert_stock_structi[b]);
		bm->v_stock_struct[b][FMN_id] = (int)(FMN_vert_stock_structi[b]);
		bm->v_stock_struct[b][FBP_id] = (int)(FBP_vert_stock_structi[b]);
		bm->v_stock_struct[b][FDD_id] = (int)(FDD_vert_stock_structi[b]);
		bm->v_stock_struct[b][FDS_id] = (int)(FDS_vert_stock_structi[b]);
		bm->v_stock_struct[b][FDB_id] = (int)(FDB_vert_stock_structi[b]);
		bm->v_stock_struct[b][FDC_id] = (int)(FDC_vert_stock_structi[b]);
		bm->v_stock_struct[b][FDO_id] = (int)(FDO_vert_stock_structi[b]);
		bm->v_stock_struct[b][FDE_id] = (int)(FDE_vert_stock_structi[b]);
		bm->v_stock_struct[b][FDF_id] = (int)(FDF_vert_stock_structi[b]);
		bm->v_stock_struct[b][FDP_id] = (int)(FDP_vert_stock_structi[b]);
		bm->v_stock_struct[b][FDM_id] = (int)(FDM_vert_stock_structi[b]);
		bm->v_stock_struct[b][SHD_id] = (int)(SHD_vert_stock_structi[b]);
		bm->v_stock_struct[b][SHC_id] = (int)(SHC_vert_stock_structi[b]);
		bm->v_stock_struct[b][SHP_id] = (int)(SHP_vert_stock_structi[b]);
		bm->v_stock_struct[b][SHB_id] = (int)(SHB_vert_stock_structi[b]);
		bm->v_stock_struct[b][SHR_id] = (int)(SHR_vert_stock_structi[b]);
		bm->v_stock_struct[b][SSK_id] = (int)(SSK_vert_stock_structi[b]);
		bm->v_stock_struct[b][SB_id] = (int)(SB_vert_stock_structi[b]);
		bm->v_stock_struct[b][SP_id] = (int)(SP_vert_stock_structi[b]);
		bm->v_stock_struct[b][REP_id] = (int)(REP_vert_stock_structi[b]);
		bm->v_stock_struct[b][PIN_id] = (int)(PIN_vert_stock_structi[b]);
		bm->v_stock_struct[b][WDG_id] = (int)(WDG_vert_stock_structi[b]);
		bm->v_stock_struct[b][WHB_id] = (int)(WHB_vert_stock_structi[b]);
		bm->v_stock_struct[b][WHT_id] = (int)(WHT_vert_stock_structi[b]);
		bm->v_stock_struct[b][WHS_id] = (int)(WHS_vert_stock_structi[b]);
	}

	/* Find number of stocks per species */
	for(sp=0; sp<bm->K_num_vert_sp; sp++){
		/** Horizontal stocks **/
		sum = -MAXDOUBLE;
		for(b=0; b<bm->nbox; b++){
			if(bm->stock_struct[b][sp] > sum){
				sum = bm->stock_struct[b][sp];
			}
		}
		/* Set number of stocks to a minimum of 1 */
		if(sum < 1)
			sum = 1;
		bm->SP_prms[sp][hstockstruct_id] = sum;
		/** Vertical stocks **/
		sum = -MAXDOUBLE;
		for(b=0; b<bm->wcnz; b++){
			if(bm->v_stock_struct[b][sp] > sum){
				sum = bm->v_stock_struct[b][sp];
			}
		}
		bm->SP_prms[sp][vstockstruct_id] = sum;
		/* Set number of stocks to a minimum of 1 */
		if(sum < 1)
			sum = 1;
		
		/* Set total number of stocks */
		bm->SP_prms[sp][numstock_id] = bm->SP_prms[sp][hstockstruct_id] * bm->SP_prms[sp][vstockstruct_id];

		/* Set stock striucture type */
		if(bm->SP_prms[sp][vstockstruct_id] > 1){
			if(bm->SP_prms[sp][hstockstruct_id] > 1)
				bm->SP_prms[sp][stockstruct_type_id] = mixed_stock;
			else 
				bm->SP_prms[sp][stockstruct_type_id] = vert_only;
		} else
			bm->SP_prms[sp][stockstruct_type_id] = horiz_only;
	}
	/* Set stock number to one for all invertebrates */
	for(sp=bm->K_num_vert_sp; sp<bm->K_num_tot_sp; sp++){
		bm->SP_prms[sp][numstock_id] = 1.0;
		bm->SP_prms[sp][hstockstruct_id] = 1.0;
		bm->SP_prms[sp][vstockstruct_id] = 1.0;
	}
		
	/* Constant recruitment per stock and availability per stock */
	sp = FPL_id;
	mstock = bm->SP_prms[sp][numstock_id];
	sum = 0;
	for(b=0; b<mstock; b++){
		KDENR[sp][b] = KDENR_FPLi[b];
		sum += KDENR_FPLi[b];
		pSTOCK[sp][b][juv_id] = pSTOCK_jFPLi[b];
		pSTOCK[sp][b][adult_id] = pSTOCK_FPLi[b];
	}
	bm->SP_prms[FPL_id][KDENR_id] = sum;

	sp = FPS_id;
	mstock = bm->SP_prms[sp][numstock_id];
	sum = 0;
	for(b=0; b<mstock; b++){
		KDENR[sp][b] = KDENR_FPSi[b];
		sum += KDENR_FPSi[b];
		pSTOCK[sp][b][juv_id] = pSTOCK_jFPSi[b];
		pSTOCK[sp][b][adult_id] = pSTOCK_FPSi[b];
	}
	bm->SP_prms[FPS_id][KDENR_id] = sum;

	sp = FPO_id;
	mstock = bm->SP_prms[sp][numstock_id];
	sum = 0;
	for(b=0; b<mstock; b++){
		KDENR[sp][b] = KDENR_FPOi[b];
		sum += KDENR_FPOi[b];
		pSTOCK[sp][b][juv_id] = pSTOCK_jFPOi[b];
		pSTOCK[sp][b][adult_id] = pSTOCK_FPOi[b];
	}
	bm->SP_prms[FPO_id][KDENR_id] = sum;

	sp = FVD_id;
	mstock = bm->SP_prms[sp][numstock_id];
	sum = 0;
	for(b=0; b<mstock; b++){
		KDENR[sp][b] = KDENR_FVDi[b];
		sum += KDENR_FVDi[b];
		pSTOCK[sp][b][juv_id] = pSTOCK_jFVDi[b];
		pSTOCK[sp][b][adult_id] = pSTOCK_FVDi[b];

	}
	bm->SP_prms[FVD_id][KDENR_id] = sum;

	sp = FVV_id;
	mstock = bm->SP_prms[sp][numstock_id];
	sum = 0;
	for(b=0; b<mstock; b++){
		KDENR[sp][b] = KDENR_FVVi[b];
		sum += KDENR_FVVi[b];
		pSTOCK[sp][b][juv_id] = pSTOCK_jFVVi[b];
		pSTOCK[sp][b][adult_id] = pSTOCK_FVVi[b];
	}
	bm->SP_prms[FVV_id][KDENR_id] = sum;

	sp = FVS_id;
	mstock = bm->SP_prms[sp][numstock_id];
	sum = 0;
	for(b=0; b<mstock; b++){
		KDENR[sp][b] = KDENR_FVSi[b];
		sum += KDENR_FVSi[b];
		pSTOCK[sp][b][juv_id] = pSTOCK_jFVSi[b];
		pSTOCK[sp][b][adult_id] = pSTOCK_FVSi[b];
	}
	bm->SP_prms[FVS_id][KDENR_id] = sum;

	sp = FVT_id;
	mstock = bm->SP_prms[sp][numstock_id];
	sum = 0;
	for(b=0; b<mstock; b++){
		KDENR[sp][b] = KDENR_FVTi[b];
		sum += KDENR_FVTi[b];
		pSTOCK[sp][b][juv_id] = pSTOCK_jFVTi[b];
		pSTOCK[sp][b][adult_id] = pSTOCK_FVTi[b];
	}
	bm->SP_prms[FVT_id][KDENR_id] = sum;

	sp = FVO_id;
	mstock = bm->SP_prms[sp][numstock_id];
	sum = 0;
	for(b=0; b<mstock; b++){
		KDENR[sp][b] = KDENR_FVOi[b];
		sum += KDENR_FVOi[b];
		pSTOCK[sp][b][juv_id] = pSTOCK_jFVOi[b];
		pSTOCK[sp][b][adult_id] = pSTOCK_FVOi[b];
	}
	bm->SP_prms[FVO_id][KDENR_id] = sum;

	sp = FVB_id;
	mstock = bm->SP_prms[sp][numstock_id];
	sum = 0;
	for(b=0; b<mstock; b++){
		KDENR[sp][b] = KDENR_FVBi[b];
		sum += KDENR_FVBi[b];
		pSTOCK[sp][b][juv_id] = pSTOCK_jFVBi[b];
		pSTOCK[sp][b][adult_id] = pSTOCK_FVBi[b];
	}
	bm->SP_prms[FVB_id][KDENR_id] = sum;

	sp = FMM_id;
	mstock = bm->SP_prms[sp][numstock_id];
	sum = 0;
	for(b=0; b<mstock; b++){
		KDENR[sp][b] = KDENR_FMMi[b];
		sum += KDENR_FMMi[b];
		pSTOCK[sp][b][juv_id] = pSTOCK_jFMMi[b];
		pSTOCK[sp][b][adult_id] = pSTOCK_FMMi[b];
	}
	bm->SP_prms[FMM_id][KDENR_id] = sum;

	sp = FMN_id;
	mstock = bm->SP_prms[sp][numstock_id];
	sum = 0;
	for(b=0; b<mstock; b++){
		KDENR[sp][b] = KDENR_FMNi[b];
		sum += KDENR_FMNi[b];
		pSTOCK[sp][b][juv_id] = pSTOCK_jFMNi[b];
		pSTOCK[sp][b][adult_id] = pSTOCK_FMNi[b];

	}
	bm->SP_prms[FMN_id][KDENR_id] = sum;

	sp = FBP_id;
	mstock = bm->SP_prms[sp][numstock_id];
	sum = 0;
	for(b=0; b<mstock; b++){
		KDENR[sp][b] = KDENR_FBPi[b];
		sum += KDENR_FBPi[b];
		pSTOCK[sp][b][juv_id] = pSTOCK_jFBPi[b];
		pSTOCK[sp][b][adult_id] = pSTOCK_FBPi[b];
	}
	bm->SP_prms[FBP_id][KDENR_id] = sum;

	sp = FDD_id;
	mstock = bm->SP_prms[sp][numstock_id];
	sum = 0;
	for(b=0; b<mstock; b++){
		KDENR[sp][b] = KDENR_FDDi[b];
		sum += KDENR_FDDi[b];
		pSTOCK[sp][b][juv_id] = pSTOCK_jFDDi[b];
		pSTOCK[sp][b][adult_id] = pSTOCK_FDDi[b];
	}
	bm->SP_prms[FDD_id][KDENR_id] = sum;

	sp = FDS_id;
	mstock = bm->SP_prms[sp][numstock_id];
	sum = 0;
	for(b=0; b<mstock; b++){
		KDENR[sp][b] = KDENR_FDSi[b];
		sum += KDENR_FDSi[b];
		pSTOCK[sp][b][juv_id] = pSTOCK_jFDSi[b];
		pSTOCK[sp][b][adult_id] = pSTOCK_FDSi[b];
	}
	bm->SP_prms[FDS_id][KDENR_id] = sum;

	sp = FDB_id;
	mstock = bm->SP_prms[sp][numstock_id];
	sum = 0;
	for(b=0; b<mstock; b++){
		KDENR[sp][b] = KDENR_FDBi[b];
		sum += KDENR_FDBi[b];
		pSTOCK[sp][b][juv_id] = pSTOCK_jFDBi[b];
		pSTOCK[sp][b][adult_id] = pSTOCK_FDBi[b];
	}
	bm->SP_prms[FDB_id][KDENR_id] = sum;

	sp = FDC_id;
	mstock = bm->SP_prms[sp][numstock_id];
	sum = 0;
	for(b=0; b<mstock; b++){
		KDENR[sp][b] = KDENR_FDCi[b];
		sum += KDENR_FDCi[b];
		pSTOCK[sp][b][juv_id] = pSTOCK_jFDCi[b];
		pSTOCK[sp][b][adult_id] = pSTOCK_FDCi[b];
	}
	bm->SP_prms[FDC_id][KDENR_id] = sum;

	sp = FDE_id;
	mstock = bm->SP_prms[sp][numstock_id];
	sum = 0;
	for(b=0; b<mstock; b++){
		KDENR[sp][b] = KDENR_FDEi[b];
		sum += KDENR_FDEi[b];
		pSTOCK[sp][b][juv_id] = pSTOCK_jFDEi[b];
		pSTOCK[sp][b][adult_id] = pSTOCK_FDEi[b];
	}
	bm->SP_prms[FDE_id][KDENR_id] = sum;

	sp = FDF_id;
	mstock = bm->SP_prms[sp][numstock_id];
	sum = 0;
	for(b=0; b<mstock; b++){
		KDENR[sp][b] = KDENR_FDFi[b];
		sum += KDENR_FDFi[b];
		pSTOCK[sp][b][juv_id] = pSTOCK_jFDFi[b];
		pSTOCK[sp][b][adult_id] = pSTOCK_FDFi[b];
	}
	bm->SP_prms[FDF_id][KDENR_id] = sum;

	sp = FDM_id;
	mstock = bm->SP_prms[sp][numstock_id];
	sum = 0;
	for(b=0; b<mstock; b++){
		KDENR[sp][b] = KDENR_FDMi[b];
		sum += KDENR_FDMi[b];
		pSTOCK[sp][b][juv_id] = pSTOCK_jFDMi[b];
		pSTOCK[sp][b][adult_id] = pSTOCK_FDMi[b];
	}
	bm->SP_prms[FDM_id][KDENR_id] = sum;

	sp = FDP_id;
	mstock = bm->SP_prms[sp][numstock_id];
	sum = 0;
	for(b=0; b<mstock; b++){
		KDENR[sp][b] = KDENR_FDPi[b];
		sum += KDENR_FDPi[b];
		pSTOCK[sp][b][juv_id] = pSTOCK_jFDPi[b];
		pSTOCK[sp][b][adult_id] = pSTOCK_FDPi[b];
	}
	bm->SP_prms[FDP_id][KDENR_id] = sum;

	sp = FDO_id;
	mstock = bm->SP_prms[sp][numstock_id];
	sum = 0;
	for(b=0; b<mstock; b++){
		KDENR[sp][b] = KDENR_FDOi[b];
		sum += KDENR_FDOi[b];
		pSTOCK[sp][b][juv_id] = pSTOCK_jFDOi[b];
		pSTOCK[sp][b][adult_id] = pSTOCK_FDOi[b];
	}
	bm->SP_prms[FDO_id][KDENR_id] = sum;

	sp = SHB_id;
	mstock = bm->SP_prms[sp][numstock_id];
	sum = 0;
	for(b=0; b<mstock; b++){
		KDENR[sp][b] = KDENR_SHBi[b];
		sum += KDENR_SHBi[b];
		pSTOCK[sp][b][juv_id] = pSTOCK_jSHBi[b];
		pSTOCK[sp][b][adult_id] = pSTOCK_SHBi[b];
	}
	bm->SP_prms[SHB_id][KDENR_id] = sum;

	sp = SHD_id;
	mstock = bm->SP_prms[sp][numstock_id];
	sum = 0;
	for(b=0; b<mstock; b++){
		KDENR[sp][b] = KDENR_SHDi[b];
		sum += KDENR_SHDi[b];
		pSTOCK[sp][b][juv_id] = pSTOCK_jSHDi[b];
		pSTOCK[sp][b][adult_id] = pSTOCK_SHDi[b];
	}
	bm->SP_prms[SHD_id][KDENR_id] = sum;

	sp = SHC_id;
	mstock = bm->SP_prms[sp][numstock_id];
	sum = 0;
	for(b=0; b<mstock; b++){
		KDENR[sp][b] = KDENR_SHCi[b];
		sum += KDENR_SHCi[b];
		pSTOCK[sp][b][juv_id] = pSTOCK_jSHCi[b];
		pSTOCK[sp][b][adult_id] = pSTOCK_SHCi[b];
	}
	bm->SP_prms[SHC_id][KDENR_id] = sum;

	sp = SHP_id;
	mstock = bm->SP_prms[sp][numstock_id];
	sum = 0;
	for(b=0; b<mstock; b++){
		KDENR[sp][b] = KDENR_SHPi[b];
		sum += KDENR_SHPi[b];
		pSTOCK[sp][b][juv_id] = pSTOCK_jSHPi[b];
		pSTOCK[sp][b][adult_id] = pSTOCK_SHPi[b];
	}
	bm->SP_prms[SHP_id][KDENR_id] = sum;

	sp = SHR_id;
	mstock = bm->SP_prms[sp][numstock_id];
	sum = 0;
	for(b=0; b<mstock; b++){
		KDENR[sp][b] = KDENR_SHRi[b];
		sum += KDENR_SHRi[b];
		pSTOCK[sp][b][juv_id] = pSTOCK_jSHRi[b];
		pSTOCK[sp][b][adult_id] = pSTOCK_SHRi[b];
	}
	bm->SP_prms[SHR_id][KDENR_id] = sum;

	sp = SSK_id;
	mstock = bm->SP_prms[sp][numstock_id];
	sum = 0;
	for(b=0; b<mstock; b++){
		KDENR[sp][b] = KDENR_SSKi[b];
		sum += KDENR_SSKi[b];
		pSTOCK[sp][b][juv_id] = pSTOCK_jSSKi[b];
		pSTOCK[sp][b][adult_id] = pSTOCK_SSKi[b];
	}
	bm->SP_prms[SSK_id][KDENR_id] = sum;

	sp = SB_id;
	mstock = bm->SP_prms[sp][numstock_id];
	sum = 0;
	for(b=0; b<mstock; b++){
		KDENR[sp][b] = KDENR_SBi[b];
		sum += KDENR_SBi[b];
		pSTOCK[sp][b][juv_id] = pSTOCK_jSBi[b];
		pSTOCK[sp][b][adult_id] = pSTOCK_SBi[b];
	}
	bm->SP_prms[SB_id][KDENR_id] = sum;

	sp = SP_id;
	mstock = bm->SP_prms[sp][numstock_id];
	sum = 0;
	for(b=0; b<mstock; b++){
		KDENR[sp][b] = KDENR_SPi[b];
		sum += KDENR_SPi[b];
		pSTOCK[sp][b][juv_id] = pSTOCK_jSPi[b];
		pSTOCK[sp][b][adult_id] = pSTOCK_SPi[b];
	}
	bm->SP_prms[SP_id][KDENR_id] = sum;

	sp = REP_id;
	mstock = bm->SP_prms[sp][numstock_id];
	sum = 0;
	for(b=0; b<mstock; b++){
		KDENR[sp][b] = KDENR_REPi[b];
		sum += KDENR_REPi[b];
		pSTOCK[sp][b][juv_id] = pSTOCK_jREPi[b];
		pSTOCK[sp][b][adult_id] = pSTOCK_REPi[b];
	}
	bm->SP_prms[REP_id][KDENR_id] = sum;

	sp = WDG_id;
	mstock = bm->SP_prms[sp][numstock_id];
	sum = 0;
	for(b=0; b<mstock; b++){
		KDENR[sp][b] = KDENR_WDGi[b];
		sum += KDENR_WDGi[b];
		pSTOCK[sp][b][juv_id] = pSTOCK_jWDGi[b];
		pSTOCK[sp][b][adult_id] = pSTOCK_WDGi[b];
	}
	bm->SP_prms[WDG_id][KDENR_id] = sum;

	sp = PIN_id;
	mstock = bm->SP_prms[sp][numstock_id];
	sum = 0;
	for(b=0; b<mstock; b++){
		KDENR[sp][b] = KDENR_PINi[b];
		sum += KDENR_PINi[b];
		pSTOCK[sp][b][juv_id] = pSTOCK_jPINi[b];
		pSTOCK[sp][b][adult_id] = pSTOCK_PINi[b];
	}
	bm->SP_prms[PIN_id][KDENR_id] = sum;

	sp = WHB_id;
	mstock = bm->SP_prms[sp][numstock_id];
	sum = 0;
	for(b=0; b<mstock; b++){
		KDENR[sp][b] = KDENR_WHBi[b];
		sum += KDENR_WHBi[b];
		pSTOCK[sp][b][juv_id] = pSTOCK_jWHBi[b];
		pSTOCK[sp][b][adult_id] = pSTOCK_WHBi[b];
	}
	bm->SP_prms[WHB_id][KDENR_id] = sum;

	sp = WHS_id;
	mstock = bm->SP_prms[sp][numstock_id];
	sum = 0;
	for(b=0; b<mstock; b++){
		KDENR[sp][b] = KDENR_WHSi[b];
		sum += KDENR_WHSi[b];
		pSTOCK[sp][b][juv_id] = pSTOCK_jWHSi[b];
		pSTOCK[sp][b][adult_id] = pSTOCK_WHSi[b];
	}
	bm->SP_prms[WHS_id][KDENR_id] = sum;

	sp = WHT_id;
	mstock = bm->SP_prms[sp][numstock_id];
	sum = 0;
	for(b=0; b<mstock; b++){
		KDENR[sp][b] = KDENR_WHTi[b];
		sum += KDENR_WHTi[b];
		pSTOCK[sp][b][juv_id] = pSTOCK_jWHTi[b];
		pSTOCK[sp][b][adult_id] = pSTOCK_WHTi[b];
	}
	bm->SP_prms[WHT_id][KDENR_id] = sum;

	/* Initialise recruitment tracking flag used in Vertebrate_Reproduction () */
	for(b=0; b<bm->K_num_vert_sp; b++){
		bm->SP_prms[b][firstrecday_id] = 1.0;
	}

	/* Rest of migration parameters */
	b = (int)(bm->SP_prms[ZLguild_id][num_migrate_id]); 
	for(i=0; i<b; i++){
		MigrateIO[ZLmigrate_id][0][i][Time_id] = ZL_Migrate_Timei[i];
		MigrateIO[ZLmigrate_id][0][i][Return_id] = ZL_Migrate_Returni[i];
		MigrateIO[ZLmigrate_id][0][i][Period_id] = ZL_Migrate_Periodi[i];
		MigrateIO[ZLmigrate_id][0][i][FSM_id] = ZL_FSMi[i];
		MigrateIO[ZLmigrate_id][0][i][FSMG_id] = ZL_FSMGi[i];
	}

	b = (int)(bm->SP_prms[BMLguild_id][num_migrate_id]); 
	for(i=0; i<b; i++){
		MigrateIO[BMLmigrate_id][0][i][Time_id] = BML_Migrate_Timei[i];
		MigrateIO[BMLmigrate_id][0][i][Return_id] = BML_Migrate_Returni[i];
		MigrateIO[BMLmigrate_id][0][i][Period_id] = BML_Migrate_Periodi[i];
		MigrateIO[BMLmigrate_id][0][i][FSM_id] = BML_FSMi[i];
		MigrateIO[BMLmigrate_id][0][i][FSMG_id] = BML_FSMGi[i];
	}

	sp = FPL_id;
	b = (int)(bm->SP_prms[sp][num_migrate_id]); 
	for(i=0; i<b; i++){
		MigrateIO[sp][adult_id][i][Time_id] = FPL_Migrate_Timei[i];
		MigrateIO[sp][adult_id][i][Return_id] = FPL_Migrate_Returni[i];
		MigrateIO[sp][adult_id][i][Period_id] = FPL_Migrate_Periodi[i];
		MigrateIO[sp][adult_id][i][FSM_id] = FPL_FSMi[i];
		MigrateIO[sp][adult_id][i][FSMG_id] = FPL_FSMGi[i];
		MigrateIO[sp][adult_id][i][returnstock_id] = FPL_ReturnStocki[i];
		MigrateIO[sp][juv_id][i][Time_id] = jFPL_Migrate_Timei[i];
		MigrateIO[sp][juv_id][i][Return_id] = jFPL_Migrate_Returni[i];
		MigrateIO[sp][juv_id][i][Period_id] = jFPL_Migrate_Periodi[i];
		MigrateIO[sp][juv_id][i][FSM_id] = jFPL_FSMi[i];
		MigrateIO[sp][juv_id][i][FSMG_id] = jFPL_FSMGi[i];
		MigrateIO[sp][juv_id][i][returnstock_id] = jFPL_ReturnStocki[i];
		MigrateIO[sp][juv_id][i][returnstock_id] = jFPL_ReturnStocki[i];
	}

	sp = FPS_id;
	b = (int)(bm->SP_prms[sp][num_migrate_id]); 
	for(i=0; i<b; i++){
		MigrateIO[sp][adult_id][i][Time_id] = FPS_Migrate_Timei[i];
		MigrateIO[sp][adult_id][i][Return_id] = FPS_Migrate_Returni[i];
		MigrateIO[sp][adult_id][i][Period_id] = FPS_Migrate_Periodi[i];
		MigrateIO[sp][adult_id][i][FSM_id] = FPS_FSMi[i];
		MigrateIO[sp][adult_id][i][FSMG_id] = FPS_FSMGi[i];
		MigrateIO[sp][adult_id][i][returnstock_id] = FPS_ReturnStocki[i];
		MigrateIO[sp][juv_id][i][Time_id] = jFPS_Migrate_Timei[i];
		MigrateIO[sp][juv_id][i][Return_id] = jFPS_Migrate_Returni[i];
		MigrateIO[sp][juv_id][i][Period_id] = jFPS_Migrate_Periodi[i];
		MigrateIO[sp][juv_id][i][FSM_id] = jFPS_FSMi[i];
		MigrateIO[sp][juv_id][i][FSMG_id] = jFPS_FSMGi[i];
		MigrateIO[sp][juv_id][i][returnstock_id] = jFPS_ReturnStocki[i];
	}
	
	sp = FPO_id;
	b = (int)(bm->SP_prms[sp][num_migrate_id]); 
	for(i=0; i<b; i++){
		MigrateIO[sp][adult_id][i][Time_id] = FPO_Migrate_Timei[i];
		MigrateIO[sp][adult_id][i][Return_id] = FPO_Migrate_Returni[i];
		MigrateIO[sp][adult_id][i][Period_id] = FPO_Migrate_Periodi[i];
		MigrateIO[sp][adult_id][i][FSM_id] = FPO_FSMi[i];
		MigrateIO[sp][adult_id][i][FSMG_id] = FPO_FSMGi[i];
		MigrateIO[sp][adult_id][i][returnstock_id] = FPO_ReturnStocki[i];
		MigrateIO[sp][juv_id][i][Time_id] = jFPO_Migrate_Timei[i];
		MigrateIO[sp][juv_id][i][Return_id] = jFPO_Migrate_Returni[i];
		MigrateIO[sp][juv_id][i][Period_id] = jFPO_Migrate_Periodi[i];
		MigrateIO[sp][juv_id][i][FSM_id] = jFPO_FSMi[i];
		MigrateIO[sp][juv_id][i][FSMG_id] = jFPO_FSMGi[i];
		MigrateIO[sp][juv_id][i][returnstock_id] = jFPO_ReturnStocki[i];
	}

	sp = FVD_id;
	b = (int)(bm->SP_prms[sp][num_migrate_id]); 
	for(i=0; i<b; i++){
		MigrateIO[sp][adult_id][i][Time_id] = FVD_Migrate_Timei[i];
		MigrateIO[sp][adult_id][i][Return_id] = FVD_Migrate_Returni[i];
		MigrateIO[sp][adult_id][i][Period_id] = FVD_Migrate_Periodi[i];
		MigrateIO[sp][adult_id][i][FSM_id] = FVD_FSMi[i];
		MigrateIO[sp][adult_id][i][FSMG_id] = FVD_FSMGi[i];
		MigrateIO[sp][adult_id][i][returnstock_id] = FVD_ReturnStocki[i];
		MigrateIO[sp][juv_id][i][Time_id] = jFVD_Migrate_Timei[i];
		MigrateIO[sp][juv_id][i][Return_id] = jFVD_Migrate_Returni[i];
		MigrateIO[sp][juv_id][i][Period_id] = jFVD_Migrate_Periodi[i];
		MigrateIO[sp][juv_id][i][FSM_id] = jFVD_FSMi[i];
		MigrateIO[sp][juv_id][i][FSMG_id] = jFVD_FSMGi[i];
		MigrateIO[sp][juv_id][i][returnstock_id] = jFVD_ReturnStocki[i];
	}

	sp = FVV_id;
	b = (int)(bm->SP_prms[sp][num_migrate_id]); 
	for(i=0; i<b; i++){
		MigrateIO[sp][adult_id][i][Time_id] = FVV_Migrate_Timei[i];
		MigrateIO[sp][adult_id][i][Return_id] = FVV_Migrate_Returni[i];
		MigrateIO[sp][adult_id][i][Period_id] = FVV_Migrate_Periodi[i];
		MigrateIO[sp][adult_id][i][FSM_id] = FVV_FSMi[i];
		MigrateIO[sp][adult_id][i][FSMG_id] = FVV_FSMGi[i];
		MigrateIO[sp][adult_id][i][returnstock_id] = FVV_ReturnStocki[i];
		MigrateIO[sp][juv_id][i][Time_id] = jFVV_Migrate_Timei[i];
		MigrateIO[sp][juv_id][i][Return_id] = jFVV_Migrate_Returni[i];
		MigrateIO[sp][juv_id][i][Period_id] = jFVV_Migrate_Periodi[i];
		MigrateIO[sp][juv_id][i][FSM_id] = jFVV_FSMi[i];
		MigrateIO[sp][juv_id][i][FSMG_id] = jFVV_FSMGi[i];
		MigrateIO[sp][juv_id][i][returnstock_id] = jFVV_ReturnStocki[i];
	}

	sp = FVS_id;
	b = (int)(bm->SP_prms[sp][num_migrate_id]); 
	for(i=0; i<b; i++){
		MigrateIO[sp][adult_id][i][Time_id] = FVS_Migrate_Timei[i];
		MigrateIO[sp][adult_id][i][Return_id] = FVS_Migrate_Returni[i];
		MigrateIO[sp][adult_id][i][Period_id] = FVS_Migrate_Periodi[i];
		MigrateIO[sp][adult_id][i][FSM_id] = FVS_FSMi[i];
		MigrateIO[sp][adult_id][i][FSMG_id] = FVS_FSMGi[i];
		MigrateIO[sp][adult_id][i][returnstock_id] = FVS_ReturnStocki[i];
		MigrateIO[sp][juv_id][i][Time_id] = jFVS_Migrate_Timei[i];
		MigrateIO[sp][juv_id][i][Return_id] = jFVS_Migrate_Returni[i];
		MigrateIO[sp][juv_id][i][Period_id] = jFVS_Migrate_Periodi[i];
		MigrateIO[sp][juv_id][i][FSM_id] = jFVS_FSMi[i];
		MigrateIO[sp][juv_id][i][FSMG_id] = jFVS_FSMGi[i];
		MigrateIO[sp][juv_id][i][returnstock_id] = jFVS_ReturnStocki[i];
	}

	sp = FVB_id;
	b = (int)(bm->SP_prms[sp][num_migrate_id]); 
	for(i=0; i<b; i++){
		MigrateIO[sp][adult_id][i][Time_id] = FVB_Migrate_Timei[i];
		MigrateIO[sp][adult_id][i][Return_id] = FVB_Migrate_Returni[i];
		MigrateIO[sp][adult_id][i][Period_id] = FVB_Migrate_Periodi[i];
		MigrateIO[sp][adult_id][i][FSM_id] = FVB_FSMi[i];
		MigrateIO[sp][adult_id][i][FSMG_id] = FVB_FSMGi[i];
		MigrateIO[sp][adult_id][i][returnstock_id] = FVT_ReturnStocki[i];
		MigrateIO[sp][juv_id][i][Time_id] = jFVB_Migrate_Timei[i];
		MigrateIO[sp][juv_id][i][Return_id] = jFVB_Migrate_Returni[i];
		MigrateIO[sp][juv_id][i][Period_id] = jFVB_Migrate_Periodi[i];
		MigrateIO[sp][juv_id][i][FSM_id] = jFVB_FSMi[i];
		MigrateIO[sp][juv_id][i][FSMG_id] = jFVB_FSMGi[i];
		MigrateIO[sp][juv_id][i][returnstock_id] = jFVB_ReturnStocki[i];

		if(bm->debug == debug_migrate && sp ==bm->which_check){
				fprintf(llogfp, "%s-juv T%d, %s-ad T: %d\n", 
					bm->spNAME[sp], (int)(MigrateIO[sp][juv_id][i][Time_id]), bm->spNAME[sp], (int)(MigrateIO[sp][adult_id][i][Time_id]));
		}
	}

	sp = FVT_id;
	b = (int)(bm->SP_prms[sp][num_migrate_id]); 
	for(i=0; i<b; i++){
		MigrateIO[sp][adult_id][i][Time_id] = FVT_Migrate_Timei[i];
		MigrateIO[sp][adult_id][i][Return_id] = FVT_Migrate_Returni[i];
		MigrateIO[sp][adult_id][i][Period_id] = FVT_Migrate_Periodi[i];
		MigrateIO[sp][adult_id][i][FSM_id] = FVT_FSMi[i];
		MigrateIO[sp][adult_id][i][FSMG_id] = FVT_FSMGi[i];
		MigrateIO[sp][juv_id][i][Time_id] = jFVT_Migrate_Timei[i];
		MigrateIO[sp][juv_id][i][Return_id] = jFVT_Migrate_Returni[i];
		MigrateIO[sp][juv_id][i][Period_id] = jFVT_Migrate_Periodi[i];
		MigrateIO[sp][juv_id][i][FSM_id] = jFVT_FSMi[i];
		MigrateIO[sp][juv_id][i][FSMG_id] = jFVT_FSMGi[i];
		MigrateIO[sp][juv_id][i][returnstock_id] = jFVT_ReturnStocki[i];
	}

	sp = FVO_id;
	b = (int)(bm->SP_prms[FVO_id][num_migrate_id]); 
	for(i=0; i<b; i++){
		MigrateIO[FVO_id][adult_id][i][Time_id] = FVO_Migrate_Timei[i];
		MigrateIO[FVO_id][adult_id][i][Return_id] = FVO_Migrate_Returni[i];
		MigrateIO[FVO_id][adult_id][i][Period_id] = FVO_Migrate_Periodi[i];
		MigrateIO[FVO_id][adult_id][i][FSM_id] = FVO_FSMi[i];
		MigrateIO[FVO_id][adult_id][i][FSMG_id] = FVO_FSMGi[i];
		MigrateIO[sp][adult_id][i][returnstock_id] = FVO_ReturnStocki[i];
		MigrateIO[FVO_id][juv_id][i][Time_id] = jFVO_Migrate_Timei[i];
		MigrateIO[FVO_id][juv_id][i][Return_id] = jFVO_Migrate_Returni[i];
		MigrateIO[FVO_id][juv_id][i][Period_id] = jFVO_Migrate_Periodi[i];
		MigrateIO[FVO_id][juv_id][i][FSM_id] = jFVO_FSMi[i];
		MigrateIO[FVO_id][juv_id][i][FSMG_id] = jFVO_FSMGi[i];
		MigrateIO[sp][juv_id][i][returnstock_id] = jFVO_ReturnStocki[i];
	}

	sp = FMM_id;
	b = (int)(bm->SP_prms[sp][num_migrate_id]); 
	for(i=0; i<b; i++){
		MigrateIO[sp][adult_id][i][Time_id] = FMM_Migrate_Timei[i];
		MigrateIO[sp][adult_id][i][Return_id] = FMM_Migrate_Returni[i];
		MigrateIO[sp][adult_id][i][Period_id] = FMM_Migrate_Periodi[i];
		MigrateIO[sp][adult_id][i][FSM_id] = FMM_FSMi[i];
		MigrateIO[sp][adult_id][i][FSMG_id] = FMM_FSMGi[i];
		MigrateIO[sp][adult_id][i][returnstock_id] = FMM_ReturnStocki[i];
		MigrateIO[sp][juv_id][i][Time_id] = jFMM_Migrate_Timei[i];
		MigrateIO[sp][juv_id][i][Return_id] = jFMM_Migrate_Returni[i];
		MigrateIO[sp][juv_id][i][Period_id] = jFMM_Migrate_Periodi[i];
		MigrateIO[sp][juv_id][i][FSM_id] = jFMM_FSMi[i];
		MigrateIO[sp][juv_id][i][FSMG_id] = jFMM_FSMGi[i];
		MigrateIO[sp][juv_id][i][returnstock_id] = jFMM_ReturnStocki[i];
	}

	sp = FMN_id;
	b = (int)(bm->SP_prms[sp][num_migrate_id]); 
	for(i=0; i<b; i++){
		MigrateIO[sp][adult_id][i][Time_id] = FMN_Migrate_Timei[i];
		MigrateIO[sp][adult_id][i][Return_id] = FMN_Migrate_Returni[i];
		MigrateIO[sp][adult_id][i][Period_id] = FMN_Migrate_Periodi[i];
		MigrateIO[sp][adult_id][i][FSM_id] = FMN_FSMi[i];
		MigrateIO[sp][adult_id][i][FSMG_id] = FMN_FSMGi[i];
		MigrateIO[sp][adult_id][i][returnstock_id] = FMN_ReturnStocki[i];
		MigrateIO[sp][juv_id][i][Time_id] = jFMN_Migrate_Timei[i];
		MigrateIO[sp][juv_id][i][Return_id] = jFMN_Migrate_Returni[i];
		MigrateIO[sp][juv_id][i][Period_id] = jFMN_Migrate_Periodi[i];
		MigrateIO[sp][juv_id][i][FSM_id] = jFMN_FSMi[i];
		MigrateIO[sp][juv_id][i][FSMG_id] = jFMN_FSMGi[i];
		MigrateIO[sp][juv_id][i][returnstock_id] = jFMN_ReturnStocki[i];
	}

	sp = FBP_id;
	b = (int)(bm->SP_prms[sp][num_migrate_id]); 
	for(i=0; i<b; i++){
		MigrateIO[sp][adult_id][i][Time_id] = FBP_Migrate_Timei[i];
		MigrateIO[sp][adult_id][i][Return_id] = FBP_Migrate_Returni[i];
		MigrateIO[sp][adult_id][i][Period_id] = FBP_Migrate_Periodi[i];
		MigrateIO[sp][adult_id][i][FSM_id] = FBP_FSMi[i];
		MigrateIO[sp][adult_id][i][FSMG_id] = FBP_FSMGi[i];
		MigrateIO[sp][adult_id][i][returnstock_id] = FBP_ReturnStocki[i];
		MigrateIO[sp][juv_id][i][Time_id] = jFBP_Migrate_Timei[i];
		MigrateIO[sp][juv_id][i][Return_id] = jFBP_Migrate_Returni[i];
		MigrateIO[sp][juv_id][i][Period_id] = jFBP_Migrate_Periodi[i];
		MigrateIO[sp][juv_id][i][FSM_id] = jFBP_FSMi[i];
		MigrateIO[sp][juv_id][i][FSMG_id] = jFBP_FSMGi[i];
		MigrateIO[sp][juv_id][i][returnstock_id] = jFBP_ReturnStocki[i];
	}

	sp = FDD_id;
	b = (int)(bm->SP_prms[sp][num_migrate_id]); 
	for(i=0; i<b; i++){
		MigrateIO[sp][adult_id][i][Time_id] = FDD_Migrate_Timei[i];
		MigrateIO[sp][adult_id][i][Return_id] = FDD_Migrate_Returni[i];
		MigrateIO[sp][adult_id][i][Period_id] = FDD_Migrate_Periodi[i];
		MigrateIO[sp][adult_id][i][FSM_id] = FDD_FSMi[i];
		MigrateIO[sp][adult_id][i][FSMG_id] = FDD_FSMGi[i];
		MigrateIO[sp][adult_id][i][returnstock_id] = FDD_ReturnStocki[i];
		MigrateIO[sp][juv_id][i][Time_id] = jFDD_Migrate_Timei[i];
		MigrateIO[sp][juv_id][i][Return_id] = jFDD_Migrate_Returni[i];
		MigrateIO[sp][juv_id][i][Period_id] = jFDD_Migrate_Periodi[i];
		MigrateIO[sp][juv_id][i][FSM_id] = jFDD_FSMi[i];
		MigrateIO[sp][juv_id][i][FSMG_id] = jFDD_FSMGi[i];
		MigrateIO[sp][juv_id][i][returnstock_id] = jFDD_ReturnStocki[i];
	}

	sp = FDS_id;
	b = (int)(bm->SP_prms[sp][num_migrate_id]); 
	for(i=0; i<b; i++){
		MigrateIO[sp][adult_id][i][Time_id] = FDS_Migrate_Timei[i];
		MigrateIO[sp][adult_id][i][Return_id] = FDS_Migrate_Returni[i];
		MigrateIO[sp][adult_id][i][Period_id] = FDS_Migrate_Periodi[i];
		MigrateIO[sp][adult_id][i][FSM_id] = FDS_FSMi[i];
		MigrateIO[sp][adult_id][i][FSMG_id] = FDS_FSMGi[i];
		MigrateIO[sp][adult_id][i][returnstock_id] = FDS_ReturnStocki[i];
		MigrateIO[sp][juv_id][i][Time_id] = jFDS_Migrate_Timei[i];
		MigrateIO[sp][juv_id][i][Return_id] = jFDS_Migrate_Returni[i];
		MigrateIO[sp][juv_id][i][Period_id] = jFDS_Migrate_Periodi[i];
		MigrateIO[sp][juv_id][i][FSM_id] = jFDS_FSMi[i];
		MigrateIO[sp][juv_id][i][FSMG_id] = jFDS_FSMGi[i];
		MigrateIO[sp][juv_id][i][returnstock_id] = jFDS_ReturnStocki[i];
	}

	sp = FDB_id;
	b = (int)(bm->SP_prms[sp][num_migrate_id]); 
	for(i=0; i<b; i++){
		MigrateIO[sp][adult_id][i][Time_id] = FDB_Migrate_Timei[i];
		MigrateIO[sp][adult_id][i][Return_id] = FDB_Migrate_Returni[i];
		MigrateIO[sp][adult_id][i][Period_id] = FDB_Migrate_Periodi[i];
		MigrateIO[sp][adult_id][i][FSM_id] = FDB_FSMi[i];
		MigrateIO[sp][adult_id][i][FSMG_id] = FDB_FSMGi[i];
		MigrateIO[sp][adult_id][i][returnstock_id] = FDB_ReturnStocki[i];
		MigrateIO[sp][juv_id][i][Time_id] = jFDB_Migrate_Timei[i];
		MigrateIO[sp][juv_id][i][Return_id] = jFDB_Migrate_Returni[i];
		MigrateIO[sp][juv_id][i][Period_id] = jFDB_Migrate_Periodi[i];
		MigrateIO[sp][juv_id][i][FSM_id] = jFDB_FSMi[i];
		MigrateIO[sp][juv_id][i][FSMG_id] = jFDB_FSMGi[i];
		MigrateIO[sp][juv_id][i][returnstock_id] = jFDB_ReturnStocki[i];
	}

	sp = FDC_id;
	b = (int)(bm->SP_prms[sp][num_migrate_id]); 
	for(i=0; i<b; i++){
		MigrateIO[sp][adult_id][i][Time_id] = FDC_Migrate_Timei[i];
		MigrateIO[sp][adult_id][i][Return_id] = FDC_Migrate_Returni[i];
		MigrateIO[sp][adult_id][i][Period_id] = FDC_Migrate_Periodi[i];
		MigrateIO[sp][adult_id][i][FSM_id] = FDC_FSMi[i];
		MigrateIO[sp][adult_id][i][FSMG_id] = FDC_FSMGi[i];
		MigrateIO[sp][adult_id][i][returnstock_id] = FDC_ReturnStocki[i];
		MigrateIO[sp][juv_id][i][Time_id] = jFDC_Migrate_Timei[i];
		MigrateIO[sp][juv_id][i][Return_id] = jFDC_Migrate_Returni[i];
		MigrateIO[sp][juv_id][i][Period_id] = jFDC_Migrate_Periodi[i];
		MigrateIO[sp][juv_id][i][FSM_id] = jFDC_FSMi[i];
		MigrateIO[sp][juv_id][i][FSMG_id] = jFDC_FSMGi[i];
		MigrateIO[sp][juv_id][i][returnstock_id] = jFDC_ReturnStocki[i];
	}

	sp = FDO_id;
	b = (int)(bm->SP_prms[FDO_id][num_migrate_id]); 
	for(i=0; i<b; i++){
		MigrateIO[FDO_id][adult_id][i][Time_id] = FDO_Migrate_Timei[i];
		MigrateIO[FDO_id][adult_id][i][Return_id] = FDO_Migrate_Returni[i];
		MigrateIO[FDO_id][adult_id][i][Period_id] = FDO_Migrate_Periodi[i];
		MigrateIO[FDO_id][adult_id][i][FSM_id] = FDO_FSMi[i];
		MigrateIO[FDO_id][adult_id][i][FSMG_id] = FDO_FSMGi[i];
		MigrateIO[sp][adult_id][i][returnstock_id] = FDO_ReturnStocki[i];
		MigrateIO[FDO_id][juv_id][i][Time_id] = jFDO_Migrate_Timei[i];
		MigrateIO[FDO_id][juv_id][i][Return_id] = jFDO_Migrate_Returni[i];
		MigrateIO[FDO_id][juv_id][i][Period_id] = jFDO_Migrate_Periodi[i];
		MigrateIO[FDO_id][juv_id][i][FSM_id] = jFDO_FSMi[i];
		MigrateIO[FDO_id][juv_id][i][FSMG_id] = jFDO_FSMGi[i];
		MigrateIO[sp][juv_id][i][returnstock_id] = jFDO_ReturnStocki[i];
	}

	sp = FDE_id;
	b = (int)(bm->SP_prms[sp][num_migrate_id]); 
	for(i=0; i<b; i++){
		MigrateIO[sp][adult_id][i][Time_id] = FDE_Migrate_Timei[i];
		MigrateIO[sp][adult_id][i][Return_id] = FDE_Migrate_Returni[i];
		MigrateIO[sp][adult_id][i][Period_id] = FDE_Migrate_Periodi[i];
		MigrateIO[sp][adult_id][i][FSM_id] = FDE_FSMi[i];
		MigrateIO[sp][adult_id][i][FSMG_id] = FDE_FSMGi[i];
		MigrateIO[sp][adult_id][i][returnstock_id] = FDE_ReturnStocki[i];
		MigrateIO[sp][juv_id][i][Time_id] = jFDE_Migrate_Timei[i];
		MigrateIO[sp][juv_id][i][Return_id] = jFDE_Migrate_Returni[i];
		MigrateIO[sp][juv_id][i][Period_id] = jFDE_Migrate_Periodi[i];
		MigrateIO[sp][juv_id][i][FSM_id] = jFDE_FSMi[i];
		MigrateIO[sp][juv_id][i][FSMG_id] = jFDE_FSMGi[i];
		MigrateIO[sp][juv_id][i][returnstock_id] = jFDE_ReturnStocki[i];
	}

	sp = FDF_id;
	b = (int)(bm->SP_prms[sp][num_migrate_id]); 
	for(i=0; i<b; i++){
		MigrateIO[sp][adult_id][i][Time_id] = FDF_Migrate_Timei[i];
		MigrateIO[sp][adult_id][i][Return_id] = FDF_Migrate_Returni[i];
		MigrateIO[sp][adult_id][i][Period_id] = FDF_Migrate_Periodi[i];
		MigrateIO[sp][adult_id][i][FSM_id] = FDF_FSMi[i];
		MigrateIO[sp][adult_id][i][FSMG_id] = FDF_FSMGi[i];
		MigrateIO[sp][adult_id][i][returnstock_id] = FDF_ReturnStocki[i];
		MigrateIO[sp][juv_id][i][Time_id] = jFDF_Migrate_Timei[i];
		MigrateIO[sp][juv_id][i][Return_id] = jFDF_Migrate_Returni[i];
		MigrateIO[sp][juv_id][i][Period_id] = jFDF_Migrate_Periodi[i];
		MigrateIO[sp][juv_id][i][FSM_id] = jFDF_FSMi[i];
		MigrateIO[sp][juv_id][i][FSMG_id] = jFDF_FSMGi[i];
		MigrateIO[sp][juv_id][i][returnstock_id] = jFDF_ReturnStocki[i];
	}

	sp = FDP_id;
	b = (int)(bm->SP_prms[sp][num_migrate_id]); 
	for(i=0; i<b; i++){
		MigrateIO[sp][adult_id][i][Time_id] = FDP_Migrate_Timei[i];
		MigrateIO[sp][adult_id][i][Return_id] = FDP_Migrate_Returni[i];
		MigrateIO[sp][adult_id][i][Period_id] = FDP_Migrate_Periodi[i];
		MigrateIO[sp][adult_id][i][FSM_id] = FDP_FSMi[i];
		MigrateIO[sp][adult_id][i][FSMG_id] = FDP_FSMGi[i];
		MigrateIO[sp][adult_id][i][returnstock_id] = FDP_ReturnStocki[i];
		MigrateIO[sp][juv_id][i][Time_id] = jFDP_Migrate_Timei[i];
		MigrateIO[sp][juv_id][i][Return_id] = jFDP_Migrate_Returni[i];
		MigrateIO[sp][juv_id][i][Period_id] = jFDP_Migrate_Periodi[i];
		MigrateIO[sp][juv_id][i][FSM_id] = jFDP_FSMi[i];
		MigrateIO[sp][juv_id][i][FSMG_id] = jFDP_FSMGi[i];
		MigrateIO[sp][juv_id][i][returnstock_id] = jFDP_ReturnStocki[i];
	}

	sp = FDM_id;
	b = (int)(bm->SP_prms[sp][num_migrate_id]); 
	for(i=0; i<b; i++){
		MigrateIO[sp][adult_id][i][Time_id] = FDM_Migrate_Timei[i];
		MigrateIO[sp][adult_id][i][Return_id] = FDM_Migrate_Returni[i];
		MigrateIO[sp][adult_id][i][Period_id] = FDM_Migrate_Periodi[i];
		MigrateIO[sp][adult_id][i][FSM_id] = FDM_FSMi[i];
		MigrateIO[sp][adult_id][i][FSMG_id] = FDM_FSMGi[i];
		MigrateIO[sp][adult_id][i][returnstock_id] = FDM_ReturnStocki[i];
		MigrateIO[sp][juv_id][i][Time_id] = jFDM_Migrate_Timei[i];
		MigrateIO[sp][juv_id][i][Return_id] = jFDM_Migrate_Returni[i];
		MigrateIO[sp][juv_id][i][Period_id] = jFDM_Migrate_Periodi[i];
		MigrateIO[sp][juv_id][i][FSM_id] = jFDM_FSMi[i];
		MigrateIO[sp][juv_id][i][FSMG_id] = jFDM_FSMGi[i];
		MigrateIO[sp][juv_id][i][returnstock_id] = jFDM_ReturnStocki[i];
	}

	sp = SHD_id;
	b = (int)(bm->SP_prms[sp][num_migrate_id]); 
	for(i=0; i<b; i++){
		MigrateIO[sp][adult_id][i][Time_id] = SHD_Migrate_Timei[i];
		MigrateIO[sp][adult_id][i][Return_id] = SHD_Migrate_Returni[i];
		MigrateIO[sp][adult_id][i][Period_id] = SHD_Migrate_Periodi[i];
		MigrateIO[sp][adult_id][i][FSM_id] = SHD_FSMi[i];
		MigrateIO[sp][adult_id][i][FSMG_id] = SHD_FSMGi[i];
		MigrateIO[sp][adult_id][i][returnstock_id] = SHD_ReturnStocki[i];
		MigrateIO[sp][juv_id][i][Time_id] = jSHD_Migrate_Timei[i];
		MigrateIO[sp][juv_id][i][Return_id] = jSHD_Migrate_Returni[i];
		MigrateIO[sp][juv_id][i][Period_id] = jSHD_Migrate_Periodi[i];
		MigrateIO[sp][juv_id][i][FSM_id] = jSHD_FSMi[i];
		MigrateIO[sp][juv_id][i][FSMG_id] = jSHD_FSMGi[i];
		MigrateIO[sp][juv_id][i][returnstock_id] = jSHD_ReturnStocki[i];
	}

	sp = SHC_id;
	b = (int)(bm->SP_prms[sp][num_migrate_id]); 
	for(i=0; i<b; i++){
		MigrateIO[sp][adult_id][i][Time_id] = SHC_Migrate_Timei[i];
		MigrateIO[sp][adult_id][i][Return_id] = SHC_Migrate_Returni[i];
		MigrateIO[sp][adult_id][i][Period_id] = SHC_Migrate_Periodi[i];
		MigrateIO[sp][adult_id][i][FSM_id] = SHC_FSMi[i];
		MigrateIO[sp][adult_id][i][FSMG_id] = SHC_FSMGi[i];
		MigrateIO[sp][adult_id][i][returnstock_id] = SHC_ReturnStocki[i];
		MigrateIO[sp][juv_id][i][Time_id] = jSHC_Migrate_Timei[i];
		MigrateIO[sp][juv_id][i][Return_id] = jSHC_Migrate_Returni[i];
		MigrateIO[sp][juv_id][i][Period_id] = jSHC_Migrate_Periodi[i];
		MigrateIO[sp][juv_id][i][FSM_id] = jSHC_FSMi[i];
		MigrateIO[sp][juv_id][i][FSMG_id] = jSHC_FSMGi[i];
		MigrateIO[sp][juv_id][i][returnstock_id] = jSHC_ReturnStocki[i];
	}

	sp = SHP_id;
	b = (int)(bm->SP_prms[sp][num_migrate_id]); 
	for(i=0; i<b; i++){
		MigrateIO[sp][adult_id][i][Time_id] = SHP_Migrate_Timei[i];
		MigrateIO[sp][adult_id][i][Return_id] = SHP_Migrate_Returni[i];
		MigrateIO[sp][adult_id][i][Period_id] = SHP_Migrate_Periodi[i];
		MigrateIO[sp][adult_id][i][FSM_id] = SHP_FSMi[i];
		MigrateIO[sp][adult_id][i][FSMG_id] = SHP_FSMGi[i];
		MigrateIO[sp][adult_id][i][returnstock_id] = SHP_ReturnStocki[i];
		MigrateIO[sp][juv_id][i][Time_id] = jSHP_Migrate_Timei[i];
		MigrateIO[sp][juv_id][i][Return_id] = jSHP_Migrate_Returni[i];
		MigrateIO[sp][juv_id][i][Period_id] = jSHP_Migrate_Periodi[i];
		MigrateIO[sp][juv_id][i][FSM_id] = jSHP_FSMi[i];
		MigrateIO[sp][juv_id][i][FSMG_id] = jSHP_FSMGi[i];
		MigrateIO[sp][juv_id][i][returnstock_id] = jSHP_ReturnStocki[i];
	}

	sp = SHB_id;
	b = (int)(bm->SP_prms[sp][num_migrate_id]); 
	for(i=0; i<b; i++){
		MigrateIO[sp][adult_id][i][Time_id] = SHB_Migrate_Timei[i];
		MigrateIO[sp][adult_id][i][Return_id] = SHB_Migrate_Returni[i];
		MigrateIO[sp][adult_id][i][Period_id] = SHB_Migrate_Periodi[i];
		MigrateIO[sp][adult_id][i][FSM_id] = SHB_FSMi[i];
		MigrateIO[sp][adult_id][i][FSMG_id] = SHB_FSMGi[i];
		MigrateIO[sp][adult_id][i][returnstock_id] = SHB_ReturnStocki[i];
		MigrateIO[sp][juv_id][i][Time_id] = jSHB_Migrate_Timei[i];
		MigrateIO[sp][juv_id][i][Return_id] = jSHB_Migrate_Returni[i];
		MigrateIO[sp][juv_id][i][Period_id] = jSHB_Migrate_Periodi[i];
		MigrateIO[sp][juv_id][i][FSM_id] = jSHB_FSMi[i];
		MigrateIO[sp][juv_id][i][FSMG_id] = jSHB_FSMGi[i];
		MigrateIO[sp][juv_id][i][returnstock_id] = jSHB_ReturnStocki[i];
	}

	sp = SHR_id;
	b = (int)(bm->SP_prms[sp][num_migrate_id]); 
	for(i=0; i<b; i++){
		MigrateIO[sp][adult_id][i][Time_id] = SHR_Migrate_Timei[i];
		MigrateIO[sp][adult_id][i][Return_id] = SHR_Migrate_Returni[i];
		MigrateIO[sp][adult_id][i][Period_id] = SHR_Migrate_Periodi[i];
		MigrateIO[sp][adult_id][i][FSM_id] = SHR_FSMi[i];
		MigrateIO[sp][adult_id][i][FSMG_id] = SHR_FSMGi[i];
		MigrateIO[sp][adult_id][i][returnstock_id] = SHR_ReturnStocki[i];
		MigrateIO[sp][juv_id][i][Time_id] = jSHR_Migrate_Timei[i];
		MigrateIO[sp][juv_id][i][Return_id] = jSHR_Migrate_Returni[i];
		MigrateIO[sp][juv_id][i][Period_id] = jSHR_Migrate_Periodi[i];
		MigrateIO[sp][juv_id][i][FSM_id] = jSHR_FSMi[i];
		MigrateIO[sp][juv_id][i][FSMG_id] = jSHR_FSMGi[i];
		MigrateIO[sp][juv_id][i][returnstock_id] = jSHR_ReturnStocki[i];
	}

	sp = SSK_id;
	b = (int)(bm->SP_prms[sp][num_migrate_id]); 
	for(i=0; i<b; i++){
		MigrateIO[sp][adult_id][i][Time_id] = SSK_Migrate_Timei[i];
		MigrateIO[sp][adult_id][i][Return_id] = SSK_Migrate_Returni[i];
		MigrateIO[sp][adult_id][i][Period_id] = SSK_Migrate_Periodi[i];
		MigrateIO[sp][adult_id][i][FSM_id] = SSK_FSMi[i];
		MigrateIO[sp][adult_id][i][FSMG_id] = SSK_FSMGi[i];
		MigrateIO[sp][adult_id][i][returnstock_id] = SSK_ReturnStocki[i];
		MigrateIO[sp][juv_id][i][Time_id] = jSSK_Migrate_Timei[i];
		MigrateIO[sp][juv_id][i][Return_id] = jSSK_Migrate_Returni[i];
		MigrateIO[sp][juv_id][i][Period_id] = jSSK_Migrate_Periodi[i];
		MigrateIO[sp][juv_id][i][FSM_id] = jSSK_FSMi[i];
		MigrateIO[sp][juv_id][i][FSMG_id] = jSSK_FSMGi[i];
		MigrateIO[sp][juv_id][i][returnstock_id] = jSSK_ReturnStocki[i];
	}

	sp = SB_id;
	b = (int)(bm->SP_prms[sp][num_migrate_id]); 
	for(i=0; i<b; i++){
		MigrateIO[sp][adult_id][i][Time_id] = SB_Migrate_Timei[i];
		MigrateIO[sp][adult_id][i][Return_id] = SB_Migrate_Returni[i];
		MigrateIO[sp][adult_id][i][Period_id] = SB_Migrate_Periodi[i];
		MigrateIO[sp][adult_id][i][FSM_id] = SB_FSMi[i];
		MigrateIO[sp][adult_id][i][FSMG_id] = SB_FSMGi[i];
		MigrateIO[sp][adult_id][i][returnstock_id] = SB_ReturnStocki[i];
		MigrateIO[sp][juv_id][i][Time_id] = jSB_Migrate_Timei[i];
		MigrateIO[sp][juv_id][i][Return_id] = jSB_Migrate_Returni[i];
		MigrateIO[sp][juv_id][i][Period_id] = jSB_Migrate_Periodi[i];
		MigrateIO[sp][juv_id][i][FSM_id] = jSB_FSMi[i];
		MigrateIO[sp][juv_id][i][FSMG_id] = jSB_FSMGi[i];
		MigrateIO[sp][juv_id][i][returnstock_id] = jSB_ReturnStocki[i];
	}

	sp = SP_id;
	b = (int)(bm->SP_prms[sp][num_migrate_id]); 
	for(i=0; i<b; i++){
		MigrateIO[sp][adult_id][i][Time_id] = SP_Migrate_Timei[i];
		MigrateIO[sp][adult_id][i][Return_id] = SP_Migrate_Returni[i];
		MigrateIO[sp][adult_id][i][Period_id] = SP_Migrate_Periodi[i];
		MigrateIO[sp][adult_id][i][FSM_id] = SP_FSMi[i];
		MigrateIO[sp][adult_id][i][FSMG_id] = SP_FSMGi[i];
		MigrateIO[sp][adult_id][i][returnstock_id] = SP_ReturnStocki[i];
		MigrateIO[sp][juv_id][i][Time_id] = jSP_Migrate_Timei[i];
		MigrateIO[sp][juv_id][i][Return_id] = jSP_Migrate_Returni[i];
		MigrateIO[sp][juv_id][i][Period_id] = jSP_Migrate_Periodi[i];
		MigrateIO[sp][juv_id][i][FSM_id] = jSP_FSMi[i];
		MigrateIO[sp][juv_id][i][FSMG_id] = jSP_FSMGi[i];
		MigrateIO[sp][juv_id][i][returnstock_id] = jSP_ReturnStocki[i];
	}

	sp = REP_id;
	b = (int)(bm->SP_prms[sp][num_migrate_id]); 
	for(i=0; i<b; i++){
		MigrateIO[sp][adult_id][i][Time_id] = REP_Migrate_Timei[i];
		MigrateIO[sp][adult_id][i][Return_id] = REP_Migrate_Returni[i];
		MigrateIO[sp][adult_id][i][Period_id] = REP_Migrate_Periodi[i];
		MigrateIO[sp][adult_id][i][FSM_id] = REP_FSMi[i];
		MigrateIO[sp][adult_id][i][FSMG_id] = REP_FSMGi[i];
		MigrateIO[sp][adult_id][i][returnstock_id] = REP_ReturnStocki[i];
		MigrateIO[sp][juv_id][i][Time_id] = jREP_Migrate_Timei[i];
		MigrateIO[sp][juv_id][i][Return_id] = jREP_Migrate_Returni[i];
		MigrateIO[sp][juv_id][i][Period_id] = jREP_Migrate_Periodi[i];
		MigrateIO[sp][juv_id][i][FSM_id] = jREP_FSMi[i];
		MigrateIO[sp][juv_id][i][FSMG_id] = jREP_FSMGi[i];
		MigrateIO[sp][juv_id][i][returnstock_id] = jREP_ReturnStocki[i];
	}

	sp = PIN_id;
	b = (int)(bm->SP_prms[sp][num_migrate_id]); 
	for(i=0; i<b; i++){
		MigrateIO[sp][adult_id][i][Time_id] = PIN_Migrate_Timei[i];
		MigrateIO[sp][adult_id][i][Return_id] = PIN_Migrate_Returni[i];
		MigrateIO[sp][adult_id][i][Period_id] = PIN_Migrate_Periodi[i];
		MigrateIO[sp][adult_id][i][FSM_id] = PIN_FSMi[i];
		MigrateIO[sp][adult_id][i][FSMG_id] = PIN_FSMGi[i];
		MigrateIO[sp][adult_id][i][returnstock_id] = PIN_ReturnStocki[i];
		MigrateIO[sp][juv_id][i][Time_id] = jPIN_Migrate_Timei[i];
		MigrateIO[sp][juv_id][i][Return_id] = jPIN_Migrate_Returni[i];
		MigrateIO[sp][juv_id][i][Period_id] = jPIN_Migrate_Periodi[i];
		MigrateIO[sp][juv_id][i][FSM_id] = jPIN_FSMi[i];
		MigrateIO[sp][juv_id][i][FSMG_id] = jPIN_FSMGi[i];
		MigrateIO[sp][juv_id][i][returnstock_id] = jPIN_ReturnStocki[i];
	}

	sp = WDG_id;
	b = (int)(bm->SP_prms[sp][num_migrate_id]); 
	for(i=0; i<b; i++){
		MigrateIO[sp][adult_id][i][Time_id] = WDG_Migrate_Timei[i];
		MigrateIO[sp][adult_id][i][Return_id] = WDG_Migrate_Returni[i];
		MigrateIO[sp][adult_id][i][Period_id] = WDG_Migrate_Periodi[i];
		MigrateIO[sp][adult_id][i][FSM_id] = WDG_FSMi[i];
		MigrateIO[sp][adult_id][i][FSMG_id] = WDG_FSMGi[i];
		MigrateIO[sp][adult_id][i][returnstock_id] = WDG_ReturnStocki[i];
		MigrateIO[sp][juv_id][i][Time_id] = jWDG_Migrate_Timei[i];
		MigrateIO[sp][juv_id][i][Return_id] = jWDG_Migrate_Returni[i];
		MigrateIO[sp][juv_id][i][Period_id] = jWDG_Migrate_Periodi[i];
		MigrateIO[sp][juv_id][i][FSM_id] = jWDG_FSMi[i];
		MigrateIO[sp][juv_id][i][FSMG_id] = jWDG_FSMGi[i];
		MigrateIO[sp][juv_id][i][returnstock_id] = jWDG_ReturnStocki[i];
	}

	sp = WHB_id;
	b = (int)(bm->SP_prms[sp][num_migrate_id]); 
	for(i=0; i<b; i++){
		MigrateIO[sp][adult_id][i][Time_id] = WHB_Migrate_Timei[i];
		MigrateIO[sp][adult_id][i][Return_id] = WHB_Migrate_Returni[i];
		MigrateIO[sp][adult_id][i][Period_id] = WHB_Migrate_Periodi[i];
		MigrateIO[sp][adult_id][i][FSM_id] = WHB_FSMi[i];
		MigrateIO[sp][adult_id][i][FSMG_id] = WHB_FSMGi[i];
		MigrateIO[sp][adult_id][i][returnstock_id] = WHB_ReturnStocki[i];
		MigrateIO[sp][juv_id][i][Time_id] = jWHB_Migrate_Timei[i];
		MigrateIO[sp][juv_id][i][Return_id] = jWHB_Migrate_Returni[i];
		MigrateIO[sp][juv_id][i][Period_id] = jWHB_Migrate_Periodi[i];
		MigrateIO[sp][juv_id][i][FSM_id] = jWHB_FSMi[i];
		MigrateIO[sp][juv_id][i][FSMG_id] = jWHB_FSMGi[i];
		MigrateIO[sp][juv_id][i][returnstock_id] = jWHB_ReturnStocki[i];
	}

	sp = WHT_id;
	b = (int)(bm->SP_prms[sp][num_migrate_id]); 
	for(i=0; i<b; i++){
		MigrateIO[sp][adult_id][i][Time_id] = WHT_Migrate_Timei[i];
		MigrateIO[sp][adult_id][i][Return_id] = WHT_Migrate_Returni[i];
		MigrateIO[sp][adult_id][i][Period_id] = WHT_Migrate_Periodi[i];
		MigrateIO[sp][adult_id][i][FSM_id] = WHT_FSMi[i];
		MigrateIO[sp][adult_id][i][FSMG_id] = WHT_FSMGi[i];
		MigrateIO[sp][adult_id][i][returnstock_id] = WHT_ReturnStocki[i];
		MigrateIO[sp][juv_id][i][Time_id] = jWHT_Migrate_Timei[i];
		MigrateIO[sp][juv_id][i][Return_id] = jWHT_Migrate_Returni[i];
		MigrateIO[sp][juv_id][i][Period_id] = jWHT_Migrate_Periodi[i];
		MigrateIO[sp][juv_id][i][FSM_id] = jWHT_FSMi[i];
		MigrateIO[sp][juv_id][i][FSMG_id] = jWHT_FSMGi[i];
		MigrateIO[sp][juv_id][i][returnstock_id] = jWHT_ReturnStocki[i];
	}
	
	sp = WHS_id;
	b = (int)(bm->SP_prms[sp][num_migrate_id]); 
	for(i=0; i<b; i++){
		MigrateIO[sp][adult_id][i][Time_id] = WHS_Migrate_Timei[i];
		MigrateIO[sp][adult_id][i][Return_id] = WHS_Migrate_Returni[i];
		MigrateIO[sp][adult_id][i][Period_id] = WHS_Migrate_Periodi[i];
		MigrateIO[sp][adult_id][i][FSM_id] = WHS_FSMi[i];
		MigrateIO[sp][adult_id][i][FSMG_id] = WHS_FSMGi[i];
		MigrateIO[sp][adult_id][i][returnstock_id] = WHS_ReturnStocki[i];
		MigrateIO[sp][juv_id][i][Time_id] = jWHS_Migrate_Timei[i];
		MigrateIO[sp][juv_id][i][Return_id] = jWHS_Migrate_Returni[i];
		MigrateIO[sp][juv_id][i][Period_id] = jWHS_Migrate_Periodi[i];
		MigrateIO[sp][juv_id][i][FSM_id] = jWHS_FSMi[i];
		MigrateIO[sp][juv_id][i][FSMG_id] = jWHS_FSMGi[i];
		MigrateIO[sp][juv_id][i][returnstock_id] = jWHS_ReturnStocki[i];
	}
	
	b = (int)(bm->SP_prms[CEPguild_id][num_migrate_id]); 
	for(i=0; i<b; i++){
		MigrateIO[CEPmigrate_id][adult_id][i][Time_id] = CEP_Migrate_Timei[i];
		MigrateIO[CEPmigrate_id][adult_id][i][Return_id] = CEP_Migrate_Returni[i];
		MigrateIO[CEPmigrate_id][adult_id][i][Period_id] = CEP_Migrate_Periodi[i];
		MigrateIO[CEPmigrate_id][adult_id][i][FSM_id] = CEP_FSMi[i];
		MigrateIO[CEPmigrate_id][adult_id][i][FSMG_id] = CEP_FSMGi[i];
		MigrateIO[CEPmigrate_id][juv_id][i][Time_id] = jCEP_Migrate_Timei[i];
		MigrateIO[CEPmigrate_id][juv_id][i][Return_id] = jCEP_Migrate_Returni[i];
		MigrateIO[CEPmigrate_id][juv_id][i][Period_id] = jCEP_Migrate_Periodi[i];
		MigrateIO[CEPmigrate_id][juv_id][i][FSM_id] = jCEP_FSMi[i];
		MigrateIO[CEPmigrate_id][juv_id][i][FSMG_id] = jCEP_FSMGi[i];
	}

	b = (int)(bm->SP_prms[PWNguild_id][num_migrate_id]); 
	for(i=0; i<b; i++){
		MigrateIO[PWNmigrate_id][adult_id][i][Time_id] = PWN_Migrate_Timei[i];
		MigrateIO[PWNmigrate_id][adult_id][i][Return_id] = PWN_Migrate_Returni[i];
		MigrateIO[PWNmigrate_id][adult_id][i][Period_id] = PWN_Migrate_Periodi[i];
		MigrateIO[PWNmigrate_id][adult_id][i][FSM_id] = PWN_FSMi[i];
		MigrateIO[PWNmigrate_id][adult_id][i][FSMG_id] = PWN_FSMGi[i];
		MigrateIO[PWNmigrate_id][juv_id][i][Time_id] = jPWN_Migrate_Timei[i];
		MigrateIO[PWNmigrate_id][juv_id][i][Return_id] = jPWN_Migrate_Returni[i];
		MigrateIO[PWNmigrate_id][juv_id][i][Period_id] = jPWN_Migrate_Periodi[i];
		MigrateIO[PWNmigrate_id][juv_id][i][FSM_id] = jPWN_FSMi[i];
		MigrateIO[PWNmigrate_id][juv_id][i][FSMG_id] = jPWN_FSMGi[i];
	}

	for(b=0; b<bm->wcnz; b++) {
		/* Vertical distribution for vertebrates */
		distribVERT_VERTICAL[1][b][0][FPL_id] = VERTday_FPL1i[b];
		distribVERT_VERTICAL[1][b][1][FPL_id] = VERTday_FPL2i[b];
		distribVERT_VERTICAL[0][b][0][FPL_id] = VERTnight_FPL1i[b];
		distribVERT_VERTICAL[0][b][1][FPL_id] = VERTnight_FPL2i[b];
		distribVERT_VERTICAL[1][b][0][FPS_id] = VERTday_FPS1i[b];
		distribVERT_VERTICAL[1][b][1][FPS_id] = VERTday_FPS2i[b];
		distribVERT_VERTICAL[0][b][0][FPS_id] = VERTnight_FPS1i[b];
		distribVERT_VERTICAL[0][b][1][FPS_id] = VERTnight_FPS2i[b];
		distribVERT_VERTICAL[1][b][0][FPO_id] = VERTday_FPO1i[b];
		distribVERT_VERTICAL[1][b][1][FPO_id] = VERTday_FPO2i[b];
		distribVERT_VERTICAL[0][b][0][FPO_id] = VERTnight_FPO1i[b];
		distribVERT_VERTICAL[0][b][1][FPO_id] = VERTnight_FPO2i[b];
		distribVERT_VERTICAL[1][b][0][FVD_id] = VERTday_FVD1i[b];
		distribVERT_VERTICAL[1][b][1][FVD_id] = VERTday_FVD2i[b];
		distribVERT_VERTICAL[0][b][0][FVD_id] = VERTnight_FVD1i[b];
		distribVERT_VERTICAL[0][b][1][FVD_id] = VERTnight_FVD2i[b];
		distribVERT_VERTICAL[1][b][0][FVV_id] = VERTday_FVV1i[b];
		distribVERT_VERTICAL[1][b][1][FVV_id] = VERTday_FVV2i[b];
		distribVERT_VERTICAL[0][b][0][FVV_id] = VERTnight_FVV1i[b];
		distribVERT_VERTICAL[0][b][1][FVV_id] = VERTnight_FVV2i[b];
		distribVERT_VERTICAL[1][b][0][FVS_id] = VERTday_FVS1i[b];
		distribVERT_VERTICAL[1][b][1][FVS_id] = VERTday_FVS2i[b];
		distribVERT_VERTICAL[0][b][0][FVS_id] = VERTnight_FVS1i[b];
		distribVERT_VERTICAL[0][b][1][FVS_id] = VERTnight_FVS2i[b];
		distribVERT_VERTICAL[1][b][0][FVT_id] = VERTday_FVT1i[b];
		distribVERT_VERTICAL[1][b][1][FVT_id] = VERTday_FVT2i[b];
		distribVERT_VERTICAL[0][b][0][FVT_id] = VERTnight_FVT1i[b];
		distribVERT_VERTICAL[0][b][1][FVT_id] = VERTnight_FVT2i[b];
		distribVERT_VERTICAL[1][b][0][FVO_id] = VERTday_FVO1i[b];
		distribVERT_VERTICAL[1][b][1][FVO_id] = VERTday_FVO2i[b];
		distribVERT_VERTICAL[0][b][0][FVO_id] = VERTnight_FVO1i[b];
		distribVERT_VERTICAL[0][b][1][FVO_id] = VERTnight_FVO2i[b];
		distribVERT_VERTICAL[1][b][0][FVB_id] = VERTday_FVB1i[b];
		distribVERT_VERTICAL[1][b][1][FVB_id] = VERTday_FVB2i[b];
		distribVERT_VERTICAL[0][b][0][FVB_id] = VERTnight_FVB1i[b];
		distribVERT_VERTICAL[0][b][1][FVB_id] = VERTnight_FVB2i[b];
		distribVERT_VERTICAL[1][b][0][FMM_id] = VERTday_FMM1i[b];
		distribVERT_VERTICAL[1][b][1][FMM_id] = VERTday_FMM2i[b];
		distribVERT_VERTICAL[0][b][0][FMM_id] = VERTnight_FMM1i[b];
		distribVERT_VERTICAL[0][b][1][FMM_id] = VERTnight_FMM2i[b];
		distribVERT_VERTICAL[1][b][0][FMN_id] = VERTday_FMN1i[b];
		distribVERT_VERTICAL[1][b][1][FMN_id] = VERTday_FMN2i[b];
		distribVERT_VERTICAL[0][b][0][FMN_id] = VERTnight_FMN1i[b];
		distribVERT_VERTICAL[0][b][1][FMN_id] = VERTnight_FMN2i[b];
		distribVERT_VERTICAL[1][b][0][FBP_id] = VERTday_FBP1i[b];
		distribVERT_VERTICAL[1][b][1][FBP_id] = VERTday_FBP2i[b];
		distribVERT_VERTICAL[0][b][0][FBP_id] = VERTnight_FBP1i[b];
		distribVERT_VERTICAL[0][b][1][FBP_id] = VERTnight_FBP2i[b];
		distribVERT_VERTICAL[1][b][0][FDD_id] = VERTday_FDD1i[b];
		distribVERT_VERTICAL[1][b][1][FDD_id] = VERTday_FDD2i[b];
		distribVERT_VERTICAL[0][b][0][FDD_id] = VERTnight_FDD1i[b];
		distribVERT_VERTICAL[0][b][1][FDD_id] = VERTnight_FDD2i[b];
		distribVERT_VERTICAL[1][b][0][FDS_id] = VERTday_FDS1i[b];
		distribVERT_VERTICAL[1][b][1][FDS_id] = VERTday_FDS2i[b];
		distribVERT_VERTICAL[0][b][0][FDS_id] = VERTnight_FDS1i[b];
		distribVERT_VERTICAL[0][b][1][FDS_id] = VERTnight_FDS2i[b];
		distribVERT_VERTICAL[1][b][0][FDB_id] = VERTday_FDB1i[b];
		distribVERT_VERTICAL[1][b][1][FDB_id] = VERTday_FDB2i[b];
		distribVERT_VERTICAL[0][b][0][FDB_id] = VERTnight_FDB1i[b];
		distribVERT_VERTICAL[0][b][1][FDB_id] = VERTnight_FDB2i[b];
		distribVERT_VERTICAL[1][b][0][FDC_id] = VERTday_FDC1i[b];
		distribVERT_VERTICAL[1][b][1][FDC_id] = VERTday_FDC2i[b];
		distribVERT_VERTICAL[0][b][0][FDC_id] = VERTnight_FDC1i[b];
		distribVERT_VERTICAL[0][b][1][FDC_id] = VERTnight_FDC2i[b];
		distribVERT_VERTICAL[1][b][0][FDO_id] = VERTday_FDO1i[b];
		distribVERT_VERTICAL[1][b][1][FDO_id] = VERTday_FDO2i[b];
		distribVERT_VERTICAL[0][b][0][FDO_id] = VERTnight_FDO1i[b];
		distribVERT_VERTICAL[0][b][1][FDO_id] = VERTnight_FDO2i[b];
		distribVERT_VERTICAL[1][b][0][FDE_id] = VERTday_FDE1i[b];
		distribVERT_VERTICAL[1][b][1][FDE_id] = VERTday_FDE2i[b];
		distribVERT_VERTICAL[0][b][0][FDE_id] = VERTnight_FDE1i[b];
		distribVERT_VERTICAL[0][b][1][FDE_id] = VERTnight_FDE2i[b];
		distribVERT_VERTICAL[1][b][0][FDF_id] = VERTday_FDF1i[b];
		distribVERT_VERTICAL[1][b][1][FDF_id] = VERTday_FDF2i[b];
		distribVERT_VERTICAL[0][b][0][FDF_id] = VERTnight_FDF1i[b];
		distribVERT_VERTICAL[0][b][1][FDF_id] = VERTnight_FDF2i[b];
		distribVERT_VERTICAL[1][b][0][FDP_id] = VERTday_FDP1i[b];
		distribVERT_VERTICAL[1][b][1][FDP_id] = VERTday_FDP2i[b];
		distribVERT_VERTICAL[0][b][0][FDP_id] = VERTnight_FDP1i[b];
		distribVERT_VERTICAL[0][b][1][FDP_id] = VERTnight_FDP2i[b];
		distribVERT_VERTICAL[1][b][0][FDM_id] = VERTday_FDM1i[b];
		distribVERT_VERTICAL[1][b][1][FDM_id] = VERTday_FDM2i[b];
		distribVERT_VERTICAL[0][b][0][FDM_id] = VERTnight_FDM1i[b];
		distribVERT_VERTICAL[0][b][1][FDM_id] = VERTnight_FDM2i[b];
		distribVERT_VERTICAL[1][b][0][SHB_id] = VERTday_SHB1i[b];
		distribVERT_VERTICAL[1][b][1][SHB_id] = VERTday_SHB2i[b];
		distribVERT_VERTICAL[0][b][0][SHB_id] = VERTnight_SHB1i[b];
		distribVERT_VERTICAL[0][b][1][SHB_id] = VERTnight_SHB2i[b];
		distribVERT_VERTICAL[1][b][0][SHD_id] = VERTday_SHD1i[b];
		distribVERT_VERTICAL[1][b][1][SHD_id] = VERTday_SHD2i[b];
		distribVERT_VERTICAL[0][b][0][SHD_id] = VERTnight_SHD1i[b];
		distribVERT_VERTICAL[0][b][1][SHD_id] = VERTnight_SHD2i[b];
		distribVERT_VERTICAL[1][b][0][SHC_id] = VERTday_SHC1i[b];
		distribVERT_VERTICAL[1][b][1][SHC_id] = VERTday_SHC2i[b];
		distribVERT_VERTICAL[0][b][0][SHC_id] = VERTnight_SHC1i[b];
		distribVERT_VERTICAL[0][b][1][SHC_id] = VERTnight_SHC2i[b];
		distribVERT_VERTICAL[1][b][0][SHP_id] = VERTday_SHP1i[b];
		distribVERT_VERTICAL[1][b][1][SHP_id] = VERTday_SHP2i[b];
		distribVERT_VERTICAL[0][b][0][SHP_id] = VERTnight_SHP1i[b];
		distribVERT_VERTICAL[0][b][1][SHP_id] = VERTnight_SHP2i[b];
		distribVERT_VERTICAL[1][b][0][SHR_id] = VERTday_SHR1i[b];
		distribVERT_VERTICAL[1][b][1][SHR_id] = VERTday_SHR2i[b];
		distribVERT_VERTICAL[0][b][0][SHR_id] = VERTnight_SHR1i[b];
		distribVERT_VERTICAL[0][b][1][SHR_id] = VERTnight_SHR2i[b];
		distribVERT_VERTICAL[1][b][0][SSK_id] = VERTday_SSK1i[b];
		distribVERT_VERTICAL[1][b][1][SSK_id] = VERTday_SSK2i[b];
		distribVERT_VERTICAL[0][b][0][SSK_id] = VERTnight_SSK1i[b];
		distribVERT_VERTICAL[0][b][1][SSK_id] = VERTnight_SSK2i[b];
		distribVERT_VERTICAL[1][b][0][SB_id] = VERTday_SBi[b];
		distribVERT_VERTICAL[1][b][1][SB_id] = VERTday_SBi[b];
		distribVERT_VERTICAL[0][b][0][SB_id] = VERTnight_SBi[b];
		distribVERT_VERTICAL[0][b][1][SB_id] = VERTnight_SBi[b];
		distribVERT_VERTICAL[1][b][0][SP_id] = VERTday_SPi[b];
		distribVERT_VERTICAL[1][b][1][SP_id] = VERTday_SPi[b];
		distribVERT_VERTICAL[0][b][0][SP_id] = VERTnight_SPi[b];
		distribVERT_VERTICAL[0][b][1][SP_id] = VERTnight_SPi[b];
		distribVERT_VERTICAL[1][b][0][REP_id] = VERTday_REP1i[b];
		distribVERT_VERTICAL[1][b][1][REP_id] = VERTday_REP2i[b];
		distribVERT_VERTICAL[0][b][0][REP_id] = VERTnight_REP1i[b];
		distribVERT_VERTICAL[0][b][1][REP_id] = VERTnight_REP2i[b];		
		distribVERT_VERTICAL[1][b][0][PIN_id] = VERTday_PIN1i[b];
		distribVERT_VERTICAL[1][b][1][PIN_id] = VERTday_PIN2i[b];
		distribVERT_VERTICAL[0][b][0][PIN_id] = VERTnight_PIN1i[b];
		distribVERT_VERTICAL[0][b][1][PIN_id] = VERTnight_PIN2i[b];		
		distribVERT_VERTICAL[1][b][0][WDG_id] = VERTday_WDG1i[b];
		distribVERT_VERTICAL[1][b][1][WDG_id] = VERTday_WDG2i[b];
		distribVERT_VERTICAL[0][b][0][WDG_id] = VERTnight_WDG1i[b];
		distribVERT_VERTICAL[0][b][1][WDG_id] = VERTnight_WDG2i[b];		
		distribVERT_VERTICAL[1][b][0][WHB_id] = VERTday_WHB1i[b];
		distribVERT_VERTICAL[1][b][1][WHB_id] = VERTday_WHB2i[b];
		distribVERT_VERTICAL[0][b][0][WHB_id] = VERTnight_WHB1i[b];
		distribVERT_VERTICAL[0][b][1][WHB_id] = VERTnight_WHB2i[b];
		distribVERT_VERTICAL[1][b][0][WHT_id] = VERTday_WHT1i[b];
		distribVERT_VERTICAL[1][b][1][WHT_id] = VERTday_WHT2i[b];
		distribVERT_VERTICAL[0][b][0][WHT_id] = VERTnight_WHT1i[b];
		distribVERT_VERTICAL[0][b][1][WHT_id] = VERTnight_WHT2i[b];
		distribVERT_VERTICAL[1][b][0][WHS_id] = VERTday_WHS1i[b];
		distribVERT_VERTICAL[1][b][1][WHS_id] = VERTday_WHS2i[b];
		distribVERT_VERTICAL[0][b][0][WHS_id] = VERTnight_WHS1i[b];
		distribVERT_VERTICAL[0][b][1][WHS_id] = VERTnight_WHS2i[b];

		/* Vertical distributions for invertebrates */
		distribINVERT_VERTICAL[1][b][jCEPmove_id] = VERTday_CEPi[b];
		distribINVERT_VERTICAL[0][b][jCEPmove_id] = VERTnight_CEPi[b];
		distribINVERT_VERTICAL[1][b][aCEPmove_id] = VERTday_CEPi[b];
		distribINVERT_VERTICAL[0][b][aCEPmove_id] = VERTnight_CEPi[b];
		distribINVERT_VERTICAL[1][b][jPWNmove_id] = VERTday_PWNi[b];
		distribINVERT_VERTICAL[0][b][jPWNmove_id] = VERTnight_PWNi[b];
		distribINVERT_VERTICAL[1][b][aPWNmove_id] = VERTday_PWNi[b];
		distribINVERT_VERTICAL[0][b][aPWNmove_id] = VERTnight_PWNi[b];
		distribINVERT_VERTICAL[1][b][ZGmove_id] = VERTday_ZGi[b];
		distribINVERT_VERTICAL[0][b][ZGmove_id] = VERTnight_ZGi[b];
		distribINVERT_VERTICAL[1][b][ZLmove_id] = VERTday_ZLi[b];
		distribINVERT_VERTICAL[0][b][ZLmove_id] = VERTnight_ZLi[b];
		distribINVERT_VERTICAL[1][b][ZMmove_id] = VERTday_ZMi[b];
		distribINVERT_VERTICAL[0][b][ZMmove_id] = VERTnight_ZMi[b];
		distribINVERT_VERTICAL[1][b][ZSmove_id] = VERTday_ZSi[b];
		distribINVERT_VERTICAL[0][b][ZSmove_id] = VERTnight_ZSi[b];

		/* Populate recruitment vertical distribution array */
		recruit_vdistrib[b][FPL_id] = FPL_recruit_vdistribi[b];
		recruit_vdistrib[b][FPS_id] = FPS_recruit_vdistribi[b];
		recruit_vdistrib[b][FPO_id] = FPO_recruit_vdistribi[b];
		recruit_vdistrib[b][FVD_id] = FVD_recruit_vdistribi[b];
		recruit_vdistrib[b][FVV_id] = FVV_recruit_vdistribi[b];
		recruit_vdistrib[b][FVS_id] = FVS_recruit_vdistribi[b];
		recruit_vdistrib[b][FVT_id] = FVT_recruit_vdistribi[b];
		recruit_vdistrib[b][FVO_id] = FVO_recruit_vdistribi[b];
		recruit_vdistrib[b][FVB_id] = FVB_recruit_vdistribi[b];
		recruit_vdistrib[b][FMM_id] = FMM_recruit_vdistribi[b];
		recruit_vdistrib[b][FMN_id] = FMN_recruit_vdistribi[b];
		recruit_vdistrib[b][FBP_id] = FBP_recruit_vdistribi[b];
		recruit_vdistrib[b][FDD_id] = FDD_recruit_vdistribi[b];
		recruit_vdistrib[b][FDS_id] = FDS_recruit_vdistribi[b];
		recruit_vdistrib[b][FDB_id] = FDB_recruit_vdistribi[b];
		recruit_vdistrib[b][FDC_id] = FDC_recruit_vdistribi[b];
		recruit_vdistrib[b][FDO_id] = FDO_recruit_vdistribi[b];
		recruit_vdistrib[b][FDF_id] = FDF_recruit_vdistribi[b];
		recruit_vdistrib[b][FDE_id] = FDE_recruit_vdistribi[b];
		recruit_vdistrib[b][FDP_id] = FDP_recruit_vdistribi[b];
		recruit_vdistrib[b][FDM_id] = FDM_recruit_vdistribi[b];
		recruit_vdistrib[b][SHD_id] = SHD_recruit_vdistribi[b];
		recruit_vdistrib[b][SHC_id] = SHC_recruit_vdistribi[b];
		recruit_vdistrib[b][SHP_id] = SHP_recruit_vdistribi[b];
		recruit_vdistrib[b][SHB_id] = SHB_recruit_vdistribi[b];
		recruit_vdistrib[b][SHR_id] = SHR_recruit_vdistribi[b];
		recruit_vdistrib[b][SSK_id] = SSK_recruit_vdistribi[b];
		recruit_vdistrib[b][SB_id] = SB_recruit_vdistribi[b];
		recruit_vdistrib[b][SP_id] = SP_recruit_vdistribi[b];
		recruit_vdistrib[b][REP_id] = REP_recruit_vdistribi[b];
		recruit_vdistrib[b][PIN_id] = PIN_recruit_vdistribi[b];
		recruit_vdistrib[b][WDG_id] = WDG_recruit_vdistribi[b];
		recruit_vdistrib[b][WHB_id] = WHB_recruit_vdistribi[b];
		recruit_vdistrib[b][WHT_id] = WHT_recruit_vdistribi[b];
		recruit_vdistrib[b][WHS_id] = WHS_recruit_vdistribi[b];
	} 
	
	/* Habitat parameters */
	for(i=0; i<bm->K_num_cover_types; i++){

		bm->HABITATlike[FPS_id][0][i] = (int)(juv_habitat_FPSi[i]);
		bm->HABITATlike[FPL_id][0][i] = (int)(juv_habitat_FPLi[i]);
		bm->HABITATlike[FPO_id][0][i] = (int)(juv_habitat_FPOi[i]);
		bm->HABITATlike[FVD_id][0][i] = (int)(juv_habitat_FVDi[i]);
		bm->HABITATlike[FVV_id][0][i] = (int)(juv_habitat_FVVi[i]);
		bm->HABITATlike[FVS_id][0][i] = (int)(juv_habitat_FVSi[i]);
		bm->HABITATlike[FVT_id][0][i] = (int)(juv_habitat_FVTi[i]);
		bm->HABITATlike[FVO_id][0][i] = (int)(juv_habitat_FVOi[i]);
		bm->HABITATlike[FVB_id][0][i] = (int)(juv_habitat_FVBi[i]);
		bm->HABITATlike[FMM_id][0][i] = (int)(juv_habitat_FMMi[i]);
		bm->HABITATlike[FMN_id][0][i] = (int)(juv_habitat_FMNi[i]);
		bm->HABITATlike[FBP_id][0][i] = (int)(juv_habitat_FBPi[i]);
		bm->HABITATlike[FDD_id][0][i] = (int)(juv_habitat_FDDi[i]);
		bm->HABITATlike[FDS_id][0][i] = (int)(juv_habitat_FDSi[i]);
		bm->HABITATlike[FDB_id][0][i] = (int)(juv_habitat_FDBi[i]);
		bm->HABITATlike[FDC_id][0][i] = (int)(juv_habitat_FDCi[i]);
		bm->HABITATlike[FDO_id][0][i] = (int)(juv_habitat_FDOi[i]);
		bm->HABITATlike[FDE_id][0][i] = (int)(juv_habitat_FDEi[i]);
		bm->HABITATlike[FDF_id][0][i] = (int)(juv_habitat_FDFi[i]);
		bm->HABITATlike[FDM_id][0][i] = (int)(juv_habitat_FDMi[i]);
		bm->HABITATlike[FDP_id][0][i] = (int)(juv_habitat_FDPi[i]);
		bm->HABITATlike[SHD_id][0][i] = (int)(juv_habitat_SHDi[i]);
		bm->HABITATlike[SHC_id][0][i] = (int)(juv_habitat_SHCi[i]);
		bm->HABITATlike[SHP_id][0][i] = (int)(juv_habitat_SHPi[i]);
		bm->HABITATlike[SHB_id][0][i] = (int)(juv_habitat_SHBi[i]);
		bm->HABITATlike[SHR_id][0][i] = (int)(juv_habitat_SHRi[i]);
		bm->HABITATlike[SSK_id][0][i] = (int)(juv_habitat_SSKi[i]);
		bm->HABITATlike[SB_id][0][i] = (int)(juv_habitat_SBi[i]);
		bm->HABITATlike[SP_id][0][i] = (int)(juv_habitat_SPi[i]);
		bm->HABITATlike[REP_id][0][i] = (int)(juv_habitat_REPi[i]);
		bm->HABITATlike[PIN_id][0][i] = (int)(juv_habitat_PINi[i]);
		bm->HABITATlike[WDG_id][0][i] = (int)(juv_habitat_WDGi[i]);
		bm->HABITATlike[WHB_id][0][i] = (int)(juv_habitat_WHBi[i]);
		bm->HABITATlike[WHT_id][0][i] = (int)(juv_habitat_WHTi[i]);
		bm->HABITATlike[WHS_id][0][i] = (int)(juv_habitat_WHSi[i]);
			
		bm->HABITATlike[FPS_id][1][i] = (int)(ad_habitat_FPSi[i]);
		bm->HABITATlike[FPL_id][1][i] = (int)(ad_habitat_FPLi[i]);
		bm->HABITATlike[FPO_id][1][i] = (int)(ad_habitat_FPOi[i]);
		bm->HABITATlike[FVD_id][1][i] = (int)(ad_habitat_FVDi[i]);
		bm->HABITATlike[FVV_id][1][i] = (int)(ad_habitat_FVVi[i]);
		bm->HABITATlike[FVS_id][1][i] = (int)(ad_habitat_FVSi[i]);
		bm->HABITATlike[FVT_id][1][i] = (int)(ad_habitat_FVTi[i]);
		bm->HABITATlike[FVO_id][1][i] = (int)(ad_habitat_FVOi[i]);
		bm->HABITATlike[FVB_id][1][i] = (int)(ad_habitat_FVBi[i]);
		bm->HABITATlike[FMM_id][1][i] = (int)(ad_habitat_FMMi[i]);
		bm->HABITATlike[FMN_id][1][i] = (int)(ad_habitat_FMNi[i]);
		bm->HABITATlike[FBP_id][1][i] = (int)(ad_habitat_FBPi[i]);
		bm->HABITATlike[FDD_id][1][i] = (int)(ad_habitat_FDDi[i]);
		bm->HABITATlike[FDS_id][1][i] = (int)(ad_habitat_FDSi[i]);
		bm->HABITATlike[FDB_id][1][i] = (int)(ad_habitat_FDBi[i]);
		bm->HABITATlike[FDC_id][1][i] = (int)(ad_habitat_FDCi[i]);
		bm->HABITATlike[FDO_id][1][i] = (int)(ad_habitat_FDOi[i]);
		bm->HABITATlike[FDE_id][1][i] = (int)(ad_habitat_FDEi[i]);
		bm->HABITATlike[FDF_id][1][i] = (int)(ad_habitat_FDFi[i]);
		bm->HABITATlike[FDP_id][1][i] = (int)(ad_habitat_FDPi[i]);
		bm->HABITATlike[FDM_id][1][i] = (int)(ad_habitat_FDMi[i]);
		bm->HABITATlike[SHD_id][1][i] = (int)(ad_habitat_SHDi[i]);
		bm->HABITATlike[SHC_id][1][i] = (int)(ad_habitat_SHCi[i]);
		bm->HABITATlike[SHP_id][1][i] = (int)(ad_habitat_SHPi[i]);
		bm->HABITATlike[SHB_id][1][i] = (int)(ad_habitat_SHBi[i]);
		bm->HABITATlike[SHR_id][1][i] = (int)(ad_habitat_SHRi[i]);
		bm->HABITATlike[SSK_id][1][i] = (int)(ad_habitat_SSKi[i]);
		bm->HABITATlike[SB_id][1][i] = (int)(ad_habitat_SBi[i]);
		bm->HABITATlike[SP_id][1][i] = (int)(ad_habitat_SPi[i]);
		bm->HABITATlike[REP_id][1][i] = (int)(ad_habitat_REPi[i]);
		bm->HABITATlike[PIN_id][1][i] = (int)(ad_habitat_PINi[i]);
		bm->HABITATlike[WDG_id][1][i] = (int)(ad_habitat_WDGi[i]);
		bm->HABITATlike[WHB_id][1][i] = (int)(ad_habitat_WHBi[i]);
		bm->HABITATlike[WHT_id][1][i] = (int)(ad_habitat_WHTi[i]);		
		bm->HABITATlike[WHS_id][1][i] = (int)(ad_habitat_WHSi[i]);		

		bm->HABITATlike[CEPguild_id][0][i] = (int)(juv_habitat_CEPi[i]);
		bm->HABITATlike[CEPguild_id][1][i] = (int)(ad_habitat_CEPi[i]);
	
		bm->HABITATlike[PWNguild_id][0][i] = (int)(juv_habitat_PWNi[i]);
		bm->HABITATlike[PWNguild_id][1][i] = (int)(ad_habitat_PWNi[i]);

		for(b=0; b<2; b++){
			bm->HABITATlike[BFSguild_id][b][i] = (int)(habitat_BFSi[i]);
			bm->HABITATlike[BFFguild_id][b][i] = (int)(habitat_BFFi[i]);
			bm->HABITATlike[BFDguild_id][b][i] = (int)(habitat_BFDi[i]);
			bm->HABITATlike[BGguild_id][b][i] = (int)(habitat_BGi[i]);
			bm->HABITATlike[BMSguild_id][b][i] = (int)(habitat_BMSi[i]);
			bm->HABITATlike[BMLguild_id][b][i] = (int)(habitat_BMLi[i]);
			bm->HABITATlike[BMDguild_id][b][i] = (int)(habitat_BMDi[i]);
			bm->HABITATlike[ZGguild_id][b][i] = (int)(habitat_ZGi[i]);
			bm->HABITATlike[ZLguild_id][b][i] = (int)(habitat_ZLi[i]);
			bm->HABITATlike[BCguild_id][b][i] = (int)(habitat_BCi[i]);
			bm->HABITATlike[BDguild_id][b][i] = (int)(habitat_BDi[i]);
			bm->HABITATlike[MAguild_id][b][i] = (int)(habitat_MAi[i]);
			bm->HABITATlike[SGguild_id][b][i] = (int)(habitat_SGi[i]);
		}

	}

	/* For cephalopods and squids copy parameter sets to both entries for those parameters
	assumed to be identical regardless of age or group splits */
	for(i=0; i<tot_prms; i++){
		/* Skip flags */
		if((i == flag_id) || (i == num_migrate_id) || (i == flagactive_id)) continue;  

		/* Skip mortality parameters as read in directly seperately */
		if((i == mQ_T15_id) || (i == mL_T15_id)) continue;  

		bm->SP_prms[jCEPguild_id][i] = bm->SP_prms[CEPguild_id][i];
		bm->SP_prms[jPWNguild_id][i] = bm->SP_prms[PWNguild_id][i];
	}

	for(b=0; b<bm->K_num_cohorts; b++) {
		/* Population info for those groups outside the model domain when the
		run begins and that migrate in during the first year */
		KMIGa_i[FPL_id][b][SN_id] = KMIGa_FPLsni[b];
		KMIGa_i[FPS_id][b][SN_id] = KMIGa_FPSsni[b];
		KMIGa_i[FPO_id][b][SN_id] = KMIGa_FPOsni[b];
		KMIGa_i[FVD_id][b][SN_id] = KMIGa_FVDsni[b];
		KMIGa_i[FVV_id][b][SN_id] = KMIGa_FVVsni[b];
		KMIGa_i[FVS_id][b][SN_id] = KMIGa_FVSsni[b];
		KMIGa_i[FVO_id][b][SN_id] = KMIGa_FVOsni[b];
		KMIGa_i[FVT_id][b][SN_id] = KMIGa_FVTsni[b];
		KMIGa_i[FVB_id][b][SN_id] = KMIGa_FVBsni[b];
		KMIGa_i[FMM_id][b][SN_id] = KMIGa_FMMsni[b];
		KMIGa_i[FMN_id][b][SN_id] = KMIGa_FMNsni[b];
		KMIGa_i[FBP_id][b][SN_id] = KMIGa_FBPsni[b];
		KMIGa_i[FDD_id][b][SN_id] = KMIGa_FDDsni[b];
		KMIGa_i[FDS_id][b][SN_id] = KMIGa_FDSsni[b];
		KMIGa_i[FDB_id][b][SN_id] = KMIGa_FDBsni[b];
		KMIGa_i[FDC_id][b][SN_id] = KMIGa_FDCsni[b];
		KMIGa_i[FDO_id][b][SN_id] = KMIGa_FDOsni[b];
		KMIGa_i[FDE_id][b][SN_id] = KMIGa_FDEsni[b];
		KMIGa_i[FDF_id][b][SN_id] = KMIGa_FDFsni[b];
		KMIGa_i[FDP_id][b][SN_id] = KMIGa_FDPsni[b];
		KMIGa_i[FDM_id][b][SN_id] = KMIGa_FDMsni[b];
		KMIGa_i[SHD_id][b][SN_id] = KMIGa_SHDsni[b];
		KMIGa_i[SHC_id][b][SN_id] = KMIGa_SHCsni[b];
		KMIGa_i[SHP_id][b][SN_id] = KMIGa_SHPsni[b];
		KMIGa_i[SHB_id][b][SN_id] = KMIGa_SHBsni[b];
		KMIGa_i[SSK_id][b][SN_id] = KMIGa_SSKsni[b];
		KMIGa_i[SB_id][b][SN_id] = KMIGa_SBsni[b];
		KMIGa_i[SP_id][b][SN_id] = KMIGa_SPsni[b];
		KMIGa_i[REP_id][b][SN_id] = KMIGa_REPsni[b];
		KMIGa_i[PIN_id][b][SN_id] = KMIGa_PINsni[b];
		KMIGa_i[WDG_id][b][SN_id] = KMIGa_WDGsni[b];
		KMIGa_i[WHB_id][b][SN_id] = KMIGa_WHBsni[b];
		KMIGa_i[WHT_id][b][SN_id] = KMIGa_WHTsni[b];
		KMIGa_i[WHS_id][b][SN_id] = KMIGa_WHSsni[b];
		
		KMIGa_i[FPL_id][b][RN_id] = KMIGa_FPLrni[b];
		KMIGa_i[FPS_id][b][RN_id] = KMIGa_FPSrni[b];
		KMIGa_i[FPO_id][b][RN_id] = KMIGa_FPOrni[b];
		KMIGa_i[FVD_id][b][RN_id] = KMIGa_FVDrni[b];
		KMIGa_i[FVV_id][b][RN_id] = KMIGa_FVVrni[b];
		KMIGa_i[FVS_id][b][RN_id] = KMIGa_FVSrni[b];
		KMIGa_i[FVO_id][b][RN_id] = KMIGa_FVOrni[b];
		KMIGa_i[FVT_id][b][RN_id] = KMIGa_FVTrni[b];
		KMIGa_i[FVB_id][b][RN_id] = KMIGa_FVBrni[b];
		KMIGa_i[FMM_id][b][RN_id] = KMIGa_FMMrni[b];
		KMIGa_i[FMN_id][b][RN_id] = KMIGa_FMNrni[b];
		KMIGa_i[FBP_id][b][RN_id] = KMIGa_FBPrni[b];
		KMIGa_i[FDD_id][b][RN_id] = KMIGa_FDDrni[b];
		KMIGa_i[FDS_id][b][RN_id] = KMIGa_FDSrni[b];
		KMIGa_i[FDB_id][b][RN_id] = KMIGa_FDBrni[b];
		KMIGa_i[FDC_id][b][RN_id] = KMIGa_FDCrni[b];
		KMIGa_i[FDO_id][b][RN_id] = KMIGa_FDOrni[b];
		KMIGa_i[FDE_id][b][RN_id] = KMIGa_FDErni[b];
		KMIGa_i[FDF_id][b][RN_id] = KMIGa_FDFrni[b];
		KMIGa_i[FDP_id][b][RN_id] = KMIGa_FDPrni[b];
		KMIGa_i[FDM_id][b][RN_id] = KMIGa_FDMrni[b];
		KMIGa_i[SHD_id][b][RN_id] = KMIGa_SHDrni[b];
		KMIGa_i[SHC_id][b][RN_id] = KMIGa_SHCrni[b];
		KMIGa_i[SHP_id][b][RN_id] = KMIGa_SHPrni[b];
		KMIGa_i[SHB_id][b][RN_id] = KMIGa_SHBrni[b];
		KMIGa_i[SSK_id][b][RN_id] = KMIGa_SSKrni[b];
		KMIGa_i[SB_id][b][RN_id] = KMIGa_SBrni[b];
		KMIGa_i[SP_id][b][RN_id] = KMIGa_SPrni[b];
		KMIGa_i[REP_id][b][RN_id] = KMIGa_REPrni[b];
		KMIGa_i[PIN_id][b][RN_id] = KMIGa_PINrni[b];
		KMIGa_i[WDG_id][b][RN_id] = KMIGa_WDGrni[b];
		KMIGa_i[WHB_id][b][RN_id] = KMIGa_WHBrni[b];
		KMIGa_i[WHT_id][b][RN_id] = KMIGa_WHTrni[b];
		KMIGa_i[WHS_id][b][RN_id] = KMIGa_WHSrni[b];
		
		KMIGa_i[FPL_id][b][DEN_id] = KMIGa_FPLi[b];
		KMIGa_i[FPS_id][b][DEN_id] = KMIGa_FPSi[b];
		KMIGa_i[FPO_id][b][DEN_id] = KMIGa_FPOi[b];
		KMIGa_i[FVD_id][b][DEN_id] = KMIGa_FVDi[b];
		KMIGa_i[FVV_id][b][DEN_id] = KMIGa_FVVi[b];
		KMIGa_i[FVS_id][b][DEN_id] = KMIGa_FVSi[b];
		KMIGa_i[FVO_id][b][DEN_id] = KMIGa_FVOi[b];
		KMIGa_i[FVT_id][b][DEN_id] = KMIGa_FVTi[b];
		KMIGa_i[FVB_id][b][DEN_id] = KMIGa_FVBi[b];
		KMIGa_i[FMM_id][b][DEN_id] = KMIGa_FMMi[b];
		KMIGa_i[FMN_id][b][DEN_id] = KMIGa_FMNi[b];
		KMIGa_i[FBP_id][b][DEN_id] = KMIGa_FBPi[b];
		KMIGa_i[FDD_id][b][DEN_id] = KMIGa_FDDi[b];
		KMIGa_i[FDS_id][b][DEN_id] = KMIGa_FDSi[b];
		KMIGa_i[FDB_id][b][DEN_id] = KMIGa_FDBi[b];
		KMIGa_i[FDC_id][b][DEN_id] = KMIGa_FDCi[b];
		KMIGa_i[FDO_id][b][DEN_id] = KMIGa_FDOi[b];
		KMIGa_i[FDE_id][b][DEN_id] = KMIGa_FDEi[b];
		KMIGa_i[FDF_id][b][DEN_id] = KMIGa_FDFi[b];
		KMIGa_i[FDP_id][b][DEN_id] = KMIGa_FDPi[b];
		KMIGa_i[FDM_id][b][DEN_id] = KMIGa_FDMi[b];
		KMIGa_i[SHD_id][b][DEN_id] = KMIGa_SHDi[b];
		KMIGa_i[SHC_id][b][DEN_id] = KMIGa_SHCi[b];
		KMIGa_i[SHP_id][b][DEN_id] = KMIGa_SHPi[b];
		KMIGa_i[SHB_id][b][DEN_id] = KMIGa_SHBi[b];
		KMIGa_i[SSK_id][b][DEN_id] = KMIGa_SSKi[b];
		KMIGa_i[SB_id][b][DEN_id] = KMIGa_SBi[b];
		KMIGa_i[SP_id][b][DEN_id] = KMIGa_SPi[b];
		KMIGa_i[REP_id][b][DEN_id] = KMIGa_REPi[b];
		KMIGa_i[PIN_id][b][DEN_id] = KMIGa_PINi[b];
		KMIGa_i[WDG_id][b][DEN_id] = KMIGa_WDGi[b];
		KMIGa_i[WHB_id][b][DEN_id] = KMIGa_WHBi[b];
		KMIGa_i[WHT_id][b][DEN_id] = KMIGa_WHTi[b];
		KMIGa_i[WHS_id][b][DEN_id] = KMIGa_WHSi[b];
		
	}

	/* Set up Migration matrices for those starting outside model domain */
	for(sp=0; sp<bm->K_num_vert_sp; sp++){
		done_it = 0;
		spmig = sp;
		spmigrate = (int)(bm->SP_prms[sp][num_migrate_id]);
		age_mat = (int)(bm->SP_prms[sp][age_mat_id]);

		for(b=0; b<bm->K_num_cohorts; b++){
			done_it = 0;
			done_itA = 0;

			if( b < age_mat )
				pid = 0;
			else 
				pid = 1;

			if(bm->debug && bm->which_check == sp){
				fprintf(llogfp, "%s cohort %d (pid: %d, age_mat: %d, spmigrate: %d)\n",
					bm->spNAME[sp], b, pid, age_mat, spmigrate);
			}

			/* Determine number of migrations spanning years end */
			for(i=0; i<3; i++){
				if(spmigrate && (MigrateIO[sp][pid][i][Time_id] > MigrateIO[sp][pid][i][Return_id])){
					done_itA++;
				}
			}

			for(i=0; i<3; i++){
				if(bm->debug && bm->which_check == sp){
					fprintf(llogfp, "%s-%d Time: %e, Return: %e\n",
						bm->spNAME[sp], b, MigrateIO[sp][pid][i][Time_id], MigrateIO[sp][pid][i][Return_id]);
				}

				if(spmigrate && (MigrateIO[sp][pid][i][Time_id] > MigrateIO[sp][pid][i][Return_id]) && (done_it < done_itA)){
					Migration[spmig][i][b][SN_id] = KMIGa_i[sp][b][SN_id];
					Migration[spmig][i][b][RN_id] = KMIGa_i[sp][b][RN_id];
					Migration[spmig][i][b][DEN_id] = KMIGa_i[sp][b][DEN_id] / done_itA;

					if(KMIGa_i[sp][b][DEN_id] > 0) 
						warn("%s-%d added %e to Migration array %d (ok if migrants are supposed to be outside model at run start)\n",
							bm->spNAME[sp], b, KMIGa_i[sp][b][DEN_id] / done_itA, i);

					if(bm->debug && bm->which_check == sp){
						fprintf(llogfp, "%s-%d added %e (SN: %e RN: %e) to Migration array %d\n",
							bm->spNAME[sp], b, KMIGa_i[sp][b][DEN_id] / done_itA, KMIGa_i[sp][b][SN_id], KMIGa_i[sp][b][RN_id], i);
					}

					done_it++;

				} else if((done_it != done_itA) && (KMIGa_i[sp][b][DEN_id] > 0) && (i < spmigrate) ){
					warn("%s-%d had %e migrants in KMIG array but its migration (%d) dates (T: %e R: %e) say that it shouldn't be away at the start of the model run\n",
						bm->spNAME[sp], b, KMIGa_i[sp][b][DEN_id], i, MigrateIO[sp][pid][i][Time_id], MigrateIO[sp][pid][i][Return_id]);
					fprintf(llogfp,"%s-%d had %e migrants in KMIG array but its migration (%d) dates (T: %e R: %e) say that it shouldn't be away at the start of the model run\n",
						bm->spNAME[sp], b, KMIGa_i[sp][b][DEN_id], i, MigrateIO[sp][pid][i][Time_id], MigrateIO[sp][pid][i][Return_id]);
				}
			}
		}
	}

	for(b=0; b<bm->K_num_invmig; b++){
		/* Include any invertebrate migration into the model after the model starts */
		k = 0;
		sp = bm->SPmove2guild[b];
		switch(b){
		case ZGmove_id: /* Getlatinous zooplankton */
		case ZMmove_id: /* Mesozooplankton */
		case ZSmove_id: /* Microzooplankton */
			continue;
			break;
		case ZLmove_id: /* Large zooplankton (e.g. krill) */
			spmig = ZLmigrate_id;
			break;
		case jCEPmove_id: /* Cephalopods (e.g. squid) */
			spmig = CEPmigrate_id;
			break;
		case aCEPmove_id:
			spmig = CEPmigrate_id;
			k = 1;
			break; 
		case jPWNmove_id: /* Prawns */
			spmig = PWNmigrate_id;
			break;
		case aPWNmove_id:
			spmig = PWNmigrate_id;
			k = 1;
			break;
		case BMLmove_id: /* Megazoobenthos */
			spmig = BMLmigrate_id;
			break;
		default:
			quit("No such migratory invertebrate defined - how did it get here in the in initialisation?\n");
			break;
		}

		for(i=0; i<3; i++){
			spmigrate = (int)(bm->SP_prms[sp][num_migrate_id]);

			if(spmigrate && (MigrateIO[sp][pid][i][Time_id] > MigrateIO[sp][pid][i][Return_id])){
				Migration[spmig][i][k][DEN_id] = KMIGa_INVERTi[b];
			}
		}
	}

	/* Allocate initial distribution of relative cohort strengths for each vertebrate
	groups - uniform distibution assumed. */
	for(sp=0; sp<bm->K_num_vert_sp; sp++){
		for(b=0; b<bm->K_num_cohorts; b++){
			for(i=0; i<bm->SP_prms[sp][AgeClassSize_id]; i++){

				/* Population age distributions */
				for(ij=0; ij<bm->nbox; ij++){
					for(k=0; k<bm->wcnz; k++){
						boxVERTpopratio[ij][k][sp][b][i] = min(1.0, 1 / bm->SP_prms[sp][AgeClassSize_id]);
					}
				}

				/* Initialise stock summaries of age distributions */
				for(ij=0; ij<bm->SP_prms[sp][numstock_id]; ij++){
					tempVERTpopratio[ij][sp][b][i] = min(1.0, 1 / bm->SP_prms[sp][AgeClassSize_id]);
				}
			}
			
			/* Make sure the props sum to one */
			update_popratio = 0;
			totsum = 0;
			for(ij=0; ij<bm->SP_prms[sp][numstock_id]; ij++){
				totsum = 0;
				for(i=0; i<bm->SP_prms[sp][AgeClassSize_id]; i++){
					totsum += tempVERTpopratio[ij][sp][b][i];
				}
				if(totsum != 1.0){
					for(i=0; i<bm->SP_prms[sp][AgeClassSize_id]; i++){
						tempVERTpopratio[ij][sp][b][i] /= totsum;
					}
					update_popratio++;
				}
			}

			if(update_popratio){
				for(ij=0; ij<bm->nbox; ij++){
					for(k=0; k<bm->wcnz; k++){
						for(i=0; i<bm->SP_prms[sp][AgeClassSize_id]; i++){
							boxVERTpopratio[ij][k][sp][b][i] = tempVERTpopratio[0][sp][b][i];
						}
					}
				}
			}
		}
	}

	/* Initialise invertebrate cohort sizes */
	for(sp=0; sp<K_num_inv_aging; sp++){
		for(i=0; i<ninvcohort; i++){
			for(k=0; k<2; k++){
				INVpopratio[sp][i][k] = 1 / (ninvcohort + small);
			}
		}
	}

	/* Allocate values from general vertical distributions to the recruit distibutions 
	for the vertebrates and initiate the number of larvae in the water for those groups
	who spawn in one calendar year and settle in the next */
	for(sp=0; sp<bm->K_num_vert_sp; sp++){
		sp_active = (int)(bm->SP_prms[sp][flagactive_id]);
		if(sp_active == 2)
			sp_active = 1;

		for(b=0; b<bm->wcnz; b++){
			recruit_vdistrib[b][sp] = distribVERT_VERTICAL[sp_active][b][0][sp];
		}
		readytospawn[sp] = 1;

		/* Handling of number of initial recruits in water column done
		   in AnnualBiology() */

		readytospawn[sp] = 1;

	}

	/* Free memory for those parameter arrays no longer needed (as allocated
	to species/time/cohort specific entries of larger arrays */
	printf("Free unneeded memory\n");
	FreeBiolParamArrays(bm);

	for(b=0; b<bm->nbox; b++) {
		/* Determine percent area of reef, soft, flat and canyon type seafloor */
		bm->coveramt[REEFcover_id][b] = bm->boxes[b].reef;
		bm->coveramt[FLATcover_id][b] = bm->boxes[b].flat;
		bm->coveramt[SOFTcover_id][b] = bm->boxes[b].soft;
		bm->coveramt[CANYONcover_id][b] = bm->boxes[b].canyon;	
	}

	/* Identify recruitment environmental forcing time series ids for each vertebrate group */
	if(bm->flagtsforcerecruit){
		for(sp=0; sp<bm->K_num_vert_sp; sp++){
			for(b=0; b<bm->env_force->nv; b++){
				if(strcmp(bm->spNAME[sp],bm->env_force->varname[b]) == 0)
					bm->SP_prms[b][envforce_id] = b;
			}
		}
	}

	/* Identify recruitment time series ids for each vertebrate group */
	check_for_ts = 0;
	for(sp=0; sp<bm->K_num_vert_sp; sp++){
		if((int)(bm->SP_prms[sp][flagrecruit_id]) == ts_recruit){
			check_for_ts++;
			break;
		}
	}
	if(check_for_ts){
		for(sp=0; sp<bm->K_num_vert_sp; sp++){
			for(b=0; b<bm->tsRecruit->nv; b++){
				if(strcmp(bm->spNAME[sp],bm->tsRecruit->varname[b]) == 0)
					bm->SP_prms[b][tsrecruit_id] = b;
			}
		}
	}

	predayt = -2.0;

	return;
}

void setspNameID(MSEBoxModel *bm)
/* This populates the name array */
{

	/* Pair up species and their names as strings (to aid in error messages) */
	sprintf(bm->spNAME[FPL_id], "%s", "FPL");
	sprintf(bm->spNAME[FPS_id], "%s", "FPS");
	sprintf(bm->spNAME[FPO_id], "%s", "FPO");
	sprintf(bm->spNAME[FVD_id], "%s", "FVD");
	sprintf(bm->spNAME[FVV_id], "%s", "FVV");
	sprintf(bm->spNAME[FVS_id], "%s", "FVS");
	sprintf(bm->spNAME[FVT_id], "%s", "FVT");
	sprintf(bm->spNAME[FVO_id], "%s", "FVO");
	sprintf(bm->spNAME[FVB_id], "%s", "FVB");
	sprintf(bm->spNAME[FMM_id], "%s", "FMM");
	sprintf(bm->spNAME[FMN_id], "%s", "FMN");
	sprintf(bm->spNAME[FBP_id], "%s", "FBP");
	sprintf(bm->spNAME[FDD_id], "%s", "FDD");
	sprintf(bm->spNAME[FDS_id], "%s", "FDS");
	sprintf(bm->spNAME[FDB_id], "%s", "FDB");
	sprintf(bm->spNAME[FDC_id], "%s", "FDC");
	sprintf(bm->spNAME[FDO_id], "%s", "FDO");
	sprintf(bm->spNAME[FDE_id], "%s", "FDE");
	sprintf(bm->spNAME[FDF_id], "%s", "FDF");
	sprintf(bm->spNAME[FDM_id], "%s", "FDM");
	sprintf(bm->spNAME[FDP_id], "%s", "FDP");
	sprintf(bm->spNAME[SHD_id], "%s", "SHD");
	sprintf(bm->spNAME[SHC_id], "%s", "SHC");
	sprintf(bm->spNAME[SHB_id], "%s", "SHB");
	sprintf(bm->spNAME[SHP_id], "%s", "SHP");
	sprintf(bm->spNAME[SHR_id], "%s", "SHR");
	sprintf(bm->spNAME[SSK_id], "%s", "SSK");
	sprintf(bm->spNAME[SB_id], "%s", "SB");
	sprintf(bm->spNAME[SP_id], "%s", "SP");
	sprintf(bm->spNAME[REP_id], "%s", "REP");
	sprintf(bm->spNAME[PIN_id], "%s", "PIN");
	sprintf(bm->spNAME[WDG_id], "%s", "WDG");
	sprintf(bm->spNAME[WHB_id], "%s", "WHB");
	sprintf(bm->spNAME[WHS_id], "%s", "WHS");
	sprintf(bm->spNAME[WHT_id], "%s", "WHT");
	sprintf(bm->spNAME[CEPguild_id], "%s", "CEP");
	sprintf(bm->spNAME[PWNguild_id], "%s", "PWN");
	sprintf(bm->spNAME[BFSguild_id], "%s", "BFS");
	sprintf(bm->spNAME[BFDguild_id], "%s", "BFD");
	sprintf(bm->spNAME[BFFguild_id], "%s", "BFF");
	sprintf(bm->spNAME[BGguild_id], "%s", "BG");
	sprintf(bm->spNAME[BMDguild_id], "%s", "BMD");
	sprintf(bm->spNAME[BMSguild_id], "%s", "BMS");
	sprintf(bm->spNAME[BMLguild_id], "%s", "BML");
	sprintf(bm->spNAME[BCguild_id], "%s", "BC");
	sprintf(bm->spNAME[MBguild_id], "%s", "MB");
	sprintf(bm->spNAME[MAguild_id], "%s", "MA");
	sprintf(bm->spNAME[ZGguild_id], "%s", "ZG");
	sprintf(bm->spNAME[BDguild_id], "%s", "BD");
	sprintf(bm->spNAME[SGguild_id], "%s", "SG");
	sprintf(bm->spNAME[PLguild_id], "%s", "PL");
	sprintf(bm->spNAME[DFguild_id], "%s", "DF");
	sprintf(bm->spNAME[PSguild_id], "%s", "PS");
	sprintf(bm->spNAME[ZLguild_id], "%s", "ZL");
	sprintf(bm->spNAME[ZMguild_id], "%s", "ZM");
	sprintf(bm->spNAME[ZSguild_id], "%s", "ZS");
	sprintf(bm->spNAME[PBguild_id], "%s", "PB");
	sprintf(bm->spNAME[BBguild_id], "%s", "BB");
	sprintf(bm->spNAME[BOguild_id], "%s", "BO");
	sprintf(bm->spNAME[DLguild_id], "%s", "DL");
	sprintf(bm->spNAME[DRguild_id], "%s", "DR");
	sprintf(bm->spNAME[DCguild_id], "%s", "DC");
	sprintf(bm->spNAME[DLsedguild_id], "%s", "DLsed");
	sprintf(bm->spNAME[DRsedguild_id], "%s", "DRsed");
	sprintf(bm->spNAME[DCsedguild_id], "%s", "DCsed");
	sprintf(bm->spNAME[jCEPguild_id], "%s", "jCEP");
	sprintf(bm->spNAME[jPWNguild_id], "%s", "jPWN");
	sprintf(bm->spNAME[bm->DIN_id], "%s", "DIN");

	return;
}

void setEcolIndxNameID(MSEBoxModel *bm)
/* This sets up names of ecological performance indices */
{
	sprintf(bm->ecolindxNAME[PDratio_id], "%s", "PelDemRatio");
	sprintf(bm->ecolindxNAME[FPFVratio_id], "%s", "PiscivPlankRatio");
	sprintf(bm->ecolindxNAME[InfEpi_id], "%s", "InfEpiRatio");
	sprintf(bm->ecolindxNAME[DivCount_id], "%s", "DivCount");
	sprintf(bm->ecolindxNAME[BSSslope_id], "%s", "BSSslope");
	sprintf(bm->ecolindxNAME[coverindx_id], "%s", "HabitCover");
	
	return;
}

void setBiologyIDMatches(MSEBoxModel *bm)
/* This populates some of the parameter and index identification arrays */
{
/* This sets the flag for each group and fishery to show whether it is benthic or pelagic.
	0 = pelagic
	1 = demersal
 */
	int counter = 0;	

	/* Set up conversion of invertebrate migration ids to guild ids for movement code */
	bm->SPmove2guild[ZGmove_id] = ZGguild_id;
	bm->SPmove2guild[ZLmove_id] = ZLguild_id;
	bm->SPmove2guild[ZMmove_id] = ZMguild_id;
	bm->SPmove2guild[ZSmove_id] = ZSguild_id;
	bm->SPmove2guild[jCEPmove_id] = CEPguild_id;
	bm->SPmove2guild[aCEPmove_id] = CEPguild_id;
	bm->SPmove2guild[jPWNmove_id] = PWNguild_id;
	bm->SPmove2guild[aPWNmove_id] = PWNguild_id;
	bm->SPmove2guild[BMLmove_id] = BMLguild_id;

	/* Set up conversion of epinids to guild ids for Activeflag code */
	epiSPnid2guild[epiBG_id] = BGguild_id;
	epiSPnid2guild[epiBFS_id] = BFSguild_id;
	epiSPnid2guild[epiBFF_id] = BFFguild_id;
	epiSPnid2guild[epiBFD_id] = BFDguild_id;
	epiSPnid2guild[epiBML_id] = BMLguild_id;
	epiSPnid2guild[epiBMS_id] = BMSguild_id;
	epiSPnid2guild[epiBMD_id] = BMDguild_id;
	epiSPnid2guild[epiMA_id] = MAguild_id;
	epiSPnid2guild[epiSG_id] = SGguild_id;

	/* Set up conversion of nids to guild ids for use in movement code */
	bm->SPnid2guild[FPL_id] = FPL_id;
	bm->SPnid2guild[FPS_id] = FPS_id;
	bm->SPnid2guild[FPO_id] = FPO_id;
	bm->SPnid2guild[FVD_id] = FVD_id;
	bm->SPnid2guild[FVV_id] = FVV_id;
	bm->SPnid2guild[FVS_id] = FVS_id;
	bm->SPnid2guild[FVT_id] = FVT_id;
	bm->SPnid2guild[FVO_id] = FVO_id;
	bm->SPnid2guild[FVB_id] = FVB_id;
	bm->SPnid2guild[FMM_id] = FMM_id;
	bm->SPnid2guild[FMN_id] = FMN_id;
	bm->SPnid2guild[FBP_id] = FBP_id;
	bm->SPnid2guild[FDD_id] = FDD_id;
	bm->SPnid2guild[FDS_id] = FDS_id;
	bm->SPnid2guild[FDB_id] = FDB_id;
	bm->SPnid2guild[FDC_id] = FDC_id;
	bm->SPnid2guild[FDO_id] = FDO_id;
	bm->SPnid2guild[FDE_id] = FDE_id;
	bm->SPnid2guild[FDF_id] = FDF_id;
	bm->SPnid2guild[FDP_id] = FDP_id;
	bm->SPnid2guild[FDM_id] = FDM_id;
	bm->SPnid2guild[SHD_id] = SHD_id;
	bm->SPnid2guild[SHC_id] = SHC_id;
	bm->SPnid2guild[SHB_id] = SHB_id;
	bm->SPnid2guild[SHP_id] = SHP_id;
	bm->SPnid2guild[SHR_id] = SHR_id;
	bm->SPnid2guild[SSK_id] = SSK_id;
	bm->SPnid2guild[SB_id] = SB_id;
	bm->SPnid2guild[SP_id] = SP_id;
	bm->SPnid2guild[REP_id] = REP_id;
	bm->SPnid2guild[PIN_id] = PIN_id;
	bm->SPnid2guild[WDG_id] = WDG_id;
	bm->SPnid2guild[WHB_id] = WHB_id;
	bm->SPnid2guild[WHS_id] = WHS_id;
	bm->SPnid2guild[WHT_id] = WHT_id;

	counter = bm->K_num_vert_sp;

	bm->SPnid2guild[FPL_id+counter] = FPL_id;
	bm->SPnid2guild[FPS_id+counter] = FPS_id;
	bm->SPnid2guild[FPO_id+counter] = FPO_id;
	bm->SPnid2guild[FVD_id+counter] = FVD_id;
	bm->SPnid2guild[FVV_id+counter] = FVV_id;
	bm->SPnid2guild[FVS_id+counter] = FVS_id;
	bm->SPnid2guild[FVT_id+counter] = FVT_id;
	bm->SPnid2guild[FVO_id+counter] = FVO_id;
	bm->SPnid2guild[FVB_id+counter] = FVB_id;
	bm->SPnid2guild[FMM_id+counter] = FMM_id;
	bm->SPnid2guild[FMN_id+counter] = FMN_id;
	bm->SPnid2guild[FBP_id+counter] = FBP_id;
	bm->SPnid2guild[FDD_id+counter] = FDD_id;
	bm->SPnid2guild[FDS_id+counter] = FDS_id;
	bm->SPnid2guild[FDB_id+counter] = FDB_id;
	bm->SPnid2guild[FDC_id+counter] = FDC_id;
	bm->SPnid2guild[FDO_id+counter] = FDO_id;
	bm->SPnid2guild[FDF_id+counter] = FDE_id;
	bm->SPnid2guild[FDE_id+counter] = FDF_id;
	bm->SPnid2guild[FDP_id+counter] = FDP_id;
	bm->SPnid2guild[FDM_id+counter] = FDM_id;
	bm->SPnid2guild[SHD_id+counter] = SHD_id;
	bm->SPnid2guild[SHC_id+counter] = SHC_id;
	bm->SPnid2guild[SHB_id+counter] = SHB_id;
	bm->SPnid2guild[SHP_id+counter] = SHP_id;
	bm->SPnid2guild[SHR_id+counter] = SHR_id;
	bm->SPnid2guild[SSK_id+counter] = SSK_id;
	bm->SPnid2guild[SB_id+counter] = SB_id;
	bm->SPnid2guild[SP_id+counter] = SP_id;
	bm->SPnid2guild[REP_id+counter] = REP_id;
	bm->SPnid2guild[PIN_id+counter] = PIN_id;
	bm->SPnid2guild[WDG_id+counter] = WDG_id;
	bm->SPnid2guild[WHB_id+counter] = WHB_id;
	bm->SPnid2guild[WHS_id+counter] = WHS_id;
	bm->SPnid2guild[WHT_id+counter] = WHT_id;

	counter += bm->K_num_vert_sp;

	bm->SPnid2guild[PL_id+counter] = PLguild_id;
	bm->SPnid2guild[DF_id+counter] = DFguild_id;
	bm->SPnid2guild[PS_id+counter] = PSguild_id;
	bm->SPnid2guild[ZG_id+counter] = ZGguild_id;
	bm->SPnid2guild[ZL_id+counter] = ZLguild_id;
	bm->SPnid2guild[ZM_id+counter] = ZMguild_id;
	bm->SPnid2guild[ZS_id+counter] = ZSguild_id;
	bm->SPnid2guild[aCEP_id+counter] = CEPguild_id;
	bm->SPnid2guild[aPWN_id+counter] = PWNguild_id;
	bm->SPnid2guild[jCEP_id+counter] = jCEPguild_id;
	bm->SPnid2guild[jPWN_id+counter] = jPWNguild_id;
	bm->SPnid2guild[PB_id+counter] = PBguild_id;
	bm->SPnid2guild[BB_id+counter] = BBguild_id;
	bm->SPnid2guild[BO_id+counter] = BOguild_id;
	bm->SPnid2guild[BD_id+counter] = BDguild_id;
	bm->SPnid2guild[BC_id+counter] = BCguild_id;
	bm->SPnid2guild[BG_id+counter] = BGguild_id;
	bm->SPnid2guild[BFS_id+counter] = BFSguild_id;
	bm->SPnid2guild[BFF_id+counter] = BFFguild_id;
	bm->SPnid2guild[BFD_id+counter] = BFDguild_id;
	bm->SPnid2guild[BMS_id+counter] = BMSguild_id;
	bm->SPnid2guild[BML_id+counter] = BMLguild_id;
	bm->SPnid2guild[BMD_id+counter] = BMDguild_id;
	bm->SPnid2guild[SG_id+counter] = SGguild_id;
	bm->SPnid2guild[MA_id+counter] = MAguild_id;
	bm->SPnid2guild[MB_id+counter] = MBguild_id;
	bm->SPnid2guild[DL_id+counter] = DLguild_id;
	bm->SPnid2guild[DC_id+counter] = DCguild_id;
	bm->SPnid2guild[DR_id+counter] = DRguild_id;

	/* Set up conversion guilds to nids for Eat()
	Note no entry for availfish_id included */
	spPREYid[PLinv_id] = PLguild_id;
	spPREYid[DFinv_id] = DFguild_id;
	spPREYid[PSinv_id] = PSguild_id;
	spPREYid[ZGinv_id] = ZGguild_id;
	spPREYid[ZLinv_id] = ZLguild_id;
	spPREYid[ZMinv_id] = ZMguild_id;
	spPREYid[ZSinv_id] = ZSguild_id;
	spPREYid[CEPinv_id] = CEPguild_id;
	spPREYid[PWNinv_id] = PWNguild_id;
	spPREYid[PBinv_id] = PBguild_id;
	spPREYid[BBinv_id] = BBguild_id;
	spPREYid[BOinv_id] = BOguild_id;
	spPREYid[BDinv_id] = BDguild_id;
	spPREYid[BCinv_id] = BCguild_id;
	spPREYid[BFSinv_id] = BFSguild_id;
	spPREYid[BFFinv_id] = BFFguild_id;
	spPREYid[BFDinv_id] = BFDguild_id;
	spPREYid[BGinv_id] = BGguild_id;
	spPREYid[BMSinv_id] = BMSguild_id;
	spPREYid[BMLinv_id] = BMLguild_id;
	spPREYid[BMDinv_id] = BMDguild_id;
	spPREYid[MAinv_id] = MAguild_id;
	spPREYid[SGinv_id] = SGguild_id;
	spPREYid[MBinv_id] = MBguild_id;
	spPREYid[DLinv_id] = DLguild_id;
	spPREYid[DRinv_id] = DRguild_id;
	spPREYid[DCinv_id] = DCguild_id;
	spPREYid[DLsedinv_id] = DLsedguild_id;
	spPREYid[DRsedinv_id] = DRsedguild_id;
	spPREYid[DCsedinv_id] = DCsedguild_id;
	spPREYid[MBwcinv_id] = MBguild_id; 
	/* MB in the water column are treated as identical to PL */
	
	/* Set up conversion guilds to pids for age specific feeding 
	in Eat() */
	for(counter=0; counter<nprey_id; counter++)
		spAGE_PREYid[counter] = Not_age_specific_id;

	spAGE_PREYid[ZGinv_id] = ZGageAGE_PREY_id;
	spAGE_PREYid[ZLinv_id] = ZLageAGE_PREY_id;
	spAGE_PREYid[ZMinv_id] = ZMageAGE_PREY_id;
	spAGE_PREYid[BDinv_id] = BDageAGE_PREY_id;
	spAGE_PREYid[BCinv_id] = BCageAGE_PREY_id;
	spAGE_PREYid[BFSinv_id] = BFSageAGE_PREY_id;
	spAGE_PREYid[BFFinv_id] = BFageAGE_PREY_id;
	spAGE_PREYid[BFDinv_id] = BFageAGE_PREY_id;
	spAGE_PREYid[BGinv_id] = BGageAGE_PREY_id;
	spAGE_PREYid[BMSinv_id] = BMageAGE_PREY_id;
	spAGE_PREYid[BMDinv_id] = BMageAGE_PREY_id;
	spAGE_PREYid[BMLinv_id] = BMLageAGE_PREY_id;
	
	/* Migration (out of model domain) ids */
	MIGRATEid[FPL_id] = FPL_id;
	MIGRATEid[FPS_id] = FPS_id;
	MIGRATEid[FPO_id] = FPO_id;
	MIGRATEid[FVD_id] = FVD_id;
	MIGRATEid[FVV_id] = FVV_id;
	MIGRATEid[FVS_id] = FVS_id;
	MIGRATEid[FVT_id] = FVT_id;
	MIGRATEid[FVO_id] = FVO_id;
	MIGRATEid[FVB_id] = FVB_id;
	MIGRATEid[FMM_id] = FMM_id;
	MIGRATEid[FMN_id] = FMN_id;
	MIGRATEid[FBP_id] = FBP_id;
	MIGRATEid[FDD_id] = FDD_id;
	MIGRATEid[FDS_id] = FDS_id;
	MIGRATEid[FDB_id] = FDB_id;
	MIGRATEid[FDC_id] = FDC_id;
	MIGRATEid[FDO_id] = FDO_id;
	MIGRATEid[FDE_id] = FDE_id;
	MIGRATEid[FDF_id] = FDF_id;
	MIGRATEid[FDP_id] = FDP_id;
	MIGRATEid[FDM_id] = FDM_id;
	MIGRATEid[SHD_id] = SHD_id;
	MIGRATEid[SHC_id] = SHC_id;
	MIGRATEid[SHB_id] = SHB_id;
	MIGRATEid[SHP_id] = SHP_id;
	MIGRATEid[SHR_id] = SHR_id;
	MIGRATEid[SSK_id] = SSK_id;
	MIGRATEid[SB_id] = SB_id;
	MIGRATEid[SP_id] = SP_id;
	MIGRATEid[REP_id] = REP_id;
	MIGRATEid[PIN_id] = PIN_id;
	MIGRATEid[WDG_id] = WDG_id;
	MIGRATEid[WHB_id] = WHB_id;
	MIGRATEid[WHT_id] = WHT_id;
	MIGRATEid[WHS_id] = WHS_id;
	MIGRATEid[ZLmigrate_id] = ZLguild_id;
	MIGRATEid[BMLmigrate_id] = BMLguild_id;
	MIGRATEid[CEPmigrate_id] = CEPguild_id;
	MIGRATEid[PWNmigrate_id] = PWNguild_id;

	return;

}

/* Index determination routines **********************************************************
The routine setTracerIndex(MSEBoxModel *bm) is called by initBiology. 

It searches through a namelist of biological tracers, and finds their index
in the MSEBoxModel tracer array.
**/

void setTracerIndex(MSEBoxModel* bm, FILE *llogfp)
/* This routine set indices of cell tracers/variables 
 * according to the order of their names in input 
 * file inmodextra.nc. The structure trnamelist is defined
 * in biology.h 
 */
{
    int ij, id;

	if( verbose > 0 )
		printf("Set tracer ids\n");

    for (id=0; id<2*numwcvar+numepivar; id++) {
		Fluxflag[id] = 0;
		Tolflag[id]  = 0;
		Bioflag[id]  = 0;
		Activeflag[id]  = 0;
    }

	for(ij=0; trnamelist[ij].name != NULL; ij++) {
        id = trIndex(bm->tinfo,bm->ntracer,trnamelist[ij].name);

        if( id < 0 )
            quit("setVariableIndex: Can't find variable %s\n", trnamelist[ij].name);
        *(trnamelist[ij].index) = id;

		/* set flag values in wc and sm tracers */
		sprintf(Varname[id].name, "%s %s", trnamelist[ij].name, "in wc");

		if(verbose > 1)
			fprintf(llogfp, "Found %s\n", Varname[id].name);
		
		Fluxflag[id] = trnamelist[ij].Flux;
		Tolflag[id]  = trnamelist[ij].Tol;
		Bioflag[id] = trnamelist[ij].Bio;

		sprintf(Varname[id+numwcvar].name, "%s %s", trnamelist[ij].name, "in sm");
		Fluxflag[id+numwcvar] = trnamelist[ij].Flux;
		Tolflag[id+numwcvar]  = trnamelist[ij].Tol;
		Bioflag[id+numwcvar] = trnamelist[ij].Bio;
    }

	return;

}

void setEpibenIndex(MSEBoxModel* bm, FILE *llogfp)
/* This routine set indices of epibenthic variables
 * according to the order of their names in input 
 * file in.nc. The structure epinamelist is defined in biology.h 
 */
{
    int ij, id;
    
	if( verbose > 0 )
		printf("Set epibenthic ids\n");

	for(ij=0; epinamelist[ij].name != NULL; ij++) {
        id = epiIndex(bm->einfo, bm->nepi, epinamelist[ij].name);
        if( id < 0 )
            quit("setEpibenIndex: Can't find variable %s\n", epinamelist[ij].name);
        *(epinamelist[ij].index) = id;

		sprintf(Varname[id+2*numwcvar].name, "%s %s", epinamelist[ij].name, "in epi");

		if(verbose > 1)
			fprintf(llogfp, "Found %s\n", Varname[id+2*numwcvar].name);

		Fluxflag[id+2*numwcvar] = epinamelist[ij].Flux;
		Tolflag[id+2*numwcvar] = epinamelist[ij].Tol;
		Bioflag[id+2*numwcvar] = epinamelist[ij].Bio;

    }

	return;
}

void setDiagnosticIndex(MSEBoxModel* bm, FILE *llogfp)
/* This routine set indices of diagnostic variables
 * according to the order of their names in file needout.nc. 
 * The structure diagnamelist is defined in biology.h 
 */
{
    int ij, id;
    
	if( verbose > 0 )
		printf("Set diagnostic ids\n");

    for (id=0; id<numdiagvar+numfstatvar; id++) {
		DiagFluxflag[id] = 1;
		DiagTolflag[id]  = 0;
		DiagBioflag[id]  = 0;
		DiagActiveflag[id]  = 0;
    }

	for(ij=0; diagnamelist[ij].name != NULL; ij++) {
        id = diagIndex(bm->dinfo, bm->ndiag, diagnamelist[ij].name);
        if( id < 0 )
            quit("setDiagnosticIndex: Can't find variable %s (ij: %d)\n", diagnamelist[ij].name, ij);
        *(diagnamelist[ij].index) = id;

		sprintf(DiagVarname[id].name, "%s", diagnamelist[ij].name);

		if(verbose > 1)
			fprintf(llogfp, "Found %s (ij: %d, id: %d)\n", DiagVarname[id].name, ij, id);

		DiagFluxflag[id] = diagnamelist[ij].Flux;
		DiagTolflag[id] = diagnamelist[ij].Tol;
		DiagBioflag[id] = diagnamelist[ij].Bio;

    }

	return;
}

void setFisheriesStatIndex(MSEBoxModel* bm, FILE *llogfp)
/* This routine set indices of cell tracers/variables 
 * according to the order of their names in input 
 * file neededout.nc. The structure fstatnamelist is defined
 * in biology.h 
 */
{
    int ij, id, minid, maxid;

	minid = MAXINT;
	maxid = 0;

	if( verbose > 0 )
		printf("Set fisheries stats ids\n");

	for(ij=0; fstatnamelist[ij].name != NULL; ij++) {
        id = fstatIndex(bm->finfo,bm->nfstat,fstatnamelist[ij].name);

        if( id < 0 )
            quit("setFisheriesStatIndex: Can't find variable %s (ij: %d)\n", fstatnamelist[ij].name, ij);
        *(fstatnamelist[ij].index) = id;

		/* set flag values in wc and sm tracers */
		sprintf(DiagVarname[id+numdiagvar].name, "%s", fstatnamelist[ij].name);

		if(verbose > 1)
			fprintf(llogfp, "Found %s (ij: %d, id: %d)\n", DiagVarname[id+numdiagvar].name, ij, id);
		
		DiagFluxflag[id+numdiagvar] = fstatnamelist[ij].Flux;
		DiagTolflag[id+numdiagvar]  = fstatnamelist[ij].Tol;
		DiagBioflag[id+numdiagvar] = fstatnamelist[ij].Bio;

		if(id < minid)
			minid = id;
		if(id > maxid)
			maxid = id;
    }

	/* Assign minimum and maximum fstat IDs - for use in resetting pools when doing cumulative fisheries
	   statistics recording 
	*/
	bm->min_fstatid = minid;
	bm->max_fstatid = maxid;

	if(verbose)
		printf("Set min_fstatid (%d) to point to %s and max_fstatid (%d) to point to %s (nStats: %d vs nfstat: %d)\n",
			minid, DiagVarname[minid+numdiagvar].name, maxid, DiagVarname[maxid+numdiagvar].name, maxid-minid+1, bm->nfstat);

	return;

}

void getVertIndex(MSEBoxModel *bm)
/* This sets up arrays of fish info to speed up fish movement and averaging process
 */
{
	int sp, nage, nmat;
	int ncohorts = bm->K_num_cohorts;

	if( verbose > 0 )
		printf("Get vert ids\n");

	bm->conflict_id = Gear_Conflict_i;

	/* Get tracer indices for vertebrate characteristics  */
	VERTind[FPL_id][0][SN_id] = Planktiv_L_Fish1_StructN_i;
	VERTind[FPL_id][1][SN_id] = Planktiv_L_Fish2_StructN_i;
	VERTind[FPL_id][2][SN_id] = Planktiv_L_Fish3_StructN_i;
	VERTind[FPL_id][3][SN_id] = Planktiv_L_Fish4_StructN_i;
	VERTind[FPL_id][4][SN_id] = Planktiv_L_Fish5_StructN_i;
	VERTind[FPL_id][5][SN_id] = Planktiv_L_Fish6_StructN_i;
	VERTind[FPL_id][6][SN_id] = Planktiv_L_Fish7_StructN_i;
	VERTind[FPL_id][7][SN_id] = Planktiv_L_Fish8_StructN_i;
	VERTind[FPL_id][8][SN_id] = Planktiv_L_Fish9_StructN_i;
	VERTind[FPL_id][9][SN_id] = Planktiv_L_Fish10_StructN_i;
	VERTind[FPL_id][0][RN_id] = Planktiv_L_Fish1_ResN_i;
	VERTind[FPL_id][1][RN_id] = Planktiv_L_Fish2_ResN_i;
	VERTind[FPL_id][2][RN_id] = Planktiv_L_Fish3_ResN_i;
	VERTind[FPL_id][3][RN_id] = Planktiv_L_Fish4_ResN_i;
	VERTind[FPL_id][4][RN_id] = Planktiv_L_Fish5_ResN_i;
	VERTind[FPL_id][5][RN_id] = Planktiv_L_Fish6_ResN_i;
	VERTind[FPL_id][6][RN_id] = Planktiv_L_Fish7_ResN_i;
	VERTind[FPL_id][7][RN_id] = Planktiv_L_Fish8_ResN_i;
	VERTind[FPL_id][8][RN_id] = Planktiv_L_Fish9_ResN_i;
	VERTind[FPL_id][9][RN_id] = Planktiv_L_Fish10_ResN_i;
	VERTind[FPL_id][0][DEN_id] = Planktiv_L_Fish1_Nums_i;
	VERTind[FPL_id][1][DEN_id] = Planktiv_L_Fish2_Nums_i;
	VERTind[FPL_id][2][DEN_id] = Planktiv_L_Fish3_Nums_i;
	VERTind[FPL_id][3][DEN_id] = Planktiv_L_Fish4_Nums_i;
	VERTind[FPL_id][4][DEN_id] = Planktiv_L_Fish5_Nums_i;
	VERTind[FPL_id][5][DEN_id] = Planktiv_L_Fish6_Nums_i;
	VERTind[FPL_id][6][DEN_id] = Planktiv_L_Fish7_Nums_i;
	VERTind[FPL_id][7][DEN_id] = Planktiv_L_Fish8_Nums_i;
	VERTind[FPL_id][8][DEN_id] = Planktiv_L_Fish9_Nums_i;
	VERTind[FPL_id][9][DEN_id] = Planktiv_L_Fish10_Nums_i;
	
	VERTind[FPS_id][0][SN_id] = Planktiv_S_Fish1_StructN_i;
	VERTind[FPS_id][1][SN_id] = Planktiv_S_Fish2_StructN_i;
	VERTind[FPS_id][2][SN_id] = Planktiv_S_Fish3_StructN_i;
	VERTind[FPS_id][3][SN_id] = Planktiv_S_Fish4_StructN_i;
	VERTind[FPS_id][4][SN_id] = Planktiv_S_Fish5_StructN_i;
	VERTind[FPS_id][5][SN_id] = Planktiv_S_Fish6_StructN_i;
	VERTind[FPS_id][6][SN_id] = Planktiv_S_Fish7_StructN_i;
	VERTind[FPS_id][7][SN_id] = Planktiv_S_Fish8_StructN_i;
	VERTind[FPS_id][8][SN_id] = Planktiv_S_Fish9_StructN_i;
	VERTind[FPS_id][9][SN_id] = Planktiv_S_Fish10_StructN_i;
	VERTind[FPS_id][0][RN_id] = Planktiv_S_Fish1_ResN_i;
	VERTind[FPS_id][1][RN_id] = Planktiv_S_Fish2_ResN_i;
	VERTind[FPS_id][2][RN_id] = Planktiv_S_Fish3_ResN_i;
	VERTind[FPS_id][3][RN_id] = Planktiv_S_Fish4_ResN_i;
	VERTind[FPS_id][4][RN_id] = Planktiv_S_Fish5_ResN_i;
	VERTind[FPS_id][5][RN_id] = Planktiv_S_Fish6_ResN_i;
	VERTind[FPS_id][6][RN_id] = Planktiv_S_Fish7_ResN_i;
	VERTind[FPS_id][7][RN_id] = Planktiv_S_Fish8_ResN_i;
	VERTind[FPS_id][8][RN_id] = Planktiv_S_Fish9_ResN_i;
	VERTind[FPS_id][9][RN_id] = Planktiv_S_Fish10_ResN_i;
	VERTind[FPS_id][0][DEN_id] = Planktiv_S_Fish1_Nums_i;
	VERTind[FPS_id][1][DEN_id] = Planktiv_S_Fish2_Nums_i;
	VERTind[FPS_id][2][DEN_id] = Planktiv_S_Fish3_Nums_i;
	VERTind[FPS_id][3][DEN_id] = Planktiv_S_Fish4_Nums_i;
	VERTind[FPS_id][4][DEN_id] = Planktiv_S_Fish5_Nums_i;
	VERTind[FPS_id][5][DEN_id] = Planktiv_S_Fish6_Nums_i;
	VERTind[FPS_id][6][DEN_id] = Planktiv_S_Fish7_Nums_i;
	VERTind[FPS_id][7][DEN_id] = Planktiv_S_Fish8_Nums_i;
	VERTind[FPS_id][8][DEN_id] = Planktiv_S_Fish9_Nums_i;
	VERTind[FPS_id][9][DEN_id] = Planktiv_S_Fish10_Nums_i;
	
	VERTind[FPO_id][0][SN_id] = Planktiv_O_Fish1_StructN_i;
	VERTind[FPO_id][1][SN_id] = Planktiv_O_Fish2_StructN_i;
	VERTind[FPO_id][2][SN_id] = Planktiv_O_Fish3_StructN_i;
	VERTind[FPO_id][3][SN_id] = Planktiv_O_Fish4_StructN_i;
	VERTind[FPO_id][4][SN_id] = Planktiv_O_Fish5_StructN_i;
	VERTind[FPO_id][5][SN_id] = Planktiv_O_Fish6_StructN_i;
	VERTind[FPO_id][6][SN_id] = Planktiv_O_Fish7_StructN_i;
	VERTind[FPO_id][7][SN_id] = Planktiv_O_Fish8_StructN_i;
	VERTind[FPO_id][8][SN_id] = Planktiv_O_Fish9_StructN_i;
	VERTind[FPO_id][9][SN_id] = Planktiv_O_Fish10_StructN_i;
	VERTind[FPO_id][0][RN_id] = Planktiv_O_Fish1_ResN_i;
	VERTind[FPO_id][1][RN_id] = Planktiv_O_Fish2_ResN_i;
	VERTind[FPO_id][2][RN_id] = Planktiv_O_Fish3_ResN_i;
	VERTind[FPO_id][3][RN_id] = Planktiv_O_Fish4_ResN_i;
	VERTind[FPO_id][4][RN_id] = Planktiv_O_Fish5_ResN_i;
	VERTind[FPO_id][5][RN_id] = Planktiv_O_Fish6_ResN_i;
	VERTind[FPO_id][6][RN_id] = Planktiv_O_Fish7_ResN_i;
	VERTind[FPO_id][7][RN_id] = Planktiv_O_Fish8_ResN_i;
	VERTind[FPO_id][8][RN_id] = Planktiv_O_Fish9_ResN_i;
	VERTind[FPO_id][9][RN_id] = Planktiv_O_Fish10_ResN_i;
	VERTind[FPO_id][0][DEN_id] = Planktiv_O_Fish1_Nums_i;
	VERTind[FPO_id][1][DEN_id] = Planktiv_O_Fish2_Nums_i;
	VERTind[FPO_id][2][DEN_id] = Planktiv_O_Fish3_Nums_i;
	VERTind[FPO_id][3][DEN_id] = Planktiv_O_Fish4_Nums_i;
	VERTind[FPO_id][4][DEN_id] = Planktiv_O_Fish5_Nums_i;
	VERTind[FPO_id][5][DEN_id] = Planktiv_O_Fish6_Nums_i;
	VERTind[FPO_id][6][DEN_id] = Planktiv_O_Fish7_Nums_i;
	VERTind[FPO_id][7][DEN_id] = Planktiv_O_Fish8_Nums_i;
	VERTind[FPO_id][8][DEN_id] = Planktiv_O_Fish9_Nums_i;
	VERTind[FPO_id][9][DEN_id] = Planktiv_O_Fish10_Nums_i;
	
	VERTind[FVD_id][0][SN_id] = Pisciv_D_Fish1_StructN_i;
	VERTind[FVD_id][1][SN_id] = Pisciv_D_Fish2_StructN_i;
	VERTind[FVD_id][2][SN_id] = Pisciv_D_Fish3_StructN_i;
	VERTind[FVD_id][3][SN_id] = Pisciv_D_Fish4_StructN_i;
	VERTind[FVD_id][4][SN_id] = Pisciv_D_Fish5_StructN_i;
	VERTind[FVD_id][5][SN_id] = Pisciv_D_Fish6_StructN_i;
	VERTind[FVD_id][6][SN_id] = Pisciv_D_Fish7_StructN_i;
	VERTind[FVD_id][7][SN_id] = Pisciv_D_Fish8_StructN_i;
	VERTind[FVD_id][8][SN_id] = Pisciv_D_Fish9_StructN_i;
	VERTind[FVD_id][9][SN_id] = Pisciv_D_Fish10_StructN_i;
	VERTind[FVD_id][0][RN_id] = Pisciv_D_Fish1_ResN_i;
	VERTind[FVD_id][1][RN_id] = Pisciv_D_Fish2_ResN_i;
	VERTind[FVD_id][2][RN_id] = Pisciv_D_Fish3_ResN_i;
	VERTind[FVD_id][3][RN_id] = Pisciv_D_Fish4_ResN_i;
	VERTind[FVD_id][4][RN_id] = Pisciv_D_Fish5_ResN_i;
	VERTind[FVD_id][5][RN_id] = Pisciv_D_Fish6_ResN_i;
	VERTind[FVD_id][6][RN_id] = Pisciv_D_Fish7_ResN_i;
	VERTind[FVD_id][7][RN_id] = Pisciv_D_Fish8_ResN_i;
	VERTind[FVD_id][8][RN_id] = Pisciv_D_Fish9_ResN_i;
	VERTind[FVD_id][9][RN_id] = Pisciv_D_Fish10_ResN_i;
	VERTind[FVD_id][0][DEN_id] = Pisciv_D_Fish1_Nums_i;
	VERTind[FVD_id][1][DEN_id] = Pisciv_D_Fish2_Nums_i;
	VERTind[FVD_id][2][DEN_id] = Pisciv_D_Fish3_Nums_i;
	VERTind[FVD_id][3][DEN_id] = Pisciv_D_Fish4_Nums_i;
	VERTind[FVD_id][4][DEN_id] = Pisciv_D_Fish5_Nums_i;
	VERTind[FVD_id][5][DEN_id] = Pisciv_D_Fish6_Nums_i;
	VERTind[FVD_id][6][DEN_id] = Pisciv_D_Fish7_Nums_i;
	VERTind[FVD_id][7][DEN_id] = Pisciv_D_Fish8_Nums_i;
	VERTind[FVD_id][8][DEN_id] = Pisciv_D_Fish9_Nums_i;
	VERTind[FVD_id][9][DEN_id] = Pisciv_D_Fish10_Nums_i;

	VERTind[FVV_id][0][SN_id] = Pisciv_V_Fish1_StructN_i;
	VERTind[FVV_id][1][SN_id] = Pisciv_V_Fish2_StructN_i;
	VERTind[FVV_id][2][SN_id] = Pisciv_V_Fish3_StructN_i;
	VERTind[FVV_id][3][SN_id] = Pisciv_V_Fish4_StructN_i;
	VERTind[FVV_id][4][SN_id] = Pisciv_V_Fish5_StructN_i;
	VERTind[FVV_id][5][SN_id] = Pisciv_V_Fish6_StructN_i;
	VERTind[FVV_id][6][SN_id] = Pisciv_V_Fish7_StructN_i;
	VERTind[FVV_id][7][SN_id] = Pisciv_V_Fish8_StructN_i;
	VERTind[FVV_id][8][SN_id] = Pisciv_V_Fish9_StructN_i;
	VERTind[FVV_id][9][SN_id] = Pisciv_V_Fish10_StructN_i;
	VERTind[FVV_id][0][RN_id] = Pisciv_V_Fish1_ResN_i;
	VERTind[FVV_id][1][RN_id] = Pisciv_V_Fish2_ResN_i;
	VERTind[FVV_id][2][RN_id] = Pisciv_V_Fish3_ResN_i;
	VERTind[FVV_id][3][RN_id] = Pisciv_V_Fish4_ResN_i;
	VERTind[FVV_id][4][RN_id] = Pisciv_V_Fish5_ResN_i;
	VERTind[FVV_id][5][RN_id] = Pisciv_V_Fish6_ResN_i;
	VERTind[FVV_id][6][RN_id] = Pisciv_V_Fish7_ResN_i;
	VERTind[FVV_id][7][RN_id] = Pisciv_V_Fish8_ResN_i;
	VERTind[FVV_id][8][RN_id] = Pisciv_V_Fish9_ResN_i;
	VERTind[FVV_id][9][RN_id] = Pisciv_V_Fish10_ResN_i;
	VERTind[FVV_id][0][DEN_id] = Pisciv_V_Fish1_Nums_i;
	VERTind[FVV_id][1][DEN_id] = Pisciv_V_Fish2_Nums_i;
	VERTind[FVV_id][2][DEN_id] = Pisciv_V_Fish3_Nums_i;
	VERTind[FVV_id][3][DEN_id] = Pisciv_V_Fish4_Nums_i;
	VERTind[FVV_id][4][DEN_id] = Pisciv_V_Fish5_Nums_i;
	VERTind[FVV_id][5][DEN_id] = Pisciv_V_Fish6_Nums_i;
	VERTind[FVV_id][6][DEN_id] = Pisciv_V_Fish7_Nums_i;
	VERTind[FVV_id][7][DEN_id] = Pisciv_V_Fish8_Nums_i;
	VERTind[FVV_id][8][DEN_id] = Pisciv_V_Fish9_Nums_i;
	VERTind[FVV_id][9][DEN_id] = Pisciv_V_Fish10_Nums_i;

	VERTind[FVS_id][0][SN_id] = Pisciv_S_Fish1_StructN_i;
	VERTind[FVS_id][1][SN_id] = Pisciv_S_Fish2_StructN_i;
	VERTind[FVS_id][2][SN_id] = Pisciv_S_Fish3_StructN_i;
	VERTind[FVS_id][3][SN_id] = Pisciv_S_Fish4_StructN_i;
	VERTind[FVS_id][4][SN_id] = Pisciv_S_Fish5_StructN_i;
	VERTind[FVS_id][5][SN_id] = Pisciv_S_Fish6_StructN_i;
	VERTind[FVS_id][6][SN_id] = Pisciv_S_Fish7_StructN_i;
	VERTind[FVS_id][7][SN_id] = Pisciv_S_Fish8_StructN_i;
	VERTind[FVS_id][8][SN_id] = Pisciv_S_Fish9_StructN_i;
	VERTind[FVS_id][9][SN_id] = Pisciv_S_Fish10_StructN_i;
	VERTind[FVS_id][0][RN_id] = Pisciv_S_Fish1_ResN_i;
	VERTind[FVS_id][1][RN_id] = Pisciv_S_Fish2_ResN_i;
	VERTind[FVS_id][2][RN_id] = Pisciv_S_Fish3_ResN_i;
	VERTind[FVS_id][3][RN_id] = Pisciv_S_Fish4_ResN_i;
	VERTind[FVS_id][4][RN_id] = Pisciv_S_Fish5_ResN_i;
	VERTind[FVS_id][5][RN_id] = Pisciv_S_Fish6_ResN_i;
	VERTind[FVS_id][6][RN_id] = Pisciv_S_Fish7_ResN_i;
	VERTind[FVS_id][7][RN_id] = Pisciv_S_Fish8_ResN_i;
	VERTind[FVS_id][8][RN_id] = Pisciv_S_Fish9_ResN_i;
	VERTind[FVS_id][9][RN_id] = Pisciv_S_Fish10_ResN_i;
	VERTind[FVS_id][0][DEN_id] = Pisciv_S_Fish1_Nums_i;
	VERTind[FVS_id][1][DEN_id] = Pisciv_S_Fish2_Nums_i;
	VERTind[FVS_id][2][DEN_id] = Pisciv_S_Fish3_Nums_i;
	VERTind[FVS_id][3][DEN_id] = Pisciv_S_Fish4_Nums_i;
	VERTind[FVS_id][4][DEN_id] = Pisciv_S_Fish5_Nums_i;
	VERTind[FVS_id][5][DEN_id] = Pisciv_S_Fish6_Nums_i;
	VERTind[FVS_id][6][DEN_id] = Pisciv_S_Fish7_Nums_i;
	VERTind[FVS_id][7][DEN_id] = Pisciv_S_Fish8_Nums_i;
	VERTind[FVS_id][8][DEN_id] = Pisciv_S_Fish9_Nums_i;
	VERTind[FVS_id][9][DEN_id] = Pisciv_S_Fish10_Nums_i;
	
	VERTind[FVT_id][0][SN_id] = Pisciv_T_Fish1_StructN_i;
	VERTind[FVT_id][1][SN_id] = Pisciv_T_Fish2_StructN_i;
	VERTind[FVT_id][2][SN_id] = Pisciv_T_Fish3_StructN_i;
	VERTind[FVT_id][3][SN_id] = Pisciv_T_Fish4_StructN_i;
	VERTind[FVT_id][4][SN_id] = Pisciv_T_Fish5_StructN_i;
	VERTind[FVT_id][5][SN_id] = Pisciv_T_Fish6_StructN_i;
	VERTind[FVT_id][6][SN_id] = Pisciv_T_Fish7_StructN_i;
	VERTind[FVT_id][7][SN_id] = Pisciv_T_Fish8_StructN_i;
	VERTind[FVT_id][8][SN_id] = Pisciv_T_Fish9_StructN_i;
	VERTind[FVT_id][9][SN_id] = Pisciv_T_Fish10_StructN_i;
	VERTind[FVT_id][0][RN_id] = Pisciv_T_Fish1_ResN_i;
	VERTind[FVT_id][1][RN_id] = Pisciv_T_Fish2_ResN_i;
	VERTind[FVT_id][2][RN_id] = Pisciv_T_Fish3_ResN_i;
	VERTind[FVT_id][3][RN_id] = Pisciv_T_Fish4_ResN_i;
	VERTind[FVT_id][4][RN_id] = Pisciv_T_Fish5_ResN_i;
	VERTind[FVT_id][5][RN_id] = Pisciv_T_Fish6_ResN_i;
	VERTind[FVT_id][6][RN_id] = Pisciv_T_Fish7_ResN_i;
	VERTind[FVT_id][7][RN_id] = Pisciv_T_Fish8_ResN_i;
	VERTind[FVT_id][8][RN_id] = Pisciv_T_Fish9_ResN_i;
	VERTind[FVT_id][9][RN_id] = Pisciv_T_Fish10_ResN_i;
	VERTind[FVT_id][0][DEN_id] = Pisciv_T_Fish1_Nums_i;
	VERTind[FVT_id][1][DEN_id] = Pisciv_T_Fish2_Nums_i;
	VERTind[FVT_id][2][DEN_id] = Pisciv_T_Fish3_Nums_i;
	VERTind[FVT_id][3][DEN_id] = Pisciv_T_Fish4_Nums_i;
	VERTind[FVT_id][4][DEN_id] = Pisciv_T_Fish5_Nums_i;
	VERTind[FVT_id][5][DEN_id] = Pisciv_T_Fish6_Nums_i;
	VERTind[FVT_id][6][DEN_id] = Pisciv_T_Fish7_Nums_i;
	VERTind[FVT_id][7][DEN_id] = Pisciv_T_Fish8_Nums_i;
	VERTind[FVT_id][8][DEN_id] = Pisciv_T_Fish9_Nums_i;
	VERTind[FVT_id][9][DEN_id] = Pisciv_T_Fish10_Nums_i;

	VERTind[FVO_id][0][SN_id] = Pisciv_O_Fish1_StructN_i;
	VERTind[FVO_id][1][SN_id] = Pisciv_O_Fish2_StructN_i;
	VERTind[FVO_id][2][SN_id] = Pisciv_O_Fish3_StructN_i;
	VERTind[FVO_id][3][SN_id] = Pisciv_O_Fish4_StructN_i;
	VERTind[FVO_id][4][SN_id] = Pisciv_O_Fish5_StructN_i;
	VERTind[FVO_id][5][SN_id] = Pisciv_O_Fish6_StructN_i;
	VERTind[FVO_id][6][SN_id] = Pisciv_O_Fish7_StructN_i;
	VERTind[FVO_id][7][SN_id] = Pisciv_O_Fish8_StructN_i;
	VERTind[FVO_id][8][SN_id] = Pisciv_O_Fish9_StructN_i;
	VERTind[FVO_id][9][SN_id] = Pisciv_O_Fish10_StructN_i;
	VERTind[FVO_id][0][RN_id] = Pisciv_O_Fish1_ResN_i;
	VERTind[FVO_id][1][RN_id] = Pisciv_O_Fish2_ResN_i;
	VERTind[FVO_id][2][RN_id] = Pisciv_O_Fish3_ResN_i;
	VERTind[FVO_id][3][RN_id] = Pisciv_O_Fish4_ResN_i;
	VERTind[FVO_id][4][RN_id] = Pisciv_O_Fish5_ResN_i;
	VERTind[FVO_id][5][RN_id] = Pisciv_O_Fish6_ResN_i;
	VERTind[FVO_id][6][RN_id] = Pisciv_O_Fish7_ResN_i;
	VERTind[FVO_id][7][RN_id] = Pisciv_O_Fish8_ResN_i;
	VERTind[FVO_id][8][RN_id] = Pisciv_O_Fish9_ResN_i;
	VERTind[FVO_id][9][RN_id] = Pisciv_O_Fish10_ResN_i;
	VERTind[FVO_id][0][DEN_id] = Pisciv_O_Fish1_Nums_i;
	VERTind[FVO_id][1][DEN_id] = Pisciv_O_Fish2_Nums_i;
	VERTind[FVO_id][2][DEN_id] = Pisciv_O_Fish3_Nums_i;
	VERTind[FVO_id][3][DEN_id] = Pisciv_O_Fish4_Nums_i;
	VERTind[FVO_id][4][DEN_id] = Pisciv_O_Fish5_Nums_i;
	VERTind[FVO_id][5][DEN_id] = Pisciv_O_Fish6_Nums_i;
	VERTind[FVO_id][6][DEN_id] = Pisciv_O_Fish7_Nums_i;
	VERTind[FVO_id][7][DEN_id] = Pisciv_O_Fish8_Nums_i;
	VERTind[FVO_id][8][DEN_id] = Pisciv_O_Fish9_Nums_i;
	VERTind[FVO_id][9][DEN_id] = Pisciv_O_Fish10_Nums_i;
			
	VERTind[FVB_id][0][SN_id] = Pisciv_B_Fish1_StructN_i;
	VERTind[FVB_id][1][SN_id] = Pisciv_B_Fish2_StructN_i;
	VERTind[FVB_id][2][SN_id] = Pisciv_B_Fish3_StructN_i;
	VERTind[FVB_id][3][SN_id] = Pisciv_B_Fish4_StructN_i;
	VERTind[FVB_id][4][SN_id] = Pisciv_B_Fish5_StructN_i;
	VERTind[FVB_id][5][SN_id] = Pisciv_B_Fish6_StructN_i;
	VERTind[FVB_id][6][SN_id] = Pisciv_B_Fish7_StructN_i;
	VERTind[FVB_id][7][SN_id] = Pisciv_B_Fish8_StructN_i;
	VERTind[FVB_id][8][SN_id] = Pisciv_B_Fish9_StructN_i;
	VERTind[FVB_id][9][SN_id] = Pisciv_B_Fish10_StructN_i;
	VERTind[FVB_id][0][RN_id] = Pisciv_B_Fish1_ResN_i;
	VERTind[FVB_id][1][RN_id] = Pisciv_B_Fish2_ResN_i;
	VERTind[FVB_id][2][RN_id] = Pisciv_B_Fish3_ResN_i;
	VERTind[FVB_id][3][RN_id] = Pisciv_B_Fish4_ResN_i;
	VERTind[FVB_id][4][RN_id] = Pisciv_B_Fish5_ResN_i;
	VERTind[FVB_id][5][RN_id] = Pisciv_B_Fish6_ResN_i;
	VERTind[FVB_id][6][RN_id] = Pisciv_B_Fish7_ResN_i;
	VERTind[FVB_id][7][RN_id] = Pisciv_B_Fish8_ResN_i;
	VERTind[FVB_id][8][RN_id] = Pisciv_B_Fish9_ResN_i;
	VERTind[FVB_id][9][RN_id] = Pisciv_B_Fish10_ResN_i;
	VERTind[FVB_id][0][DEN_id] = Pisciv_B_Fish1_Nums_i;
	VERTind[FVB_id][1][DEN_id] = Pisciv_B_Fish2_Nums_i;
	VERTind[FVB_id][2][DEN_id] = Pisciv_B_Fish3_Nums_i;
	VERTind[FVB_id][3][DEN_id] = Pisciv_B_Fish4_Nums_i;
	VERTind[FVB_id][4][DEN_id] = Pisciv_B_Fish5_Nums_i;
	VERTind[FVB_id][5][DEN_id] = Pisciv_B_Fish6_Nums_i;
	VERTind[FVB_id][6][DEN_id] = Pisciv_B_Fish7_Nums_i;
	VERTind[FVB_id][7][DEN_id] = Pisciv_B_Fish8_Nums_i;
	VERTind[FVB_id][8][DEN_id] = Pisciv_B_Fish9_Nums_i;
	VERTind[FVB_id][9][DEN_id] = Pisciv_B_Fish10_Nums_i;

	VERTind[FMM_id][0][SN_id] = Mesopel_M_Fish1_StructN_i;
	VERTind[FMM_id][1][SN_id] = Mesopel_M_Fish2_StructN_i;
	VERTind[FMM_id][2][SN_id] = Mesopel_M_Fish3_StructN_i;
	VERTind[FMM_id][3][SN_id] = Mesopel_M_Fish4_StructN_i;
	VERTind[FMM_id][4][SN_id] = Mesopel_M_Fish5_StructN_i;
	VERTind[FMM_id][5][SN_id] = Mesopel_M_Fish6_StructN_i;
	VERTind[FMM_id][6][SN_id] = Mesopel_M_Fish7_StructN_i;
	VERTind[FMM_id][7][SN_id] = Mesopel_M_Fish8_StructN_i;
	VERTind[FMM_id][8][SN_id] = Mesopel_M_Fish9_StructN_i;
	VERTind[FMM_id][9][SN_id] = Mesopel_M_Fish10_StructN_i;
	VERTind[FMM_id][0][RN_id] = Mesopel_M_Fish1_ResN_i;
	VERTind[FMM_id][1][RN_id] = Mesopel_M_Fish2_ResN_i;
	VERTind[FMM_id][2][RN_id] = Mesopel_M_Fish3_ResN_i;
	VERTind[FMM_id][3][RN_id] = Mesopel_M_Fish4_ResN_i;
	VERTind[FMM_id][4][RN_id] = Mesopel_M_Fish5_ResN_i;
	VERTind[FMM_id][5][RN_id] = Mesopel_M_Fish6_ResN_i;
	VERTind[FMM_id][6][RN_id] = Mesopel_M_Fish7_ResN_i;
	VERTind[FMM_id][7][RN_id] = Mesopel_M_Fish8_ResN_i;
	VERTind[FMM_id][8][RN_id] = Mesopel_M_Fish9_ResN_i;
	VERTind[FMM_id][9][RN_id] = Mesopel_M_Fish10_ResN_i;
	VERTind[FMM_id][0][DEN_id] = Mesopel_M_Fish1_Nums_i;
	VERTind[FMM_id][1][DEN_id] = Mesopel_M_Fish2_Nums_i;
	VERTind[FMM_id][2][DEN_id] = Mesopel_M_Fish3_Nums_i;
	VERTind[FMM_id][3][DEN_id] = Mesopel_M_Fish4_Nums_i;
	VERTind[FMM_id][4][DEN_id] = Mesopel_M_Fish5_Nums_i;
	VERTind[FMM_id][5][DEN_id] = Mesopel_M_Fish6_Nums_i;
	VERTind[FMM_id][6][DEN_id] = Mesopel_M_Fish7_Nums_i;
	VERTind[FMM_id][7][DEN_id] = Mesopel_M_Fish8_Nums_i;
	VERTind[FMM_id][8][DEN_id] = Mesopel_M_Fish9_Nums_i;
	VERTind[FMM_id][9][DEN_id] = Mesopel_M_Fish10_Nums_i;

	VERTind[FMN_id][0][SN_id] = Mesopel_N_Fish1_StructN_i;
	VERTind[FMN_id][1][SN_id] = Mesopel_N_Fish2_StructN_i;
	VERTind[FMN_id][2][SN_id] = Mesopel_N_Fish3_StructN_i;
	VERTind[FMN_id][3][SN_id] = Mesopel_N_Fish4_StructN_i;
	VERTind[FMN_id][4][SN_id] = Mesopel_N_Fish5_StructN_i;
	VERTind[FMN_id][5][SN_id] = Mesopel_N_Fish6_StructN_i;
	VERTind[FMN_id][6][SN_id] = Mesopel_N_Fish7_StructN_i;
	VERTind[FMN_id][7][SN_id] = Mesopel_N_Fish8_StructN_i;
	VERTind[FMN_id][8][SN_id] = Mesopel_N_Fish9_StructN_i;
	VERTind[FMN_id][9][SN_id] = Mesopel_N_Fish10_StructN_i;
	VERTind[FMN_id][0][RN_id] = Mesopel_N_Fish1_ResN_i;
	VERTind[FMN_id][1][RN_id] = Mesopel_N_Fish2_ResN_i;
	VERTind[FMN_id][2][RN_id] = Mesopel_N_Fish3_ResN_i;
	VERTind[FMN_id][3][RN_id] = Mesopel_N_Fish4_ResN_i;
	VERTind[FMN_id][4][RN_id] = Mesopel_N_Fish5_ResN_i;
	VERTind[FMN_id][5][RN_id] = Mesopel_N_Fish6_ResN_i;
	VERTind[FMN_id][6][RN_id] = Mesopel_N_Fish7_ResN_i;
	VERTind[FMN_id][7][RN_id] = Mesopel_N_Fish8_ResN_i;
	VERTind[FMN_id][8][RN_id] = Mesopel_N_Fish9_ResN_i;
	VERTind[FMN_id][9][RN_id] = Mesopel_N_Fish10_ResN_i;
	VERTind[FMN_id][0][DEN_id] = Mesopel_N_Fish1_Nums_i;
	VERTind[FMN_id][1][DEN_id] = Mesopel_N_Fish2_Nums_i;
	VERTind[FMN_id][2][DEN_id] = Mesopel_N_Fish3_Nums_i;
	VERTind[FMN_id][3][DEN_id] = Mesopel_N_Fish4_Nums_i;
	VERTind[FMN_id][4][DEN_id] = Mesopel_N_Fish5_Nums_i;
	VERTind[FMN_id][5][DEN_id] = Mesopel_N_Fish6_Nums_i;
	VERTind[FMN_id][6][DEN_id] = Mesopel_N_Fish7_Nums_i;
	VERTind[FMN_id][7][DEN_id] = Mesopel_N_Fish8_Nums_i;
	VERTind[FMN_id][8][DEN_id] = Mesopel_N_Fish9_Nums_i;
	VERTind[FMN_id][9][DEN_id] = Mesopel_N_Fish10_Nums_i;

	VERTind[FBP_id][0][SN_id] = Benthopel_Fish1_StructN_i;
	VERTind[FBP_id][1][SN_id] = Benthopel_Fish2_StructN_i;
	VERTind[FBP_id][2][SN_id] = Benthopel_Fish3_StructN_i;
	VERTind[FBP_id][3][SN_id] = Benthopel_Fish4_StructN_i;
	VERTind[FBP_id][4][SN_id] = Benthopel_Fish5_StructN_i;
	VERTind[FBP_id][5][SN_id] = Benthopel_Fish6_StructN_i;
	VERTind[FBP_id][6][SN_id] = Benthopel_Fish7_StructN_i;
	VERTind[FBP_id][7][SN_id] = Benthopel_Fish8_StructN_i;
	VERTind[FBP_id][8][SN_id] = Benthopel_Fish9_StructN_i;
	VERTind[FBP_id][9][SN_id] = Benthopel_Fish10_StructN_i;
	VERTind[FBP_id][0][RN_id] = Benthopel_Fish1_ResN_i;
	VERTind[FBP_id][1][RN_id] = Benthopel_Fish2_ResN_i;
	VERTind[FBP_id][2][RN_id] = Benthopel_Fish3_ResN_i;
	VERTind[FBP_id][3][RN_id] = Benthopel_Fish4_ResN_i;
	VERTind[FBP_id][4][RN_id] = Benthopel_Fish5_ResN_i;
	VERTind[FBP_id][5][RN_id] = Benthopel_Fish6_ResN_i;
	VERTind[FBP_id][6][RN_id] = Benthopel_Fish7_ResN_i;
	VERTind[FBP_id][7][RN_id] = Benthopel_Fish8_ResN_i;
	VERTind[FBP_id][8][RN_id] = Benthopel_Fish9_ResN_i;
	VERTind[FBP_id][9][RN_id] = Benthopel_Fish10_ResN_i;
	VERTind[FBP_id][0][DEN_id] = Benthopel_Fish1_Nums_i;
	VERTind[FBP_id][1][DEN_id] = Benthopel_Fish2_Nums_i;
	VERTind[FBP_id][2][DEN_id] = Benthopel_Fish3_Nums_i;
	VERTind[FBP_id][3][DEN_id] = Benthopel_Fish4_Nums_i;
	VERTind[FBP_id][4][DEN_id] = Benthopel_Fish5_Nums_i;
	VERTind[FBP_id][5][DEN_id] = Benthopel_Fish6_Nums_i;
	VERTind[FBP_id][6][DEN_id] = Benthopel_Fish7_Nums_i;
	VERTind[FBP_id][7][DEN_id] = Benthopel_Fish8_Nums_i;
	VERTind[FBP_id][8][DEN_id] = Benthopel_Fish9_Nums_i;
	VERTind[FBP_id][9][DEN_id] = Benthopel_Fish10_Nums_i;
		
	VERTind[FDD_id][0][SN_id] = Demersal_D_Fish1_StructN_i;
	VERTind[FDD_id][1][SN_id] = Demersal_D_Fish2_StructN_i;
	VERTind[FDD_id][2][SN_id] = Demersal_D_Fish3_StructN_i;
	VERTind[FDD_id][3][SN_id] = Demersal_D_Fish4_StructN_i;
	VERTind[FDD_id][4][SN_id] = Demersal_D_Fish5_StructN_i;
	VERTind[FDD_id][5][SN_id] = Demersal_D_Fish6_StructN_i;
	VERTind[FDD_id][6][SN_id] = Demersal_D_Fish7_StructN_i;
	VERTind[FDD_id][7][SN_id] = Demersal_D_Fish8_StructN_i;
	VERTind[FDD_id][8][SN_id] = Demersal_D_Fish9_StructN_i;
	VERTind[FDD_id][9][SN_id] = Demersal_D_Fish10_StructN_i;
	VERTind[FDD_id][0][RN_id] = Demersal_D_Fish1_ResN_i;
	VERTind[FDD_id][1][RN_id] = Demersal_D_Fish2_ResN_i;
	VERTind[FDD_id][2][RN_id] = Demersal_D_Fish3_ResN_i;
	VERTind[FDD_id][3][RN_id] = Demersal_D_Fish4_ResN_i;
	VERTind[FDD_id][4][RN_id] = Demersal_D_Fish5_ResN_i;
	VERTind[FDD_id][5][RN_id] = Demersal_D_Fish6_ResN_i;
	VERTind[FDD_id][6][RN_id] = Demersal_D_Fish7_ResN_i;
	VERTind[FDD_id][7][RN_id] = Demersal_D_Fish8_ResN_i;
	VERTind[FDD_id][8][RN_id] = Demersal_D_Fish9_ResN_i;
	VERTind[FDD_id][9][RN_id] = Demersal_D_Fish10_ResN_i;
	VERTind[FDD_id][0][DEN_id] = Demersal_D_Fish1_Nums_i;
	VERTind[FDD_id][1][DEN_id] = Demersal_D_Fish2_Nums_i;
	VERTind[FDD_id][2][DEN_id] = Demersal_D_Fish3_Nums_i;
	VERTind[FDD_id][3][DEN_id] = Demersal_D_Fish4_Nums_i;
	VERTind[FDD_id][4][DEN_id] = Demersal_D_Fish5_Nums_i;
	VERTind[FDD_id][5][DEN_id] = Demersal_D_Fish6_Nums_i;
	VERTind[FDD_id][6][DEN_id] = Demersal_D_Fish7_Nums_i;
	VERTind[FDD_id][7][DEN_id] = Demersal_D_Fish8_Nums_i;
	VERTind[FDD_id][8][DEN_id] = Demersal_D_Fish9_Nums_i;
	VERTind[FDD_id][9][DEN_id] = Demersal_D_Fish10_Nums_i;
		
	VERTind[FDS_id][0][SN_id] = Demersal_S_Fish1_StructN_i;
	VERTind[FDS_id][1][SN_id] = Demersal_S_Fish2_StructN_i;
	VERTind[FDS_id][2][SN_id] = Demersal_S_Fish3_StructN_i;
	VERTind[FDS_id][3][SN_id] = Demersal_S_Fish4_StructN_i;
	VERTind[FDS_id][4][SN_id] = Demersal_S_Fish5_StructN_i;
	VERTind[FDS_id][5][SN_id] = Demersal_S_Fish6_StructN_i;
	VERTind[FDS_id][6][SN_id] = Demersal_S_Fish7_StructN_i;
	VERTind[FDS_id][7][SN_id] = Demersal_S_Fish8_StructN_i;
	VERTind[FDS_id][8][SN_id] = Demersal_S_Fish9_StructN_i;
	VERTind[FDS_id][9][SN_id] = Demersal_S_Fish10_StructN_i;
	VERTind[FDS_id][0][RN_id] = Demersal_S_Fish1_ResN_i;
	VERTind[FDS_id][1][RN_id] = Demersal_S_Fish2_ResN_i;
	VERTind[FDS_id][2][RN_id] = Demersal_S_Fish3_ResN_i;
	VERTind[FDS_id][3][RN_id] = Demersal_S_Fish4_ResN_i;
	VERTind[FDS_id][4][RN_id] = Demersal_S_Fish5_ResN_i;
	VERTind[FDS_id][5][RN_id] = Demersal_S_Fish6_ResN_i;
	VERTind[FDS_id][6][RN_id] = Demersal_S_Fish7_ResN_i;
	VERTind[FDS_id][7][RN_id] = Demersal_S_Fish8_ResN_i;
	VERTind[FDS_id][8][RN_id] = Demersal_S_Fish9_ResN_i;
	VERTind[FDS_id][9][RN_id] = Demersal_S_Fish10_ResN_i;
	VERTind[FDS_id][0][DEN_id] = Demersal_S_Fish1_Nums_i;
	VERTind[FDS_id][1][DEN_id] = Demersal_S_Fish2_Nums_i;
	VERTind[FDS_id][2][DEN_id] = Demersal_S_Fish3_Nums_i;
	VERTind[FDS_id][3][DEN_id] = Demersal_S_Fish4_Nums_i;
	VERTind[FDS_id][4][DEN_id] = Demersal_S_Fish5_Nums_i;
	VERTind[FDS_id][5][DEN_id] = Demersal_S_Fish6_Nums_i;
	VERTind[FDS_id][6][DEN_id] = Demersal_S_Fish7_Nums_i;
	VERTind[FDS_id][7][DEN_id] = Demersal_S_Fish8_Nums_i;
	VERTind[FDS_id][8][DEN_id] = Demersal_S_Fish9_Nums_i;
	VERTind[FDS_id][9][DEN_id] = Demersal_S_Fish10_Nums_i;
		
	VERTind[FDB_id][0][SN_id] = Demersal_B_Fish1_StructN_i;
	VERTind[FDB_id][1][SN_id] = Demersal_B_Fish2_StructN_i;
	VERTind[FDB_id][2][SN_id] = Demersal_B_Fish3_StructN_i;
	VERTind[FDB_id][3][SN_id] = Demersal_B_Fish4_StructN_i;
	VERTind[FDB_id][4][SN_id] = Demersal_B_Fish5_StructN_i;
	VERTind[FDB_id][5][SN_id] = Demersal_B_Fish6_StructN_i;
	VERTind[FDB_id][6][SN_id] = Demersal_B_Fish7_StructN_i;
	VERTind[FDB_id][7][SN_id] = Demersal_B_Fish8_StructN_i;
	VERTind[FDB_id][8][SN_id] = Demersal_B_Fish9_StructN_i;
	VERTind[FDB_id][9][SN_id] = Demersal_B_Fish10_StructN_i;
	VERTind[FDB_id][0][RN_id] = Demersal_B_Fish1_ResN_i;
	VERTind[FDB_id][1][RN_id] = Demersal_B_Fish2_ResN_i;
	VERTind[FDB_id][2][RN_id] = Demersal_B_Fish3_ResN_i;
	VERTind[FDB_id][3][RN_id] = Demersal_B_Fish4_ResN_i;
	VERTind[FDB_id][4][RN_id] = Demersal_B_Fish5_ResN_i;
	VERTind[FDB_id][5][RN_id] = Demersal_B_Fish6_ResN_i;
	VERTind[FDB_id][6][RN_id] = Demersal_B_Fish7_ResN_i;
	VERTind[FDB_id][7][RN_id] = Demersal_B_Fish8_ResN_i;
	VERTind[FDB_id][8][RN_id] = Demersal_B_Fish9_ResN_i;
	VERTind[FDB_id][9][RN_id] = Demersal_B_Fish10_ResN_i;
	VERTind[FDB_id][0][DEN_id] = Demersal_B_Fish1_Nums_i;
	VERTind[FDB_id][1][DEN_id] = Demersal_B_Fish2_Nums_i;
	VERTind[FDB_id][2][DEN_id] = Demersal_B_Fish3_Nums_i;
	VERTind[FDB_id][3][DEN_id] = Demersal_B_Fish4_Nums_i;
	VERTind[FDB_id][4][DEN_id] = Demersal_B_Fish5_Nums_i;
	VERTind[FDB_id][5][DEN_id] = Demersal_B_Fish6_Nums_i;
	VERTind[FDB_id][6][DEN_id] = Demersal_B_Fish7_Nums_i;
	VERTind[FDB_id][7][DEN_id] = Demersal_B_Fish8_Nums_i;
	VERTind[FDB_id][8][DEN_id] = Demersal_B_Fish9_Nums_i;
	VERTind[FDB_id][9][DEN_id] = Demersal_B_Fish10_Nums_i;
		
	VERTind[FDC_id][0][SN_id] = Demersal_DC_Fish1_StructN_i;
	VERTind[FDC_id][1][SN_id] = Demersal_DC_Fish2_StructN_i;
	VERTind[FDC_id][2][SN_id] = Demersal_DC_Fish3_StructN_i;
	VERTind[FDC_id][3][SN_id] = Demersal_DC_Fish4_StructN_i;
	VERTind[FDC_id][4][SN_id] = Demersal_DC_Fish5_StructN_i;
	VERTind[FDC_id][5][SN_id] = Demersal_DC_Fish6_StructN_i;
	VERTind[FDC_id][6][SN_id] = Demersal_DC_Fish7_StructN_i;
	VERTind[FDC_id][7][SN_id] = Demersal_DC_Fish8_StructN_i;
	VERTind[FDC_id][8][SN_id] = Demersal_DC_Fish9_StructN_i;
	VERTind[FDC_id][9][SN_id] = Demersal_DC_Fish10_StructN_i;
	VERTind[FDC_id][0][RN_id] = Demersal_DC_Fish1_ResN_i;
	VERTind[FDC_id][1][RN_id] = Demersal_DC_Fish2_ResN_i;
	VERTind[FDC_id][2][RN_id] = Demersal_DC_Fish3_ResN_i;
	VERTind[FDC_id][3][RN_id] = Demersal_DC_Fish4_ResN_i;
	VERTind[FDC_id][4][RN_id] = Demersal_DC_Fish5_ResN_i;
	VERTind[FDC_id][5][RN_id] = Demersal_DC_Fish6_ResN_i;
	VERTind[FDC_id][6][RN_id] = Demersal_DC_Fish7_ResN_i;
	VERTind[FDC_id][7][RN_id] = Demersal_DC_Fish8_ResN_i;
	VERTind[FDC_id][8][RN_id] = Demersal_DC_Fish9_ResN_i;
	VERTind[FDC_id][9][RN_id] = Demersal_DC_Fish10_ResN_i;
	VERTind[FDC_id][0][DEN_id] = Demersal_DC_Fish1_Nums_i;
	VERTind[FDC_id][1][DEN_id] = Demersal_DC_Fish2_Nums_i;
	VERTind[FDC_id][2][DEN_id] = Demersal_DC_Fish3_Nums_i;
	VERTind[FDC_id][3][DEN_id] = Demersal_DC_Fish4_Nums_i;
	VERTind[FDC_id][4][DEN_id] = Demersal_DC_Fish5_Nums_i;
	VERTind[FDC_id][5][DEN_id] = Demersal_DC_Fish6_Nums_i;
	VERTind[FDC_id][6][DEN_id] = Demersal_DC_Fish7_Nums_i;
	VERTind[FDC_id][7][DEN_id] = Demersal_DC_Fish8_Nums_i;
	VERTind[FDC_id][8][DEN_id] = Demersal_DC_Fish9_Nums_i;
	VERTind[FDC_id][9][DEN_id] = Demersal_DC_Fish10_Nums_i;

	VERTind[FDO_id][0][SN_id] = Demersal_O_Fish1_StructN_i;
	VERTind[FDO_id][1][SN_id] = Demersal_O_Fish2_StructN_i;
	VERTind[FDO_id][2][SN_id] = Demersal_O_Fish3_StructN_i;
	VERTind[FDO_id][3][SN_id] = Demersal_O_Fish4_StructN_i;
	VERTind[FDO_id][4][SN_id] = Demersal_O_Fish5_StructN_i;
	VERTind[FDO_id][5][SN_id] = Demersal_O_Fish6_StructN_i;
	VERTind[FDO_id][6][SN_id] = Demersal_O_Fish7_StructN_i;
	VERTind[FDO_id][7][SN_id] = Demersal_O_Fish8_StructN_i;
	VERTind[FDO_id][8][SN_id] = Demersal_O_Fish9_StructN_i;
	VERTind[FDO_id][9][SN_id] = Demersal_O_Fish10_StructN_i;
	VERTind[FDO_id][0][RN_id] = Demersal_O_Fish1_ResN_i;
	VERTind[FDO_id][1][RN_id] = Demersal_O_Fish2_ResN_i;
	VERTind[FDO_id][2][RN_id] = Demersal_O_Fish3_ResN_i;
	VERTind[FDO_id][3][RN_id] = Demersal_O_Fish4_ResN_i;
	VERTind[FDO_id][4][RN_id] = Demersal_O_Fish5_ResN_i;
	VERTind[FDO_id][5][RN_id] = Demersal_O_Fish6_ResN_i;
	VERTind[FDO_id][6][RN_id] = Demersal_O_Fish7_ResN_i;
	VERTind[FDO_id][7][RN_id] = Demersal_O_Fish8_ResN_i;
	VERTind[FDO_id][8][RN_id] = Demersal_O_Fish9_ResN_i;
	VERTind[FDO_id][9][RN_id] = Demersal_O_Fish10_ResN_i;
	VERTind[FDO_id][0][DEN_id] = Demersal_O_Fish1_Nums_i;
	VERTind[FDO_id][1][DEN_id] = Demersal_O_Fish2_Nums_i;
	VERTind[FDO_id][2][DEN_id] = Demersal_O_Fish3_Nums_i;
	VERTind[FDO_id][3][DEN_id] = Demersal_O_Fish4_Nums_i;
	VERTind[FDO_id][4][DEN_id] = Demersal_O_Fish5_Nums_i;
	VERTind[FDO_id][5][DEN_id] = Demersal_O_Fish6_Nums_i;
	VERTind[FDO_id][6][DEN_id] = Demersal_O_Fish7_Nums_i;
	VERTind[FDO_id][7][DEN_id] = Demersal_O_Fish8_Nums_i;
	VERTind[FDO_id][8][DEN_id] = Demersal_O_Fish9_Nums_i;
	VERTind[FDO_id][9][DEN_id] = Demersal_O_Fish10_Nums_i;
		
	VERTind[FDE_id][0][SN_id] = Demersal_E_Fish1_StructN_i;
	VERTind[FDE_id][1][SN_id] = Demersal_E_Fish2_StructN_i;
	VERTind[FDE_id][2][SN_id] = Demersal_E_Fish3_StructN_i;
	VERTind[FDE_id][3][SN_id] = Demersal_E_Fish4_StructN_i;
	VERTind[FDE_id][4][SN_id] = Demersal_E_Fish5_StructN_i;
	VERTind[FDE_id][5][SN_id] = Demersal_E_Fish6_StructN_i;
	VERTind[FDE_id][6][SN_id] = Demersal_E_Fish7_StructN_i;
	VERTind[FDE_id][7][SN_id] = Demersal_E_Fish8_StructN_i;
	VERTind[FDE_id][8][SN_id] = Demersal_E_Fish9_StructN_i;
	VERTind[FDE_id][9][SN_id] = Demersal_E_Fish10_StructN_i;
	VERTind[FDE_id][0][RN_id] = Demersal_E_Fish1_ResN_i;
	VERTind[FDE_id][1][RN_id] = Demersal_E_Fish2_ResN_i;
	VERTind[FDE_id][2][RN_id] = Demersal_E_Fish3_ResN_i;
	VERTind[FDE_id][3][RN_id] = Demersal_E_Fish4_ResN_i;
	VERTind[FDE_id][4][RN_id] = Demersal_E_Fish5_ResN_i;
	VERTind[FDE_id][5][RN_id] = Demersal_E_Fish6_ResN_i;
	VERTind[FDE_id][6][RN_id] = Demersal_E_Fish7_ResN_i;
	VERTind[FDE_id][7][RN_id] = Demersal_E_Fish8_ResN_i;
	VERTind[FDE_id][8][RN_id] = Demersal_E_Fish9_ResN_i;
	VERTind[FDE_id][9][RN_id] = Demersal_E_Fish10_ResN_i;
	VERTind[FDE_id][0][DEN_id] = Demersal_E_Fish1_Nums_i;
	VERTind[FDE_id][1][DEN_id] = Demersal_E_Fish2_Nums_i;
	VERTind[FDE_id][2][DEN_id] = Demersal_E_Fish3_Nums_i;
	VERTind[FDE_id][3][DEN_id] = Demersal_E_Fish4_Nums_i;
	VERTind[FDE_id][4][DEN_id] = Demersal_E_Fish5_Nums_i;
	VERTind[FDE_id][5][DEN_id] = Demersal_E_Fish6_Nums_i;
	VERTind[FDE_id][6][DEN_id] = Demersal_E_Fish7_Nums_i;
	VERTind[FDE_id][7][DEN_id] = Demersal_E_Fish8_Nums_i;
	VERTind[FDE_id][8][DEN_id] = Demersal_E_Fish9_Nums_i;
	VERTind[FDE_id][9][DEN_id] = Demersal_E_Fish10_Nums_i;
		
	VERTind[FDF_id][0][SN_id] = Demersal_F_Fish1_StructN_i;
	VERTind[FDF_id][1][SN_id] = Demersal_F_Fish2_StructN_i;
	VERTind[FDF_id][2][SN_id] = Demersal_F_Fish3_StructN_i;
	VERTind[FDF_id][3][SN_id] = Demersal_F_Fish4_StructN_i;
	VERTind[FDF_id][4][SN_id] = Demersal_F_Fish5_StructN_i;
	VERTind[FDF_id][5][SN_id] = Demersal_F_Fish6_StructN_i;
	VERTind[FDF_id][6][SN_id] = Demersal_F_Fish7_StructN_i;
	VERTind[FDF_id][7][SN_id] = Demersal_F_Fish8_StructN_i;
	VERTind[FDF_id][8][SN_id] = Demersal_F_Fish9_StructN_i;
	VERTind[FDF_id][9][SN_id] = Demersal_F_Fish10_StructN_i;
	VERTind[FDF_id][0][RN_id] = Demersal_F_Fish1_ResN_i;
	VERTind[FDF_id][1][RN_id] = Demersal_F_Fish2_ResN_i;
	VERTind[FDF_id][2][RN_id] = Demersal_F_Fish3_ResN_i;
	VERTind[FDF_id][3][RN_id] = Demersal_F_Fish4_ResN_i;
	VERTind[FDF_id][4][RN_id] = Demersal_F_Fish5_ResN_i;
	VERTind[FDF_id][5][RN_id] = Demersal_F_Fish6_ResN_i;
	VERTind[FDF_id][6][RN_id] = Demersal_F_Fish7_ResN_i;
	VERTind[FDF_id][7][RN_id] = Demersal_F_Fish8_ResN_i;
	VERTind[FDF_id][8][RN_id] = Demersal_F_Fish9_ResN_i;
	VERTind[FDF_id][9][RN_id] = Demersal_F_Fish10_ResN_i;
	VERTind[FDF_id][0][DEN_id] = Demersal_F_Fish1_Nums_i;
	VERTind[FDF_id][1][DEN_id] = Demersal_F_Fish2_Nums_i;
	VERTind[FDF_id][2][DEN_id] = Demersal_F_Fish3_Nums_i;
	VERTind[FDF_id][3][DEN_id] = Demersal_F_Fish4_Nums_i;
	VERTind[FDF_id][4][DEN_id] = Demersal_F_Fish5_Nums_i;
	VERTind[FDF_id][5][DEN_id] = Demersal_F_Fish6_Nums_i;
	VERTind[FDF_id][6][DEN_id] = Demersal_F_Fish7_Nums_i;
	VERTind[FDF_id][7][DEN_id] = Demersal_F_Fish8_Nums_i;
	VERTind[FDF_id][8][DEN_id] = Demersal_F_Fish9_Nums_i;
	VERTind[FDF_id][9][DEN_id] = Demersal_F_Fish10_Nums_i;
		
	VERTind[FDM_id][0][SN_id] = Demersal_M_Fish1_StructN_i;
	VERTind[FDM_id][1][SN_id] = Demersal_M_Fish2_StructN_i;
	VERTind[FDM_id][2][SN_id] = Demersal_M_Fish3_StructN_i;
	VERTind[FDM_id][3][SN_id] = Demersal_M_Fish4_StructN_i;
	VERTind[FDM_id][4][SN_id] = Demersal_M_Fish5_StructN_i;
	VERTind[FDM_id][5][SN_id] = Demersal_M_Fish6_StructN_i;
	VERTind[FDM_id][6][SN_id] = Demersal_M_Fish7_StructN_i;
	VERTind[FDM_id][7][SN_id] = Demersal_M_Fish8_StructN_i;
	VERTind[FDM_id][8][SN_id] = Demersal_M_Fish9_StructN_i;
	VERTind[FDM_id][9][SN_id] = Demersal_M_Fish10_StructN_i;
	VERTind[FDM_id][0][RN_id] = Demersal_M_Fish1_ResN_i;
	VERTind[FDM_id][1][RN_id] = Demersal_M_Fish2_ResN_i;
	VERTind[FDM_id][2][RN_id] = Demersal_M_Fish3_ResN_i;
	VERTind[FDM_id][3][RN_id] = Demersal_M_Fish4_ResN_i;
	VERTind[FDM_id][4][RN_id] = Demersal_M_Fish5_ResN_i;
	VERTind[FDM_id][5][RN_id] = Demersal_M_Fish6_ResN_i;
	VERTind[FDM_id][6][RN_id] = Demersal_M_Fish7_ResN_i;
	VERTind[FDM_id][7][RN_id] = Demersal_M_Fish8_ResN_i;
	VERTind[FDM_id][8][RN_id] = Demersal_M_Fish9_ResN_i;
	VERTind[FDM_id][9][RN_id] = Demersal_M_Fish10_ResN_i;
	VERTind[FDM_id][0][DEN_id] = Demersal_M_Fish1_Nums_i;
	VERTind[FDM_id][1][DEN_id] = Demersal_M_Fish2_Nums_i;
	VERTind[FDM_id][2][DEN_id] = Demersal_M_Fish3_Nums_i;
	VERTind[FDM_id][3][DEN_id] = Demersal_M_Fish4_Nums_i;
	VERTind[FDM_id][4][DEN_id] = Demersal_M_Fish5_Nums_i;
	VERTind[FDM_id][5][DEN_id] = Demersal_M_Fish6_Nums_i;
	VERTind[FDM_id][6][DEN_id] = Demersal_M_Fish7_Nums_i;
	VERTind[FDM_id][7][DEN_id] = Demersal_M_Fish8_Nums_i;
	VERTind[FDM_id][8][DEN_id] = Demersal_M_Fish9_Nums_i;
	VERTind[FDM_id][9][DEN_id] = Demersal_M_Fish10_Nums_i;
	
	VERTind[FDP_id][0][SN_id] = Demersal_P_Fish1_StructN_i;
	VERTind[FDP_id][1][SN_id] = Demersal_P_Fish2_StructN_i;
	VERTind[FDP_id][2][SN_id] = Demersal_P_Fish3_StructN_i;
	VERTind[FDP_id][3][SN_id] = Demersal_P_Fish4_StructN_i;
	VERTind[FDP_id][4][SN_id] = Demersal_P_Fish5_StructN_i;
	VERTind[FDP_id][5][SN_id] = Demersal_P_Fish6_StructN_i;
	VERTind[FDP_id][6][SN_id] = Demersal_P_Fish7_StructN_i;
	VERTind[FDP_id][7][SN_id] = Demersal_P_Fish8_StructN_i;
	VERTind[FDP_id][8][SN_id] = Demersal_P_Fish9_StructN_i;
	VERTind[FDP_id][9][SN_id] = Demersal_P_Fish10_StructN_i;
	VERTind[FDP_id][0][RN_id] = Demersal_P_Fish1_ResN_i;
	VERTind[FDP_id][1][RN_id] = Demersal_P_Fish2_ResN_i;
	VERTind[FDP_id][2][RN_id] = Demersal_P_Fish3_ResN_i;
	VERTind[FDP_id][3][RN_id] = Demersal_P_Fish4_ResN_i;
	VERTind[FDP_id][4][RN_id] = Demersal_P_Fish5_ResN_i;
	VERTind[FDP_id][5][RN_id] = Demersal_P_Fish6_ResN_i;
	VERTind[FDP_id][6][RN_id] = Demersal_P_Fish7_ResN_i;
	VERTind[FDP_id][7][RN_id] = Demersal_P_Fish8_ResN_i;
	VERTind[FDP_id][8][RN_id] = Demersal_P_Fish9_ResN_i;
	VERTind[FDP_id][9][RN_id] = Demersal_P_Fish10_ResN_i;
	VERTind[FDP_id][0][DEN_id] = Demersal_P_Fish1_Nums_i;
	VERTind[FDP_id][1][DEN_id] = Demersal_P_Fish2_Nums_i;
	VERTind[FDP_id][2][DEN_id] = Demersal_P_Fish3_Nums_i;
	VERTind[FDP_id][3][DEN_id] = Demersal_P_Fish4_Nums_i;
	VERTind[FDP_id][4][DEN_id] = Demersal_P_Fish5_Nums_i;
	VERTind[FDP_id][5][DEN_id] = Demersal_P_Fish6_Nums_i;
	VERTind[FDP_id][6][DEN_id] = Demersal_P_Fish7_Nums_i;
	VERTind[FDP_id][7][DEN_id] = Demersal_P_Fish8_Nums_i;
	VERTind[FDP_id][8][DEN_id] = Demersal_P_Fish9_Nums_i;
	VERTind[FDP_id][9][DEN_id] = Demersal_P_Fish10_Nums_i;
	
	VERTind[SHD_id][0][SN_id] = Shark_D1_StructN_i;
	VERTind[SHD_id][1][SN_id] = Shark_D2_StructN_i;
	VERTind[SHD_id][2][SN_id] = Shark_D3_StructN_i;
	VERTind[SHD_id][3][SN_id] = Shark_D4_StructN_i;
	VERTind[SHD_id][4][SN_id] = Shark_D5_StructN_i;
	VERTind[SHD_id][5][SN_id] = Shark_D6_StructN_i;
	VERTind[SHD_id][6][SN_id] = Shark_D7_StructN_i;
	VERTind[SHD_id][7][SN_id] = Shark_D8_StructN_i;
	VERTind[SHD_id][8][SN_id] = Shark_D9_StructN_i;
	VERTind[SHD_id][9][SN_id] = Shark_D10_StructN_i;
	VERTind[SHD_id][0][RN_id] = Shark_D1_ResN_i;
	VERTind[SHD_id][1][RN_id] = Shark_D2_ResN_i;
	VERTind[SHD_id][2][RN_id] = Shark_D3_ResN_i;
	VERTind[SHD_id][3][RN_id] = Shark_D4_ResN_i;
	VERTind[SHD_id][4][RN_id] = Shark_D5_ResN_i;
	VERTind[SHD_id][5][RN_id] = Shark_D6_ResN_i;
	VERTind[SHD_id][6][RN_id] = Shark_D7_ResN_i;
	VERTind[SHD_id][7][RN_id] = Shark_D8_ResN_i;
	VERTind[SHD_id][8][RN_id] = Shark_D9_ResN_i;
	VERTind[SHD_id][9][RN_id] = Shark_D10_ResN_i;
	VERTind[SHD_id][0][DEN_id] = Shark_D1_Nums_i;
	VERTind[SHD_id][1][DEN_id] = Shark_D2_Nums_i;
	VERTind[SHD_id][2][DEN_id] = Shark_D3_Nums_i;
	VERTind[SHD_id][3][DEN_id] = Shark_D4_Nums_i;
	VERTind[SHD_id][4][DEN_id] = Shark_D5_Nums_i;
	VERTind[SHD_id][5][DEN_id] = Shark_D6_Nums_i;
	VERTind[SHD_id][6][DEN_id] = Shark_D7_Nums_i;
	VERTind[SHD_id][7][DEN_id] = Shark_D8_Nums_i;
	VERTind[SHD_id][8][DEN_id] = Shark_D9_Nums_i;
	VERTind[SHD_id][9][DEN_id] = Shark_D10_Nums_i;
		
	VERTind[SHC_id][0][SN_id] = Shark_C1_StructN_i;
	VERTind[SHC_id][1][SN_id] = Shark_C2_StructN_i;
	VERTind[SHC_id][2][SN_id] = Shark_C3_StructN_i;
	VERTind[SHC_id][3][SN_id] = Shark_C4_StructN_i;
	VERTind[SHC_id][4][SN_id] = Shark_C5_StructN_i;
	VERTind[SHC_id][5][SN_id] = Shark_C6_StructN_i;
	VERTind[SHC_id][6][SN_id] = Shark_C7_StructN_i;
	VERTind[SHC_id][7][SN_id] = Shark_C8_StructN_i;
	VERTind[SHC_id][8][SN_id] = Shark_C9_StructN_i;
	VERTind[SHC_id][9][SN_id] = Shark_C10_StructN_i;
	VERTind[SHC_id][0][RN_id] = Shark_C1_ResN_i;
	VERTind[SHC_id][1][RN_id] = Shark_C2_ResN_i;
	VERTind[SHC_id][2][RN_id] = Shark_C3_ResN_i;
	VERTind[SHC_id][3][RN_id] = Shark_C4_ResN_i;
	VERTind[SHC_id][4][RN_id] = Shark_C5_ResN_i;
	VERTind[SHC_id][5][RN_id] = Shark_C6_ResN_i;
	VERTind[SHC_id][6][RN_id] = Shark_C7_ResN_i;
	VERTind[SHC_id][7][RN_id] = Shark_C8_ResN_i;
	VERTind[SHC_id][8][RN_id] = Shark_C9_ResN_i;
	VERTind[SHC_id][9][RN_id] = Shark_C10_ResN_i;
	VERTind[SHC_id][0][DEN_id] = Shark_C1_Nums_i;
	VERTind[SHC_id][1][DEN_id] = Shark_C2_Nums_i;
	VERTind[SHC_id][2][DEN_id] = Shark_C3_Nums_i;
	VERTind[SHC_id][3][DEN_id] = Shark_C4_Nums_i;
	VERTind[SHC_id][4][DEN_id] = Shark_C5_Nums_i;
	VERTind[SHC_id][5][DEN_id] = Shark_C6_Nums_i;
	VERTind[SHC_id][6][DEN_id] = Shark_C7_Nums_i;
	VERTind[SHC_id][7][DEN_id] = Shark_C8_Nums_i;
	VERTind[SHC_id][8][DEN_id] = Shark_C9_Nums_i;
	VERTind[SHC_id][9][DEN_id] = Shark_C10_Nums_i;
		
	VERTind[SHB_id][0][SN_id] = Shark_B1_StructN_i;
	VERTind[SHB_id][1][SN_id] = Shark_B2_StructN_i;
	VERTind[SHB_id][2][SN_id] = Shark_B3_StructN_i;
	VERTind[SHB_id][3][SN_id] = Shark_B4_StructN_i;
	VERTind[SHB_id][4][SN_id] = Shark_B5_StructN_i;
	VERTind[SHB_id][5][SN_id] = Shark_B6_StructN_i;
	VERTind[SHB_id][6][SN_id] = Shark_B7_StructN_i;
	VERTind[SHB_id][7][SN_id] = Shark_B8_StructN_i;
	VERTind[SHB_id][8][SN_id] = Shark_B9_StructN_i;
	VERTind[SHB_id][9][SN_id] = Shark_B10_StructN_i;
	VERTind[SHB_id][0][RN_id] = Shark_B1_ResN_i;
	VERTind[SHB_id][1][RN_id] = Shark_B2_ResN_i;
	VERTind[SHB_id][2][RN_id] = Shark_B3_ResN_i;
	VERTind[SHB_id][3][RN_id] = Shark_B4_ResN_i;
	VERTind[SHB_id][4][RN_id] = Shark_B5_ResN_i;
	VERTind[SHB_id][5][RN_id] = Shark_B6_ResN_i;
	VERTind[SHB_id][6][RN_id] = Shark_B7_ResN_i;
	VERTind[SHB_id][7][RN_id] = Shark_B8_ResN_i;
	VERTind[SHB_id][8][RN_id] = Shark_B9_ResN_i;
	VERTind[SHB_id][9][RN_id] = Shark_B10_ResN_i;
	VERTind[SHB_id][0][DEN_id] = Shark_B1_Nums_i;
	VERTind[SHB_id][1][DEN_id] = Shark_B2_Nums_i;
	VERTind[SHB_id][2][DEN_id] = Shark_B3_Nums_i;
	VERTind[SHB_id][3][DEN_id] = Shark_B4_Nums_i;
	VERTind[SHB_id][4][DEN_id] = Shark_B5_Nums_i;
	VERTind[SHB_id][5][DEN_id] = Shark_B6_Nums_i;
	VERTind[SHB_id][6][DEN_id] = Shark_B7_Nums_i;
	VERTind[SHB_id][7][DEN_id] = Shark_B8_Nums_i;
	VERTind[SHB_id][8][DEN_id] = Shark_B9_Nums_i;
	VERTind[SHB_id][9][DEN_id] = Shark_B10_Nums_i;

	VERTind[SHP_id][0][SN_id] = Shark_P1_StructN_i;
	VERTind[SHP_id][1][SN_id] = Shark_P2_StructN_i;
	VERTind[SHP_id][2][SN_id] = Shark_P3_StructN_i;
	VERTind[SHP_id][3][SN_id] = Shark_P4_StructN_i;
	VERTind[SHP_id][4][SN_id] = Shark_P5_StructN_i;
	VERTind[SHP_id][5][SN_id] = Shark_P6_StructN_i;
	VERTind[SHP_id][6][SN_id] = Shark_P7_StructN_i;
	VERTind[SHP_id][7][SN_id] = Shark_P8_StructN_i;
	VERTind[SHP_id][8][SN_id] = Shark_P9_StructN_i;
	VERTind[SHP_id][9][SN_id] = Shark_P10_StructN_i;
	VERTind[SHP_id][0][RN_id] = Shark_P1_ResN_i;
	VERTind[SHP_id][1][RN_id] = Shark_P2_ResN_i;
	VERTind[SHP_id][2][RN_id] = Shark_P3_ResN_i;
	VERTind[SHP_id][3][RN_id] = Shark_P4_ResN_i;
	VERTind[SHP_id][4][RN_id] = Shark_P5_ResN_i;
	VERTind[SHP_id][5][RN_id] = Shark_P6_ResN_i;
	VERTind[SHP_id][6][RN_id] = Shark_P7_ResN_i;
	VERTind[SHP_id][7][RN_id] = Shark_P8_ResN_i;
	VERTind[SHP_id][8][RN_id] = Shark_P9_ResN_i;
	VERTind[SHP_id][9][RN_id] = Shark_P10_ResN_i;
	VERTind[SHP_id][0][DEN_id] = Shark_P1_Nums_i;
	VERTind[SHP_id][1][DEN_id] = Shark_P2_Nums_i;
	VERTind[SHP_id][2][DEN_id] = Shark_P3_Nums_i;
	VERTind[SHP_id][3][DEN_id] = Shark_P4_Nums_i;
	VERTind[SHP_id][4][DEN_id] = Shark_P5_Nums_i;
	VERTind[SHP_id][5][DEN_id] = Shark_P6_Nums_i;
	VERTind[SHP_id][6][DEN_id] = Shark_P7_Nums_i;
	VERTind[SHP_id][7][DEN_id] = Shark_P8_Nums_i;
	VERTind[SHP_id][8][DEN_id] = Shark_P9_Nums_i;
	VERTind[SHP_id][9][DEN_id] = Shark_P10_Nums_i;
		
	VERTind[SHR_id][0][SN_id] = Shark_R1_StructN_i;
	VERTind[SHR_id][1][SN_id] = Shark_R2_StructN_i;
	VERTind[SHR_id][2][SN_id] = Shark_R3_StructN_i;
	VERTind[SHR_id][3][SN_id] = Shark_R4_StructN_i;
	VERTind[SHR_id][4][SN_id] = Shark_R5_StructN_i;
	VERTind[SHR_id][5][SN_id] = Shark_R6_StructN_i;
	VERTind[SHR_id][6][SN_id] = Shark_R7_StructN_i;
	VERTind[SHR_id][7][SN_id] = Shark_R8_StructN_i;
	VERTind[SHR_id][8][SN_id] = Shark_R9_StructN_i;
	VERTind[SHR_id][9][SN_id] = Shark_R10_StructN_i;
	VERTind[SHR_id][0][RN_id] = Shark_R1_ResN_i;
	VERTind[SHR_id][1][RN_id] = Shark_R2_ResN_i;
	VERTind[SHR_id][2][RN_id] = Shark_R3_ResN_i;
	VERTind[SHR_id][3][RN_id] = Shark_R4_ResN_i;
	VERTind[SHR_id][4][RN_id] = Shark_R5_ResN_i;
	VERTind[SHR_id][5][RN_id] = Shark_R6_ResN_i;
	VERTind[SHR_id][6][RN_id] = Shark_R7_ResN_i;
	VERTind[SHR_id][7][RN_id] = Shark_R8_ResN_i;
	VERTind[SHR_id][8][RN_id] = Shark_R9_ResN_i;
	VERTind[SHR_id][9][RN_id] = Shark_R10_ResN_i;
	VERTind[SHR_id][0][DEN_id] = Shark_R1_Nums_i;
	VERTind[SHR_id][1][DEN_id] = Shark_R2_Nums_i;
	VERTind[SHR_id][2][DEN_id] = Shark_R3_Nums_i;
	VERTind[SHR_id][3][DEN_id] = Shark_R4_Nums_i;
	VERTind[SHR_id][4][DEN_id] = Shark_R5_Nums_i;
	VERTind[SHR_id][5][DEN_id] = Shark_R6_Nums_i;
	VERTind[SHR_id][6][DEN_id] = Shark_R7_Nums_i;
	VERTind[SHR_id][7][DEN_id] = Shark_R8_Nums_i;
	VERTind[SHR_id][8][DEN_id] = Shark_R9_Nums_i;
	VERTind[SHR_id][9][DEN_id] = Shark_R10_Nums_i;

	VERTind[SSK_id][0][SN_id] = SkateRay1_StructN_i;
	VERTind[SSK_id][1][SN_id] = SkateRay2_StructN_i;
	VERTind[SSK_id][2][SN_id] = SkateRay3_StructN_i;
	VERTind[SSK_id][3][SN_id] = SkateRay4_StructN_i;
	VERTind[SSK_id][4][SN_id] = SkateRay5_StructN_i;
	VERTind[SSK_id][5][SN_id] = SkateRay6_StructN_i;
	VERTind[SSK_id][6][SN_id] = SkateRay7_StructN_i;
	VERTind[SSK_id][7][SN_id] = SkateRay8_StructN_i;
	VERTind[SSK_id][8][SN_id] = SkateRay9_StructN_i;
	VERTind[SSK_id][9][SN_id] = SkateRay10_StructN_i;
	VERTind[SSK_id][0][RN_id] = SkateRay1_ResN_i;
	VERTind[SSK_id][1][RN_id] = SkateRay2_ResN_i;
	VERTind[SSK_id][2][RN_id] = SkateRay3_ResN_i;
	VERTind[SSK_id][3][RN_id] = SkateRay4_ResN_i;
	VERTind[SSK_id][4][RN_id] = SkateRay5_ResN_i;
	VERTind[SSK_id][5][RN_id] = SkateRay6_ResN_i;
	VERTind[SSK_id][6][RN_id] = SkateRay7_ResN_i;
	VERTind[SSK_id][7][RN_id] = SkateRay8_ResN_i;
	VERTind[SSK_id][8][RN_id] = SkateRay9_ResN_i;
	VERTind[SSK_id][9][RN_id] = SkateRay10_ResN_i;
	VERTind[SSK_id][0][DEN_id] = SkateRay1_Nums_i;
	VERTind[SSK_id][1][DEN_id] = SkateRay2_Nums_i;
	VERTind[SSK_id][2][DEN_id] = SkateRay3_Nums_i;
	VERTind[SSK_id][3][DEN_id] = SkateRay4_Nums_i;
	VERTind[SSK_id][4][DEN_id] = SkateRay5_Nums_i;
	VERTind[SSK_id][5][DEN_id] = SkateRay6_Nums_i;
	VERTind[SSK_id][6][DEN_id] = SkateRay7_Nums_i;
	VERTind[SSK_id][7][DEN_id] = SkateRay8_Nums_i;
	VERTind[SSK_id][8][DEN_id] = SkateRay9_Nums_i;
	VERTind[SSK_id][9][DEN_id] = SkateRay10_Nums_i;

	VERTind[SB_id][0][SN_id] = Seabird1_StructN_i;
	VERTind[SB_id][1][SN_id] = Seabird2_StructN_i;
	VERTind[SB_id][2][SN_id] = Seabird3_StructN_i;
	VERTind[SB_id][3][SN_id] = Seabird4_StructN_i;
	VERTind[SB_id][4][SN_id] = Seabird5_StructN_i;
	VERTind[SB_id][5][SN_id] = Seabird6_StructN_i;
	VERTind[SB_id][6][SN_id] = Seabird7_StructN_i;
	VERTind[SB_id][7][SN_id] = Seabird8_StructN_i;
	VERTind[SB_id][8][SN_id] = Seabird9_StructN_i;
	VERTind[SB_id][9][SN_id] = Seabird10_StructN_i;
	VERTind[SB_id][0][RN_id] = Seabird1_ResN_i;
	VERTind[SB_id][1][RN_id] = Seabird2_ResN_i;
	VERTind[SB_id][2][RN_id] = Seabird3_ResN_i;
	VERTind[SB_id][3][RN_id] = Seabird4_ResN_i;
	VERTind[SB_id][4][RN_id] = Seabird5_ResN_i;
	VERTind[SB_id][5][RN_id] = Seabird6_ResN_i;
	VERTind[SB_id][6][RN_id] = Seabird7_ResN_i;
	VERTind[SB_id][7][RN_id] = Seabird8_ResN_i;
	VERTind[SB_id][8][RN_id] = Seabird9_ResN_i;
	VERTind[SB_id][9][RN_id] = Seabird10_ResN_i;
	VERTind[SB_id][0][DEN_id] = Seabird1_Nums_i;
	VERTind[SB_id][1][DEN_id] = Seabird2_Nums_i;
	VERTind[SB_id][2][DEN_id] = Seabird3_Nums_i;
	VERTind[SB_id][3][DEN_id] = Seabird4_Nums_i;
	VERTind[SB_id][4][DEN_id] = Seabird5_Nums_i;
	VERTind[SB_id][5][DEN_id] = Seabird6_Nums_i;
	VERTind[SB_id][6][DEN_id] = Seabird7_Nums_i;
	VERTind[SB_id][7][DEN_id] = Seabird8_Nums_i;
	VERTind[SB_id][8][DEN_id] = Seabird9_Nums_i;
	VERTind[SB_id][9][DEN_id] = Seabird10_Nums_i;
		
	VERTind[SP_id][0][SN_id] = Penguin1_StructN_i;
	VERTind[SP_id][1][SN_id] = Penguin2_StructN_i;
	VERTind[SP_id][2][SN_id] = Penguin3_StructN_i;
	VERTind[SP_id][3][SN_id] = Penguin4_StructN_i;
	VERTind[SP_id][4][SN_id] = Penguin5_StructN_i;
	VERTind[SP_id][5][SN_id] = Penguin6_StructN_i;
	VERTind[SP_id][6][SN_id] = Penguin7_StructN_i;
	VERTind[SP_id][7][SN_id] = Penguin8_StructN_i;
	VERTind[SP_id][8][SN_id] = Penguin9_StructN_i;
	VERTind[SP_id][9][SN_id] = Penguin10_StructN_i;
	VERTind[SP_id][0][RN_id] = Penguin1_ResN_i;
	VERTind[SP_id][1][RN_id] = Penguin2_ResN_i;
	VERTind[SP_id][2][RN_id] = Penguin3_ResN_i;
	VERTind[SP_id][3][RN_id] = Penguin4_ResN_i;
	VERTind[SP_id][4][RN_id] = Penguin5_ResN_i;
	VERTind[SP_id][5][RN_id] = Penguin6_ResN_i;
	VERTind[SP_id][6][RN_id] = Penguin7_ResN_i;
	VERTind[SP_id][7][RN_id] = Penguin8_ResN_i;
	VERTind[SP_id][8][RN_id] = Penguin9_ResN_i;
	VERTind[SP_id][9][RN_id] = Penguin10_ResN_i;
	VERTind[SP_id][0][DEN_id] = Penguin1_Nums_i;
	VERTind[SP_id][1][DEN_id] = Penguin2_Nums_i;
	VERTind[SP_id][2][DEN_id] = Penguin3_Nums_i;
	VERTind[SP_id][3][DEN_id] = Penguin4_Nums_i;
	VERTind[SP_id][4][DEN_id] = Penguin5_Nums_i;
	VERTind[SP_id][5][DEN_id] = Penguin6_Nums_i;
	VERTind[SP_id][6][DEN_id] = Penguin7_Nums_i;
	VERTind[SP_id][7][DEN_id] = Penguin8_Nums_i;
	VERTind[SP_id][8][DEN_id] = Penguin9_Nums_i;
	VERTind[SP_id][9][DEN_id] = Penguin10_Nums_i;
			
	VERTind[PIN_id][0][SN_id] = Pinniped1_StructN_i;
	VERTind[PIN_id][1][SN_id] = Pinniped2_StructN_i;
	VERTind[PIN_id][2][SN_id] = Pinniped3_StructN_i;
	VERTind[PIN_id][3][SN_id] = Pinniped4_StructN_i;
	VERTind[PIN_id][4][SN_id] = Pinniped5_StructN_i;
	VERTind[PIN_id][5][SN_id] = Pinniped6_StructN_i;
	VERTind[PIN_id][6][SN_id] = Pinniped7_StructN_i;
	VERTind[PIN_id][7][SN_id] = Pinniped8_StructN_i;
	VERTind[PIN_id][8][SN_id] = Pinniped9_StructN_i;
	VERTind[PIN_id][9][SN_id] = Pinniped10_StructN_i;
	VERTind[PIN_id][0][RN_id] = Pinniped1_ResN_i;
	VERTind[PIN_id][1][RN_id] = Pinniped2_ResN_i;
	VERTind[PIN_id][2][RN_id] = Pinniped3_ResN_i;
	VERTind[PIN_id][3][RN_id] = Pinniped4_ResN_i;
	VERTind[PIN_id][4][RN_id] = Pinniped5_ResN_i;
	VERTind[PIN_id][5][RN_id] = Pinniped6_ResN_i;
	VERTind[PIN_id][6][RN_id] = Pinniped7_ResN_i;
	VERTind[PIN_id][7][RN_id] = Pinniped8_ResN_i;
	VERTind[PIN_id][8][RN_id] = Pinniped9_ResN_i;
	VERTind[PIN_id][9][RN_id] = Pinniped10_ResN_i;
	VERTind[PIN_id][0][DEN_id] = Pinniped1_Nums_i;
	VERTind[PIN_id][1][DEN_id] = Pinniped2_Nums_i;
	VERTind[PIN_id][2][DEN_id] = Pinniped3_Nums_i;
	VERTind[PIN_id][3][DEN_id] = Pinniped4_Nums_i;
	VERTind[PIN_id][4][DEN_id] = Pinniped5_Nums_i;
	VERTind[PIN_id][5][DEN_id] = Pinniped6_Nums_i;
	VERTind[PIN_id][6][DEN_id] = Pinniped7_Nums_i;
	VERTind[PIN_id][7][DEN_id] = Pinniped8_Nums_i;
	VERTind[PIN_id][8][DEN_id] = Pinniped9_Nums_i;
	VERTind[PIN_id][9][DEN_id] = Pinniped10_Nums_i;
	
	VERTind[REP_id][0][SN_id] = Reptile1_StructN_i;
	VERTind[REP_id][1][SN_id] = Reptile2_StructN_i;
	VERTind[REP_id][2][SN_id] = Reptile3_StructN_i;
	VERTind[REP_id][3][SN_id] = Reptile4_StructN_i;
	VERTind[REP_id][4][SN_id] = Reptile5_StructN_i;
	VERTind[REP_id][5][SN_id] = Reptile6_StructN_i;
	VERTind[REP_id][6][SN_id] = Reptile7_StructN_i;
	VERTind[REP_id][7][SN_id] = Reptile8_StructN_i;
	VERTind[REP_id][8][SN_id] = Reptile9_StructN_i;
	VERTind[REP_id][9][SN_id] = Reptile10_StructN_i;
	VERTind[REP_id][0][RN_id] = Reptile1_ResN_i;
	VERTind[REP_id][1][RN_id] = Reptile2_ResN_i;
	VERTind[REP_id][2][RN_id] = Reptile3_ResN_i;
	VERTind[REP_id][3][RN_id] = Reptile4_ResN_i;
	VERTind[REP_id][4][RN_id] = Reptile5_ResN_i;
	VERTind[REP_id][5][RN_id] = Reptile6_ResN_i;
	VERTind[REP_id][6][RN_id] = Reptile7_ResN_i;
	VERTind[REP_id][7][RN_id] = Reptile8_ResN_i;
	VERTind[REP_id][8][RN_id] = Reptile9_ResN_i;
	VERTind[REP_id][9][RN_id] = Reptile10_ResN_i;
	VERTind[REP_id][0][DEN_id] = Reptile1_Nums_i;
	VERTind[REP_id][1][DEN_id] = Reptile2_Nums_i;
	VERTind[REP_id][2][DEN_id] = Reptile3_Nums_i;
	VERTind[REP_id][3][DEN_id] = Reptile4_Nums_i;
	VERTind[REP_id][4][DEN_id] = Reptile5_Nums_i;
	VERTind[REP_id][5][DEN_id] = Reptile6_Nums_i;
	VERTind[REP_id][6][DEN_id] = Reptile7_Nums_i;
	VERTind[REP_id][7][DEN_id] = Reptile8_Nums_i;
	VERTind[REP_id][8][DEN_id] = Reptile9_Nums_i;
	VERTind[REP_id][9][DEN_id] = Reptile10_Nums_i;
	
	VERTind[WDG_id][0][SN_id] = Dugong1_StructN_i;
	VERTind[WDG_id][1][SN_id] = Dugong2_StructN_i;
	VERTind[WDG_id][2][SN_id] = Dugong3_StructN_i;
	VERTind[WDG_id][3][SN_id] = Dugong4_StructN_i;
	VERTind[WDG_id][4][SN_id] = Dugong5_StructN_i;
	VERTind[WDG_id][5][SN_id] = Dugong6_StructN_i;
	VERTind[WDG_id][6][SN_id] = Dugong7_StructN_i;
	VERTind[WDG_id][7][SN_id] = Dugong8_StructN_i;
	VERTind[WDG_id][8][SN_id] = Dugong9_StructN_i;
	VERTind[WDG_id][9][SN_id] = Dugong10_StructN_i;
	VERTind[WDG_id][0][RN_id] = Dugong1_ResN_i;
	VERTind[WDG_id][1][RN_id] = Dugong2_ResN_i;
	VERTind[WDG_id][2][RN_id] = Dugong3_ResN_i;
	VERTind[WDG_id][3][RN_id] = Dugong4_ResN_i;
	VERTind[WDG_id][4][RN_id] = Dugong5_ResN_i;
	VERTind[WDG_id][5][RN_id] = Dugong6_ResN_i;
	VERTind[WDG_id][6][RN_id] = Dugong7_ResN_i;
	VERTind[WDG_id][7][RN_id] = Dugong8_ResN_i;
	VERTind[WDG_id][8][RN_id] = Dugong9_ResN_i;
	VERTind[WDG_id][9][RN_id] = Dugong10_ResN_i;
	VERTind[WDG_id][0][DEN_id] = Dugong1_Nums_i;
	VERTind[WDG_id][1][DEN_id] = Dugong2_Nums_i;
	VERTind[WDG_id][2][DEN_id] = Dugong3_Nums_i;
	VERTind[WDG_id][3][DEN_id] = Dugong4_Nums_i;
	VERTind[WDG_id][4][DEN_id] = Dugong5_Nums_i;
	VERTind[WDG_id][5][DEN_id] = Dugong6_Nums_i;
	VERTind[WDG_id][6][DEN_id] = Dugong7_Nums_i;
	VERTind[WDG_id][7][DEN_id] = Dugong8_Nums_i;
	VERTind[WDG_id][8][DEN_id] = Dugong9_Nums_i;
	VERTind[WDG_id][9][DEN_id] = Dugong10_Nums_i;
	
	VERTind[WHB_id][0][SN_id] = Whale_Baleen1_StructN_i;
	VERTind[WHB_id][1][SN_id] = Whale_Baleen2_StructN_i;
	VERTind[WHB_id][2][SN_id] = Whale_Baleen3_StructN_i;
	VERTind[WHB_id][3][SN_id] = Whale_Baleen4_StructN_i;
	VERTind[WHB_id][4][SN_id] = Whale_Baleen5_StructN_i;
	VERTind[WHB_id][5][SN_id] = Whale_Baleen6_StructN_i;
	VERTind[WHB_id][6][SN_id] = Whale_Baleen7_StructN_i;
	VERTind[WHB_id][7][SN_id] = Whale_Baleen8_StructN_i;
	VERTind[WHB_id][8][SN_id] = Whale_Baleen9_StructN_i;
	VERTind[WHB_id][9][SN_id] = Whale_Baleen10_StructN_i;
	VERTind[WHB_id][0][RN_id] = Whale_Baleen1_ResN_i;
	VERTind[WHB_id][1][RN_id] = Whale_Baleen2_ResN_i;
	VERTind[WHB_id][2][RN_id] = Whale_Baleen3_ResN_i;
	VERTind[WHB_id][3][RN_id] = Whale_Baleen4_ResN_i;
	VERTind[WHB_id][4][RN_id] = Whale_Baleen5_ResN_i;
	VERTind[WHB_id][5][RN_id] = Whale_Baleen6_ResN_i;
	VERTind[WHB_id][6][RN_id] = Whale_Baleen7_ResN_i;
	VERTind[WHB_id][7][RN_id] = Whale_Baleen8_ResN_i;
	VERTind[WHB_id][8][RN_id] = Whale_Baleen9_ResN_i;
	VERTind[WHB_id][9][RN_id] = Whale_Baleen10_ResN_i;
	VERTind[WHB_id][0][DEN_id] = Whale_Baleen1_Nums_i;
	VERTind[WHB_id][1][DEN_id] = Whale_Baleen2_Nums_i;
	VERTind[WHB_id][2][DEN_id] = Whale_Baleen3_Nums_i;
	VERTind[WHB_id][3][DEN_id] = Whale_Baleen4_Nums_i;
	VERTind[WHB_id][4][DEN_id] = Whale_Baleen5_Nums_i;
	VERTind[WHB_id][5][DEN_id] = Whale_Baleen6_Nums_i;
	VERTind[WHB_id][6][DEN_id] = Whale_Baleen7_Nums_i;
	VERTind[WHB_id][7][DEN_id] = Whale_Baleen8_Nums_i;
	VERTind[WHB_id][8][DEN_id] = Whale_Baleen9_Nums_i;
	VERTind[WHB_id][9][DEN_id] = Whale_Baleen10_Nums_i;
	
	VERTind[WHT_id][0][SN_id] = Whale_Tooth1_StructN_i;
	VERTind[WHT_id][1][SN_id] = Whale_Tooth2_StructN_i;
	VERTind[WHT_id][2][SN_id] = Whale_Tooth3_StructN_i;
	VERTind[WHT_id][3][SN_id] = Whale_Tooth4_StructN_i;
	VERTind[WHT_id][4][SN_id] = Whale_Tooth5_StructN_i;
	VERTind[WHT_id][5][SN_id] = Whale_Tooth6_StructN_i;
	VERTind[WHT_id][6][SN_id] = Whale_Tooth7_StructN_i;
	VERTind[WHT_id][7][SN_id] = Whale_Tooth8_StructN_i;
	VERTind[WHT_id][8][SN_id] = Whale_Tooth9_StructN_i;
	VERTind[WHT_id][9][SN_id] = Whale_Tooth10_StructN_i;
	VERTind[WHT_id][0][RN_id] = Whale_Tooth1_ResN_i;
	VERTind[WHT_id][1][RN_id] = Whale_Tooth2_ResN_i;
	VERTind[WHT_id][2][RN_id] = Whale_Tooth3_ResN_i;
	VERTind[WHT_id][3][RN_id] = Whale_Tooth4_ResN_i;
	VERTind[WHT_id][4][RN_id] = Whale_Tooth5_ResN_i;
	VERTind[WHT_id][5][RN_id] = Whale_Tooth6_ResN_i;
	VERTind[WHT_id][6][RN_id] = Whale_Tooth7_ResN_i;
	VERTind[WHT_id][7][RN_id] = Whale_Tooth8_ResN_i;
	VERTind[WHT_id][8][RN_id] = Whale_Tooth9_ResN_i;
	VERTind[WHT_id][9][RN_id] = Whale_Tooth10_ResN_i;
	VERTind[WHT_id][0][DEN_id] = Whale_Tooth1_Nums_i;
	VERTind[WHT_id][1][DEN_id] = Whale_Tooth2_Nums_i;
	VERTind[WHT_id][2][DEN_id] = Whale_Tooth3_Nums_i;
	VERTind[WHT_id][3][DEN_id] = Whale_Tooth4_Nums_i;
	VERTind[WHT_id][4][DEN_id] = Whale_Tooth5_Nums_i;
	VERTind[WHT_id][5][DEN_id] = Whale_Tooth6_Nums_i;
	VERTind[WHT_id][6][DEN_id] = Whale_Tooth7_Nums_i;
	VERTind[WHT_id][7][DEN_id] = Whale_Tooth8_Nums_i;
	VERTind[WHT_id][8][DEN_id] = Whale_Tooth9_Nums_i;
	VERTind[WHT_id][9][DEN_id] = Whale_Tooth10_Nums_i;
	
	VERTind[WHS_id][0][SN_id] = Whale_Small1_StructN_i;
	VERTind[WHS_id][1][SN_id] = Whale_Small2_StructN_i;
	VERTind[WHS_id][2][SN_id] = Whale_Small3_StructN_i;
	VERTind[WHS_id][3][SN_id] = Whale_Small4_StructN_i;
	VERTind[WHS_id][4][SN_id] = Whale_Small5_StructN_i;
	VERTind[WHS_id][5][SN_id] = Whale_Small6_StructN_i;
	VERTind[WHS_id][6][SN_id] = Whale_Small7_StructN_i;
	VERTind[WHS_id][7][SN_id] = Whale_Small8_StructN_i;
	VERTind[WHS_id][8][SN_id] = Whale_Small9_StructN_i;
	VERTind[WHS_id][9][SN_id] = Whale_Small10_StructN_i;
	VERTind[WHS_id][0][RN_id] = Whale_Small1_ResN_i;
	VERTind[WHS_id][1][RN_id] = Whale_Small2_ResN_i;
	VERTind[WHS_id][2][RN_id] = Whale_Small3_ResN_i;
	VERTind[WHS_id][3][RN_id] = Whale_Small4_ResN_i;
	VERTind[WHS_id][4][RN_id] = Whale_Small5_ResN_i;
	VERTind[WHS_id][5][RN_id] = Whale_Small6_ResN_i;
	VERTind[WHS_id][6][RN_id] = Whale_Small7_ResN_i;
	VERTind[WHS_id][7][RN_id] = Whale_Small8_ResN_i;
	VERTind[WHS_id][8][RN_id] = Whale_Small9_ResN_i;
	VERTind[WHS_id][9][RN_id] = Whale_Small10_ResN_i;
	VERTind[WHS_id][0][DEN_id] = Whale_Small1_Nums_i;
	VERTind[WHS_id][1][DEN_id] = Whale_Small2_Nums_i;
	VERTind[WHS_id][2][DEN_id] = Whale_Small3_Nums_i;
	VERTind[WHS_id][3][DEN_id] = Whale_Small4_Nums_i;
	VERTind[WHS_id][4][DEN_id] = Whale_Small5_Nums_i;
	VERTind[WHS_id][5][DEN_id] = Whale_Small6_Nums_i;
	VERTind[WHS_id][6][DEN_id] = Whale_Small7_Nums_i;
	VERTind[WHS_id][7][DEN_id] = Whale_Small8_Nums_i;
	VERTind[WHS_id][8][DEN_id] = Whale_Small9_Nums_i;
	VERTind[WHS_id][9][DEN_id] = Whale_Small10_Nums_i;

	/* Get indices to use in movement allocation routines */
	for(sp=0; sp<bm->K_num_vert_sp; sp++){
		/* Remember the indices for smallest and largest sizes of the current fish eaters */

		nage = (int)(bm->SP_prms[sp][age_mat_id] - 1);
		nmat = (int)(bm->SP_prms[sp][age_mat_id]); 
		/* For the vertebrate eaters, set bounds on juvenile and adult size (upper and lower
		bounds on structural weight) so can determine which grey groups can fit through
		their gapes. */
		spMinMax[sp][0] = VERTind[sp][0][SN_id];
		spMinMax[sp][1] = VERTind[sp][nage][SN_id];
		spMinMax[sp][2] = VERTind[sp][nmat][SN_id];
		spMinMax[sp][3] = VERTind[sp][ncohorts-1][SN_id];
	}	
	
	return;
}
	

void getInvertIndex(MSEBoxModel *bm)
/* This sets up arrays of fish prey and invertebrate migration and cover info 
to speed up movement subroutines
 */
{	
	if( verbose > 0 )
		printf("Get invertebrate ids\n");

	/* Get tracer indices for invertebrate prey characteristics  */
	PREYid[PL_id] = Diatom_N_i;
	PREYid[PS_id] = PicoPhytopl_N_i;
	PREYid[DF_id] = DinoFlag_N_i;

	PREYid[ZG_id] = Gelat_Zoo_N_i;
	MOVEid[ZGmove_id] = Gelat_Zoo_N_i;

	PREYid[ZL_id] = Carniv_Zoo_N_i;
	MOVEid[ZLmove_id] = Carniv_Zoo_N_i;
	
	PREYid[ZM_id] = Zoo_N_i;
	MOVEid[ZMmove_id] = Zoo_N_i;
	
	PREYid[ZS_id] = MicroZoo_N_i;
	MOVEid[ZSmove_id] = MicroZoo_N_i;
	
	PREYid[jCEP_id] = Cephalopod_N1_i;
	MOVEid[jCEPmove_id] = Cephalopod_N1_i;
	
	PREYid[aCEP_id] = Cephalopod_N2_i;
	MOVEid[aCEPmove_id] = Cephalopod_N2_i;
	
	PREYid[jPWN_id] = Prawn_N1_i;
	MOVEid[jPWNmove_id] = Prawn_N1_i;
	
	PREYid[aPWN_id] = Prawn_N2_i;
	MOVEid[aPWNmove_id] = Prawn_N2_i;
	
	PREYid[PB_id] = Pelag_Bact_N_i;
	PREYid[BB_id] = Sed_Bact_N_i;	
	
	PREYid[BO_id] = Meiobenth_N_i;
	PREYid[BD_id] = Deposit_Feeder_N_i;
	PREYid[BC_id] = Benthic_Carniv_N_i;
	PREYid[MB_id] = MicroPB_N_i;
	PREYid[DL_id] = Lab_Det_N_i;
	PREYid[DR_id] = Ref_Det_N_i;
	PREYid[DC_id] = Carrion_N_i;
	
	epiPREYid[epiBFS_id] = PREYid[BFS_id] = Filter_Shallow_N_i;
	epiPREYid[epiBFD_id] = PREYid[BFD_id] = Filter_Deep_N_i;
	epiPREYid[epiBFF_id] = PREYid[BFF_id] = Filter_Other_N_i;
	
	epiPREYid[epiBML_id] = PREYid[BML_id] = Megazoobenthos_N_i;
	MOVEid[BMLmove_id] = Megazoobenthos_N_i;
	
	epiPREYid[epiBMS_id] = PREYid[BMS_id] = Macrobenth_Shallow_N_i;
	epiPREYid[epiBMD_id] = PREYid[BMD_id] = Macrobenth_Deep_N_i;
	
	epiPREYid[epiSG_id] = PREYid[SG_id] = Seagrass_N_i;
	epiPREYid[epiMA_id] = PREYid[MA_id] = Macroalgae_N_i;
	epiPREYid[epiBG_id] = PREYid[BG_id] = Benthic_grazer_N_i;

	/* Cover defining characteristics */
	COVERid[BFScover_id] = Filter_Shallow_Cover_i;
	COVERid[BFDcover_id] = Filter_Deep_Cover_i;
	COVERid[BFFcover_id] = Filter_Other_Cover_i;
	COVERid[MAcover_id] = Macroalgae_Cover_i;
	COVERid[SGcover_id] = Seagrass_Cover_i;
	COVERid[MBcover_id] = MicroPB_Cover_i;

	return;
}

/* Set ActiveFlag status ********************************************************************/
void setActiveFlag(MSEBoxModel *bm, FILE *llogfp){
	int ij, checkdone, sp, chrt, pij, guild, id;
	int nvertsp = bm->K_num_vert_sp;

	/* First water column and sediment variables */
	for(ij=0; trnamelist[ij].name != NULL; ij++) {
        id = trIndex(bm->tinfo,bm->ntracer,trnamelist[ij].name);

		if(Bioflag[id]){
			/* Find out which groupis being checked */
			checkdone = 0;
			for(sp=0; sp<bm->K_num_vert_sp; sp++){
				if(!checkdone){
					for(chrt=0; chrt<bm->K_num_cohorts; chrt++){
						if(!checkdone){
							for(pij=SN_id; pij<DEN_id+1; pij++){
								if(id == VERTind[sp][chrt][pij]){
									guild = sp;
									checkdone++;
									break;
								}
							}
						}
					}
				}
			}
			if(!checkdone){
				for(sp=0; sp<K_num_prey; sp++){
					if(id == PREYid[sp]){				
						pij = 2*nvertsp + sp;
						guild = bm->SPnid2guild[pij];
						checkdone++;
						break;
					}
				}

			}

			/* Check separately for Diatom and Microphytobenthos silica */
			if(strcmp(trnamelist[ij].name, "Diatom_S") == 0)
				guild = PLguild_id;
			else if(strcmp(trnamelist[ij].name, "MicroPB_S") == 0)
				guild = MBguild_id;

			if(strcmp(trnamelist[ij].name, "MicroNut") != 0){
				/* Check if group NOT active */
				if(!((int)(bm->SP_prms[guild][flag_id]))){
					Activeflag[id] = 0;
					Activeflag[id+numwcvar] = 0;
					bm->tinfo[id].flagid = 0;
				} else {
					Activeflag[id] = 1;
					Activeflag[id+numwcvar] = 1;
					bm->tinfo[id].flagid = 1;
				}
			} else {
				/* Only set micronutrients active if micronutrient limitation being used */
				if(!bm->flagmicro){
					Activeflag[id] = 0;
					Activeflag[id+numwcvar] = 0;
					bm->tinfo[id].flagid = 0;
				} else {
					Activeflag[id] = 1;
					Activeflag[id+numwcvar] = 1;
					bm->tinfo[id].flagid = 1;
				}
			}


			if(verbose > 1)
				fprintf(llogfp, "Doing %s -> %s has Activeflag %d (id %d)\n", trnamelist[ij].name, bm->spNAME[guild], Activeflag[id], id);
		}
	}

	/* Then epibenthic variables */
	for(ij=0; epinamelist[ij].name != NULL; ij++) {
        id = epiIndex(bm->einfo, bm->nepi, epinamelist[ij].name);

		if(Bioflag[id+2*numwcvar]){
			/* Find out which groupis being checked */
			for(sp=0; sp<K_num_epi_prey; sp++){
				if(id == epiPREYid[sp]){				
					guild = epiSPnid2guild[sp];
					break;
				}
			}

			/* Check if NOT active */
			if(!((int)(bm->SP_prms[guild][flag_id]))){
				Activeflag[id+2*numwcvar] = 0;
				bm->einfo[id].flagid = 0;
			} else {
				Activeflag[id+2*numwcvar] = 1;
				bm->einfo[id].flagid = 1;
			}

			if(verbose > 1)
				fprintf(llogfp, "Doing %s -> %s has Activeflag %d (%d)\n", epinamelist[ij].name, bm->spNAME[guild], Activeflag[id+2*numwcvar], id);
			
		}
	}
	return;
}

/* Total system state ******************************************************************/
void initPopulations(MSEBoxModel *bm, FILE *llogfp)
{
	int ij, k, n, sp, age_mat, spmig, flag_sp, sp_stock_type, stock_id, diff,
		sn, rn, den, pid, nid, mid, sid, relk, maxij, give_warn, alert_msg;
	int ncells = bm->nbox;
	//int totnum = bm->K_num_vert_sp + K_num_prey;	// Before added in NH3
	int totnum = bm->K_num_tot_sp + 1;	// The +1 is for DIN
	int nvertsp = bm->K_num_vert_sp;
	int ncohorts = bm->K_num_cohorts;
	double sp_abund, diffs, sumstock;
	
	/* Initialise size spectra parameters */
	bm->smallID = -1;
	bm->largeID = -1;
	bm->smallsize = MAXDOUBLE;
	bm->largesize = 0;

	/* Initialise local arrays */
	for(sp=0; sp<totnum; sp++){
		bm->totbiom[sp] = 0.0;
		bm->totinitpop[sp] = 0.0;
	}

	/* Initialise VERTinfo array */
	for(sp=0; sp<nvertsp; sp++){
		for(n=0; n<ncohorts; n++){  
			for(ij=0; ij<3; ij++){
				initVERTinfo[sp][n][ij] = 0.0;
			}
		}
		totden[sp][0] = 0;

		/* Initialise stock sums */
		for(ij=0; ij<bm->K_num_stocks_per_sp; ij++){
			stock_struct_prop[sp][0][ij] = 0.0;
		}

	}

	/* Determine total biomass for each group */
	for(ij=0; ij<ncells; ij++){
		if(bm->boxes[ij].type != BOUNDARY){
			diff = bm->wcnz - bm->boxes[ij].nz;
			for(k=0; k<bm->boxes[ij].nz; k++){
				relk = k + diff;
				for(n=0; n<ncohorts; n++){  
					for(sp=0; sp<bm->K_num_vert_sp; sp++){  /* Vertebrates */
						flag_sp = (int)(bm->SP_prms[sp][flag_id]);

						sn = VERTind[sp][n][SN_id];
						rn = VERTind[sp][n][RN_id];
						den = VERTind[sp][n][DEN_id];
						bm->totbiom[sp] += (bm->boxes[ij].tr[k][sn]+bm->boxes[ij].tr[k][rn])
							* bm->boxes[ij].tr[k][den];

						totden[sp][n] += bm->boxes[ij].tr[k][den];

						/* Get size spectra info */
						if(flag_sp && (n == (ncohorts - 1))){
							if((bm->boxes[ij].tr[k][sn]+bm->boxes[ij].tr[k][rn]) < bm->smallsize){
								bm->smallID = sp;
								bm->smallsize = bm->boxes[ij].tr[k][sn]+bm->boxes[ij].tr[k][rn];
							}
							if((bm->boxes[ij].tr[k][sn]+bm->boxes[ij].tr[k][rn]) > bm->largesize){
								bm->largeID = sp;
								bm->largesize = bm->boxes[ij].tr[k][sn]+bm->boxes[ij].tr[k][rn];
							}
						}

						/**/
						if((bm->debug > debug_stock) && sp == bm->which_check){
							fprintf(llogfp,"%s in %d-%d contribs %.16f to totden %e\n", 
								bm->spNAME[sp], ij, k, bm->boxes[ij].tr[k][den], totden[sp][n]);
						}
						/**/

						if(!n){
							/* Get initial young-of-the-year stock sizes - so can check
							for artifical reseeding */

							sp_stock_type = (int)(bm->SP_prms[sp][stockstruct_type_id]);
							switch(sp_stock_type){
							case horiz_only:
								stock_id = bm->stock_struct[ij][sp] - 1;
								break;
							case vert_only:
								stock_id = bm->v_stock_struct[relk][sp] - 1;
								break;
							case mixed_stock:
								stock_id = (bm->stock_struct[ij][sp] - 1) + 
									(bm->v_stock_struct[relk][sp] - 1) * ((int)(bm->SP_prms[sp][hstockstruct_id]));
								break;
							default:
								quit("No such stock structure case (%d) defined. Recode\n");
								break;
							}

							stock_struct_prop[sp][n][stock_id] += bm->boxes[ij].tr[k][den];

							/**/
							if((bm->debug == debug_stock) && ((sp == bm->which_check) || (sp == bm->move_check))){
								fprintf(llogfp,"sp: %s, adding: %e, stock-%d: %e, totden: %e\n", 
									bm->spNAME[sp], bm->boxes[ij].tr[k][den], stock_id, stock_struct_prop[sp][n][stock_id], totden[sp][n]);
							}
							/**/
						}
					}
				}
				for(n=0; n<aCEP_id; n++){			   /* Pelagic Invertebrates */
					pid = PREYid[n];
					sid = 2*nvertsp + n;
					nid = bm->SPnid2guild[sid];
					bm->totbiom[nid] += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
				}
				pid = PREYid[PS_id];
				bm->totbiom[PSguild_id] += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
				
				pid = PREYid[DF_id];
				bm->totbiom[DFguild_id] += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
				
				pid = PREYid[PB_id];
				bm->totbiom[PBguild_id] += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;

				/* Store cephalopod from each age groups of cephalopods as a single entry */
				flag_sp = (int)(bm->SP_prms[jCEPguild_id][flag_id]);
				if(flag_sp){
					pid = PREYid[jCEP_id];
					bm->totbiom[CEPguild_id] += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
				}
				
				flag_sp = (int)(bm->SP_prms[CEPguild_id][flag_id]);
				if(flag_sp){
					pid = PREYid[aCEP_id];
					bm->totbiom[CEPguild_id] += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
				}

				/* Store prawn from each age groups of cephalopods as a single entry */
				flag_sp = (int)(bm->SP_prms[jPWNguild_id][flag_id]);
				if(flag_sp){
					pid = PREYid[jPWN_id];
					bm->totbiom[PWNguild_id] += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
				}

				flag_sp = (int)(bm->SP_prms[PWNguild_id][flag_id]);
				if(flag_sp){	
					pid = PREYid[aPWN_id];
					bm->totbiom[PWNguild_id] += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
				}

				pid = PREYid[DC_id];			/* Discards from fisheries */
				bm->totbiom[DCguild_id] += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;

				pid = NH3_i;			/* Water column DIN - use hardwired references as above and
									beyond dynamic numbers used for prey elsewhere in the code */
				nid = bm->DIN_id;
				bm->totbiom[nid] += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;

				pid = NO3_i;
				nid = bm->DIN_id;
				bm->totbiom[nid] += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
			}
			for(k=0; k<bm->boxes[ij].sm.nz; k++){
				for(n=BO_id; n<BG_id; n++){			/* Benthic Invertebrates */
					pid = PREYid[n];
					sid = 2*nvertsp + n;
					nid = bm->SPnid2guild[sid];
					bm->totbiom[nid] += bm->boxes[ij].sm.tr[k][pid] * bm->boxes[ij].sm.dz[k] * bm->boxes[ij].area;
				}
				pid = PREYid[BB_id];
				bm->totbiom[BBguild_id] += bm->boxes[ij].sm.tr[k][pid] * bm->boxes[ij].sm.dz[k] * bm->boxes[ij].area;			

				pid = PREYid[DL_id];			/* Sediment labile detritus */
				bm->totbiom[DLguild_id] += bm->boxes[ij].sm.tr[k][pid] * bm->boxes[ij].sm.dz[k] * bm->boxes[ij].area;

				pid = PREYid[DR_id];			/* Sediment refractory detritus */
				bm->totbiom[DRguild_id] += bm->boxes[ij].sm.tr[k][pid] * bm->boxes[ij].sm.dz[k] * bm->boxes[ij].area;

				pid = PREYid[DC_id];			/* Sediment carrion */
				bm->totbiom[DCguild_id] += bm->boxes[ij].sm.tr[k][pid] * bm->boxes[ij].sm.dz[k] * bm->boxes[ij].area;
			}
			for(n=BG_id; n<DL_id; n++){				/* Epibenthos */
				pid = PREYid[n];				
				sid = 2*nvertsp + n;
				nid = bm->SPnid2guild[sid];
				bm->totbiom[nid] += bm->boxes[ij].epi[pid] * bm->boxes[ij].area;
			}
		}
	}

	/* Determine average initial conditions for fish size */
	for(n=0; n<ncohorts; n++){  
		for(sp=0; sp<nvertsp; sp++){ 
			/* Initialise min and max per species */
			sizeMinMax[sp][min_SN_id] = MAXDOUBLE; // Minimum SN
			sizeMinMax[sp][max_SN_id] = 0;		 // Maximum SN
			sizeMinMax[sp][min_RN_id] = MAXDOUBLE; // Minimum RN
			sizeMinMax[sp][max_RN_id] = 0;		 // Maximum RN

			/* Initialise abundance */
			sp_abund = 0;

			sn = VERTind[sp][n][SN_id];
			rn = VERTind[sp][n][RN_id];
			den = VERTind[sp][n][DEN_id];

			for(ij=0; ij<ncells; ij++){
				if(bm->boxes[ij].type != BOUNDARY){
					for(k=0; k<bm->boxes[ij].nz; k++){
						sp_abund += bm->boxes[ij].tr[k][den];

						if(bm->boxes[ij].tr[k][den] > bm->min_pool){
							/* Check minimum SN */
							if(bm->boxes[ij].tr[k][sn] < sizeMinMax[sp][min_SN_id])
								sizeMinMax[sp][min_SN_id] = bm->boxes[ij].tr[k][sn];
							/* Check maximum SN */
							if(bm->boxes[ij].tr[k][sn] > sizeMinMax[sp][max_SN_id])
								sizeMinMax[sp][max_SN_id] = bm->boxes[ij].tr[k][sn];
							/* Check minimum RN */
							if(bm->boxes[ij].tr[k][rn] < sizeMinMax[sp][min_RN_id])
								sizeMinMax[sp][min_RN_id] = bm->boxes[ij].tr[k][rn];
							/* Check maximum RN */
							if(bm->boxes[ij].tr[k][rn] > sizeMinMax[sp][max_RN_id])
								sizeMinMax[sp][max_RN_id] = bm->boxes[ij].tr[k][rn];
						}
						/**/
						if((bm->debug > debug_stock) && sp == bm->which_check){
							fprintf(llogfp,"SN-%d: %e RN-%d %e DEN-%d %e\n", 
								n, bm->boxes[ij].tr[k][sn], n, bm->boxes[ij].tr[k][rn], n, bm->boxes[ij].tr[k][den]);
						}
						/**/
					}
				}
			}

			/* For those that haven't migrated in yet */
			/* Include any migration into the model after the model starts */
			age_mat = (int)(bm->SP_prms[sp][age_mat_id]); 

			if( n < age_mat )
				mid = 0;
			else 
				mid = 1;
			
			spmig = sp;
			for(k=0; k<3; k++){
				bm->totbiom[sp] += MigrateIO[sp][mid][k][FSM_id] * (Migration[sp][k][n][DEN_id] * (Migration[sp][k][n][SN_id] + Migration[sp][k][n][RN_id]));
				sp_abund += Migration[sp][k][n][DEN_id];

				if(Migration[spmig][k][n][DEN_id] > bm->min_pool){

					if((bm->debug > debug_stock) && sp == bm->which_check){
						fprintf(llogfp,"mig %d, MigSN-%d: %e (min: %e, max: %e) MigRN-%d %e MigDEN-%d %e\n", 
							k, n, Migration[spmig][k][n][SN_id], sizeMinMax[sp][min_SN_id], sizeMinMax[sp][max_SN_id], n, Migration[spmig][k][n][RN_id], n, Migration[spmig][k][n][DEN_id]);
					}

					/* Check minimum SN */
					if(Migration[spmig][k][n][SN_id]  < sizeMinMax[sp][min_SN_id])
						sizeMinMax[sp][min_SN_id] = Migration[spmig][k][n][SN_id];
					/* Check maximum SN */
					if(Migration[spmig][k][n][SN_id] > sizeMinMax[sp][max_SN_id])
						sizeMinMax[sp][max_SN_id] = Migration[spmig][k][n][SN_id];
					/* Check minimum RN */
					if(Migration[spmig][k][n][RN_id] < sizeMinMax[sp][min_RN_id])
						sizeMinMax[sp][min_RN_id] = Migration[spmig][k][n][RN_id];
					/* Check maximum RN */
					if(Migration[spmig][k][n][RN_id] > sizeMinMax[sp][max_RN_id])
						sizeMinMax[sp][max_RN_id] = Migration[spmig][k][n][RN_id];

					/* Get size spectra info */
					if(flag_sp && (n == (ncohorts - 1))){
						if((Migration[spmig][k][n][SN_id]+Migration[spmig][k][n][RN_id]) < bm->smallsize){
							bm->smallID = sp;
							bm->smallsize = Migration[spmig][k][n][SN_id]+Migration[spmig][k][n][RN_id];
						}
						if((Migration[spmig][k][n][SN_id]+Migration[spmig][k][n][RN_id]) > bm->largesize){
							bm->largeID = sp;
							bm->largesize = Migration[spmig][k][n][SN_id]+Migration[spmig][k][n][RN_id];
						}
					}


				}

				/**/
				if((bm->debug > debug_stock) && sp == bm->which_check){
					fprintf(llogfp,"mig %d, MigSN-%d: %e MigRN-%d %e MigDEN-%d %e\n", 
						k, n, Migration[spmig][k][n][SN_id], n, Migration[spmig][k][n][RN_id], n, Migration[spmig][k][n][DEN_id]);
				}
				/**/

			}
			
			/* Check to see if any entries recorded */
			flag_sp = (int)(bm->SP_prms[sp][flag_id]);

			/* Check here to see if numbers are very small */
			if(flag_sp && sizeMinMax[sp][min_SN_id] < buffer_rounding){
				warn("inital size of %s-SN is VERY small: %e;\n", bm->spNAME[sp], sizeMinMax[sp][min_SN_id]);
				fprintf(llogfp,"inital size of %s-SN is VERY small: %e;\n", bm->spNAME[sp], sizeMinMax[sp][min_SN_id]);
			}
			if(flag_sp && sizeMinMax[sp][min_RN_id] < buffer_rounding ){
				warn("inital size of %s-RN is VERY small: %e;\n", bm->spNAME[sp], sizeMinMax[sp][min_RN_id]);
				fprintf(llogfp,"inital size of %s-RN is VERY small: %e;\n", bm->spNAME[sp], sizeMinMax[sp][min_RN_id]);
			}

			/* Use 10000 to arbitrate the check here as numbers involved
			   are huge when dealing with MAXDOUBLE */
			if(flag_sp && sizeMinMax[sp][min_SN_id] > MAXDOUBLE / 3){
				warn("inital size of %s-SN is VERY large: %e;\n", bm->spNAME[sp], sizeMinMax[sp][min_SN_id]);
				fprintf(llogfp,"inital size of %s-SN is VERY large: %e;\n", bm->spNAME[sp], sizeMinMax[sp][min_SN_id]);
			}
			if(flag_sp && sizeMinMax[sp][min_RN_id] > MAXDOUBLE / 3 ){
				warn("inital size of %s-RN is VERY large: %e;\n", bm->spNAME[sp], sizeMinMax[sp][min_RN_id]);
				fprintf(llogfp,"inital size of %s-RN is VERY large: %e;\n", bm->spNAME[sp], sizeMinMax[sp][min_RN_id]);
			}

			/* Check size spectra parameters make sense */
			if(bm->smallID < 0)
				quit("No suitable small vertebrate found for size spectra (smallID: %d)\n", bm->smallID);
			if(bm->largeID < 0)
				quit("No suitable large vertebrate found for size spectra (largeID: %d)\n", bm->largeID);
			if(!bm->smallsize)
				quit("Smallest vertebrate (%s) has zero size\n", bm->spNAME[bm->smallID]);
			if(!bm->largesize)
				quit("Largest vertebrate (%s) has zero size\n", bm->spNAME[bm->largeID]);

			/* Store final results - including average size for each species */
			initVERTinfo[sp][n][DEN_id] = sp_abund;
			initVERTinfo[sp][n][SN_id] = (sizeMinMax[sp][min_SN_id] + sizeMinMax[sp][max_SN_id]) / 2;
			initVERTinfo[sp][n][RN_id] = (sizeMinMax[sp][min_RN_id] + sizeMinMax[sp][max_RN_id]) / 2;

			/* Store population sizes */
			if(fishtest){
				VERTabund_check[sp][n] = totden[sp][n];
			}

			/* Also normalise stock structure for recruitment reseeding check below */
			if(!n){
				maxij = (int)(bm->SP_prms[sp][numstock_id]);		
				for(ij=0; ij<maxij; ij++){
					stock_struct_prop[sp][n][ij] = stock_struct_prop[sp][n][ij] / (totden[sp][n] + small);
				}
			}
		}
	}

	/* Output name of smallest and largest vertebrates */
	printf("%s is smallest vertebrate (at %e kg)\n", bm->spNAME[bm->smallID], bm->smallsize * 5.7 * 20 / 1000000);
	printf("%s is largest vertebrate (at %e kg)\n", bm->spNAME[bm->largeID], bm->largesize * 5.7 * 20 / 1000000);

	for(mid=0; mid<bm->K_num_invmig; mid++){
		/* Include any invertebrate migration into the model after the model starts */
		n = 0;
		sp = bm->SPmove2guild[mid];
		switch(mid){
		case ZGmove_id: /* Getlatinous zooplankton */
		case ZMmove_id: /* Mesozooplankton */
		case ZSmove_id: /* Microzooplankton */
			continue;
			break;
		case ZLmove_id: /* Large zooplankton (e.g. krill) */
			spmig = ZLmigrate_id;
			break;
		case jCEPmove_id: /* Cephalopods (e.g. squid) */
			spmig = CEPmigrate_id;
			break;
		case aCEPmove_id:
			spmig = CEPmigrate_id;
			n = 1;
			break; 
		case jPWNmove_id: /* Prawns */
			spmig = PWNmigrate_id;
			break;
		case aPWNmove_id:
			spmig = PWNmigrate_id;
			n = 1;
			break;
		case BMLmove_id: /* Megazoobenthos */
			spmig = BMLmigrate_id;
			break;
		default:
			quit("No such migratory invertebrate defined - how did it get here in the virgin biomass calculation?\n");
			break;
		}

		for(k=0; k<3; k++){
			bm->totbiom[sp] += MigrateIO[spmig][n][k][FSM_id] * Migration[spmig][k][n][DEN_id];
		}
	}

	/* Initial total population size */
	tot_model_area = 0.0;
	for(ij=0; ij<ncells; ij++)
		tot_model_area += bm->boxes[ij].area;
	
	for(sp=0; sp<totnum; sp++){
		bm->totinitpop[sp] = bm->totbiom[sp];
		if(sp<DLguild_id)
			flag_sp = (int)(bm->SP_prms[sp][flag_id]);
		else
			flag_sp = 1;
		if((sp < DLsedguild_id|| sp > jPWNguild_id) && flag_sp){
			fprintf(llogfp, "Time: %e, species %s virgin biomass is %f t\n",
				bm->dayt, bm->spNAME[sp], bm->totinitpop[sp] * 5.7 * 20 / 1000000000);			
		}
	}	

	/* Check for artifical stock reseeding in horizontal recruitment distributions */
	for(sp=0; sp<bm->K_num_vert_sp; sp++){
		
		/* Initialise the sum */
		for(ij=0; ij<bm->K_num_stocks_per_sp; ij++){
			init_stock_struct_prop[sp][0][ij] = 0.0;
		}

		/* Get allocation per stock */
		sp_stock_type = (int)(bm->SP_prms[sp][stockstruct_type_id]);
		switch(sp_stock_type){
		case horiz_only:
			for(ij=0; ij<bm->nbox; ij++){ 
				if(bm->boxes[ij].type != BOUNDARY){
					stock_id = bm->stock_struct[ij][sp] - 1;
					init_stock_struct_prop[sp][0][stock_id] += bm->recruit_hdistrib[ij][sp];
				}
			}
			break;
		case vert_only:
		case mixed_stock:
			warn("initBiology: %s has vertical or mixed stock definition so isn't currently checked for artifical stock reseeding\n", bm->spNAME[sp]);
			break;
		default:
			quit("No such stock structure case (%d) defined for %s. Recode\n", sp_stock_type, bm->spNAME[sp]);
			break;
		}


		/* If horizontal stocks, normalise if sum doesn't match what it needs to */
		if(sp_stock_type == horiz_only){
			give_warn = 0;
			alert_msg = 0;
			sumstock = 0;
			maxij = (int)(bm->SP_prms[sp][numstock_id]);		
			for(ij=0; ij<maxij; ij++){
				diffs = fabs(init_stock_struct_prop[sp][0][ij] - stock_struct_prop[sp][0][ij]);
				if(diffs > buffer_rounding){
					give_warn = 1;
					warn("initBiology: %s stock %d (of %d) would have recruit contrib %.12f, but stock prop is %.12f\n",
						bm->spNAME[sp], ij, maxij, init_stock_struct_prop[sp][0][ij], stock_struct_prop[sp][0][ij]);
				}
				sumstock += stock_struct_prop[sp][0][ij];
			}

			if(sumstock < small){
				give_warn = 0;
				alert_msg = 1;
			}
			for(k=0; k<3; k++){
				if(Migration[sp][k][0][DEN_id] > 1.0){
					give_warn = 0;
					alert_msg = 1;
				}
			}

			if(give_warn){
				warn("initBiology: Renormalising %s recruit_hdistrib as entered values would cause artifical resseding of stocks\n", bm->spNAME[sp]);
				for(ij=0; ij<bm->nbox; ij++){ 
					if(bm->boxes[ij].type != BOUNDARY){
						stock_id = bm->stock_struct[ij][sp] - 1;
						bm->recruit_hdistrib[ij][sp] = bm->recruit_hdistrib[ij][sp] * stock_struct_prop[sp][0][stock_id] / (init_stock_struct_prop[sp][0][stock_id] + small);
					}
				}
			}

			if(alert_msg){
				warn("initBiology: %s has migrants outside model domain at model start so can't perform artifical reseeding preventative check.\n", bm->spNAME[sp]);
				warn("initBiology: This is probably not an issue, but if you are having troubles with %s check recruit_hdistrib.\n", bm->spNAME[sp]);
			}
		}
	}

	return;
}

/* Array initialisation ********************************************************************/
void InitialiseArrays(MSEBoxModel *bm)
/* Initialise parameter arrays */
{

	int ncells = bm->nbox;
	int ntotspecies = bm->K_num_tot_sp;
	int nf = tot_target_id;
	int sp, i, b, nummigsp, k, m;

	if( verbose > 0)
		printf("Initialise biological arrays\n");

	nummigsp = bm->K_num_vert_sp + K_num_migrating_inverts;

	for(sp=0; sp<nummigsp; sp++){
		for(i=0; i<bm->K_num_cohorts; i++){
			for(b=0; b<3; b++){
				for(k=0;k<3;k++)
					Migration[sp][k][i][b] = 0;
			}
		}
		for(i=0; i<2; i++){
			for(b=0; b<3; b++){
				for(k=0;k<num_mig_param;k++){
					MigrateIO[sp][i][b][k] = 0;
				}			}
		}
	}

	for(sp=0; sp<bm->K_num_vert_sp; sp++){
		for(i=0; i<bm->K_num_cohorts; i++){
			for(b=0; b<3; b++){
				KMIGa_i[sp][i][b] = 0;
			}
			for(b=0; b<Not_age_specific_id; b++){
				bm->pSPageeat[sp][i][b] = 0.0;
			}
			VERTabund_check[sp][i] = 0;
			for(b=0; b<bm->K_num_stocks_per_sp; b++){
				for(k=0; k<3; k++){
					bm->agingVERT[sp][i][b][k] = 0.0;
				}
			}
			bm->agingMIG[sp][i] = 0.0;
			totprop_mig[sp][i] = 0.0;
			for(b=0; b<3; b++){
				prop_mig[sp][i][b] = 0.0;
			}
		}
		for(b=0; b<bm->K_num_stocks_per_sp; b++){
			KDENR[sp][b] = 0;
			pSTOCK[sp][b][juv_id] = 1.0;
			pSTOCK[sp][b][adult_id] = 1.0;
		}
		for(b=0; b<3; b++){
			MIGrecruit[sp][b] = 0;
		}
	}

	for(b=0; b<3; b++){
		for(i=0; i<2; i++){
			for(sp=0; sp<nummigsp; sp++){
				MigrateBack[b][i][sp] = 0;
				MigrateAway[b][i][sp] = 0;
			}
		}
	}
		

	for(b=0; b<ncells; b++){
		for(k=0; k<3; k++){
			for(i=0; i<2; i++){
				for(sp=0; sp<bm->K_num_migout; sp++){
					MigIOBox[b][k][i][sp] = 0;
				}
			}
		}
	}

	for(i=0; i<bm->K_num_cohorts; i++){
		totboxden[i] = 0;
		IndSpawn[i] = 0;
		totroc[i] = 0;
		for(b=0; b<ncells; b++){
			VERTfoodAnim[b][i] = 0;
			VERTfoodPlant[b][i] = 0;
			VERTfoodDead[b][i] = 0;
			boxden[b][i] = 0;
			roc[b][i] = 0;
		}
	}
	for(sp=0; sp<bm->K_num_tot_sp; sp++){
		bm->totbiom[sp] = 0;
		for(b=0; b<bm->K_num_tot_sp; b++){
			DIET_check[sp][b] = 0;
		}

	}

	for(sp=0; sp<bm->K_num_vert_sp; sp++){
		TotVERT[sp] = 0;
		for(i=0; i<bm->K_num_cohorts; i++){
			VERTgrazeLive[sp][i] = 0;
			VERTdead[sp][i] = 0;
			for(b=0; b<2; b++){
				VERTgrow[sp][i][b] = 0;
			}
			for(b=0; b<3; b++){
				VERTinfo[sp][i][b] = 0;
			}
		}
		readytospawn[sp] = 0;
		recover_help_set[sp] = 0;
		for(i=0; i<2; i++)
			recover_help[sp][i] = 0;
		shiftVERTON[sp] = 0;
		Spawn_Now[sp] = 0;
		sp_amt[sp] = 0;
		Age_Now[sp] = 0;
		StartDay[sp] = 0;
		StartDayOld[sp] = 0;
		EndDay[sp] = 0;
		EndDayOld[sp] = 0;
		Wrap[sp] = 0;
		WrapOld[sp] = 0;
		RecruitPeriod[sp] = 0;
		RecruitPeriodOld[sp] = 0;
		for(i=0; i<bm->K_num_stocks_per_sp; i++){
			VERTembryo[sp][i] = 0;
			VERTembryoOld[sp][i] = 0;
			totrecruit[sp][i] = 0;
		}
		for(i=0; i<2; i++){
			for(b=0; b<2; b++){
				for(k=0; k<bm->wcnz; k++){
					distribVERT_VERTICAL[b][k][i][sp] = 0;
				}
			}
			for(b=0; b<4; b++){
				for(k=0; k<bm->nbox; k++){
					distribVERT[k][b][i][sp] = 0;
				}
			}
		}
		for(i=0; i<4; i++){
			spMinMax[sp][i] = 0;
			sizeMinMax[sp][i] = 0.0;
		}
		for(i=0; i<ncells; i++){
			starve_vert[sp][i] = 0;
			for(b=0; b<bm->wcnz; b++){
				num_recruits[i][b][sp] = 0;
				num_recruits_old[i][b][sp] = 0;
			}
		}	
		for(i=0; i<bm->wcnz; i++)
			recruit_vdistrib[i][sp] = 0;

		for(i=0; i<bm->K_num_cohorts; i++){
			totden[sp][i] = 0;
			leftden[sp][i] = 0;
			for(b=0; b<3; b++){
				VERTind[sp][i][b] = 0;
				shiftVERT[sp][i][b] = 0;
	
			}
			for(b=0; b<bm->wcnz; b++){
				for(k=0; k<ncells; k++){
					AGEnewden[sp][i][b][k] = 0;
					newden[sp][i][b][k] = 0;
					currentden[sp][i][b][k] = 0;
				}
			}
		}
	}

	for(sp=0; sp<bm->K_num_invmig; sp++){
		for(i=0; i<bm->wcnz; i++){
			for(b=0; b<2; b++){
				distribINVERT_VERTICAL[b][i][sp] = 0;
			}
		}
		for(b=0; b<4; b++){
			for(i=0; i<ncells; i++){
				distribINVERT[i][b][sp] = 0;
			}
		}
	}

	for(sp=0; sp<K_num_inv_aging; sp++){
		for(i=0; i<bm->K_num_invcohorts; i++){
			for(k=0; k<invert_reprod_prm; k++){
				tempINVpopratio[sp][i][k] = 0;
			}
		}
	}

	for(i=0; i<K_num_prey; i++){
		PREYid[i] = 0;
	}

	for(i=0; i<K_num_epi_prey; i++){
		epiPREYid[i] = 0;
	}

	for(i=0; i<K_num_inv_move; i++){
		MOVEid[i] = 0;
	}

	for(i=0; i<nummigsp; i++){
		MIGRATEid[i] = 0;
	}

	i = 2*bm->K_num_vert_sp + K_num_prey;
	for(k=0; k<i; k++){
		for(b=0; b<ncells; b++){
			preyamt[k][b] = 0;
		}
	}

	for(k=0; k<ncells; k++){
		for(m=0; m<bm->wcnz; m++){
			for(sp=0; sp<bm->K_num_vert_sp; sp++){
				for(b=0; b<bm->K_num_cohorts; b++){
					for(i=0; i<maxspage; i++){
						boxVERTpopratio[k][m][sp][b][i] = 0.0;					
					}
				}
			}
		}
	}

	for(sp=0; sp<K_num_inv_aging; sp++){
		for(i=0; i<bm->K_num_invcohorts; i++){
			Inv_Spawn_Now[sp][i] = 0;
			Inv_Age_Now[sp][i] = 0;
		}
	}

	for(sp=0; sp<K_num_sed_type; sp++){
		for(i=0; i<BEDchange_max_num; i++){
			BEDchange[sp][i][0] = 0;
			BEDchange[sp][i][1] = 1.0;
			BEDchange[sp][i][2] = 1.0;
		}
	}
	for(b=0; b<K_num_sed_type; b++)
		BED_scale[b] = 1.0;
	
	return;
}

/* Memory rationalisation ************************************************************/
void FreeBiolParamArrays(MSEBoxModel *bm)
/* Free memory for those parameter arrays no longer needed (as allocated
to species/time/cohort specific entries of larger arrays in the main setup code) */
{

	if( verbose > 1 )
		printf("Freeing FSBP\n");

	d_free1d(FSPB_FPSi);
	d_free1d(FSPB_FPLi);
	d_free1d(FSPB_FPOi);
	d_free1d(FSPB_FVSi);
	d_free1d(FSPB_FVDi);
	d_free1d(FSPB_FVVi);
	d_free1d(FSPB_FVTi);
	d_free1d(FSPB_FDSi);
	d_free1d(FSPB_FDDi);
	d_free1d(FSPB_FMMi);
	d_free1d(FSPB_FMNi);
	d_free1d(FSPB_SHDi);
	d_free1d(FSPB_SHCi);
	d_free1d(FSPB_SHPi);
	d_free1d(FSPB_SBi);
	d_free1d(FSPB_PINi);
	d_free1d(FSPB_WHBi);
	d_free1d(FSPB_WHTi);
	d_free1d(FSPB_WHSi);
	d_free1d(FSPB_FDBi);
	d_free1d(FSPB_SHBi);
	d_free1d(FSPB_FDCi);
	d_free1d(FSPB_FDOi);
	d_free1d(FSPB_FVOi);
	d_free1d(FSPB_FVBi);
	d_free1d(FSPB_FBPi);
	d_free1d(FSPB_FDEi);
	d_free1d(FSPB_FDFi);
	d_free1d(FSPB_FDPi);
	d_free1d(FSPB_FDMi);
	d_free1d(FSPB_SHRi);
	d_free1d(FSPB_SSKi);
	d_free1d(FSPB_SPi);
	d_free1d(FSPB_REPi);
	d_free1d(FSPB_WDGi);

	if( verbose > 1 )
		printf("Freeing mum\n");
	
	d_free1d(mum_FPSi);
	d_free1d(mum_FPLi);
	d_free1d(mum_FPOi);
	d_free1d(mum_FVSi);
	d_free1d(mum_FVDi);
	d_free1d(mum_FVVi);
	d_free1d(mum_FVTi);
	d_free1d(mum_FDSi);
	d_free1d(mum_FDDi);
	d_free1d(mum_FMMi);
	d_free1d(mum_FMNi);
	d_free1d(mum_SHDi);
	d_free1d(mum_SHCi);
	d_free1d(mum_SHPi);
	d_free1d(mum_SBi);
	d_free1d(mum_PINi);
	d_free1d(mum_WHBi);
	d_free1d(mum_WHTi);
	d_free1d(mum_WHSi);
	d_free1d(mum_FDBi);
	d_free1d(mum_SHBi);
	d_free1d(mum_FDCi);
	d_free1d(mum_FDOi);
	d_free1d(mum_FVOi);
	d_free1d(mum_FVBi);
	d_free1d(mum_FBPi);
	d_free1d(mum_FDEi);
	d_free1d(mum_FDFi);
	d_free1d(mum_FDPi);
	d_free1d(mum_FDMi);
	d_free1d(mum_SHRi);
	d_free1d(mum_SSKi);
	d_free1d(mum_SPi);
	d_free1d(mum_REPi);
	d_free1d(mum_WDGi);

	if( verbose > 1 )
		printf("Freeing C\n");
	
	d_free1d(C_FPSi);
	d_free1d(C_FPLi);
	d_free1d(C_FPOi);
	d_free1d(C_FVSi);
	d_free1d(C_FVDi);
	d_free1d(C_FVVi);
	d_free1d(C_FVTi);
	d_free1d(C_FDSi);
	d_free1d(C_FDDi);
	d_free1d(C_FMMi);
	d_free1d(C_FMNi);
	d_free1d(C_SHDi);
	d_free1d(C_SHCi);
	d_free1d(C_SHPi);
	d_free1d(C_SBi);
	d_free1d(C_PINi);
	d_free1d(C_WHBi);
	d_free1d(C_WHTi);
	d_free1d(C_WHSi);
	d_free1d(C_FDBi);
	d_free1d(C_SHBi);
	d_free1d(C_FDCi);
	d_free1d(C_FDOi);
	d_free1d(C_FVOi);
	d_free1d(C_FVBi);
	d_free1d(C_FBPi);
	d_free1d(C_FDEi);
	d_free1d(C_FDFi);
	d_free1d(C_FDPi);
	d_free1d(C_FDMi);
	d_free1d(C_SHRi);
	d_free1d(C_SSKi);
	d_free1d(C_SPi);
	d_free1d(C_REPi);
	d_free1d(C_WDGi);

	if( verbose > 1 )
		printf("pPREY for verts \n");

	d_free1d(pPREY1FPL1i);
	d_free1d(pPREY2FPL1i);
	d_free1d(pPREY1FPL2i);
	d_free1d(pPREY2FPL2i);
	d_free1d(pPREY1FPS1i); 
	d_free1d(pPREY2FPS1i); 
	d_free1d(pPREY1FPS2i); 
	d_free1d(pPREY2FPS2i); 
	d_free1d(pPREY1FPO1i);
	d_free1d(pPREY2FPO1i);
	d_free1d(pPREY1FPO2i);
	d_free1d(pPREY2FPO2i);
	d_free1d(pPREY1FVD1i);
	d_free1d(pPREY2FVD1i);
	d_free1d(pPREY1FVD2i);
	d_free1d(pPREY2FVD2i);
	d_free1d(pPREY1FVV1i);
	d_free1d(pPREY2FVV1i);
	d_free1d(pPREY1FVV2i);
	d_free1d(pPREY2FVV2i);
	d_free1d(pPREY1FVS1i); 
	d_free1d(pPREY2FVS1i); 
	d_free1d(pPREY1FVS2i); 
	d_free1d(pPREY2FVS2i); 
	d_free1d(pPREY1FVT1i); 
	d_free1d(pPREY2FVT1i); 
	d_free1d(pPREY1FVT2i); 
	d_free1d(pPREY2FVT2i); 
	d_free1d(pPREY1FVO1i); 
	d_free1d(pPREY2FVO1i); 
	d_free1d(pPREY1FVO2i); 
	d_free1d(pPREY2FVO2i);
	d_free1d(pPREY1FVB1i); 
	d_free1d(pPREY2FVB1i); 
	d_free1d(pPREY1FVB2i); 
	d_free1d(pPREY2FVB2i);
	d_free1d(pPREY1FMM1i);
	d_free1d(pPREY2FMM1i);
	d_free1d(pPREY1FMM2i);
	d_free1d(pPREY2FMM2i);
	d_free1d(pPREY1FMN1i);
	d_free1d(pPREY2FMN1i);
	d_free1d(pPREY1FMN2i);
	d_free1d(pPREY2FMN2i);
	d_free1d(pPREY1FBP1i);
	d_free1d(pPREY2FBP1i);
	d_free1d(pPREY1FBP2i);
	d_free1d(pPREY2FBP2i);
	d_free1d(pPREY1FDD1i);
	d_free1d(pPREY2FDD1i);
	d_free1d(pPREY1FDD2i);
	d_free1d(pPREY2FDD2i);
	d_free1d(pPREY1FDS1i);
	d_free1d(pPREY2FDS1i);
	d_free1d(pPREY1FDS2i);
	d_free1d(pPREY2FDS2i);	
	d_free1d(pPREY1FDB1i); 
	d_free1d(pPREY2FDB1i); 
	d_free1d(pPREY1FDB2i); 
	d_free1d(pPREY2FDB2i);
	d_free1d(pPREY1FDC1i); 
	d_free1d(pPREY2FDC1i); 
	d_free1d(pPREY1FDC2i); 
	d_free1d(pPREY2FDC2i);
	d_free1d(pPREY1FDO1i); 
	d_free1d(pPREY2FDO1i); 
	d_free1d(pPREY1FDO2i); 
	d_free1d(pPREY2FDO2i);
	d_free1d(pPREY1FDE1i); 
	d_free1d(pPREY2FDE1i); 
	d_free1d(pPREY1FDE2i); 
	d_free1d(pPREY2FDE2i);
	d_free1d(pPREY1FDF1i); 
	d_free1d(pPREY2FDF1i); 
	d_free1d(pPREY1FDF2i); 
	d_free1d(pPREY2FDF2i);
	d_free1d(pPREY1FDP1i); 
	d_free1d(pPREY2FDP1i); 
	d_free1d(pPREY1FDP2i); 
	d_free1d(pPREY2FDP2i);
	d_free1d(pPREY1FDM1i); 
	d_free1d(pPREY2FDM1i); 
	d_free1d(pPREY1FDM2i); 
	d_free1d(pPREY2FDM2i);
	d_free1d(pPREY1SHD1i); 
	d_free1d(pPREY2SHD1i); 
	d_free1d(pPREY1SHD2i); 
	d_free1d(pPREY2SHD2i);
	d_free1d(pPREY1SHC1i); 
	d_free1d(pPREY2SHC1i); 
	d_free1d(pPREY1SHC2i); 
	d_free1d(pPREY2SHC2i);
	d_free1d(pPREY1SHP1i); 
	d_free1d(pPREY2SHP1i); 
	d_free1d(pPREY1SHP2i); 
	d_free1d(pPREY2SHP2i);
	d_free1d(pPREY1SHB1i); 
	d_free1d(pPREY2SHB1i); 
	d_free1d(pPREY1SHB2i); 
	d_free1d(pPREY2SHB2i);
	d_free1d(pPREY1SHR1i); 
	d_free1d(pPREY2SHR1i); 
	d_free1d(pPREY1SHR2i); 
	d_free1d(pPREY2SHR2i);
	d_free1d(pPREY1SSK1i); 
	d_free1d(pPREY2SSK1i); 
	d_free1d(pPREY1SSK2i); 
	d_free1d(pPREY2SSK2i);
	d_free1d(pPREY1SB1i); 
	d_free1d(pPREY2SB1i); 
	d_free1d(pPREY1SB2i); 
	d_free1d(pPREY2SB2i);
	d_free1d(pPREY1SP1i); 
	d_free1d(pPREY2SP1i); 
	d_free1d(pPREY1SP2i); 
	d_free1d(pPREY2SP2i);
	d_free1d(pPREY1PIN1i); 
	d_free1d(pPREY2PIN1i); 
	d_free1d(pPREY1PIN2i); 
	d_free1d(pPREY2PIN2i);
	d_free1d(pPREY1REP1i); 
	d_free1d(pPREY2REP1i); 
	d_free1d(pPREY1REP2i); 
	d_free1d(pPREY2REP2i);
	d_free1d(pPREY1WHB1i); 
	d_free1d(pPREY2WHB1i); 
	d_free1d(pPREY1WHB2i); 
	d_free1d(pPREY2WHB2i); 
	d_free1d(pPREY1WHT1i); 
	d_free1d(pPREY2WHT1i); 
	d_free1d(pPREY1WHT2i); 
	d_free1d(pPREY2WHT2i); 
	d_free1d(pPREY1WHS1i); 
	d_free1d(pPREY2WHS1i); 
	d_free1d(pPREY1WHS2i); 
	d_free1d(pPREY2WHS2i); 
	d_free1d(pPREY1WDG1i); 
	d_free1d(pPREY2WDG1i); 
	d_free1d(pPREY1WDG2i); 
	d_free1d(pPREY2WDG2i); 

	if( verbose > 1 )
		printf("Freeing pFC\n");

	d_free1d(pFCPINi);
	d_free1d(pFCWHTi);
	d_free1d(pFCWHSi);
	 
	if( verbose > 1 )
		printf("Freeing pPREY for inverts\n");

	d_free1d(pPREYZGi); 
	d_free1d(pPREYZLi); 
	d_free1d(pPREYZMi); 
	d_free1d(pPREYZSi); 
	d_free1d(pPREYBDi); 
	d_free1d(pPREYBOi); 
	d_free1d(pPREYBCi); 
	d_free1d(pPREYBFSi); 
	d_free1d(pPREYBFFi); 
	d_free1d(pPREYBFDi); 
	d_free1d(pPREYBGi); 
	d_free1d(pPREYCEP1i);
	d_free1d(pPREYCEP2i);
	d_free1d(pPREYPWN1i);
	d_free1d(pPREYPWN2i);
	d_free1d(pPREYBMSi); 
	d_free1d(pPREYBMLi); 
	d_free1d(pPREYBMDi); 

	if( verbose > 1 )
		printf("Freeing mS_SB\n");

	if( verbose > 1)
		printf("Freeing ontogenetic feeding parameters\n");

	d_free1d(p_ZGFVDi);
	d_free1d(p_ZLFVDi);
	d_free1d(p_ZMFVDi);
	d_free1d(p_BCFVDi);
	d_free1d(p_BDFVDi);
	d_free1d(p_BFFVDi);
	d_free1d(p_BFSFVDi);
	d_free1d(p_BGFVDi);
	d_free1d(p_BMFVDi);
	d_free1d(p_BMLFVDi);
	
	d_free1d(p_ZGFVSi);
	d_free1d(p_ZLFVSi);
	d_free1d(p_ZMFVSi);
	d_free1d(p_BCFVSi);
	d_free1d(p_BDFVSi);
	d_free1d(p_BFFVSi);
	d_free1d(p_BFSFVSi);
	d_free1d(p_BGFVSi);
	d_free1d(p_BMFVSi);
	d_free1d(p_BMLFVSi);
	
	d_free1d(p_ZGFVVi);
	d_free1d(p_ZLFVVi);
	d_free1d(p_ZMFVVi);
	d_free1d(p_BCFVVi);
	d_free1d(p_BDFVVi);
	d_free1d(p_BFFVVi);
	d_free1d(p_BFSFVVi);
	d_free1d(p_BGFVVi);
	d_free1d(p_BMFVVi);
	d_free1d(p_BMLFVVi);

	d_free1d(p_ZGFVBi);
	d_free1d(p_ZLFVBi);
	d_free1d(p_ZMFVBi);
	d_free1d(p_BCFVBi);
	d_free1d(p_BDFVBi);
	d_free1d(p_BFFVBi);
	d_free1d(p_BFSFVBi);
	d_free1d(p_BGFVBi);
	d_free1d(p_BMFVBi);
	d_free1d(p_BMLFVBi);
	
	d_free1d(p_ZGFVTi);
	d_free1d(p_ZLFVTi);
	d_free1d(p_ZMFVTi);
	d_free1d(p_BCFVTi);
	d_free1d(p_BDFVTi);
	d_free1d(p_BFFVTi);
	d_free1d(p_BFSFVTi);
	d_free1d(p_BGFVTi);
	d_free1d(p_BMFVTi);
	d_free1d(p_BMLFVTi);
	
	d_free1d(p_ZGFVOi);
	d_free1d(p_ZLFVOi);
	d_free1d(p_ZMFVOi);
	d_free1d(p_BCFVOi);
	d_free1d(p_BDFVOi);
	d_free1d(p_BFFVOi);
	d_free1d(p_BFSFVOi);
	d_free1d(p_BGFVOi);
	d_free1d(p_BMFVOi);
	d_free1d(p_BMLFVOi);
	
	d_free1d(p_ZGFMMi);
	d_free1d(p_ZLFMMi);
	d_free1d(p_ZMFMMi);
	d_free1d(p_BCFMMi);
	d_free1d(p_BDFMMi);
	d_free1d(p_BFFMMi);
	d_free1d(p_BFSFMMi);
	d_free1d(p_BGFMMi);
	d_free1d(p_BMFMMi);
	d_free1d(p_BMLFMMi);
	
	d_free1d(p_ZGFDDi);
	d_free1d(p_ZLFDDi);
	d_free1d(p_ZMFDDi);
	d_free1d(p_BCFDDi);
	d_free1d(p_BDFDDi);
	d_free1d(p_BFFDDi);
	d_free1d(p_BFSFDDi);
	d_free1d(p_BGFDDi);
	d_free1d(p_BMFDDi);
	d_free1d(p_BMLFDDi);
	
	d_free1d(p_ZGFDSi);
	d_free1d(p_ZLFDSi);
	d_free1d(p_ZMFDSi);
	d_free1d(p_BCFDSi);
	d_free1d(p_BDFDSi);
	d_free1d(p_BFFDSi);
	d_free1d(p_BFSFDSi);
	d_free1d(p_BGFDSi);
	d_free1d(p_BMFDSi);
	d_free1d(p_BMLFDSi);
	
	d_free1d(p_ZGFDCi);
	d_free1d(p_ZLFDCi);
	d_free1d(p_ZMFDCi);
	d_free1d(p_BCFDCi);
	d_free1d(p_BDFDCi);
	d_free1d(p_BFFDCi);
	d_free1d(p_BFSFDCi);
	d_free1d(p_BGFDCi);
	d_free1d(p_BMFDCi);
	d_free1d(p_BMLFDCi);
	
	d_free1d(p_ZGFDBi);
	d_free1d(p_ZLFDBi);
	d_free1d(p_ZMFDBi);
	d_free1d(p_BCFDBi);
	d_free1d(p_BDFDBi);
	d_free1d(p_BFFDBi);
	d_free1d(p_BFSFDBi);
	d_free1d(p_BGFDBi);
	d_free1d(p_BMFDBi);
	d_free1d(p_BMLFDBi);
	
	d_free1d(p_ZGFDOi);
	d_free1d(p_ZLFDOi);
	d_free1d(p_ZMFDOi);
	d_free1d(p_BCFDOi);
	d_free1d(p_BDFDOi);
	d_free1d(p_BFFDOi);
	d_free1d(p_BFSFDOi);
	d_free1d(p_BGFDOi);
	d_free1d(p_BMFDOi);
	d_free1d(p_BMLFDOi);
	
	d_free1d(p_ZGFDEi);
	d_free1d(p_ZLFDEi);
	d_free1d(p_ZMFDEi);
	d_free1d(p_BCFDEi);
	d_free1d(p_BDFDEi);
	d_free1d(p_BFFDEi);
	d_free1d(p_BFSFDEi);
	d_free1d(p_BGFDEi);
	d_free1d(p_BMFDEi);
	d_free1d(p_BMLFDEi);
	
	d_free1d(p_ZGFDFi);
	d_free1d(p_ZLFDFi);
	d_free1d(p_ZMFDFi);
	d_free1d(p_BCFDFi);
	d_free1d(p_BDFDFi);
	d_free1d(p_BFFDFi);
	d_free1d(p_BFSFDFi);
	d_free1d(p_BGFDFi);
	d_free1d(p_BMFDFi);
	d_free1d(p_BMLFDFi);
	
	d_free1d(p_ZGSHBi);
	d_free1d(p_ZLSHBi);
	d_free1d(p_ZMSHBi);
	d_free1d(p_BCSHBi);
	d_free1d(p_BDSHBi);
	d_free1d(p_BFSHBi);
	d_free1d(p_BFSSHBi);
	d_free1d(p_BGSHBi);
	d_free1d(p_BMSHBi);
	d_free1d(p_BMLSHBi);
	
	d_free1d(p_ZGSHDi);
	d_free1d(p_ZLSHDi);
	d_free1d(p_ZMSHDi);
	d_free1d(p_BCSHDi);
	d_free1d(p_BDSHDi);
	d_free1d(p_BFSHDi);
	d_free1d(p_BFSSHDi);
	d_free1d(p_BGSHDi);
	d_free1d(p_BMSHDi);
	d_free1d(p_BMLSHDi);
	
	d_free1d(p_ZGSHCi);
	d_free1d(p_ZLSHCi);
	d_free1d(p_ZMSHCi);
	d_free1d(p_BCSHCi);
	d_free1d(p_BDSHCi);
	d_free1d(p_BFSHCi);
	d_free1d(p_BFSSHCi);
	d_free1d(p_BGSHCi);
	d_free1d(p_BMSHCi);
	d_free1d(p_BMLSHCi);

	d_free1d(p_ZGSHPi);
	d_free1d(p_ZLSHPi);
	d_free1d(p_ZMSHPi);
	d_free1d(p_BCSHPi);
	d_free1d(p_BDSHPi);
	d_free1d(p_BFSHPi);
	d_free1d(p_BFSSHPi);
	d_free1d(p_BGSHPi);
	d_free1d(p_BMSHPi);
	d_free1d(p_BMLSHPi);
	
	d_free1d(p_ZGSHRi);
	d_free1d(p_ZLSHRi);
	d_free1d(p_ZMSHRi);
	d_free1d(p_BCSHRi);
	d_free1d(p_BDSHRi);
	d_free1d(p_BFSHRi);
	d_free1d(p_BFSSHRi);
	d_free1d(p_BGSHRi);
	d_free1d(p_BMSHRi);
	d_free1d(p_BMLSHRi);
	
	d_free1d(mS_SBFPSi);
	d_free1d(mS_SBFPLi);
	d_free1d(mS_SBFPOi);
	d_free1d(mS_SBFBPi);
	d_free1d(mS_SBFVSi);
	d_free1d(mS_SBFVTi);
	d_free1d(mS_SBFVBi);
	d_free1d(mS_SBFDSi);
	d_free1d(mS_SBFDEi);
	d_free1d(mS_SBFDBi);
	
	if( verbose > 1 )
		printf("Freeing mS_FD\n");

	d_free1d(mS_FDFPSi);
	d_free1d(mS_FDFPLi);
	d_free1d(mS_FDFPOi);
	d_free1d(mS_FDFVSi);
	d_free1d(mS_FDFDSi);
	d_free1d(mS_FDFDDi);
	d_free1d(mS_FDFMMi);
	d_free1d(mS_FDFMNi);
	d_free1d(mS_FDFDBi);
	d_free1d(mS_FDSHBi);
	d_free1d(mS_FDFDCi);
	d_free1d(mS_FDFDOi);
	d_free1d(mS_FDFVOi);
	d_free1d(mS_FDFVTi);
	d_free1d(mS_FDFVBi);
	d_free1d(mS_FDFBPi);
	d_free1d(mS_FDFDEi);
	d_free1d(mS_FDFDFi);

	if( verbose > 1 )
		printf("Freeing _S1 to _S4 movement arrays\n");

	d_free1d(FFPS_S1i);
	d_free1d(FFPS_S2i);
	d_free1d(FFPS_S3i);
	d_free1d(FFPS_S4i);
	d_free1d(FFPL_S1i);
	d_free1d(FFPL_S2i);
	d_free1d(FFPL_S3i);
	d_free1d(FFPL_S4i);
	d_free1d(FFPO_S1i);
	d_free1d(FFPO_S2i);
	d_free1d(FFPO_S3i);
	d_free1d(FFPO_S4i);
	d_free1d(FFVD_S1i);
	d_free1d(FFVD_S2i);
	d_free1d(FFVD_S3i);
	d_free1d(FFVD_S4i);
	d_free1d(FFVV_S1i);
	d_free1d(FFVV_S2i);
	d_free1d(FFVV_S3i);
	d_free1d(FFVV_S4i);
	d_free1d(FFVS_S1i);
	d_free1d(FFVS_S2i);
	d_free1d(FFVS_S3i);
	d_free1d(FFVS_S4i);
	d_free1d(FFVT_S1i);
	d_free1d(FFVT_S2i);
	d_free1d(FFVT_S3i);
	d_free1d(FFVT_S4i);
	d_free1d(FFVO_S1i);
	d_free1d(FFVO_S2i);
	d_free1d(FFVO_S3i);
	d_free1d(FFVO_S4i);
	d_free1d(FFVB_S1i);
	d_free1d(FFVB_S2i);
	d_free1d(FFVB_S3i);
	d_free1d(FFVB_S4i);
	d_free1d(FFMM_S1i);
	d_free1d(FFMM_S2i);
	d_free1d(FFMM_S3i);
	d_free1d(FFMM_S4i);
	d_free1d(FFMN_S1i);
	d_free1d(FFMN_S2i);
	d_free1d(FFMN_S3i);
	d_free1d(FFMN_S4i);
	d_free1d(FFBP_S1i);
	d_free1d(FFBP_S2i);
	d_free1d(FFBP_S3i);
	d_free1d(FFBP_S4i);
	d_free1d(FFDS_S1i);
	d_free1d(FFDS_S2i);
	d_free1d(FFDS_S3i);
	d_free1d(FFDS_S4i);
	d_free1d(FFDD_S1i);
	d_free1d(FFDD_S2i);
	d_free1d(FFDD_S3i);
	d_free1d(FFDD_S4i);
	d_free1d(FFDB_S1i);
	d_free1d(FFDB_S2i);
	d_free1d(FFDB_S3i);
	d_free1d(FFDB_S4i);
	d_free1d(FFDC_S1i);
	d_free1d(FFDC_S2i);
	d_free1d(FFDC_S3i);
	d_free1d(FFDC_S4i);
	d_free1d(FFDO_S1i);
	d_free1d(FFDO_S2i);
	d_free1d(FFDO_S3i);
	d_free1d(FFDO_S4i);
	d_free1d(FFDE_S1i);
	d_free1d(FFDE_S2i);
	d_free1d(FFDE_S3i);
	d_free1d(FFDE_S4i);
	d_free1d(FFDF_S1i);
	d_free1d(FFDF_S2i);
	d_free1d(FFDF_S3i);
	d_free1d(FFDF_S4i);
	d_free1d(FFDP_S1i);
	d_free1d(FFDP_S2i);
	d_free1d(FFDP_S3i);
	d_free1d(FFDP_S4i);
	d_free1d(FFDM_S1i);
	d_free1d(FFDM_S2i);
	d_free1d(FFDM_S3i);
	d_free1d(FFDM_S4i);
	d_free1d(FSHB_S1i);
	d_free1d(FSHB_S2i);
	d_free1d(FSHB_S3i);
	d_free1d(FSHB_S4i);
	d_free1d(FSHD_S1i);
	d_free1d(FSHD_S2i);
	d_free1d(FSHD_S3i);
	d_free1d(FSHD_S4i);
	d_free1d(FSHC_S1i);
	d_free1d(FSHC_S2i);
	d_free1d(FSHC_S3i);
	d_free1d(FSHC_S4i);
	d_free1d(FSHP_S1i);
	d_free1d(FSHP_S2i);
	d_free1d(FSHP_S3i);
	d_free1d(FSHP_S4i);
	d_free1d(FSHR_S1i);
	d_free1d(FSHR_S2i);
	d_free1d(FSHR_S3i);
	d_free1d(FSHR_S4i);
	d_free1d(FSSK_S1i);
	d_free1d(FSSK_S2i);
	d_free1d(FSSK_S3i);
	d_free1d(FSSK_S4i);
	d_free1d(FSB_S1i);
	d_free1d(FSB_S2i);
	d_free1d(FSB_S3i);
	d_free1d(FSB_S4i);
	d_free1d(FSP_S1i);
	d_free1d(FSP_S2i);
	d_free1d(FSP_S3i);
	d_free1d(FSP_S4i);
	d_free1d(FREP_S1i);
	d_free1d(FREP_S2i);
	d_free1d(FREP_S3i);
	d_free1d(FREP_S4i);
	d_free1d(FPIN_S1i);
	d_free1d(FPIN_S2i);
	d_free1d(FPIN_S3i);
	d_free1d(FPIN_S4i);
	d_free1d(FWDG_S1i);
	d_free1d(FWDG_S2i);
	d_free1d(FWDG_S3i);
	d_free1d(FWDG_S4i);
	d_free1d(FWHB_S1i);
	d_free1d(FWHB_S2i);
	d_free1d(FWHB_S3i);
	d_free1d(FWHB_S4i);
	d_free1d(FWHT_S1i);
	d_free1d(FWHT_S2i);
	d_free1d(FWHT_S3i);
	d_free1d(FWHT_S4i);
	d_free1d(FWHS_S1i);
	d_free1d(FWHS_S2i);
	d_free1d(FWHS_S3i);
	d_free1d(FWHS_S4i);
	d_free1d(FCEP_S1i);
	d_free1d(FCEP_S2i);
	d_free1d(FCEP_S3i);
	d_free1d(FCEP_S4i);
	d_free1d(FPWN_S1i);
	d_free1d(FPWN_S2i);
	d_free1d(FPWN_S3i);
	d_free1d(FPWN_S4i);
	d_free1d(FBML_S1i);
	d_free1d(FBML_S2i);
	d_free1d(FBML_S3i);
	d_free1d(FBML_S4i);
	d_free1d(FZL_S1i);
	d_free1d(FZL_S2i);
	d_free1d(FZL_S3i);
	d_free1d(FZL_S4i);

	if( verbose > 1 )
		printf("Freeing _S1 to _S4 for juveniles\n");

	d_free1d(FFPS_S1juvi);
	d_free1d(FFPS_S2juvi);
	d_free1d(FFPS_S3juvi);
	d_free1d(FFPS_S4juvi);
	d_free1d(FFPL_S1juvi);
	d_free1d(FFPL_S2juvi);
	d_free1d(FFPL_S3juvi);
	d_free1d(FFPL_S4juvi);
	d_free1d(FFPO_S1juvi);
	d_free1d(FFPO_S2juvi);
	d_free1d(FFPO_S3juvi);
	d_free1d(FFPO_S4juvi);
	d_free1d(FFVD_S1juvi);
	d_free1d(FFVD_S2juvi);
	d_free1d(FFVD_S3juvi);
	d_free1d(FFVD_S4juvi);
	d_free1d(FFVV_S1juvi);
	d_free1d(FFVV_S2juvi);
	d_free1d(FFVV_S3juvi);
	d_free1d(FFVV_S4juvi);
	d_free1d(FFVS_S1juvi);
	d_free1d(FFVS_S2juvi);
	d_free1d(FFVS_S3juvi);
	d_free1d(FFVS_S4juvi);
	d_free1d(FFVT_S1juvi);
	d_free1d(FFVT_S2juvi);
	d_free1d(FFVT_S3juvi);
	d_free1d(FFVT_S4juvi);
	d_free1d(FFVO_S1juvi);
	d_free1d(FFVO_S2juvi);
	d_free1d(FFVO_S3juvi);
	d_free1d(FFVO_S4juvi);
	d_free1d(FFVB_S1juvi);
	d_free1d(FFVB_S2juvi);
	d_free1d(FFVB_S3juvi);
	d_free1d(FFVB_S4juvi);
	d_free1d(FFMM_S1juvi);
	d_free1d(FFMM_S2juvi);
	d_free1d(FFMM_S3juvi);
	d_free1d(FFMM_S4juvi);
	d_free1d(FFMN_S1juvi);
	d_free1d(FFMN_S2juvi);
	d_free1d(FFMN_S3juvi);
	d_free1d(FFMN_S4juvi);
	d_free1d(FFBP_S1juvi);
	d_free1d(FFBP_S2juvi);
	d_free1d(FFBP_S3juvi);
	d_free1d(FFBP_S4juvi);
	d_free1d(FFDS_S1juvi);
	d_free1d(FFDS_S2juvi);
	d_free1d(FFDS_S3juvi);
	d_free1d(FFDS_S4juvi);
	d_free1d(FFDD_S1juvi);
	d_free1d(FFDD_S2juvi);
	d_free1d(FFDD_S3juvi);
	d_free1d(FFDD_S4juvi);
	d_free1d(FFDB_S1juvi);
	d_free1d(FFDB_S2juvi);
	d_free1d(FFDB_S3juvi);
	d_free1d(FFDB_S4juvi);
	d_free1d(FFDC_S1juvi);
	d_free1d(FFDC_S2juvi);
	d_free1d(FFDC_S3juvi);
	d_free1d(FFDC_S4juvi);
	d_free1d(FFDO_S1juvi);
	d_free1d(FFDO_S2juvi);
	d_free1d(FFDO_S3juvi);
	d_free1d(FFDO_S4juvi);
	d_free1d(FFDE_S1juvi);
	d_free1d(FFDE_S2juvi);
	d_free1d(FFDE_S3juvi);
	d_free1d(FFDE_S4juvi);
	d_free1d(FFDF_S1juvi);
	d_free1d(FFDF_S2juvi);
	d_free1d(FFDF_S3juvi);
	d_free1d(FFDF_S4juvi);
	d_free1d(FFDM_S1juvi);
	d_free1d(FFDM_S2juvi);
	d_free1d(FFDM_S3juvi);
	d_free1d(FFDM_S4juvi);
	d_free1d(FFDP_S1juvi);
	d_free1d(FFDP_S2juvi);
	d_free1d(FFDP_S3juvi);
	d_free1d(FFDP_S4juvi);
	d_free1d(FSHB_S1juvi);
	d_free1d(FSHB_S2juvi);
	d_free1d(FSHB_S3juvi);
	d_free1d(FSHB_S4juvi);
	d_free1d(FSHD_S1juvi);
	d_free1d(FSHD_S2juvi);
	d_free1d(FSHD_S3juvi);
	d_free1d(FSHD_S4juvi);
	d_free1d(FSHC_S1juvi);
	d_free1d(FSHC_S2juvi);
	d_free1d(FSHC_S3juvi);
	d_free1d(FSHC_S4juvi);
	d_free1d(FSHP_S1juvi);
	d_free1d(FSHP_S2juvi);
	d_free1d(FSHP_S3juvi);
	d_free1d(FSHP_S4juvi);
	d_free1d(FSHR_S1juvi);
	d_free1d(FSHR_S2juvi);
	d_free1d(FSHR_S3juvi);
	d_free1d(FSHR_S4juvi);
	d_free1d(FSSK_S1juvi);
	d_free1d(FSSK_S2juvi);
	d_free1d(FSSK_S3juvi);
	d_free1d(FSSK_S4juvi);
	d_free1d(FSB_S1juvi);
	d_free1d(FSB_S2juvi);
	d_free1d(FSB_S3juvi);
	d_free1d(FSB_S4juvi);
	d_free1d(FSP_S1juvi);
	d_free1d(FSP_S2juvi);
	d_free1d(FSP_S3juvi);
	d_free1d(FSP_S4juvi);
	d_free1d(FREP_S1juvi);
	d_free1d(FREP_S2juvi);
	d_free1d(FREP_S3juvi);
	d_free1d(FREP_S4juvi);
	d_free1d(FPIN_S1juvi);
	d_free1d(FPIN_S2juvi);
	d_free1d(FPIN_S3juvi);
	d_free1d(FPIN_S4juvi);
	d_free1d(FWDG_S1juvi);
	d_free1d(FWDG_S2juvi);
	d_free1d(FWDG_S3juvi);
	d_free1d(FWDG_S4juvi);
	d_free1d(FWHB_S1juvi);
	d_free1d(FWHB_S2juvi);
	d_free1d(FWHB_S3juvi);
	d_free1d(FWHB_S4juvi);
	d_free1d(FWHT_S1juvi);
	d_free1d(FWHT_S2juvi);
	d_free1d(FWHT_S3juvi);
	d_free1d(FWHT_S4juvi);
	d_free1d(FWHS_S1juvi);
	d_free1d(FWHS_S2juvi);
	d_free1d(FWHS_S3juvi);
	d_free1d(FWHS_S4juvi);
	d_free1d(FCEP_S1juvi);
	d_free1d(FCEP_S2juvi);
	d_free1d(FCEP_S3juvi);
	d_free1d(FCEP_S4juvi);
	d_free1d(FPWN_S1juvi);
	d_free1d(FPWN_S2juvi);
	d_free1d(FPWN_S3juvi);
	d_free1d(FPWN_S4juvi);

	if( verbose > 1 )
		printf("Freeing VERTday\n");

	d_free1d(VERTday_SBi);
	d_free1d(VERTday_SPi);
	d_free1d(VERTday_FPS1i);
	d_free1d(VERTday_FPS2i);
	d_free1d(VERTday_FPL1i);
	d_free1d(VERTday_FPL2i);
	d_free1d(VERTday_FPO1i);
	d_free1d(VERTday_FPO2i);
	d_free1d(VERTday_FVS1i);
	d_free1d(VERTday_FVS2i);
	d_free1d(VERTday_FVD1i);
	d_free1d(VERTday_FVD2i);
	d_free1d(VERTday_FVV1i);
	d_free1d(VERTday_FVV2i);
	d_free1d(VERTday_FVT1i);
	d_free1d(VERTday_FVT2i);
	d_free1d(VERTday_FVO1i);
	d_free1d(VERTday_FVO2i);
	d_free1d(VERTday_FVB1i);
	d_free1d(VERTday_FVB2i);
	d_free1d(VERTday_FMM1i);
	d_free1d(VERTday_FMM2i);
	d_free1d(VERTday_FMN1i);
	d_free1d(VERTday_FMN2i);
	d_free1d(VERTday_FBP1i);
	d_free1d(VERTday_FBP2i);
	d_free1d(VERTday_FDS1i);
	d_free1d(VERTday_FDS2i);
	d_free1d(VERTday_FDD1i);
	d_free1d(VERTday_FDD2i);
	d_free1d(VERTday_FDB1i);
	d_free1d(VERTday_FDB2i);
	d_free1d(VERTday_FDC1i);
	d_free1d(VERTday_FDC2i);
	d_free1d(VERTday_FDO1i);
	d_free1d(VERTday_FDO2i);
	d_free1d(VERTday_FDE1i);
	d_free1d(VERTday_FDE2i);
	d_free1d(VERTday_FDF1i);
	d_free1d(VERTday_FDF2i);
	d_free1d(VERTday_FDM1i);
	d_free1d(VERTday_FDM2i);
	d_free1d(VERTday_FDP1i);
	d_free1d(VERTday_FDP2i);
	d_free1d(VERTday_SHD1i);
	d_free1d(VERTday_SHD2i);
	d_free1d(VERTday_SHC1i);
	d_free1d(VERTday_SHC2i);
	d_free1d(VERTday_SHP1i);
	d_free1d(VERTday_SHP2i);
	d_free1d(VERTday_SHB1i);
	d_free1d(VERTday_SHB2i);
	d_free1d(VERTday_SHR1i);
	d_free1d(VERTday_SHR2i);
	d_free1d(VERTday_SSK1i);
	d_free1d(VERTday_SSK2i);
	d_free1d(VERTday_REP1i);
	d_free1d(VERTday_REP2i);
	d_free1d(VERTday_PIN1i);
	d_free1d(VERTday_PIN2i);
	d_free1d(VERTday_WDG1i);
	d_free1d(VERTday_WDG2i);
	d_free1d(VERTday_WHB1i);
	d_free1d(VERTday_WHB2i);
	d_free1d(VERTday_WHT1i);
	d_free1d(VERTday_WHT2i);
	d_free1d(VERTday_WHS1i);
	d_free1d(VERTday_WHS2i);
	
	if( verbose > 1 )
		printf("Freeing VERTnight\n");

	d_free1d(VERTnight_SBi);
	d_free1d(VERTnight_SPi);
	d_free1d(VERTnight_FPS1i);
	d_free1d(VERTnight_FPS2i);
	d_free1d(VERTnight_FPL1i);
	d_free1d(VERTnight_FPL2i);
	d_free1d(VERTnight_FPO1i);
	d_free1d(VERTnight_FPO2i);
	d_free1d(VERTnight_FVS1i);
	d_free1d(VERTnight_FVS2i);
	d_free1d(VERTnight_FVD1i);
	d_free1d(VERTnight_FVD2i);
	d_free1d(VERTnight_FVV1i);
	d_free1d(VERTnight_FVV2i);
	d_free1d(VERTnight_FVT1i);
	d_free1d(VERTnight_FVT2i);
	d_free1d(VERTnight_FVO1i);
	d_free1d(VERTnight_FVO2i);
	d_free1d(VERTnight_FVB1i);
	d_free1d(VERTnight_FVB2i);
	d_free1d(VERTnight_FMM1i);
	d_free1d(VERTnight_FMM2i);
	d_free1d(VERTnight_FMN1i);
	d_free1d(VERTnight_FMN2i);
	d_free1d(VERTnight_FBP1i);
	d_free1d(VERTnight_FBP2i);
	d_free1d(VERTnight_FDS1i);
	d_free1d(VERTnight_FDS2i);
	d_free1d(VERTnight_FDD1i);
	d_free1d(VERTnight_FDD2i);
	d_free1d(VERTnight_FDB1i);
	d_free1d(VERTnight_FDB2i);
	d_free1d(VERTnight_FDC1i);
	d_free1d(VERTnight_FDC2i);
	d_free1d(VERTnight_FDO1i);
	d_free1d(VERTnight_FDO2i);
	d_free1d(VERTnight_FDE1i);
	d_free1d(VERTnight_FDE2i);
	d_free1d(VERTnight_FDF1i);
	d_free1d(VERTnight_FDF2i);
	d_free1d(VERTnight_FDP1i);
	d_free1d(VERTnight_FDP2i);
	d_free1d(VERTnight_FDM1i);
	d_free1d(VERTnight_FDM2i);
	d_free1d(VERTnight_SHD1i);
	d_free1d(VERTnight_SHD2i);
	d_free1d(VERTnight_SHC1i);
	d_free1d(VERTnight_SHC2i);
	d_free1d(VERTnight_SHP1i);
	d_free1d(VERTnight_SHP2i);
	d_free1d(VERTnight_SHB1i);
	d_free1d(VERTnight_SHB2i);
	d_free1d(VERTnight_SHR1i);
	d_free1d(VERTnight_SHR2i);
	d_free1d(VERTnight_SSK1i);
	d_free1d(VERTnight_SSK2i);
	d_free1d(VERTnight_REP1i);
	d_free1d(VERTnight_REP2i);
	d_free1d(VERTnight_PIN1i);
	d_free1d(VERTnight_PIN2i);
	d_free1d(VERTnight_WDG1i);
	d_free1d(VERTnight_WDG2i);
	d_free1d(VERTnight_WHB1i);
	d_free1d(VERTnight_WHB2i);
	d_free1d(VERTnight_WHT1i);
	d_free1d(VERTnight_WHT2i);
	d_free1d(VERTnight_WHS1i);
	d_free1d(VERTnight_WHS2i);

	if( verbose > 1 )
		printf("Freeing Migration arrays\n");

	d_free1d(ZL_Migrate_Timei);
	d_free1d(BML_Migrate_Timei);
	d_free1d(jFPL_Migrate_Timei);
	d_free1d(jFPS_Migrate_Timei);
	d_free1d(jFPO_Migrate_Timei);
	d_free1d(jFVD_Migrate_Timei);
	d_free1d(jFVV_Migrate_Timei);
	d_free1d(jFVS_Migrate_Timei);
	d_free1d(jFVB_Migrate_Timei);
	d_free1d(jFVT_Migrate_Timei);
	d_free1d(jFVO_Migrate_Timei);
	d_free1d(jFMM_Migrate_Timei);
	d_free1d(jFMN_Migrate_Timei);
	d_free1d(jFBP_Migrate_Timei);
	d_free1d(jFDD_Migrate_Timei);
	d_free1d(jFDS_Migrate_Timei);
	d_free1d(jFDB_Migrate_Timei);
	d_free1d(jFDC_Migrate_Timei);
	d_free1d(jFDO_Migrate_Timei);
	d_free1d(jFDE_Migrate_Timei);
	d_free1d(jFDF_Migrate_Timei);
	d_free1d(jFDP_Migrate_Timei);
	d_free1d(jFDM_Migrate_Timei);
	d_free1d(jSHD_Migrate_Timei);
	d_free1d(jSHC_Migrate_Timei);
	d_free1d(jSHP_Migrate_Timei);
	d_free1d(jSHB_Migrate_Timei);
	d_free1d(jSHR_Migrate_Timei);
	d_free1d(jSSK_Migrate_Timei);
	d_free1d(jSB_Migrate_Timei);
	d_free1d(jSP_Migrate_Timei);
	d_free1d(jREP_Migrate_Timei);
	d_free1d(jPIN_Migrate_Timei);
	d_free1d(jWDG_Migrate_Timei);
	d_free1d(jWHB_Migrate_Timei);
	d_free1d(jWHT_Migrate_Timei);
	d_free1d(jWHS_Migrate_Timei);
	d_free1d(jCEP_Migrate_Timei);
	d_free1d(jPWN_Migrate_Timei);
	d_free1d(FPL_Migrate_Timei);
	d_free1d(FPO_Migrate_Timei);
	d_free1d(FPS_Migrate_Timei);
	d_free1d(FVD_Migrate_Timei);
	d_free1d(FVV_Migrate_Timei);
	d_free1d(FVS_Migrate_Timei);
	d_free1d(FVB_Migrate_Timei);
	d_free1d(FVT_Migrate_Timei);
	d_free1d(FVO_Migrate_Timei);
	d_free1d(FMM_Migrate_Timei);
	d_free1d(FMN_Migrate_Timei);
	d_free1d(FBP_Migrate_Timei);
	d_free1d(FDD_Migrate_Timei);
	d_free1d(FDS_Migrate_Timei);
	d_free1d(FDB_Migrate_Timei);
	d_free1d(FDC_Migrate_Timei);
	d_free1d(FDO_Migrate_Timei);
	d_free1d(FDE_Migrate_Timei);
	d_free1d(FDF_Migrate_Timei);
	d_free1d(FDP_Migrate_Timei);
	d_free1d(FDM_Migrate_Timei);
	d_free1d(SHD_Migrate_Timei);
	d_free1d(SHC_Migrate_Timei);
	d_free1d(SHP_Migrate_Timei);
	d_free1d(SHB_Migrate_Timei);
	d_free1d(SHR_Migrate_Timei);
	d_free1d(SSK_Migrate_Timei);
	d_free1d(SB_Migrate_Timei);
	d_free1d(SP_Migrate_Timei);
	d_free1d(REP_Migrate_Timei);
	d_free1d(PIN_Migrate_Timei);
	d_free1d(WDG_Migrate_Timei);
	d_free1d(WHB_Migrate_Timei);
	d_free1d(WHT_Migrate_Timei);
	d_free1d(WHS_Migrate_Timei);
	d_free1d(CEP_Migrate_Timei);
	d_free1d(PWN_Migrate_Timei);
	d_free1d(ZL_Migrate_Returni);
	d_free1d(BML_Migrate_Returni);
	d_free1d(jFPL_Migrate_Returni);
	d_free1d(jFPO_Migrate_Returni);
	d_free1d(jFPS_Migrate_Returni);
	d_free1d(jFVD_Migrate_Returni);
	d_free1d(jFVV_Migrate_Returni);
	d_free1d(jFVS_Migrate_Returni);
	d_free1d(jFVB_Migrate_Returni);
	d_free1d(jFVT_Migrate_Returni);
	d_free1d(jFVO_Migrate_Returni);
	d_free1d(jFMM_Migrate_Returni);
	d_free1d(jFMN_Migrate_Returni);
	d_free1d(jFBP_Migrate_Returni);
	d_free1d(jFDD_Migrate_Returni);
	d_free1d(jFDS_Migrate_Returni);
	d_free1d(jFDB_Migrate_Returni);
	d_free1d(jFDC_Migrate_Returni);
	d_free1d(jFDO_Migrate_Returni);
	d_free1d(jFDE_Migrate_Returni);
	d_free1d(jFDF_Migrate_Returni);
	d_free1d(jFDP_Migrate_Returni);
	d_free1d(jFDM_Migrate_Returni);
	d_free1d(jSHD_Migrate_Returni);
	d_free1d(jSHC_Migrate_Returni);
	d_free1d(jSHP_Migrate_Returni);
	d_free1d(jSHB_Migrate_Returni);
	d_free1d(jSHR_Migrate_Returni);
	d_free1d(jSSK_Migrate_Returni);
	d_free1d(jSB_Migrate_Returni);
	d_free1d(jSP_Migrate_Returni);
	d_free1d(jREP_Migrate_Returni);
	d_free1d(jPIN_Migrate_Returni);
	d_free1d(jWDG_Migrate_Returni);
	d_free1d(jWHB_Migrate_Returni);
	d_free1d(jWHT_Migrate_Returni);
	d_free1d(jWHS_Migrate_Returni);
	d_free1d(jCEP_Migrate_Returni);
	d_free1d(jPWN_Migrate_Returni);
	d_free1d(FPL_Migrate_Returni);
	d_free1d(FPO_Migrate_Returni);
	d_free1d(FPS_Migrate_Returni);
	d_free1d(FVD_Migrate_Returni);
	d_free1d(FVV_Migrate_Returni);
	d_free1d(FVS_Migrate_Returni);
	d_free1d(FVB_Migrate_Returni);
	d_free1d(FVT_Migrate_Returni);
	d_free1d(FVO_Migrate_Returni);
	d_free1d(FMM_Migrate_Returni);
	d_free1d(FMN_Migrate_Returni);
	d_free1d(FBP_Migrate_Returni);
	d_free1d(FDD_Migrate_Returni);
	d_free1d(FDS_Migrate_Returni);
	d_free1d(FDB_Migrate_Returni);
	d_free1d(FDC_Migrate_Returni);
	d_free1d(FDO_Migrate_Returni);
	d_free1d(FDE_Migrate_Returni);
	d_free1d(FDF_Migrate_Returni);
	d_free1d(FDP_Migrate_Returni);
	d_free1d(FDM_Migrate_Returni);
	d_free1d(SHD_Migrate_Returni);
	d_free1d(SHC_Migrate_Returni);
	d_free1d(SHP_Migrate_Returni);
	d_free1d(SHB_Migrate_Returni);
	d_free1d(SHR_Migrate_Returni);
	d_free1d(SSK_Migrate_Returni);
	d_free1d(SB_Migrate_Returni);
	d_free1d(SP_Migrate_Returni);
	d_free1d(REP_Migrate_Returni);
	d_free1d(PIN_Migrate_Returni);
	d_free1d(WDG_Migrate_Returni);
	d_free1d(WHB_Migrate_Returni);
	d_free1d(WHT_Migrate_Returni);
	d_free1d(WHS_Migrate_Returni);
	d_free1d(CEP_Migrate_Returni);
	d_free1d(PWN_Migrate_Returni);
	d_free1d(ZL_Migrate_Periodi);
	d_free1d(BML_Migrate_Periodi);
	d_free1d(jFPL_Migrate_Periodi);
	d_free1d(jFPO_Migrate_Periodi);
	d_free1d(jFPS_Migrate_Periodi);
	d_free1d(jFVD_Migrate_Periodi);
	d_free1d(jFVV_Migrate_Periodi);
	d_free1d(jFVS_Migrate_Periodi);
	d_free1d(jFVB_Migrate_Periodi);
	d_free1d(jFVT_Migrate_Periodi);
	d_free1d(jFVO_Migrate_Periodi);
	d_free1d(jFMM_Migrate_Periodi);
	d_free1d(jFMN_Migrate_Periodi);
	d_free1d(jFBP_Migrate_Periodi);
	d_free1d(jFDD_Migrate_Periodi);
	d_free1d(jFDS_Migrate_Periodi);
	d_free1d(jFDB_Migrate_Periodi);
	d_free1d(jFDC_Migrate_Periodi);
	d_free1d(jFDO_Migrate_Periodi);
	d_free1d(jFDE_Migrate_Periodi);
	d_free1d(jFDF_Migrate_Periodi);
	d_free1d(jFDP_Migrate_Periodi);
	d_free1d(jFDM_Migrate_Periodi);
	d_free1d(jSHD_Migrate_Periodi);
	d_free1d(jSHC_Migrate_Periodi);
	d_free1d(jSHP_Migrate_Periodi);
	d_free1d(jSHB_Migrate_Periodi);
	d_free1d(jSHR_Migrate_Periodi);
	d_free1d(jSSK_Migrate_Periodi);
	d_free1d(jSB_Migrate_Periodi);
	d_free1d(jSP_Migrate_Periodi);
	d_free1d(jREP_Migrate_Periodi);
	d_free1d(jPIN_Migrate_Periodi);
	d_free1d(jWDG_Migrate_Periodi);
	d_free1d(jWHB_Migrate_Periodi);
	d_free1d(jWHT_Migrate_Periodi);
	d_free1d(jWHS_Migrate_Periodi);
	d_free1d(jCEP_Migrate_Periodi);
	d_free1d(jPWN_Migrate_Periodi);
	d_free1d(FPL_Migrate_Periodi);
	d_free1d(FPS_Migrate_Periodi);
	d_free1d(FPO_Migrate_Periodi);
	d_free1d(FVD_Migrate_Periodi);
	d_free1d(FVV_Migrate_Periodi);
	d_free1d(FVS_Migrate_Periodi);
	d_free1d(FVB_Migrate_Periodi);
	d_free1d(FVT_Migrate_Periodi);
	d_free1d(FVO_Migrate_Periodi);
	d_free1d(FMM_Migrate_Periodi);
	d_free1d(FMN_Migrate_Periodi);
	d_free1d(FBP_Migrate_Periodi);
	d_free1d(FDD_Migrate_Periodi);
	d_free1d(FDS_Migrate_Periodi);
	d_free1d(FDB_Migrate_Periodi);
	d_free1d(FDC_Migrate_Periodi);
	d_free1d(FDO_Migrate_Periodi);
	d_free1d(FDE_Migrate_Periodi);
	d_free1d(FDF_Migrate_Periodi);
	d_free1d(FDP_Migrate_Periodi);
	d_free1d(FDM_Migrate_Periodi);
	d_free1d(SHD_Migrate_Periodi);
	d_free1d(SHC_Migrate_Periodi);
	d_free1d(SHP_Migrate_Periodi);
	d_free1d(SHB_Migrate_Periodi);
	d_free1d(SHR_Migrate_Periodi);
	d_free1d(SSK_Migrate_Periodi);
	d_free1d(SB_Migrate_Periodi);
	d_free1d(SP_Migrate_Periodi);
	d_free1d(REP_Migrate_Periodi);
	d_free1d(PIN_Migrate_Periodi);
	d_free1d(WDG_Migrate_Periodi);
	d_free1d(WHB_Migrate_Periodi);
	d_free1d(WHT_Migrate_Periodi);
	d_free1d(WHS_Migrate_Periodi);
	d_free1d(CEP_Migrate_Periodi);
	d_free1d(PWN_Migrate_Periodi);
	d_free1d(ZL_FSMi);
	d_free1d(BML_FSMi);
	d_free1d(jFPL_FSMi);
	d_free1d(jFPS_FSMi);
	d_free1d(jFPO_FSMi);
	d_free1d(jFVD_FSMi);
	d_free1d(jFVV_FSMi);
	d_free1d(jFVS_FSMi);
	d_free1d(jFVB_FSMi);
	d_free1d(jFVT_FSMi);
	d_free1d(jFVO_FSMi);
	d_free1d(jFMM_FSMi);
	d_free1d(jFMN_FSMi);
	d_free1d(jFBP_FSMi);
	d_free1d(jFDD_FSMi);
	d_free1d(jFDS_FSMi);
	d_free1d(jFDB_FSMi);
	d_free1d(jFDC_FSMi);
	d_free1d(jFDO_FSMi);
	d_free1d(jFDE_FSMi);
	d_free1d(jFDF_FSMi);
	d_free1d(jFDP_FSMi);
	d_free1d(jFDM_FSMi);
	d_free1d(jSHD_FSMi);
	d_free1d(jSHC_FSMi);
	d_free1d(jSHP_FSMi);
	d_free1d(jSHB_FSMi);
	d_free1d(jSHR_FSMi);
	d_free1d(jSSK_FSMi);
	d_free1d(jSB_FSMi);
	d_free1d(jSP_FSMi);
	d_free1d(jREP_FSMi);
	d_free1d(jPIN_FSMi);
	d_free1d(jWDG_FSMi);
	d_free1d(jWHB_FSMi);
	d_free1d(jWHT_FSMi);
	d_free1d(jWHS_FSMi);
	d_free1d(jCEP_FSMi);
	d_free1d(jPWN_FSMi);
	d_free1d(FPL_FSMi);
	d_free1d(FPS_FSMi);
	d_free1d(FPO_FSMi);
	d_free1d(FVD_FSMi);
	d_free1d(FVV_FSMi);
	d_free1d(FVS_FSMi);
	d_free1d(FVB_FSMi);
	d_free1d(FVT_FSMi);
	d_free1d(FVO_FSMi);
	d_free1d(FMM_FSMi);
	d_free1d(FMN_FSMi);
	d_free1d(FBP_FSMi);
	d_free1d(FDD_FSMi);
	d_free1d(FDS_FSMi);
	d_free1d(FDB_FSMi);
	d_free1d(FDC_FSMi);
	d_free1d(FDO_FSMi);
	d_free1d(FDE_FSMi);
	d_free1d(FDF_FSMi);
	d_free1d(FDP_FSMi);
	d_free1d(FDM_FSMi);
	d_free1d(SHD_FSMi);
	d_free1d(SHC_FSMi);
	d_free1d(SHP_FSMi);
	d_free1d(SHB_FSMi);
	d_free1d(SHR_FSMi);
	d_free1d(SSK_FSMi);
	d_free1d(SB_FSMi);
	d_free1d(SP_FSMi);
	d_free1d(REP_FSMi);
	d_free1d(PIN_FSMi);
	d_free1d(WDG_FSMi);
	d_free1d(WHB_FSMi);
	d_free1d(WHS_FSMi);
	d_free1d(WHT_FSMi);
	d_free1d(CEP_FSMi);
	d_free1d(PWN_FSMi);
	d_free1d(ZL_FSMGi);
	d_free1d(BML_FSMGi);
	d_free1d(jFPL_FSMGi);
	d_free1d(jFPO_FSMGi);
	d_free1d(jFPS_FSMGi);
	d_free1d(jFVD_FSMGi);
	d_free1d(jFVV_FSMGi);
	d_free1d(jFVS_FSMGi);
	d_free1d(jFVB_FSMGi);
	d_free1d(jFVT_FSMGi);
	d_free1d(jFVO_FSMGi);
	d_free1d(jFMM_FSMGi);
	d_free1d(jFMN_FSMGi);
	d_free1d(jFBP_FSMGi);
	d_free1d(jFDD_FSMGi);
	d_free1d(jFDS_FSMGi);
	d_free1d(jFDB_FSMGi);
	d_free1d(jFDC_FSMGi);
	d_free1d(jFDO_FSMGi);
	d_free1d(jFDE_FSMGi);
	d_free1d(jFDF_FSMGi);
	d_free1d(jFDP_FSMGi);
	d_free1d(jFDM_FSMGi);
	d_free1d(jSHD_FSMGi);
	d_free1d(jSHC_FSMGi);
	d_free1d(jSHP_FSMGi);
	d_free1d(jSHB_FSMGi);
	d_free1d(jSHR_FSMGi);
	d_free1d(jSSK_FSMGi);
	d_free1d(jSB_FSMGi);
	d_free1d(jSP_FSMGi);
	d_free1d(jREP_FSMGi);
	d_free1d(jPIN_FSMGi);
	d_free1d(jWDG_FSMGi);
	d_free1d(jWHB_FSMGi);
	d_free1d(jWHS_FSMGi);
	d_free1d(jWHT_FSMGi);
	d_free1d(jCEP_FSMGi);
	d_free1d(jPWN_FSMGi);
	d_free1d(FPL_FSMGi);
	d_free1d(FPS_FSMGi);
	d_free1d(FPO_FSMGi);
	d_free1d(FVD_FSMGi);
	d_free1d(FVV_FSMGi);
	d_free1d(FVS_FSMGi);
	d_free1d(FVB_FSMGi);
	d_free1d(FVT_FSMGi);
	d_free1d(FVO_FSMGi);
	d_free1d(FMM_FSMGi);
	d_free1d(FMN_FSMGi);
	d_free1d(FBP_FSMGi);
	d_free1d(FDD_FSMGi);
	d_free1d(FDS_FSMGi);
	d_free1d(FDB_FSMGi);
	d_free1d(FDC_FSMGi);
	d_free1d(FDO_FSMGi);
	d_free1d(FDE_FSMGi);
	d_free1d(FDF_FSMGi);
	d_free1d(FDP_FSMGi);
	d_free1d(FDM_FSMGi);
	d_free1d(SHD_FSMGi);
	d_free1d(SHC_FSMGi);
	d_free1d(SHP_FSMGi);
	d_free1d(SHB_FSMGi);
	d_free1d(SHR_FSMGi);
	d_free1d(SSK_FSMGi);
	d_free1d(SB_FSMGi);
	d_free1d(SP_FSMGi);
	d_free1d(REP_FSMGi);
	d_free1d(PIN_FSMGi);
	d_free1d(WDG_FSMGi);
	d_free1d(WHB_FSMGi);
	d_free1d(WHT_FSMGi);
	d_free1d(WHS_FSMGi);
	d_free1d(CEP_FSMGi);
	d_free1d(PWN_FSMGi);
	d_free1d(MigIOBox_ZLi);
	d_free1d(MigIOBox_BMLi);
	d_free1d(MigIOBox_FPLjuvi);
	d_free1d(MigIOBox_FPSjuvi);
	d_free1d(MigIOBox_FPOjuvi);
	d_free1d(MigIOBox_FVDjuvi);
	d_free1d(MigIOBox_FVVjuvi);
	d_free1d(MigIOBox_FVSjuvi);
	d_free1d(MigIOBox_FVBjuvi);
	d_free1d(MigIOBox_FVBjuv2i);
	d_free1d(MigIOBox_FVTjuvi);
	d_free1d(MigIOBox_FVTjuv2i);
	d_free1d(MigIOBox_FVOjuvi);
	d_free1d(MigIOBox_FVOjuv2i);
	d_free1d(MigIOBox_FVOjuv3i);
	d_free1d(MigIOBox_FMMjuvi);
	d_free1d(MigIOBox_FMNjuvi);
	d_free1d(MigIOBox_FBPjuvi);
	d_free1d(MigIOBox_FDDjuvi);
	d_free1d(MigIOBox_FDSjuvi);
	d_free1d(MigIOBox_FDBjuvi);
	d_free1d(MigIOBox_FDCjuvi);
	d_free1d(MigIOBox_FDOjuvi);
	d_free1d(MigIOBox_FDEjuvi);
	d_free1d(MigIOBox_FDFjuvi);
	d_free1d(MigIOBox_FDPjuvi);
	d_free1d(MigIOBox_FDMjuvi);
	d_free1d(MigIOBox_SHDjuvi);
	d_free1d(MigIOBox_SHCjuvi);
	d_free1d(MigIOBox_SHPjuvi);
	d_free1d(MigIOBox_SHPjuv2i);
	d_free1d(MigIOBox_SHBjuvi);
	d_free1d(MigIOBox_SHRjuvi);
	d_free1d(MigIOBox_SSKjuvi);
	d_free1d(MigIOBox_SBjuvi);
	d_free1d(MigIOBox_SPjuvi);
	d_free1d(MigIOBox_REPjuvi);
	d_free1d(MigIOBox_REPjuv2i);
	d_free1d(MigIOBox_PINjuvi);
	d_free1d(MigIOBox_PINjuv2i);
	d_free1d(MigIOBox_WDGjuvi);
	d_free1d(MigIOBox_WHBjuvi);
	d_free1d(MigIOBox_WHBjuv2i);
	d_free1d(MigIOBox_WHTjuvi);
	d_free1d(MigIOBox_WHTjuv2i);
	d_free1d(MigIOBox_WHSjuvi);
	d_free1d(MigIOBox_CEPjuvi);
	d_free1d(MigIOBox_PWNjuvi);
	d_free1d(MigIOBox_FPLadi);
	d_free1d(MigIOBox_FPSadi);
	d_free1d(MigIOBox_FPOadi);
	d_free1d(MigIOBox_FVDadi);
	d_free1d(MigIOBox_FVVadi);
	d_free1d(MigIOBox_FVSadi);
	d_free1d(MigIOBox_FVBadi);
	d_free1d(MigIOBox_FVBad2i);
	d_free1d(MigIOBox_FVTadi);
	d_free1d(MigIOBox_FVTad2i);
	d_free1d(MigIOBox_FVOadi);
	d_free1d(MigIOBox_FVOad2i);
	d_free1d(MigIOBox_FVOad3i);
	d_free1d(MigIOBox_FMMadi);
	d_free1d(MigIOBox_FMNadi);
	d_free1d(MigIOBox_FBPadi);
	d_free1d(MigIOBox_FDDadi);
	d_free1d(MigIOBox_FDSadi);
	d_free1d(MigIOBox_FDBadi);
	d_free1d(MigIOBox_FDCadi);
	d_free1d(MigIOBox_FDOadi);
	d_free1d(MigIOBox_FDEadi);
	d_free1d(MigIOBox_FDFadi);
	d_free1d(MigIOBox_FDPadi);
	d_free1d(MigIOBox_FDMadi);
	d_free1d(MigIOBox_SHDadi);
	d_free1d(MigIOBox_SHCadi);
	d_free1d(MigIOBox_SHPadi);
	d_free1d(MigIOBox_SHPad2i);
	d_free1d(MigIOBox_SHBadi);
	d_free1d(MigIOBox_SHRadi);
	d_free1d(MigIOBox_SSKadi);
	d_free1d(MigIOBox_SBadi);
	d_free1d(MigIOBox_SPadi);
	d_free1d(MigIOBox_REPadi);
	d_free1d(MigIOBox_REPad2i);
	d_free1d(MigIOBox_PINadi);
	d_free1d(MigIOBox_PINad2i);
	d_free1d(MigIOBox_WDGadi);
	d_free1d(MigIOBox_WHBadi);
	d_free1d(MigIOBox_WHBad2i);
	d_free1d(MigIOBox_WHTadi);
	d_free1d(MigIOBox_WHTad2i);
	d_free1d(MigIOBox_WHSadi);
	d_free1d(MigIOBox_CEPadi);
	d_free1d(MigIOBox_PWNadi);
	d_free1d(jFPL_ReturnStocki);
	d_free1d(jFPS_ReturnStocki);
	d_free1d(jFPO_ReturnStocki);
	d_free1d(jFVD_ReturnStocki);
	d_free1d(jFVV_ReturnStocki);
	d_free1d(jFVS_ReturnStocki);
	d_free1d(jFVB_ReturnStocki);
	d_free1d(jFVT_ReturnStocki);
	d_free1d(jFVO_ReturnStocki);
	d_free1d(jFMM_ReturnStocki);
	d_free1d(jFMN_ReturnStocki);
	d_free1d(jFBP_ReturnStocki);
	d_free1d(jFDD_ReturnStocki);
	d_free1d(jFDS_ReturnStocki);
	d_free1d(jFDB_ReturnStocki);
	d_free1d(jFDC_ReturnStocki);
	d_free1d(jFDO_ReturnStocki);
	d_free1d(jFDE_ReturnStocki);
	d_free1d(jFDF_ReturnStocki);
	d_free1d(jFDP_ReturnStocki);
	d_free1d(jFDM_ReturnStocki);
	d_free1d(jSHD_ReturnStocki);
	d_free1d(jSHC_ReturnStocki);
	d_free1d(jSHP_ReturnStocki);
	d_free1d(jSHB_ReturnStocki);
	d_free1d(jSHR_ReturnStocki);
	d_free1d(jSSK_ReturnStocki);
	d_free1d(jSB_ReturnStocki);
	d_free1d(jSP_ReturnStocki);
	d_free1d(jREP_ReturnStocki);
	d_free1d(jPIN_ReturnStocki);
	d_free1d(jWDG_ReturnStocki);
	d_free1d(jWHB_ReturnStocki);
	d_free1d(jWHT_ReturnStocki);
	d_free1d(jWHS_ReturnStocki);
	d_free1d(FPL_ReturnStocki);
	d_free1d(FPO_ReturnStocki);
	d_free1d(FPS_ReturnStocki);
	d_free1d(FVD_ReturnStocki);
	d_free1d(FVV_ReturnStocki);
	d_free1d(FVS_ReturnStocki);
	d_free1d(FVB_ReturnStocki);
	d_free1d(FVT_ReturnStocki);
	d_free1d(FVO_ReturnStocki);
	d_free1d(FMM_ReturnStocki);
	d_free1d(FMN_ReturnStocki);
	d_free1d(FBP_ReturnStocki);
	d_free1d(FDD_ReturnStocki);
	d_free1d(FDS_ReturnStocki);
	d_free1d(FDB_ReturnStocki);
	d_free1d(FDC_ReturnStocki);
	d_free1d(FDO_ReturnStocki);
	d_free1d(FDE_ReturnStocki);
	d_free1d(FDF_ReturnStocki);
	d_free1d(FDP_ReturnStocki);
	d_free1d(FDM_ReturnStocki);
	d_free1d(SHD_ReturnStocki);
	d_free1d(SHC_ReturnStocki);
	d_free1d(SHP_ReturnStocki);
	d_free1d(SHB_ReturnStocki);
	d_free1d(SHR_ReturnStocki);
	d_free1d(SSK_ReturnStocki);
	d_free1d(SB_ReturnStocki);
	d_free1d(SP_ReturnStocki);
	d_free1d(REP_ReturnStocki);
	d_free1d(PIN_ReturnStocki);
	d_free1d(WDG_ReturnStocki);
	d_free1d(WHB_ReturnStocki);
	d_free1d(WHT_ReturnStocki);
	d_free1d(WHS_ReturnStocki);
	

	if( verbose > 1 )
		printf("Freeing KMIG arrays\n");

	d_free1d(KMIGa_INVERTi);
	d_free1d(KMIGa_FPLi);
	d_free1d(KMIGa_FPLrni);
	d_free1d(KMIGa_FPLsni);
	d_free1d(KMIGa_FPSi);
	d_free1d(KMIGa_FPSrni);
	d_free1d(KMIGa_FPSsni);
	d_free1d(KMIGa_FPOi);
	d_free1d(KMIGa_FPOrni);
	d_free1d(KMIGa_FPOsni);
	d_free1d(KMIGa_FVDi);
	d_free1d(KMIGa_FVDrni);
	d_free1d(KMIGa_FVDsni);
	d_free1d(KMIGa_FVVi);
	d_free1d(KMIGa_FVVrni);
	d_free1d(KMIGa_FVVsni);
	d_free1d(KMIGa_FVSi);
	d_free1d(KMIGa_FVSrni);
	d_free1d(KMIGa_FVSsni);
	d_free1d(KMIGa_FVBi);
	d_free1d(KMIGa_FVBrni);
	d_free1d(KMIGa_FVBsni);
	d_free1d(KMIGa_FVTi);
	d_free1d(KMIGa_FVTrni);
	d_free1d(KMIGa_FVTsni);
	d_free1d(KMIGa_FVOi);
	d_free1d(KMIGa_FVOrni);
	d_free1d(KMIGa_FVOsni);
	d_free1d(KMIGa_FMMi);
	d_free1d(KMIGa_FMMrni);
	d_free1d(KMIGa_FMMsni);
	d_free1d(KMIGa_FMNi);
	d_free1d(KMIGa_FMNrni);
	d_free1d(KMIGa_FMNsni);
	d_free1d(KMIGa_FBPi);
	d_free1d(KMIGa_FBPrni);
	d_free1d(KMIGa_FBPsni);
	d_free1d(KMIGa_FDDi);
	d_free1d(KMIGa_FDDrni);
	d_free1d(KMIGa_FDDsni);
	d_free1d(KMIGa_FDSi);
	d_free1d(KMIGa_FDSrni);
	d_free1d(KMIGa_FDSsni);
	d_free1d(KMIGa_FDBi);
	d_free1d(KMIGa_FDBrni);
	d_free1d(KMIGa_FDBsni);
	d_free1d(KMIGa_FDCi);
	d_free1d(KMIGa_FDCrni);
	d_free1d(KMIGa_FDCsni);
	d_free1d(KMIGa_FDOi);
	d_free1d(KMIGa_FDOrni);
	d_free1d(KMIGa_FDOsni);
	d_free1d(KMIGa_FDEi);
	d_free1d(KMIGa_FDErni);
	d_free1d(KMIGa_FDEsni);
	d_free1d(KMIGa_FDFi);
	d_free1d(KMIGa_FDFrni);
	d_free1d(KMIGa_FDFsni);
	d_free1d(KMIGa_FDPi);
	d_free1d(KMIGa_FDPrni);
	d_free1d(KMIGa_FDPsni);
	d_free1d(KMIGa_FDMi);
	d_free1d(KMIGa_FDMrni);
	d_free1d(KMIGa_FDMsni);
	d_free1d(KMIGa_SHDi);
	d_free1d(KMIGa_SHDrni);
	d_free1d(KMIGa_SHDsni);
	d_free1d(KMIGa_SHCi);
	d_free1d(KMIGa_SHCrni);
	d_free1d(KMIGa_SHCsni);
	d_free1d(KMIGa_SHPi);
	d_free1d(KMIGa_SHPrni);
	d_free1d(KMIGa_SHPsni);
	d_free1d(KMIGa_SHBi);
	d_free1d(KMIGa_SHBrni);
	d_free1d(KMIGa_SHBsni);
	d_free1d(KMIGa_SHRi);
	d_free1d(KMIGa_SHRrni);
	d_free1d(KMIGa_SHRsni);
	d_free1d(KMIGa_SSKi);
	d_free1d(KMIGa_SSKrni);
	d_free1d(KMIGa_SSKsni);
	d_free1d(KMIGa_SBi);
	d_free1d(KMIGa_SBrni);
	d_free1d(KMIGa_SBsni); 
	d_free1d(KMIGa_SPi);
	d_free1d(KMIGa_SPrni);
	d_free1d(KMIGa_SPsni);
	d_free1d(KMIGa_REPi);
	d_free1d(KMIGa_REPrni);
	d_free1d(KMIGa_REPsni);
	d_free1d(KMIGa_PINi);
	d_free1d(KMIGa_PINrni);
	d_free1d(KMIGa_PINsni);
	d_free1d(KMIGa_WDGi);
	d_free1d(KMIGa_WDGrni);
	d_free1d(KMIGa_WDGsni);
	d_free1d(KMIGa_WHBi);
	d_free1d(KMIGa_WHBrni);
	d_free1d(KMIGa_WHBsni); 
	d_free1d(KMIGa_WHTi);
	d_free1d(KMIGa_WHTrni);
	d_free1d(KMIGa_WHTsni);
	d_free1d(KMIGa_WHSi);
	d_free1d(KMIGa_WHSrni);
	d_free1d(KMIGa_WHSsni);
	
	if( verbose > 1 )
		printf("Freeing recruit_vdistrib\n");

	d_free1d(FPS_recruit_vdistribi);
	d_free1d(FPL_recruit_vdistribi);
	d_free1d(FPO_recruit_vdistribi);
	d_free1d(FVD_recruit_vdistribi);
	d_free1d(FVV_recruit_vdistribi);
	d_free1d(FVS_recruit_vdistribi);
	d_free1d(FVT_recruit_vdistribi);
	d_free1d(FVO_recruit_vdistribi);
	d_free1d(FVB_recruit_vdistribi);
	d_free1d(FMM_recruit_vdistribi);
	d_free1d(FMN_recruit_vdistribi);
	d_free1d(FBP_recruit_vdistribi);
	d_free1d(FDD_recruit_vdistribi);
	d_free1d(FDS_recruit_vdistribi);
	d_free1d(FDB_recruit_vdistribi);
	d_free1d(FDC_recruit_vdistribi);
	d_free1d(FDO_recruit_vdistribi);
	d_free1d(FDE_recruit_vdistribi);
	d_free1d(FDF_recruit_vdistribi);
	d_free1d(FDP_recruit_vdistribi);
	d_free1d(FDM_recruit_vdistribi);
	d_free1d(SHD_recruit_vdistribi);
	d_free1d(SHC_recruit_vdistribi);
	d_free1d(SHP_recruit_vdistribi);
	d_free1d(SHB_recruit_vdistribi);
	d_free1d(SHR_recruit_vdistribi);
	d_free1d(SSK_recruit_vdistribi);
	d_free1d(SB_recruit_vdistribi);
	d_free1d(SP_recruit_vdistribi);
	d_free1d(REP_recruit_vdistribi);
	d_free1d(PIN_recruit_vdistribi);
	d_free1d(WDG_recruit_vdistribi);
	d_free1d(WHB_recruit_vdistribi);
	d_free1d(WHT_recruit_vdistribi);
	d_free1d(WHS_recruit_vdistribi);

	if( verbose > 1 )
		printf("Freeing recruit_hdistrib\n");

	d_free1d(FPS_recruit_hdistribi);
	d_free1d(FPL_recruit_hdistribi);
	d_free1d(FPO_recruit_hdistribi);
	d_free1d(FVD_recruit_hdistribi);
	d_free1d(FVV_recruit_hdistribi);
	d_free1d(FVS_recruit_hdistribi);
	d_free1d(FVT_recruit_hdistribi);
	d_free1d(FVO_recruit_hdistribi);
	d_free1d(FVB_recruit_hdistribi);
	d_free1d(FMM_recruit_hdistribi);
	d_free1d(FMN_recruit_hdistribi);
	d_free1d(FBP_recruit_hdistribi);
	d_free1d(FDD_recruit_hdistribi);
	d_free1d(FDS_recruit_hdistribi);
	d_free1d(FDB_recruit_hdistribi);
	d_free1d(FDC_recruit_hdistribi);
	d_free1d(FDO_recruit_hdistribi);
	d_free1d(FDF_recruit_hdistribi);
	d_free1d(FDE_recruit_hdistribi);
	d_free1d(FDM_recruit_hdistribi);
	d_free1d(FDP_recruit_hdistribi);
	d_free1d(SHD_recruit_hdistribi);
	d_free1d(SHC_recruit_hdistribi);
	d_free1d(SHP_recruit_hdistribi);
	d_free1d(SHB_recruit_hdistribi);
	d_free1d(SHR_recruit_hdistribi);
	d_free1d(SSK_recruit_hdistribi);
	d_free1d(SB_recruit_hdistribi);
	d_free1d(SP_recruit_hdistribi);
	d_free1d(REP_recruit_hdistribi);
	d_free1d(PIN_recruit_hdistribi);
	d_free1d(WDG_recruit_hdistribi);
	d_free1d(WHB_recruit_hdistribi);
	d_free1d(WHT_recruit_hdistribi);
	d_free1d(WHS_recruit_hdistribi);

	if( verbose > 1 )
		printf("Freeing KDENR\n");

	d_free1d(KDENR_FPSi);
	d_free1d(KDENR_FPLi);
	d_free1d(KDENR_FPOi);
	d_free1d(KDENR_FVDi);
	d_free1d(KDENR_FVVi);
	d_free1d(KDENR_FVSi);
	d_free1d(KDENR_FVTi);
	d_free1d(KDENR_FVOi);
	d_free1d(KDENR_FVBi);
	d_free1d(KDENR_FMMi);
	d_free1d(KDENR_FMNi);
	d_free1d(KDENR_FBPi);
	d_free1d(KDENR_FDDi);
	d_free1d(KDENR_FDSi);
	d_free1d(KDENR_FDBi);
	d_free1d(KDENR_FDCi);
	d_free1d(KDENR_FDOi);
	d_free1d(KDENR_FDFi);
	d_free1d(KDENR_FDEi);
	d_free1d(KDENR_FDMi);
	d_free1d(KDENR_FDPi);
	d_free1d(KDENR_SHDi);
	d_free1d(KDENR_SHCi);
	d_free1d(KDENR_SHPi);
	d_free1d(KDENR_SHBi);
	d_free1d(KDENR_SHRi);
	d_free1d(KDENR_SSKi);
	d_free1d(KDENR_SBi);
	d_free1d(KDENR_SPi);
	d_free1d(KDENR_REPi);
	d_free1d(KDENR_PINi);
	d_free1d(KDENR_WDGi);
	d_free1d(KDENR_WHBi);
	d_free1d(KDENR_WHTi);
	d_free1d(KDENR_WHSi);

	if( verbose > 1 )
		printf("Freeing pSTOCK\n");

	d_free1d(pSTOCK_FPSi);
	d_free1d(pSTOCK_FPLi);
	d_free1d(pSTOCK_FPOi);
	d_free1d(pSTOCK_FVDi);
	d_free1d(pSTOCK_FVVi);
	d_free1d(pSTOCK_FVSi);
	d_free1d(pSTOCK_FVTi);
	d_free1d(pSTOCK_FVOi);
	d_free1d(pSTOCK_FVBi);
	d_free1d(pSTOCK_FMMi);
	d_free1d(pSTOCK_FMNi);
	d_free1d(pSTOCK_FBPi);
	d_free1d(pSTOCK_FDDi);
	d_free1d(pSTOCK_FDSi);
	d_free1d(pSTOCK_FDBi);
	d_free1d(pSTOCK_FDCi);
	d_free1d(pSTOCK_FDOi);
	d_free1d(pSTOCK_FDFi);
	d_free1d(pSTOCK_FDEi);
	d_free1d(pSTOCK_FDMi);
	d_free1d(pSTOCK_FDPi);
	d_free1d(pSTOCK_SHDi);
	d_free1d(pSTOCK_SHCi);
	d_free1d(pSTOCK_SHPi);
	d_free1d(pSTOCK_SHBi);
	d_free1d(pSTOCK_SHRi);
	d_free1d(pSTOCK_SSKi);
	d_free1d(pSTOCK_SBi);
	d_free1d(pSTOCK_SPi);
	d_free1d(pSTOCK_REPi);
	d_free1d(pSTOCK_PINi);
	d_free1d(pSTOCK_WDGi);
	d_free1d(pSTOCK_WHBi);
	d_free1d(pSTOCK_WHTi);
	d_free1d(pSTOCK_WHSi);

	if( verbose > 1 )
		printf("Freeing stock_struct\n");

	d_free1d(FPS_stock_structi);
	d_free1d(FPL_stock_structi);
	d_free1d(FPO_stock_structi);
	d_free1d(FVD_stock_structi);
	d_free1d(FVV_stock_structi);
	d_free1d(FVS_stock_structi);
	d_free1d(FVT_stock_structi);
	d_free1d(FVO_stock_structi);
	d_free1d(FVB_stock_structi);
	d_free1d(FMM_stock_structi);
	d_free1d(FMN_stock_structi);
	d_free1d(FBP_stock_structi);
	d_free1d(FDD_stock_structi);
	d_free1d(FDS_stock_structi);
	d_free1d(FDB_stock_structi);
	d_free1d(FDC_stock_structi);
	d_free1d(FDO_stock_structi);
	d_free1d(FDF_stock_structi);
	d_free1d(FDE_stock_structi);
	d_free1d(FDM_stock_structi);
	d_free1d(FDP_stock_structi);
	d_free1d(SHD_stock_structi);
	d_free1d(SHC_stock_structi);
	d_free1d(SHP_stock_structi);
	d_free1d(SHB_stock_structi);
	d_free1d(SHR_stock_structi);
	d_free1d(SSK_stock_structi);
	d_free1d(SB_stock_structi);
	d_free1d(SP_stock_structi);
	d_free1d(REP_stock_structi);
	d_free1d(PIN_stock_structi);
	d_free1d(WDG_stock_structi);
	d_free1d(WHB_stock_structi);
	d_free1d(WHT_stock_structi);
	d_free1d(WHS_stock_structi);

	d_free1d(FPS_vert_stock_structi);
	d_free1d(FPL_vert_stock_structi);
	d_free1d(FPO_vert_stock_structi);
	d_free1d(FVD_vert_stock_structi);
	d_free1d(FVV_vert_stock_structi);
	d_free1d(FVS_vert_stock_structi);
	d_free1d(FVT_vert_stock_structi);
	d_free1d(FVO_vert_stock_structi);
	d_free1d(FVB_vert_stock_structi);
	d_free1d(FMM_vert_stock_structi);
	d_free1d(FMN_vert_stock_structi);
	d_free1d(FBP_vert_stock_structi);
	d_free1d(FDD_vert_stock_structi);
	d_free1d(FDS_vert_stock_structi);
	d_free1d(FDB_vert_stock_structi);
	d_free1d(FDC_vert_stock_structi);
	d_free1d(FDO_vert_stock_structi);
	d_free1d(FDF_vert_stock_structi);
	d_free1d(FDE_vert_stock_structi);
	d_free1d(FDM_vert_stock_structi);
	d_free1d(FDP_vert_stock_structi);
	d_free1d(SHD_vert_stock_structi);
	d_free1d(SHC_vert_stock_structi);
	d_free1d(SHP_vert_stock_structi);
	d_free1d(SHB_vert_stock_structi);
	d_free1d(SHR_vert_stock_structi);
	d_free1d(SSK_vert_stock_structi);
	d_free1d(SB_vert_stock_structi);
	d_free1d(SP_vert_stock_structi);
	d_free1d(REP_vert_stock_structi);
	d_free1d(PIN_vert_stock_structi);
	d_free1d(WDG_vert_stock_structi);
	d_free1d(WHB_vert_stock_structi);
	d_free1d(WHT_vert_stock_structi);
	d_free1d(WHS_vert_stock_structi);

	if( verbose > 1 )
		printf("Freeing habitat for inverts\n");

	d_free1d(habitat_BFSi); 
	d_free1d(habitat_BFFi);
	d_free1d(habitat_BFDi); 
	d_free1d(habitat_BGi); 
	d_free1d(habitat_BMSi); 
	d_free1d(habitat_BMLi); 
	d_free1d(habitat_BMDi); 
	d_free1d(habitat_ZGi); 
	d_free1d(habitat_ZLi); 
	d_free1d(habitat_BCi); 
	d_free1d(habitat_BDi); 
	d_free1d(habitat_MAi); 
	d_free1d(habitat_SGi); 

	if( verbose > 1 )
		printf("Freeing juv_habitat\n");

	d_free1d(juv_habitat_CEPi); 
	d_free1d(juv_habitat_PWNi); 
	d_free1d(juv_habitat_FPSi); 
	d_free1d(juv_habitat_FPLi); 
	d_free1d(juv_habitat_FPOi); 
	d_free1d(juv_habitat_FVSi); 
	d_free1d(juv_habitat_FVDi);  
	d_free1d(juv_habitat_FVVi);
	d_free1d(juv_habitat_FVTi); 
	d_free1d(juv_habitat_FVOi);
	d_free1d(juv_habitat_FVBi);
	d_free1d(juv_habitat_FMMi); 
	d_free1d(juv_habitat_FMNi); 
	d_free1d(juv_habitat_FBPi); 
	d_free1d(juv_habitat_FDSi); 
	d_free1d(juv_habitat_FDDi); 
	d_free1d(juv_habitat_FDBi); 
	d_free1d(juv_habitat_FDCi); 
	d_free1d(juv_habitat_FDOi); 
	d_free1d(juv_habitat_FDFi); 
	d_free1d(juv_habitat_FDEi);  
	d_free1d(juv_habitat_FDPi);  
	d_free1d(juv_habitat_FDMi);  
	d_free1d(juv_habitat_SHDi);   
	d_free1d(juv_habitat_SHCi);
	d_free1d(juv_habitat_SHPi); 
	d_free1d(juv_habitat_SHBi); 
	d_free1d(juv_habitat_SHRi); 
	d_free1d(juv_habitat_SSKi); 
	d_free1d(juv_habitat_SBi); 
	d_free1d(juv_habitat_SPi); 
	d_free1d(juv_habitat_REPi); 
	d_free1d(juv_habitat_PINi); 
	d_free1d(juv_habitat_WDGi); 
	d_free1d(juv_habitat_WHBi); 
	d_free1d(juv_habitat_WHTi);
	d_free1d(juv_habitat_WHSi);

	if( verbose > 1 )
		printf("Freeing ad_habitat\n");

	d_free1d(ad_habitat_CEPi); 
	d_free1d(ad_habitat_PWNi); 
	d_free1d(ad_habitat_FPSi); 
	d_free1d(ad_habitat_FPLi); 
	d_free1d(ad_habitat_FPOi); 
	d_free1d(ad_habitat_FVSi); 
	d_free1d(ad_habitat_FVDi);  
	d_free1d(ad_habitat_FVVi);
	d_free1d(ad_habitat_FVTi); 
	d_free1d(ad_habitat_FMMi); 
	d_free1d(ad_habitat_FMNi); 
	d_free1d(ad_habitat_FDSi); 
	d_free1d(ad_habitat_FDDi); 
	d_free1d(ad_habitat_FDBi); 
	d_free1d(ad_habitat_SHBi); 
	d_free1d(ad_habitat_FDCi); 
	d_free1d(ad_habitat_FDOi); 
	d_free1d(ad_habitat_FVOi); 
	d_free1d(ad_habitat_SHDi); 
	d_free1d(ad_habitat_SHCi); 
	d_free1d(ad_habitat_SHPi); 
	d_free1d(ad_habitat_SBi); 
	d_free1d(ad_habitat_PINi); 
	d_free1d(ad_habitat_WHBi); 
	d_free1d(ad_habitat_WHTi); 
	d_free1d(ad_habitat_WHSi); 
	d_free1d(ad_habitat_FVBi);
	d_free1d(ad_habitat_FDEi);
	d_free1d(ad_habitat_FDFi);
	d_free1d(ad_habitat_FDPi);
	d_free1d(ad_habitat_FDMi);
	d_free1d(ad_habitat_FBPi);
	d_free1d(ad_habitat_SPi);
	d_free1d(ad_habitat_SHRi);
	d_free1d(ad_habitat_SSKi);
	d_free1d(ad_habitat_WDGi);
	d_free1d(ad_habitat_REPi);

	if( verbose > 1 )
		printf("Freeing Tchange\n");

	d_free1d(Tchange_starti);
	d_free1d(Tchange_periodi);
	d_free1d(Tchange_multi);
	d_free1d(vertTchange_multi);

	if( verbose > 1 )
		printf("Freeing Schange\n");

	d_free1d(Schange_starti);
	d_free1d(Schange_periodi);
	d_free1d(Schange_multi);
	d_free1d(vertSchange_multi);

	if( verbose > 1 )
		printf("Freeing REEFchange, FLATchange and SOFTchange\n");

	d_free1d(REEFchange_starti);
	d_free1d(REEFchange_periodi);
	d_free1d(REEFchange_multi);
	d_free1d(FLATchange_starti);
	d_free1d(FLATchange_periodi);
	d_free1d(FLATchange_multi);
	d_free1d(SOFTchange_starti);
	d_free1d(SOFTchange_periodi);
	d_free1d(SOFTchange_multi);

	return;
}

/* Parameter reading **********************************************************************/

double  readValue(int localecotest, int non_reg, FILE *infile, int entry_type, char *valueName)
/*  This routine reads a parameter value of ecological models and
    modelling process according to its name, by searching from 
    the begining of the file. 
 
    Inputs: FILE  *infile:  handle of input file,  
 	    char  *valueName: parameter name.
    Output: returned value of the parameter, or 0.0 if it's not found.
 
    11/8/1995, KYO
    29/4/1996, KYO, Updated
    9/10/96,   KYO, Updated
 */
{
    double	value, base, diff;
    char	ch,  buf[200], seps[] = " ,\t\n";
    char	*varstr, *valuestr;
    int		buflen = 200;

   /* Loop for all lines */
    fseek(infile, 0L, 0);
    while (fgets(buf, buflen, infile) != NULL) { 
	   ch = buf[0];
	   if ( (ch != '#') && (ch != ' ') && 
		(ch != '\n')&& (ch != '\t') )
	   {  /* it's a parameter line */

	      varstr = strtok( buf, seps);

	      if (strcmp(varstr, valueName) == 0) {
			valuestr = strtok( NULL, seps);
            if (localecotest > 2)
				printf("Ecosystem parameter: %s = %s\n", varstr, valuestr);
 			value = (double) atof(valuestr);
			if (value < 0.0 && non_reg) 
				quit("Error: Parameter %s with an invalid value: %e\n", varstr, value);
			switch(entry_type){
			case no_checking:
				/* No check necessary */
				break;
			case binary_check:
				/* flag value so either 1 or 0 */
				if(value != 0.0 && value != 1.0)
					quit("Error: flag %s must be either 1 or 0\n", valueName);
				break;
			case proportion_check:
				/* value must be between 0 and 1 */
				if(value < 0.0 && value > 1.0)
					quit("Error: flag %s must be between 0 and 1 (currently %f)\n", valueName, value);
				break;
			case integer_check:
				/* value must be integer */
				base = floor(value);
				diff = fabs(base - value);
				if(diff > 0)
					quit("Error: value of %s must be an integer (currently %f)\n", valueName, value);
				break;
			default:
				quit("Error: invalid entry_value must be set to 0, 1, 2, or 4, but current set to %d for %s (3 would indicate a sum which is of no use for single value entries)\n", entry_type, valueName);
				break;
			}
	        return value;
	      }	  
	   }
    } 
    quit("Error: Cannot find ecological parameter %s.\n", valueName); 
    return 0.0;
}

int readModelBioParameter(MSEBoxModel *bm, char *filename)
/*  This routine reads all parameters of the ecological models
 *
 *  Input:  char *filename: pointer to constant filename 
 *
 */
{
	FILE	*infile;
	double  numsec = 86400.0;		/* number of seconds in a day */
	double  numsechr = 3600.0;		/* number of seconds in a hour */
	int  quarters = 4;				/* number of quarters a year */
	int  matclasses = 2;			/* number distinct maturity types, juvenile and adult */
	int  counter;					/* spare counter for use when reading in arrays */
	int  cohort = bm->K_num_cohorts;
	int  numbox = bm->nbox;
	int  numlayer = bm->wcnz;
	int  invcohort = bm->K_num_invcohorts;
	int  sp, verifcounter;
	double nset, base, diff;

	if ((infile = fopen(filename, "rt")) == NULL)
	{ 
	  fprintf(stderr, "Cannot open biological input file. \n");
	  return FALSE;
	}
	/* Note: time dependent parameters adjusted from /d to /s */

	/** Flags and switches **********************************************************************************************/

/* Flags and switches determining set-up and recording */
	printf("Biological parameter file loading\n");
	printf("0                                 100\n");
	printf("**");
	
	bm->ecotest = (int) readValue(bm->ecotest, 1, infile, no_checking, "ecotest");
	bm->do_availflag = (int) readValue(bm->ecotest, 1, infile, binary_check, "availflag");
	bm->flagrandom	=(int) readValue(bm->ecotest, 1, infile, binary_check, "flagrandom");
	bm->K_num_invmig = (int) readValue(bm->ecotest, 1, infile, no_checking, "K_num_invmig");
	if(bm->K_num_invmig > K_num_inv_move)
		quit("readModelBioParameter: Code currently assumes %d as maximum size of K_num_invmig. Reset or recode\n", K_num_inv_move);
	if(bm->K_num_invmig != K_num_inv_move)
		quit("readModelBioParameter: Code optimised assuming %d as size of K_num_invmig. Be attentive for unanticipated consequences of your choice\n", K_num_inv_move);

	flagresp = (int) readValue(bm->ecotest, 1, infile, binary_check, "flagresp");
	bm->flagavgmig = (int) readValue(bm->ecotest, 1, infile, binary_check, "flagavgmig");
	flagkdrop = (int) readValue(bm->ecotest, 1, infile, binary_check, "flagkdrop");
	flagbactstim = (int) readValue(bm->ecotest, 1, infile, binary_check, "flagbactstim");
	flagBOlim = (int) readValue(bm->ecotest, 1, infile, binary_check, "flagBOlim");
	flagBDlim = (int) readValue(bm->ecotest, 1, infile, binary_check, "flagBDlim");
	flagBGlim = (int) readValue(bm->ecotest, 1, infile, binary_check, "flagBGlim");
	flagBFlim = (int) readValue(bm->ecotest, 1, infile, binary_check, "flagBFlim");
	
	/* Those determining which temperature, light, oxygen and nutrient limitation
	formulations are used */
	bm->flagtrackpops = (int) readValue(bm->ecotest, 1, infile, binary_check, "flagtrackpops");
	bm->flagseason = (int) readValue(bm->ecotest, 1, infile, binary_check, "flagseason");
	bm->flaglight = (int) readValue(bm->ecotest, 1, infile, binary_check, "flaglight");
	bm->flaglightopt = (int) readValue(bm->ecotest, 1, infile, binary_check, "flaglightopt");
	bm->flagmodeltemp = (int) readValue(bm->ecotest, 1, infile, binary_check, "flagmodeltemp");
	bm->flagq10 = (int) readValue(bm->ecotest, 1, infile, binary_check, "flagq10");
	bm->O2case = (int) readValue(bm->ecotest, 1, infile, integer_check, "O2case");
	bm->flagnut = (int) readValue(bm->ecotest, 1, infile, integer_check, "flagnut");
	bm->flagmicro = (int) readValue(bm->ecotest, 1, infile, integer_check, "flagmicro");
	bm->flagtempchange = (int) readValue(bm->ecotest, 1, infile, binary_check, "flagtempchange");
	bm->flagsaltchange = (int) readValue(bm->ecotest, 1, infile, binary_check, "flagsaltchange");
	bm->flagstarve = (int) readValue(bm->ecotest, 1, infile, binary_check, "flagstarve");
	bm->flagdegrade = (int) readValue(bm->ecotest, 1, infile, binary_check, "flagdegrade");
	bm->flagroc = (int) readValue(bm->ecotest, 1, infile, integer_check, "flagroc");
	bm->flaghomog_sp = (int) readValue(bm->ecotest, 1, infile, binary_check, "flaghomog_sp");
	bm->flagagestruct = (int) readValue(bm->ecotest, 1, infile, binary_check, "flagagestruct");
	bm->flagsenesce = (int) readValue(bm->ecotest, 1, infile, binary_check, "flagsenesce");
	bm->flagtsforcerecruit = (int) readValue(bm->ecotest, 1, infile, binary_check, "flagtsforcerecruit");

	gen_nut_case = bm->flagnut;

	/* Groups functioning */
	bm->SP_prms[PLguild_id][flag_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagPL");
	bm->SP_prms[PSguild_id][flag_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagPS");
	bm->SP_prms[DFguild_id][flag_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagDF");
	bm->SP_prms[MAguild_id][flag_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagMA");
	bm->SP_prms[MBguild_id][flag_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagMB");
	bm->SP_prms[SGguild_id][flag_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagSG");
	bm->SP_prms[ZGguild_id][flag_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagZG");
	bm->SP_prms[ZLguild_id][flag_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagZL");
	bm->SP_prms[ZMguild_id][flag_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagZM");
	bm->SP_prms[ZSguild_id][flag_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagZS");
	bm->SP_prms[FPS_id][flag_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagFPS");
	bm->SP_prms[FPL_id][flag_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagFPL");
	bm->SP_prms[FPO_id][flag_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagFPO");
	bm->SP_prms[FVS_id][flag_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagFVS");
	bm->SP_prms[FVD_id][flag_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagFVD");
	bm->SP_prms[FVV_id][flag_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagFVV");
	bm->SP_prms[FVT_id][flag_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagFVT");
	bm->SP_prms[FVO_id][flag_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagFVO");
	bm->SP_prms[FVB_id][flag_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagFVB");
	bm->SP_prms[FMM_id][flag_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagFMM");
	bm->SP_prms[FMN_id][flag_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagFMN");
	bm->SP_prms[FBP_id][flag_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagFBP");
	bm->SP_prms[FDD_id][flag_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagFDD");
	bm->SP_prms[FDS_id][flag_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagFDS");
	bm->SP_prms[FDB_id][flag_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagFDB");
	bm->SP_prms[FDC_id][flag_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagFDC");
	bm->SP_prms[FDO_id][flag_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagFDO");	
	bm->SP_prms[FDE_id][flag_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagFDE");	
	bm->SP_prms[FDF_id][flag_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagFDF");	
	bm->SP_prms[FDP_id][flag_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagFDP");	
	bm->SP_prms[FDM_id][flag_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagFDM");	
	bm->SP_prms[SHD_id][flag_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagSHD");
	bm->SP_prms[SHC_id][flag_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagSHC");
	bm->SP_prms[SHP_id][flag_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagSHP");
	bm->SP_prms[SHB_id][flag_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagSHB");
	bm->SP_prms[SHR_id][flag_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagSHR");
	bm->SP_prms[SSK_id][flag_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagSSK");
	bm->SP_prms[SB_id][flag_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagSB");
	bm->SP_prms[SP_id][flag_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagSP");
	bm->SP_prms[REP_id][flag_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagREP");
	bm->SP_prms[PIN_id][flag_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagPIN");
	bm->SP_prms[WDG_id][flag_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagWDG");
	bm->SP_prms[WHB_id][flag_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagWHB");
	bm->SP_prms[WHT_id][flag_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagWHT");
	bm->SP_prms[WHS_id][flag_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagWHS");
	bm->SP_prms[PBguild_id][flag_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagPB");
	bm->SP_prms[BBguild_id][flag_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagBB");
	bm->SP_prms[BOguild_id][flag_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagBO");
	bm->SP_prms[BDguild_id][flag_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagBD");
	bm->SP_prms[BCguild_id][flag_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagBC");
	bm->SP_prms[BFSguild_id][flag_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagBFS");
	bm->SP_prms[BFDguild_id][flag_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagBFD");
	bm->SP_prms[BFFguild_id][flag_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagBFF");
	bm->SP_prms[BGguild_id][flag_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagBG");
	bm->SP_prms[BMSguild_id][flag_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagBMS");
	bm->SP_prms[BMLguild_id][flag_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagBML");
	bm->SP_prms[BMDguild_id][flag_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagBMD");
	bm->SP_prms[CEPguild_id][flag_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagCEP");
	bm->SP_prms[jCEPguild_id][flag_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagjCEP");
	bm->SP_prms[PWNguild_id][flag_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagPWN");
	bm->SP_prms[jPWNguild_id][flag_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagjPWN");

	printf("**");
	
	/* Location of groups */
	bm->SP_prms[PLguild_id][flagdem_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagdemPL");
	bm->SP_prms[PSguild_id][flagdem_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagdemPS");
	bm->SP_prms[MAguild_id][flagdem_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagdemMA");
	bm->SP_prms[MBguild_id][flagdem_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagdemMB");
	bm->SP_prms[SGguild_id][flagdem_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagdemSG");
	bm->SP_prms[ZGguild_id][flagdem_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagdemZG");
	bm->SP_prms[ZLguild_id][flagdem_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagdemZL");
	bm->SP_prms[ZMguild_id][flagdem_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagdemZM");
	bm->SP_prms[ZSguild_id][flagdem_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagdemZS");
	bm->SP_prms[FPS_id][flagdem_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagdemFPS");
	bm->SP_prms[FPL_id][flagdem_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagdemFPL");
	bm->SP_prms[FPO_id][flagdem_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagdemFPO");
	bm->SP_prms[FVS_id][flagdem_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagdemFVS");
	bm->SP_prms[FVD_id][flagdem_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagdemFVD");
	bm->SP_prms[FVV_id][flagdem_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagdemFVV");
	bm->SP_prms[FVT_id][flagdem_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagdemFVT");
	bm->SP_prms[FVO_id][flagdem_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagdemFVO");
	bm->SP_prms[FVB_id][flagdem_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagdemFVB");
	bm->SP_prms[FMM_id][flagdem_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagdemFMM");
	bm->SP_prms[FMN_id][flagdem_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagdemFMN");
	bm->SP_prms[FBP_id][flagdem_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagdemFBP");
	bm->SP_prms[FDD_id][flagdem_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagdemFDD");
	bm->SP_prms[FDS_id][flagdem_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagdemFDS");
	bm->SP_prms[FDB_id][flagdem_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagdemFDB");
	bm->SP_prms[FDC_id][flagdem_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagdemFDC");
	bm->SP_prms[FDO_id][flagdem_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagdemFDO");	
	bm->SP_prms[FDE_id][flagdem_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagdemFDE");	
	bm->SP_prms[FDF_id][flagdem_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagdemFDF");	
	bm->SP_prms[FDP_id][flagdem_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagdemFDP");	
	bm->SP_prms[FDM_id][flagdem_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagdemFDM");	
	bm->SP_prms[SHD_id][flagdem_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagdemSHD");
	bm->SP_prms[SHC_id][flagdem_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagdemSHC");
	bm->SP_prms[SHP_id][flagdem_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagdemSHP");
	bm->SP_prms[SHB_id][flagdem_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagdemSHB");
	bm->SP_prms[SHR_id][flagdem_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagdemSHR");
	bm->SP_prms[SSK_id][flagdem_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagdemSSK");
	bm->SP_prms[SB_id][flagdem_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagdemSB");
	bm->SP_prms[SP_id][flagdem_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagdemSP");
	bm->SP_prms[REP_id][flagdem_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagdemREP");
	bm->SP_prms[PIN_id][flagdem_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagdemPIN");
	bm->SP_prms[WDG_id][flagdem_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagdemWDG");
	bm->SP_prms[WHB_id][flagdem_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagdemWHB");
	bm->SP_prms[WHT_id][flagdem_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagdemWHT");
	bm->SP_prms[WHS_id][flagdem_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagdemWHS");
	bm->SP_prms[PBguild_id][flagdem_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagdemPB");
	bm->SP_prms[BBguild_id][flagdem_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagdemBB");
	bm->SP_prms[BOguild_id][flagdem_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagdemBO");
	bm->SP_prms[BDguild_id][flagdem_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagdemBD");
	bm->SP_prms[BCguild_id][flagdem_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagdemBC");
	bm->SP_prms[BFSguild_id][flagdem_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagdemBFS");
	bm->SP_prms[BFDguild_id][flagdem_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagdemBFD");
	bm->SP_prms[BFFguild_id][flagdem_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagdemBFF");
	bm->SP_prms[BGguild_id][flagdem_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagdemBG");
	bm->SP_prms[BMSguild_id][flagdem_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagdemBMS");
	bm->SP_prms[BMLguild_id][flagdem_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagdemBML");
	bm->SP_prms[BMDguild_id][flagdem_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagdemBMD");
	bm->SP_prms[CEPguild_id][flagdem_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagdemCEP");
	bm->SP_prms[jCEPguild_id][flagdem_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagdemjCEP");
	bm->SP_prms[PWNguild_id][flagdem_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagdemPWN");
	bm->SP_prms[jPWNguild_id][flagdem_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagdemjPWN");

	/* Identify planktivores */
	bm->SP_prms[FPS_id][flagplankfish_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagplankfishFPS");
	bm->SP_prms[FPL_id][flagplankfish_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagplankfishFPL");
	bm->SP_prms[FPO_id][flagplankfish_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagplankfishFPO");
	bm->SP_prms[FVS_id][flagplankfish_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagplankfishFVS");
	bm->SP_prms[FVD_id][flagplankfish_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagplankfishFVD");
	bm->SP_prms[FVV_id][flagplankfish_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagplankfishFVV");
	bm->SP_prms[FVT_id][flagplankfish_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagplankfishFVT");
	bm->SP_prms[FVO_id][flagplankfish_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagplankfishFVO");
	bm->SP_prms[FVB_id][flagplankfish_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagplankfishFVB");
	bm->SP_prms[FMM_id][flagplankfish_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagplankfishFMM");
	bm->SP_prms[FMN_id][flagplankfish_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagplankfishFMN");
	bm->SP_prms[FBP_id][flagplankfish_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagplankfishFBP");
	bm->SP_prms[FDD_id][flagplankfish_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagplankfishFDD");
	bm->SP_prms[FDS_id][flagplankfish_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagplankfishFDS");
	bm->SP_prms[FDB_id][flagplankfish_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagplankfishFDB");
	bm->SP_prms[FDC_id][flagplankfish_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagplankfishFDC");
	bm->SP_prms[FDO_id][flagplankfish_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagplankfishFDO");	
	bm->SP_prms[FDE_id][flagplankfish_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagplankfishFDE");	
	bm->SP_prms[FDF_id][flagplankfish_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagplankfishFDF");	
	bm->SP_prms[FDP_id][flagplankfish_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagplankfishFDP");	
	bm->SP_prms[FDM_id][flagplankfish_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagplankfishFDM");	
	bm->SP_prms[SHD_id][flagplankfish_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagplankfishSHD");
	bm->SP_prms[SHC_id][flagplankfish_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagplankfishSHC");
	bm->SP_prms[SHP_id][flagplankfish_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagplankfishSHP");
	bm->SP_prms[SHB_id][flagplankfish_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagplankfishSHB");
	bm->SP_prms[SHR_id][flagplankfish_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagplankfishSHR");
	bm->SP_prms[SSK_id][flagplankfish_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagplankfishSSK");
	bm->SP_prms[SB_id][flagplankfish_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagplankfishSB");
	bm->SP_prms[SP_id][flagplankfish_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagplankfishSP");
	bm->SP_prms[REP_id][flagplankfish_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagplankfishREP");
	bm->SP_prms[PIN_id][flagplankfish_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagplankfishPIN");
	bm->SP_prms[WDG_id][flagplankfish_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagplankfishWDG");
	bm->SP_prms[WHB_id][flagplankfish_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagplankfishWHB");
	bm->SP_prms[WHT_id][flagplankfish_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagplankfishWHT");
	bm->SP_prms[WHS_id][flagplankfish_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagplankfishWHS");

	/* Identify bird groups */
	bm->SP_prms[FPS_id][isbird_id] = readValue(bm->ecotest, 1, infile, binary_check, "isbirdFPS");
	bm->SP_prms[FPL_id][isbird_id] = readValue(bm->ecotest, 1, infile, binary_check, "isbirdFPL");
	bm->SP_prms[FPO_id][isbird_id] = readValue(bm->ecotest, 1, infile, binary_check, "isbirdFPO");
	bm->SP_prms[FVS_id][isbird_id] = readValue(bm->ecotest, 1, infile, binary_check, "isbirdFVS");
	bm->SP_prms[FVD_id][isbird_id] = readValue(bm->ecotest, 1, infile, binary_check, "isbirdFVD");
	bm->SP_prms[FVV_id][isbird_id] = readValue(bm->ecotest, 1, infile, binary_check, "isbirdFVV");
	bm->SP_prms[FVT_id][isbird_id] = readValue(bm->ecotest, 1, infile, binary_check, "isbirdFVT");
	bm->SP_prms[FVO_id][isbird_id] = readValue(bm->ecotest, 1, infile, binary_check, "isbirdFVO");
	bm->SP_prms[FVB_id][isbird_id] = readValue(bm->ecotest, 1, infile, binary_check, "isbirdFVB");
	bm->SP_prms[FMM_id][isbird_id] = readValue(bm->ecotest, 1, infile, binary_check, "isbirdFMM");
	bm->SP_prms[FMN_id][isbird_id] = readValue(bm->ecotest, 1, infile, binary_check, "isbirdFMN");
	bm->SP_prms[FBP_id][isbird_id] = readValue(bm->ecotest, 1, infile, binary_check, "isbirdFBP");
	bm->SP_prms[FDD_id][isbird_id] = readValue(bm->ecotest, 1, infile, binary_check, "isbirdFDD");
	bm->SP_prms[FDS_id][isbird_id] = readValue(bm->ecotest, 1, infile, binary_check, "isbirdFDS");
	bm->SP_prms[FDB_id][isbird_id] = readValue(bm->ecotest, 1, infile, binary_check, "isbirdFDB");
	bm->SP_prms[FDC_id][isbird_id] = readValue(bm->ecotest, 1, infile, binary_check, "isbirdFDC");
	bm->SP_prms[FDO_id][isbird_id] = readValue(bm->ecotest, 1, infile, binary_check, "isbirdFDO");	
	bm->SP_prms[FDE_id][isbird_id] = readValue(bm->ecotest, 1, infile, binary_check, "isbirdFDE");	
	bm->SP_prms[FDF_id][isbird_id] = readValue(bm->ecotest, 1, infile, binary_check, "isbirdFDF");	
	bm->SP_prms[FDP_id][isbird_id] = readValue(bm->ecotest, 1, infile, binary_check, "isbirdFDP");	
	bm->SP_prms[FDM_id][isbird_id] = readValue(bm->ecotest, 1, infile, binary_check, "isbirdFDM");	
	bm->SP_prms[SHD_id][isbird_id] = readValue(bm->ecotest, 1, infile, binary_check, "isbirdSHD");
	bm->SP_prms[SHC_id][isbird_id] = readValue(bm->ecotest, 1, infile, binary_check, "isbirdSHC");
	bm->SP_prms[SHP_id][isbird_id] = readValue(bm->ecotest, 1, infile, binary_check, "isbirdSHP");
	bm->SP_prms[SHB_id][isbird_id] = readValue(bm->ecotest, 1, infile, binary_check, "isbirdSHB");
	bm->SP_prms[SHR_id][isbird_id] = readValue(bm->ecotest, 1, infile, binary_check, "isbirdSHR");
	bm->SP_prms[SSK_id][isbird_id] = readValue(bm->ecotest, 1, infile, binary_check, "isbirdSSK");
	bm->SP_prms[SB_id][isbird_id] = readValue(bm->ecotest, 1, infile, binary_check, "isbirdSB");
	bm->SP_prms[SP_id][isbird_id] = readValue(bm->ecotest, 1, infile, binary_check, "isbirdSP");
	bm->SP_prms[REP_id][isbird_id] = readValue(bm->ecotest, 1, infile, binary_check, "isbirdREP");
	bm->SP_prms[PIN_id][isbird_id] = readValue(bm->ecotest, 1, infile, binary_check, "isbirdPIN");
	bm->SP_prms[WDG_id][isbird_id] = readValue(bm->ecotest, 1, infile, binary_check, "isbirdWDG");
	bm->SP_prms[WHB_id][isbird_id] = readValue(bm->ecotest, 1, infile, binary_check, "isbirdWHB");
	bm->SP_prms[WHT_id][isbird_id] = readValue(bm->ecotest, 1, infile, binary_check, "isbirdWHT");
	bm->SP_prms[WHS_id][isbird_id] = readValue(bm->ecotest, 1, infile, binary_check, "isbirdWHS");
	
	/* Identify shark groups */
	bm->SP_prms[FPS_id][isshark_id] = readValue(bm->ecotest, 1, infile, binary_check, "issharkFPS");
	bm->SP_prms[FPL_id][isshark_id] = readValue(bm->ecotest, 1, infile, binary_check, "issharkFPL");
	bm->SP_prms[FPO_id][isshark_id] = readValue(bm->ecotest, 1, infile, binary_check, "issharkFPO");
	bm->SP_prms[FVS_id][isshark_id] = readValue(bm->ecotest, 1, infile, binary_check, "issharkFVS");
	bm->SP_prms[FVD_id][isshark_id] = readValue(bm->ecotest, 1, infile, binary_check, "issharkFVD");
	bm->SP_prms[FVV_id][isshark_id] = readValue(bm->ecotest, 1, infile, binary_check, "issharkFVV");
	bm->SP_prms[FVT_id][isshark_id] = readValue(bm->ecotest, 1, infile, binary_check, "issharkFVT");
	bm->SP_prms[FVO_id][isshark_id] = readValue(bm->ecotest, 1, infile, binary_check, "issharkFVO");
	bm->SP_prms[FVB_id][isshark_id] = readValue(bm->ecotest, 1, infile, binary_check, "issharkFVB");
	bm->SP_prms[FMM_id][isshark_id] = readValue(bm->ecotest, 1, infile, binary_check, "issharkFMM");
	bm->SP_prms[FMN_id][isshark_id] = readValue(bm->ecotest, 1, infile, binary_check, "issharkFMN");
	bm->SP_prms[FBP_id][isshark_id] = readValue(bm->ecotest, 1, infile, binary_check, "issharkFBP");
	bm->SP_prms[FDD_id][isshark_id] = readValue(bm->ecotest, 1, infile, binary_check, "issharkFDD");
	bm->SP_prms[FDS_id][isshark_id] = readValue(bm->ecotest, 1, infile, binary_check, "issharkFDS");
	bm->SP_prms[FDB_id][isshark_id] = readValue(bm->ecotest, 1, infile, binary_check, "issharkFDB");
	bm->SP_prms[FDC_id][isshark_id] = readValue(bm->ecotest, 1, infile, binary_check, "issharkFDC");
	bm->SP_prms[FDO_id][isshark_id] = readValue(bm->ecotest, 1, infile, binary_check, "issharkFDO");	
	bm->SP_prms[FDE_id][isshark_id] = readValue(bm->ecotest, 1, infile, binary_check, "issharkFDE");	
	bm->SP_prms[FDF_id][isshark_id] = readValue(bm->ecotest, 1, infile, binary_check, "issharkFDF");	
	bm->SP_prms[FDP_id][isshark_id] = readValue(bm->ecotest, 1, infile, binary_check, "issharkFDP");	
	bm->SP_prms[FDM_id][isshark_id] = readValue(bm->ecotest, 1, infile, binary_check, "issharkFDM");	
	bm->SP_prms[SHD_id][isshark_id] = readValue(bm->ecotest, 1, infile, binary_check, "issharkSHD");
	bm->SP_prms[SHC_id][isshark_id] = readValue(bm->ecotest, 1, infile, binary_check, "issharkSHC");
	bm->SP_prms[SHP_id][isshark_id] = readValue(bm->ecotest, 1, infile, binary_check, "issharkSHP");
	bm->SP_prms[SHB_id][isshark_id] = readValue(bm->ecotest, 1, infile, binary_check, "issharkSHB");
	bm->SP_prms[SHR_id][isshark_id] = readValue(bm->ecotest, 1, infile, binary_check, "issharkSHR");
	bm->SP_prms[SSK_id][isshark_id] = readValue(bm->ecotest, 1, infile, binary_check, "issharkSSK");
	bm->SP_prms[SB_id][isshark_id] = readValue(bm->ecotest, 1, infile, binary_check, "issharkSB");
	bm->SP_prms[SP_id][isshark_id] = readValue(bm->ecotest, 1, infile, binary_check, "issharkSP");
	bm->SP_prms[REP_id][isshark_id] = readValue(bm->ecotest, 1, infile, binary_check, "issharkREP");
	bm->SP_prms[PIN_id][isshark_id] = readValue(bm->ecotest, 1, infile, binary_check, "issharkPIN");
	bm->SP_prms[WDG_id][isshark_id] = readValue(bm->ecotest, 1, infile, binary_check, "issharkWDG");
	bm->SP_prms[WHB_id][isshark_id] = readValue(bm->ecotest, 1, infile, binary_check, "issharkWHB");
	bm->SP_prms[WHT_id][isshark_id] = readValue(bm->ecotest, 1, infile, binary_check, "issharkWHT");
	bm->SP_prms[WHS_id][isshark_id] = readValue(bm->ecotest, 1, infile, binary_check, "issharkWHS");
	
	/* Identify mammal groups */
	bm->SP_prms[FPS_id][ismammal_id] = readValue(bm->ecotest, 1, infile, binary_check, "ismammalFPS");
	bm->SP_prms[FPL_id][ismammal_id] = readValue(bm->ecotest, 1, infile, binary_check, "ismammalFPL");
	bm->SP_prms[FPO_id][ismammal_id] = readValue(bm->ecotest, 1, infile, binary_check, "ismammalFPO");
	bm->SP_prms[FVS_id][ismammal_id] = readValue(bm->ecotest, 1, infile, binary_check, "ismammalFVS");
	bm->SP_prms[FVD_id][ismammal_id] = readValue(bm->ecotest, 1, infile, binary_check, "ismammalFVD");
	bm->SP_prms[FVV_id][ismammal_id] = readValue(bm->ecotest, 1, infile, binary_check, "ismammalFVV");
	bm->SP_prms[FVT_id][ismammal_id] = readValue(bm->ecotest, 1, infile, binary_check, "ismammalFVT");
	bm->SP_prms[FVO_id][ismammal_id] = readValue(bm->ecotest, 1, infile, binary_check, "ismammalFVO");
	bm->SP_prms[FVB_id][ismammal_id] = readValue(bm->ecotest, 1, infile, binary_check, "ismammalFVB");
	bm->SP_prms[FMM_id][ismammal_id] = readValue(bm->ecotest, 1, infile, binary_check, "ismammalFMM");
	bm->SP_prms[FMN_id][ismammal_id] = readValue(bm->ecotest, 1, infile, binary_check, "ismammalFMN");
	bm->SP_prms[FBP_id][ismammal_id] = readValue(bm->ecotest, 1, infile, binary_check, "ismammalFBP");
	bm->SP_prms[FDD_id][ismammal_id] = readValue(bm->ecotest, 1, infile, binary_check, "ismammalFDD");
	bm->SP_prms[FDS_id][ismammal_id] = readValue(bm->ecotest, 1, infile, binary_check, "ismammalFDS");
	bm->SP_prms[FDB_id][ismammal_id] = readValue(bm->ecotest, 1, infile, binary_check, "ismammalFDB");
	bm->SP_prms[FDC_id][ismammal_id] = readValue(bm->ecotest, 1, infile, binary_check, "ismammalFDC");
	bm->SP_prms[FDO_id][ismammal_id] = readValue(bm->ecotest, 1, infile, binary_check, "ismammalFDO");	
	bm->SP_prms[FDE_id][ismammal_id] = readValue(bm->ecotest, 1, infile, binary_check, "ismammalFDE");	
	bm->SP_prms[FDF_id][ismammal_id] = readValue(bm->ecotest, 1, infile, binary_check, "ismammalFDF");	
	bm->SP_prms[FDP_id][ismammal_id] = readValue(bm->ecotest, 1, infile, binary_check, "ismammalFDP");	
	bm->SP_prms[FDM_id][ismammal_id] = readValue(bm->ecotest, 1, infile, binary_check, "ismammalFDM");	
	bm->SP_prms[SHD_id][ismammal_id] = readValue(bm->ecotest, 1, infile, binary_check, "ismammalSHD");
	bm->SP_prms[SHC_id][ismammal_id] = readValue(bm->ecotest, 1, infile, binary_check, "ismammalSHC");
	bm->SP_prms[SHP_id][ismammal_id] = readValue(bm->ecotest, 1, infile, binary_check, "ismammalSHP");
	bm->SP_prms[SHB_id][ismammal_id] = readValue(bm->ecotest, 1, infile, binary_check, "ismammalSHB");
	bm->SP_prms[SHR_id][ismammal_id] = readValue(bm->ecotest, 1, infile, binary_check, "ismammalSHR");
	bm->SP_prms[SSK_id][ismammal_id] = readValue(bm->ecotest, 1, infile, binary_check, "ismammalSSK");
	bm->SP_prms[SB_id][ismammal_id] = readValue(bm->ecotest, 1, infile, binary_check, "ismammalSB");
	bm->SP_prms[SP_id][ismammal_id] = readValue(bm->ecotest, 1, infile, binary_check, "ismammalSP");
	bm->SP_prms[REP_id][ismammal_id] = readValue(bm->ecotest, 1, infile, binary_check, "ismammalREP");
	bm->SP_prms[PIN_id][ismammal_id] = readValue(bm->ecotest, 1, infile, binary_check, "ismammalPIN");
	bm->SP_prms[WDG_id][ismammal_id] = readValue(bm->ecotest, 1, infile, binary_check, "ismammalWDG");
	bm->SP_prms[WHB_id][ismammal_id] = readValue(bm->ecotest, 1, infile, binary_check, "ismammalWHB");
	bm->SP_prms[WHT_id][ismammal_id] = readValue(bm->ecotest, 1, infile, binary_check, "ismammalWHT");
	bm->SP_prms[WHS_id][ismammal_id] = readValue(bm->ecotest, 1, infile, binary_check, "ismammalWHS");
	
	/* Check for fish based on ismammal, isbird and isshark - assume if not one of these then isfish */
	for(sp=0; sp<bm->K_num_vert_sp; sp++){
		if((bm->SP_prms[sp][ismammal_id] < 1) && (bm->SP_prms[sp][isshark_id] < 1) && (bm->SP_prms[sp][isbird_id] < 1))
			bm->SP_prms[sp][isfish_id] = 1;
		else
			bm->SP_prms[sp][isfish_id] = 0;
	}

	/* Record habitat defining groups */
	bm->SP_prms[BFSguild_id][isbiogenhab_id] = 1;
	bm->SP_prms[BFFguild_id][isbiogenhab_id] = 1;
	bm->SP_prms[BFDguild_id][isbiogenhab_id] = 1;
	bm->SP_prms[MAguild_id][isbiogenhab_id] = 1;
	bm->SP_prms[SGguild_id][isbiogenhab_id] = 1;
	bm->SP_prms[MBguild_id][isbiogenhab_id] = 1;
	
	/* Spawning related */
	flagtrecruitdistrib = (int) readValue(bm->ecotest, 1, infile, binary_check, "flagtrecruitdistrib");

	bm->SP_prms[CEPguild_id][flagrecruit_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagrecruitCEP");
	bm->SP_prms[CEPguild_id][flagseperate_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagseperateCEP");
	bm->SP_prms[PWNguild_id][flagrecruit_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagrecruitPWN");
	bm->SP_prms[PWNguild_id][flagseperate_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagseperatePWN");

	bm->SP_prms[FPS_id][flagrecruit_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagrecruitFPS");
	bm->SP_prms[FPL_id][flagrecruit_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagrecruitFPL");
	bm->SP_prms[FPO_id][flagrecruit_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagrecruitFPO");
	bm->SP_prms[FVD_id][flagrecruit_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagrecruitFVD");
	bm->SP_prms[FVV_id][flagrecruit_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagrecruitFVV");
	bm->SP_prms[FVS_id][flagrecruit_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagrecruitFVS");
	bm->SP_prms[FVT_id][flagrecruit_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagrecruitFVT");
	bm->SP_prms[FVO_id][flagrecruit_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagrecruitFVO");
	bm->SP_prms[FVB_id][flagrecruit_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagrecruitFVB");
	bm->SP_prms[FMM_id][flagrecruit_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagrecruitFMM");
	bm->SP_prms[FMN_id][flagrecruit_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagrecruitFMN");
	bm->SP_prms[FBP_id][flagrecruit_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagrecruitFBP");
	bm->SP_prms[FDD_id][flagrecruit_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagrecruitFDD");
	bm->SP_prms[FDS_id][flagrecruit_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagrecruitFDS");
	bm->SP_prms[FDB_id][flagrecruit_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagrecruitFDB");
	bm->SP_prms[FDC_id][flagrecruit_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagrecruitFDC");
	bm->SP_prms[FDO_id][flagrecruit_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagrecruitFDO");
	bm->SP_prms[FDF_id][flagrecruit_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagrecruitFDF");
	bm->SP_prms[FDE_id][flagrecruit_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagrecruitFDE");
	bm->SP_prms[FDP_id][flagrecruit_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagrecruitFDP");
	bm->SP_prms[FDM_id][flagrecruit_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagrecruitFDM");
	bm->SP_prms[SHD_id][flagrecruit_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagrecruitSHD");
	bm->SP_prms[SHC_id][flagrecruit_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagrecruitSHC");
	bm->SP_prms[SHP_id][flagrecruit_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagrecruitSHP");
	bm->SP_prms[SHB_id][flagrecruit_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagrecruitSHB");
	bm->SP_prms[SHR_id][flagrecruit_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagrecruitSHR");
	bm->SP_prms[SSK_id][flagrecruit_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagrecruitSSK");
	bm->SP_prms[SB_id][flagrecruit_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagrecruitSB");
	bm->SP_prms[SP_id][flagrecruit_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagrecruitSP");
	bm->SP_prms[REP_id][flagrecruit_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagrecruitREP");
	bm->SP_prms[PIN_id][flagrecruit_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagrecruitPIN");
	bm->SP_prms[WDG_id][flagrecruit_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagrecruitWDG");
	bm->SP_prms[WHB_id][flagrecruit_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagrecruitWHB");
	bm->SP_prms[WHT_id][flagrecruit_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagrecruitWHT");
	bm->SP_prms[WHS_id][flagrecruit_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagrecruitWHS");

	bm->SP_prms[FPS_id][flagrecpeak_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagrecpeakFPS");
	bm->SP_prms[FPL_id][flagrecpeak_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagrecpeakFPL");
	bm->SP_prms[FPO_id][flagrecpeak_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagrecpeakFPO");
	bm->SP_prms[FVD_id][flagrecpeak_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagrecpeakFVD");
	bm->SP_prms[FVV_id][flagrecpeak_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagrecpeakFVV");
	bm->SP_prms[FVS_id][flagrecpeak_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagrecpeakFVS");
	bm->SP_prms[FVT_id][flagrecpeak_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagrecpeakFVT");
	bm->SP_prms[FVO_id][flagrecpeak_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagrecpeakFVO");
	bm->SP_prms[FVB_id][flagrecpeak_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagrecpeakFVB");
	bm->SP_prms[FMM_id][flagrecpeak_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagrecpeakFMM");
	bm->SP_prms[FMN_id][flagrecpeak_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagrecpeakFMN");
	bm->SP_prms[FBP_id][flagrecpeak_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagrecpeakFBP");
	bm->SP_prms[FDD_id][flagrecpeak_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagrecpeakFDD");
	bm->SP_prms[FDS_id][flagrecpeak_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagrecpeakFDS");
	bm->SP_prms[FDB_id][flagrecpeak_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagrecpeakFDB");
	bm->SP_prms[FDC_id][flagrecpeak_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagrecpeakFDC");
	bm->SP_prms[FDO_id][flagrecpeak_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagrecpeakFDO");
	bm->SP_prms[FDF_id][flagrecpeak_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagrecpeakFDF");
	bm->SP_prms[FDE_id][flagrecpeak_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagrecpeakFDE");
	bm->SP_prms[FDP_id][flagrecpeak_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagrecpeakFDP");
	bm->SP_prms[FDM_id][flagrecpeak_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagrecpeakFDM");
	bm->SP_prms[SHD_id][flagrecpeak_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagrecpeakSHD");
	bm->SP_prms[SHC_id][flagrecpeak_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagrecpeakSHC");
	bm->SP_prms[SHP_id][flagrecpeak_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagrecpeakSHP");
	bm->SP_prms[SHB_id][flagrecpeak_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagrecpeakSHB");
	bm->SP_prms[SHR_id][flagrecpeak_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagrecpeakSHR");
	bm->SP_prms[SSK_id][flagrecpeak_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagrecpeakSSK");
	bm->SP_prms[SB_id][flagrecpeak_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagrecpeakSB");
	bm->SP_prms[SP_id][flagrecpeak_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagrecpeakSP");
	bm->SP_prms[REP_id][flagrecpeak_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagrecpeakREP");
	bm->SP_prms[PIN_id][flagrecpeak_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagrecpeakPIN");
	bm->SP_prms[WDG_id][flagrecpeak_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagrecpeakWDG");
	bm->SP_prms[WHB_id][flagrecpeak_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagrecpeakWHB");
	bm->SP_prms[WHT_id][flagrecpeak_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagrecpeakWHT");
	bm->SP_prms[WHS_id][flagrecpeak_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagrecpeakWHS");

	bm->SP_prms[FPS_id][flaglocalrecruit_id] = readValue(bm->ecotest, 1, infile, integer_check, "flaglocalrecruitFPS");
	bm->SP_prms[FPL_id][flaglocalrecruit_id] = readValue(bm->ecotest, 1, infile, integer_check, "flaglocalrecruitFPL");
	bm->SP_prms[FPO_id][flaglocalrecruit_id] = readValue(bm->ecotest, 1, infile, integer_check, "flaglocalrecruitFPO");
	bm->SP_prms[FVD_id][flaglocalrecruit_id] = readValue(bm->ecotest, 1, infile, integer_check, "flaglocalrecruitFVD");
	bm->SP_prms[FVV_id][flaglocalrecruit_id] = readValue(bm->ecotest, 1, infile, integer_check, "flaglocalrecruitFVV");
	bm->SP_prms[FVS_id][flaglocalrecruit_id] = readValue(bm->ecotest, 1, infile, integer_check, "flaglocalrecruitFVS");
	bm->SP_prms[FVT_id][flaglocalrecruit_id] = readValue(bm->ecotest, 1, infile, integer_check, "flaglocalrecruitFVT");
	bm->SP_prms[FVO_id][flaglocalrecruit_id] = readValue(bm->ecotest, 1, infile, integer_check, "flaglocalrecruitFVO");
	bm->SP_prms[FVB_id][flaglocalrecruit_id] = readValue(bm->ecotest, 1, infile, integer_check, "flaglocalrecruitFVB");
	bm->SP_prms[FMM_id][flaglocalrecruit_id] = readValue(bm->ecotest, 1, infile, integer_check, "flaglocalrecruitFMM");
	bm->SP_prms[FMN_id][flaglocalrecruit_id] = readValue(bm->ecotest, 1, infile, integer_check, "flaglocalrecruitFMN");
	bm->SP_prms[FBP_id][flaglocalrecruit_id] = readValue(bm->ecotest, 1, infile, integer_check, "flaglocalrecruitFBP");
	bm->SP_prms[FDD_id][flaglocalrecruit_id] = readValue(bm->ecotest, 1, infile, integer_check, "flaglocalrecruitFDD");
	bm->SP_prms[FDS_id][flaglocalrecruit_id] = readValue(bm->ecotest, 1, infile, integer_check, "flaglocalrecruitFDS");
	bm->SP_prms[FDB_id][flaglocalrecruit_id] = readValue(bm->ecotest, 1, infile, integer_check, "flaglocalrecruitFDB");
	bm->SP_prms[FDC_id][flaglocalrecruit_id] = readValue(bm->ecotest, 1, infile, integer_check, "flaglocalrecruitFDC");
	bm->SP_prms[FDO_id][flaglocalrecruit_id] = readValue(bm->ecotest, 1, infile, integer_check, "flaglocalrecruitFDO");
	bm->SP_prms[FDF_id][flaglocalrecruit_id] = readValue(bm->ecotest, 1, infile, integer_check, "flaglocalrecruitFDF");
	bm->SP_prms[FDE_id][flaglocalrecruit_id] = readValue(bm->ecotest, 1, infile, integer_check, "flaglocalrecruitFDE");
	bm->SP_prms[FDP_id][flaglocalrecruit_id] = readValue(bm->ecotest, 1, infile, integer_check, "flaglocalrecruitFDP");
	bm->SP_prms[FDM_id][flaglocalrecruit_id] = readValue(bm->ecotest, 1, infile, integer_check, "flaglocalrecruitFDM");
	bm->SP_prms[SHD_id][flaglocalrecruit_id] = readValue(bm->ecotest, 1, infile, integer_check, "flaglocalrecruitSHD");
	bm->SP_prms[SHC_id][flaglocalrecruit_id] = readValue(bm->ecotest, 1, infile, integer_check, "flaglocalrecruitSHC");
	bm->SP_prms[SHP_id][flaglocalrecruit_id] = readValue(bm->ecotest, 1, infile, integer_check, "flaglocalrecruitSHP");
	bm->SP_prms[SHB_id][flaglocalrecruit_id] = readValue(bm->ecotest, 1, infile, integer_check, "flaglocalrecruitSHB");
	bm->SP_prms[SHR_id][flaglocalrecruit_id] = readValue(bm->ecotest, 1, infile, integer_check, "flaglocalrecruitSHR");
	bm->SP_prms[SSK_id][flaglocalrecruit_id] = readValue(bm->ecotest, 1, infile, integer_check, "flaglocalrecruitSSK");
	bm->SP_prms[SB_id][flaglocalrecruit_id] = readValue(bm->ecotest, 1, infile, integer_check, "flaglocalrecruitSB");
	bm->SP_prms[SP_id][flaglocalrecruit_id] = readValue(bm->ecotest, 1, infile, integer_check, "flaglocalrecruitSP");
	bm->SP_prms[REP_id][flaglocalrecruit_id] = readValue(bm->ecotest, 1, infile, integer_check, "flaglocalrecruitREP");
	bm->SP_prms[PIN_id][flaglocalrecruit_id] = readValue(bm->ecotest, 1, infile, integer_check, "flaglocalrecruitPIN");
	bm->SP_prms[WDG_id][flaglocalrecruit_id] = readValue(bm->ecotest, 1, infile, integer_check, "flaglocalrecruitWDG");
	bm->SP_prms[WHB_id][flaglocalrecruit_id] = readValue(bm->ecotest, 1, infile, integer_check, "flaglocalrecruitWHB");
	bm->SP_prms[WHT_id][flaglocalrecruit_id] = readValue(bm->ecotest, 1, infile, integer_check, "flaglocalrecruitWHT");
	bm->SP_prms[WHS_id][flaglocalrecruit_id] = readValue(bm->ecotest, 1, infile, integer_check, "flaglocalrecruitWHS");
	
	bm->SP_prms[FPS_id][flagbearlive_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagbearliveFPS");
	bm->SP_prms[FPL_id][flagbearlive_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagbearliveFPL");
	bm->SP_prms[FPO_id][flagbearlive_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagbearliveFPO");
	bm->SP_prms[FVD_id][flagbearlive_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagbearliveFVD");
	bm->SP_prms[FVV_id][flagbearlive_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagbearliveFVV");
	bm->SP_prms[FVS_id][flagbearlive_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagbearliveFVS");
	bm->SP_prms[FVT_id][flagbearlive_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagbearliveFVT");
	bm->SP_prms[FVO_id][flagbearlive_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagbearliveFVO");
	bm->SP_prms[FVB_id][flagbearlive_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagbearliveFVB");
	bm->SP_prms[FMM_id][flagbearlive_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagbearliveFMM");
	bm->SP_prms[FMN_id][flagbearlive_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagbearliveFMN");
	bm->SP_prms[FBP_id][flagbearlive_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagbearliveFBP");
	bm->SP_prms[FDD_id][flagbearlive_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagbearliveFDD");
	bm->SP_prms[FDS_id][flagbearlive_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagbearliveFDS");
	bm->SP_prms[FDB_id][flagbearlive_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagbearliveFDB");
	bm->SP_prms[FDC_id][flagbearlive_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagbearliveFDC");
	bm->SP_prms[FDO_id][flagbearlive_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagbearliveFDO");
	bm->SP_prms[FDF_id][flagbearlive_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagbearliveFDF");
	bm->SP_prms[FDE_id][flagbearlive_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagbearliveFDE");
	bm->SP_prms[FDP_id][flagbearlive_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagbearliveFDP");
	bm->SP_prms[FDM_id][flagbearlive_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagbearliveFDM");
	bm->SP_prms[SHD_id][flagbearlive_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagbearliveSHD");
	bm->SP_prms[SHC_id][flagbearlive_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagbearliveSHC");
	bm->SP_prms[SHP_id][flagbearlive_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagbearliveSHP");
	bm->SP_prms[SHB_id][flagbearlive_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagbearliveSHB");
	bm->SP_prms[SHR_id][flagbearlive_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagbearliveSHR");
	bm->SP_prms[SSK_id][flagbearlive_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagbearliveSSK");
	bm->SP_prms[SB_id][flagbearlive_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagbearliveSB");
	bm->SP_prms[SP_id][flagbearlive_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagbearliveSP");
	bm->SP_prms[REP_id][flagbearlive_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagbearliveREP");
	bm->SP_prms[PIN_id][flagbearlive_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagbearlivePIN");
	bm->SP_prms[WDG_id][flagbearlive_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagbearliveWDG");
	bm->SP_prms[WHB_id][flagbearlive_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagbearliveWHB");
	bm->SP_prms[WHT_id][flagbearlive_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagbearliveWHT");
	bm->SP_prms[WHS_id][flagbearlive_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagbearliveWHS");
	
	bm->SP_prms[FPS_id][flagmother_id] = readValue(bm->ecotest, 0, infile, integer_check, "flagmotherFPS");
	bm->SP_prms[FPL_id][flagmother_id] = readValue(bm->ecotest, 0, infile, integer_check, "flagmotherFPL");
	bm->SP_prms[FPO_id][flagmother_id] = readValue(bm->ecotest, 0, infile, integer_check, "flagmotherFPO");
	bm->SP_prms[FVD_id][flagmother_id] = readValue(bm->ecotest, 0, infile, integer_check, "flagmotherFVD");
	bm->SP_prms[FVV_id][flagmother_id] = readValue(bm->ecotest, 0, infile, integer_check, "flagmotherFVV");
	bm->SP_prms[FVS_id][flagmother_id] = readValue(bm->ecotest, 0, infile, integer_check, "flagmotherFVS");
	bm->SP_prms[FVT_id][flagmother_id] = readValue(bm->ecotest, 0, infile, integer_check, "flagmotherFVT");
	bm->SP_prms[FVO_id][flagmother_id] = readValue(bm->ecotest, 0, infile, integer_check, "flagmotherFVO");
	bm->SP_prms[FVB_id][flagmother_id] = readValue(bm->ecotest, 0, infile, integer_check, "flagmotherFVB");
	bm->SP_prms[FMM_id][flagmother_id] = readValue(bm->ecotest, 0, infile, integer_check, "flagmotherFMM");
	bm->SP_prms[FMN_id][flagmother_id] = readValue(bm->ecotest, 0, infile, integer_check, "flagmotherFMN");
	bm->SP_prms[FBP_id][flagmother_id] = readValue(bm->ecotest, 0, infile, integer_check, "flagmotherFBP");
	bm->SP_prms[FDD_id][flagmother_id] = readValue(bm->ecotest, 0, infile, integer_check, "flagmotherFDD");
	bm->SP_prms[FDS_id][flagmother_id] = readValue(bm->ecotest, 0, infile, integer_check, "flagmotherFDS");
	bm->SP_prms[FDB_id][flagmother_id] = readValue(bm->ecotest, 0, infile, integer_check, "flagmotherFDB");
	bm->SP_prms[FDC_id][flagmother_id] = readValue(bm->ecotest, 0, infile, integer_check, "flagmotherFDC");
	bm->SP_prms[FDO_id][flagmother_id] = readValue(bm->ecotest, 0, infile, integer_check, "flagmotherFDO");
	bm->SP_prms[FDF_id][flagmother_id] = readValue(bm->ecotest, 0, infile, integer_check, "flagmotherFDF");
	bm->SP_prms[FDE_id][flagmother_id] = readValue(bm->ecotest, 0, infile, integer_check, "flagmotherFDE");
	bm->SP_prms[FDP_id][flagmother_id] = readValue(bm->ecotest, 0, infile, integer_check, "flagmotherFDP");
	bm->SP_prms[FDM_id][flagmother_id] = readValue(bm->ecotest, 0, infile, integer_check, "flagmotherFDM");
	bm->SP_prms[SHD_id][flagmother_id] = readValue(bm->ecotest, 0, infile, integer_check, "flagmotherSHD");
	bm->SP_prms[SHC_id][flagmother_id] = readValue(bm->ecotest, 0, infile, integer_check, "flagmotherSHC");
	bm->SP_prms[SHP_id][flagmother_id] = readValue(bm->ecotest, 0, infile, integer_check, "flagmotherSHP");
	bm->SP_prms[SHB_id][flagmother_id] = readValue(bm->ecotest, 0, infile, integer_check, "flagmotherSHB");
	bm->SP_prms[SHR_id][flagmother_id] = readValue(bm->ecotest, 0, infile, integer_check, "flagmotherSHR");
	bm->SP_prms[SSK_id][flagmother_id] = readValue(bm->ecotest, 0, infile, integer_check, "flagmotherSSK");
	bm->SP_prms[SB_id][flagmother_id] = readValue(bm->ecotest, 0, infile, integer_check, "flagmotherSB");
	bm->SP_prms[SP_id][flagmother_id] = readValue(bm->ecotest, 0, infile, integer_check, "flagmotherSP");
	bm->SP_prms[REP_id][flagmother_id] = readValue(bm->ecotest, 0, infile, integer_check, "flagmotherREP");
	bm->SP_prms[PIN_id][flagmother_id] = readValue(bm->ecotest, 0, infile, integer_check, "flagmotherPIN");
	bm->SP_prms[WDG_id][flagmother_id] = readValue(bm->ecotest, 0, infile, integer_check, "flagmotherWDG");
	bm->SP_prms[WHB_id][flagmother_id] = readValue(bm->ecotest, 0, infile, integer_check, "flagmotherWHB");
	bm->SP_prms[WHT_id][flagmother_id] = readValue(bm->ecotest, 0, infile, integer_check, "flagmotherWHT");
	bm->SP_prms[WHS_id][flagmother_id] = readValue(bm->ecotest, 0, infile, integer_check, "flagmotherWHS");
	
	bm->SP_prms[FPS_id][feed_while_spawn_id] = readValue(bm->ecotest, 1, infile, binary_check, "feed_while_spawnFPS");
	bm->SP_prms[FPL_id][feed_while_spawn_id] = readValue(bm->ecotest, 1, infile, binary_check, "feed_while_spawnFPL");
	bm->SP_prms[FPO_id][feed_while_spawn_id] = readValue(bm->ecotest, 1, infile, binary_check, "feed_while_spawnFPO");
	bm->SP_prms[FVD_id][feed_while_spawn_id] = readValue(bm->ecotest, 1, infile, binary_check, "feed_while_spawnFVD");
	bm->SP_prms[FVV_id][feed_while_spawn_id] = readValue(bm->ecotest, 1, infile, binary_check, "feed_while_spawnFVV");
	bm->SP_prms[FVS_id][feed_while_spawn_id] = readValue(bm->ecotest, 1, infile, binary_check, "feed_while_spawnFVS");
	bm->SP_prms[FVT_id][feed_while_spawn_id] = readValue(bm->ecotest, 1, infile, binary_check, "feed_while_spawnFVT");
	bm->SP_prms[FVO_id][feed_while_spawn_id] = readValue(bm->ecotest, 1, infile, binary_check, "feed_while_spawnFVO");
	bm->SP_prms[FVB_id][feed_while_spawn_id] = readValue(bm->ecotest, 1, infile, binary_check, "feed_while_spawnFVB");
	bm->SP_prms[FMM_id][feed_while_spawn_id] = readValue(bm->ecotest, 1, infile, binary_check, "feed_while_spawnFMM");
	bm->SP_prms[FMN_id][feed_while_spawn_id] = readValue(bm->ecotest, 1, infile, binary_check, "feed_while_spawnFMN");
	bm->SP_prms[FBP_id][feed_while_spawn_id] = readValue(bm->ecotest, 1, infile, binary_check, "feed_while_spawnFBP");
	bm->SP_prms[FDD_id][feed_while_spawn_id] = readValue(bm->ecotest, 1, infile, binary_check, "feed_while_spawnFDD");
	bm->SP_prms[FDS_id][feed_while_spawn_id] = readValue(bm->ecotest, 1, infile, binary_check, "feed_while_spawnFDS");
	bm->SP_prms[FDB_id][feed_while_spawn_id] = readValue(bm->ecotest, 1, infile, binary_check, "feed_while_spawnFDB");
	bm->SP_prms[FDC_id][feed_while_spawn_id] = readValue(bm->ecotest, 1, infile, binary_check, "feed_while_spawnFDC");
	bm->SP_prms[FDO_id][feed_while_spawn_id] = readValue(bm->ecotest, 1, infile, binary_check, "feed_while_spawnFDO");
	bm->SP_prms[FDF_id][feed_while_spawn_id] = readValue(bm->ecotest, 1, infile, binary_check, "feed_while_spawnFDF");
	bm->SP_prms[FDE_id][feed_while_spawn_id] = readValue(bm->ecotest, 1, infile, binary_check, "feed_while_spawnFDE");
	bm->SP_prms[FDP_id][feed_while_spawn_id] = readValue(bm->ecotest, 1, infile, binary_check, "feed_while_spawnFDP");
	bm->SP_prms[FDM_id][feed_while_spawn_id] = readValue(bm->ecotest, 1, infile, binary_check, "feed_while_spawnFDM");
	bm->SP_prms[SHD_id][feed_while_spawn_id] = readValue(bm->ecotest, 1, infile, binary_check, "feed_while_spawnSHD");
	bm->SP_prms[SHC_id][feed_while_spawn_id] = readValue(bm->ecotest, 1, infile, binary_check, "feed_while_spawnSHC");
	bm->SP_prms[SHP_id][feed_while_spawn_id] = readValue(bm->ecotest, 1, infile, binary_check, "feed_while_spawnSHP");
	bm->SP_prms[SHB_id][feed_while_spawn_id] = readValue(bm->ecotest, 1, infile, binary_check, "feed_while_spawnSHB");
	bm->SP_prms[SHR_id][feed_while_spawn_id] = readValue(bm->ecotest, 1, infile, binary_check, "feed_while_spawnSHR");
	bm->SP_prms[SSK_id][feed_while_spawn_id] = readValue(bm->ecotest, 1, infile, binary_check, "feed_while_spawnSSK");
	bm->SP_prms[SB_id][feed_while_spawn_id] = readValue(bm->ecotest, 1, infile, binary_check, "feed_while_spawnSB");
	bm->SP_prms[SP_id][feed_while_spawn_id] = readValue(bm->ecotest, 1, infile, binary_check, "feed_while_spawnSP");
	bm->SP_prms[REP_id][feed_while_spawn_id] = readValue(bm->ecotest, 1, infile, binary_check, "feed_while_spawnREP");
	bm->SP_prms[PIN_id][feed_while_spawn_id] = readValue(bm->ecotest, 1, infile, binary_check, "feed_while_spawnPIN");
	bm->SP_prms[WDG_id][feed_while_spawn_id] = readValue(bm->ecotest, 1, infile, binary_check, "feed_while_spawnWDG");
	bm->SP_prms[WHB_id][feed_while_spawn_id] = readValue(bm->ecotest, 1, infile, binary_check, "feed_while_spawnWHB");
	bm->SP_prms[WHT_id][feed_while_spawn_id] = readValue(bm->ecotest, 1, infile, binary_check, "feed_while_spawnWHT");
	bm->SP_prms[WHS_id][feed_while_spawn_id] = readValue(bm->ecotest, 1, infile, binary_check, "feed_while_spawnWHS");
	bm->SP_prms[CEPguild_id][feed_while_spawn_id] = readValue(bm->ecotest, 1, infile, binary_check, "feed_while_spawnCEP");
	bm->SP_prms[PWNguild_id][feed_while_spawn_id] = readValue(bm->ecotest, 1, infile, binary_check, "feed_while_spawnPWN");

	/* Temperature sensitiviity */
	bm->SP_prms[FPS_id][flagq10eff_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagq10effFPS");
	bm->SP_prms[FPL_id][flagq10eff_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagq10effFPL");
	bm->SP_prms[FPO_id][flagq10eff_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagq10effFPO");
	bm->SP_prms[FVD_id][flagq10eff_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagq10effFVD");
	bm->SP_prms[FVV_id][flagq10eff_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagq10effFVV");
	bm->SP_prms[FVS_id][flagq10eff_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagq10effFVS");
	bm->SP_prms[FVT_id][flagq10eff_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagq10effFVT");
	bm->SP_prms[FVO_id][flagq10eff_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagq10effFVO");
	bm->SP_prms[FVB_id][flagq10eff_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagq10effFVB");
	bm->SP_prms[FMM_id][flagq10eff_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagq10effFMM");
	bm->SP_prms[FMN_id][flagq10eff_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagq10effFMN");
	bm->SP_prms[FBP_id][flagq10eff_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagq10effFBP");
	bm->SP_prms[FDD_id][flagq10eff_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagq10effFDD");
	bm->SP_prms[FDS_id][flagq10eff_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagq10effFDS");
	bm->SP_prms[FDB_id][flagq10eff_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagq10effFDB");
	bm->SP_prms[FDC_id][flagq10eff_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagq10effFDC");
	bm->SP_prms[FDO_id][flagq10eff_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagq10effFDO");
	bm->SP_prms[FDF_id][flagq10eff_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagq10effFDF");
	bm->SP_prms[FDE_id][flagq10eff_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagq10effFDE");
	bm->SP_prms[FDP_id][flagq10eff_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagq10effFDP");
	bm->SP_prms[FDM_id][flagq10eff_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagq10effFDM");
	bm->SP_prms[SHD_id][flagq10eff_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagq10effSHD");
	bm->SP_prms[SHC_id][flagq10eff_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagq10effSHC");
	bm->SP_prms[SHP_id][flagq10eff_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagq10effSHP");
	bm->SP_prms[SHB_id][flagq10eff_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagq10effSHB");
	bm->SP_prms[SHR_id][flagq10eff_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagq10effSHR");
	bm->SP_prms[SSK_id][flagq10eff_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagq10effSSK");
	bm->SP_prms[SB_id][flagq10eff_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagq10effSB");
	bm->SP_prms[SP_id][flagq10eff_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagq10effSP");
	bm->SP_prms[REP_id][flagq10eff_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagq10effREP");
	bm->SP_prms[PIN_id][flagq10eff_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagq10effPIN");
	bm->SP_prms[WDG_id][flagq10eff_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagq10effWDG");
	bm->SP_prms[WHB_id][flagq10eff_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagq10effWHB");
	bm->SP_prms[WHT_id][flagq10eff_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagq10effWHT");
	bm->SP_prms[WHS_id][flagq10eff_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagq10effWHS");
	
	bm->SP_prms[FPS_id][flagtempsensitive_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagtempsensitiveFPS");
	bm->SP_prms[FPL_id][flagtempsensitive_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagtempsensitiveFPL");
	bm->SP_prms[FPO_id][flagtempsensitive_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagtempsensitiveFPO");
	bm->SP_prms[FVD_id][flagtempsensitive_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagtempsensitiveFVD");
	bm->SP_prms[FVV_id][flagtempsensitive_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagtempsensitiveFVV");
	bm->SP_prms[FVS_id][flagtempsensitive_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagtempsensitiveFVS");
	bm->SP_prms[FVT_id][flagtempsensitive_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagtempsensitiveFVT");
	bm->SP_prms[FVO_id][flagtempsensitive_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagtempsensitiveFVO");
	bm->SP_prms[FVB_id][flagtempsensitive_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagtempsensitiveFVB");
	bm->SP_prms[FMM_id][flagtempsensitive_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagtempsensitiveFMM");
	bm->SP_prms[FMN_id][flagtempsensitive_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagtempsensitiveFMN");
	bm->SP_prms[FBP_id][flagtempsensitive_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagtempsensitiveFBP");
	bm->SP_prms[FDD_id][flagtempsensitive_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagtempsensitiveFDD");
	bm->SP_prms[FDS_id][flagtempsensitive_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagtempsensitiveFDS");
	bm->SP_prms[FDB_id][flagtempsensitive_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagtempsensitiveFDB");
	bm->SP_prms[FDC_id][flagtempsensitive_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagtempsensitiveFDC");
	bm->SP_prms[FDO_id][flagtempsensitive_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagtempsensitiveFDO");
	bm->SP_prms[FDF_id][flagtempsensitive_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagtempsensitiveFDF");
	bm->SP_prms[FDE_id][flagtempsensitive_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagtempsensitiveFDE");
	bm->SP_prms[FDP_id][flagtempsensitive_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagtempsensitiveFDP");
	bm->SP_prms[FDM_id][flagtempsensitive_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagtempsensitiveFDM");
	bm->SP_prms[SHD_id][flagtempsensitive_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagtempsensitiveSHD");
	bm->SP_prms[SHC_id][flagtempsensitive_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagtempsensitiveSHC");
	bm->SP_prms[SHP_id][flagtempsensitive_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagtempsensitiveSHP");
	bm->SP_prms[SHB_id][flagtempsensitive_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagtempsensitiveSHB");
	bm->SP_prms[SHR_id][flagtempsensitive_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagtempsensitiveSHR");
	bm->SP_prms[SSK_id][flagtempsensitive_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagtempsensitiveSSK");
	bm->SP_prms[SB_id][flagtempsensitive_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagtempsensitiveSB");
	bm->SP_prms[SP_id][flagtempsensitive_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagtempsensitiveSP");
	bm->SP_prms[REP_id][flagtempsensitive_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagtempsensitiveREP");
	bm->SP_prms[PIN_id][flagtempsensitive_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagtempsensitivePIN");
	bm->SP_prms[WDG_id][flagtempsensitive_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagtempsensitiveWDG");
	bm->SP_prms[WHB_id][flagtempsensitive_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagtempsensitiveWHB");
	bm->SP_prms[WHT_id][flagtempsensitive_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagtempsensitiveWHT");
	bm->SP_prms[WHS_id][flagtempsensitive_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagtempsensitiveWHS");
	
	bm->SP_prms[CEPguild_id][flagtempsensitive_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagtempsensitiveCEP");
	bm->SP_prms[PWNguild_id][flagtempsensitive_id] = readValue(bm->ecotest, 1, infile, binary_check, "flagtempsensitivePWN");

	/* Movement related */
	bm->flaghabdepend = (int) readValue(bm->ecotest, 1, infile, binary_check, "flaghabdepend");

	bm->SP_prms[FPS_id][habitat_dependent_id] = (int) readValue(bm->ecotest, 1, infile, binary_check, "FPS_habdepend");
	bm->SP_prms[FPL_id][habitat_dependent_id] = (int) readValue(bm->ecotest, 1, infile, binary_check, "FPL_habdepend");
	bm->SP_prms[FPO_id][habitat_dependent_id] = (int) readValue(bm->ecotest, 1, infile, binary_check, "FPO_habdepend");
	bm->SP_prms[FVD_id][habitat_dependent_id] = (int) readValue(bm->ecotest, 1, infile, binary_check, "FVD_habdepend");
	bm->SP_prms[FVV_id][habitat_dependent_id] = (int) readValue(bm->ecotest, 1, infile, binary_check, "FVV_habdepend");
	bm->SP_prms[FVS_id][habitat_dependent_id] = (int) readValue(bm->ecotest, 1, infile, binary_check, "FVS_habdepend");
	bm->SP_prms[FVT_id][habitat_dependent_id] = (int) readValue(bm->ecotest, 1, infile, binary_check, "FVT_habdepend");
	bm->SP_prms[FVO_id][habitat_dependent_id] = (int) readValue(bm->ecotest, 1, infile, binary_check, "FVO_habdepend");
	bm->SP_prms[FVB_id][habitat_dependent_id] = (int) readValue(bm->ecotest, 1, infile, binary_check, "FVB_habdepend");
	bm->SP_prms[FMM_id][habitat_dependent_id] = (int) readValue(bm->ecotest, 1, infile, binary_check, "FMM_habdepend");
	bm->SP_prms[FMN_id][habitat_dependent_id] = (int) readValue(bm->ecotest, 1, infile, binary_check, "FMN_habdepend");
	bm->SP_prms[FBP_id][habitat_dependent_id] = (int) readValue(bm->ecotest, 1, infile, binary_check, "FBP_habdepend");
	bm->SP_prms[FDD_id][habitat_dependent_id] = (int) readValue(bm->ecotest, 1, infile, binary_check, "FDD_habdepend");
	bm->SP_prms[FDS_id][habitat_dependent_id] = (int) readValue(bm->ecotest, 1, infile, binary_check, "FDS_habdepend");
	bm->SP_prms[FDB_id][habitat_dependent_id] = (int) readValue(bm->ecotest, 1, infile, binary_check, "FDB_habdepend");
	bm->SP_prms[FDC_id][habitat_dependent_id] = (int) readValue(bm->ecotest, 1, infile, binary_check, "FDC_habdepend");
	bm->SP_prms[FDO_id][habitat_dependent_id] = (int) readValue(bm->ecotest, 1, infile, binary_check, "FDO_habdepend");
	bm->SP_prms[FDF_id][habitat_dependent_id] = (int) readValue(bm->ecotest, 1, infile, binary_check, "FDF_habdepend");
	bm->SP_prms[FDE_id][habitat_dependent_id] = (int) readValue(bm->ecotest, 1, infile, binary_check, "FDE_habdepend");
	bm->SP_prms[FDP_id][habitat_dependent_id] = (int) readValue(bm->ecotest, 1, infile, binary_check, "FDP_habdepend");
	bm->SP_prms[FDM_id][habitat_dependent_id] = (int) readValue(bm->ecotest, 1, infile, binary_check, "FDM_habdepend");
	bm->SP_prms[SHD_id][habitat_dependent_id] = (int) readValue(bm->ecotest, 1, infile, binary_check, "SHD_habdepend");
	bm->SP_prms[SHC_id][habitat_dependent_id] = (int) readValue(bm->ecotest, 1, infile, binary_check, "SHC_habdepend");
	bm->SP_prms[SHP_id][habitat_dependent_id] = (int) readValue(bm->ecotest, 1, infile, binary_check, "SHP_habdepend");
	bm->SP_prms[SHB_id][habitat_dependent_id] = (int) readValue(bm->ecotest, 1, infile, binary_check, "SHB_habdepend");
	bm->SP_prms[SHR_id][habitat_dependent_id] = (int) readValue(bm->ecotest, 1, infile, binary_check, "SHR_habdepend");
	bm->SP_prms[SSK_id][habitat_dependent_id] = (int) readValue(bm->ecotest, 1, infile, binary_check, "SSK_habdepend");
	bm->SP_prms[SB_id][habitat_dependent_id] = (int) readValue(bm->ecotest, 1, infile, binary_check, "SB_habdepend");
	bm->SP_prms[SP_id][habitat_dependent_id] = (int) readValue(bm->ecotest, 1, infile, binary_check, "SP_habdepend");
	bm->SP_prms[REP_id][habitat_dependent_id] = (int) readValue(bm->ecotest, 1, infile, binary_check, "REP_habdepend");
	bm->SP_prms[PIN_id][habitat_dependent_id] = (int) readValue(bm->ecotest, 1, infile, binary_check, "PIN_habdepend");
	bm->SP_prms[WDG_id][habitat_dependent_id] = (int) readValue(bm->ecotest, 1, infile, binary_check, "WDG_habdepend");
	bm->SP_prms[WHB_id][habitat_dependent_id] = (int) readValue(bm->ecotest, 1, infile, binary_check, "WHB_habdepend");
	bm->SP_prms[WHT_id][habitat_dependent_id] = (int) readValue(bm->ecotest, 1, infile, binary_check, "WHT_habdepend");		
	bm->SP_prms[WHS_id][habitat_dependent_id] = (int) readValue(bm->ecotest, 1, infile, binary_check, "WHS_habdepend");		
	
	bm->flagtempdepend = (int) readValue(bm->ecotest, 1, infile, integer_check, "flagtempdepend");
	bm->SP_prms[FPS_id][ddepend_move_id] = readValue(bm->ecotest, 1, infile, integer_check, "FPS_ddepend_move");
	bm->SP_prms[FPL_id][ddepend_move_id] = readValue(bm->ecotest, 1, infile, integer_check, "FPL_ddepend_move");
	bm->SP_prms[FPO_id][ddepend_move_id] = readValue(bm->ecotest, 1, infile, integer_check, "FPO_ddepend_move");
	bm->SP_prms[FVS_id][ddepend_move_id] = readValue(bm->ecotest, 1, infile, integer_check, "FVS_ddepend_move");
	bm->SP_prms[FVD_id][ddepend_move_id] = readValue(bm->ecotest, 1, infile, integer_check, "FVD_ddepend_move");
	bm->SP_prms[FVV_id][ddepend_move_id] = readValue(bm->ecotest, 1, infile, integer_check, "FVV_ddepend_move");
	bm->SP_prms[FVT_id][ddepend_move_id] = readValue(bm->ecotest, 1, infile, integer_check, "FVT_ddepend_move");
	bm->SP_prms[FVO_id][ddepend_move_id] = readValue(bm->ecotest, 1, infile, integer_check, "FVO_ddepend_move");
	bm->SP_prms[FVB_id][ddepend_move_id] = readValue(bm->ecotest, 1, infile, integer_check, "FVB_ddepend_move");
	bm->SP_prms[FMM_id][ddepend_move_id] = readValue(bm->ecotest, 1, infile, integer_check, "FMM_ddepend_move");
	bm->SP_prms[FMN_id][ddepend_move_id] = readValue(bm->ecotest, 1, infile, integer_check, "FMN_ddepend_move");
	bm->SP_prms[FBP_id][ddepend_move_id] = readValue(bm->ecotest, 1, infile, integer_check, "FBP_ddepend_move");
	bm->SP_prms[FDS_id][ddepend_move_id] = readValue(bm->ecotest, 1, infile, integer_check, "FDS_ddepend_move");
	bm->SP_prms[FDD_id][ddepend_move_id] = readValue(bm->ecotest, 1, infile, integer_check, "FDD_ddepend_move");
	bm->SP_prms[FDB_id][ddepend_move_id] = readValue(bm->ecotest, 1, infile, integer_check, "FDB_ddepend_move");
	bm->SP_prms[FDC_id][ddepend_move_id] = readValue(bm->ecotest, 1, infile, integer_check, "FDC_ddepend_move");
	bm->SP_prms[FDO_id][ddepend_move_id] = readValue(bm->ecotest, 1, infile, integer_check, "FDO_ddepend_move");
	bm->SP_prms[FDE_id][ddepend_move_id] = readValue(bm->ecotest, 1, infile, integer_check, "FDE_ddepend_move");
	bm->SP_prms[FDF_id][ddepend_move_id] = readValue(bm->ecotest, 1, infile, integer_check, "FDF_ddepend_move");
	bm->SP_prms[FDP_id][ddepend_move_id] = readValue(bm->ecotest, 1, infile, integer_check, "FDP_ddepend_move");
	bm->SP_prms[FDM_id][ddepend_move_id] = readValue(bm->ecotest, 1, infile, integer_check, "FDM_ddepend_move");
	bm->SP_prms[SHD_id][ddepend_move_id] = readValue(bm->ecotest, 1, infile, integer_check, "SHD_ddepend_move");
	bm->SP_prms[SHC_id][ddepend_move_id] = readValue(bm->ecotest, 1, infile, integer_check, "SHC_ddepend_move");
	bm->SP_prms[SHP_id][ddepend_move_id] = readValue(bm->ecotest, 1, infile, integer_check, "SHP_ddepend_move");
	bm->SP_prms[SHB_id][ddepend_move_id] = readValue(bm->ecotest, 1, infile, integer_check, "SHB_ddepend_move");
	bm->SP_prms[SHR_id][ddepend_move_id] = readValue(bm->ecotest, 1, infile, integer_check, "SHR_ddepend_move");
	bm->SP_prms[SSK_id][ddepend_move_id] = readValue(bm->ecotest, 1, infile, integer_check, "SSK_ddepend_move");
	bm->SP_prms[SB_id][ddepend_move_id] = readValue(bm->ecotest, 1, infile, integer_check, "SB_ddepend_move");
	bm->SP_prms[SP_id][ddepend_move_id] = readValue(bm->ecotest, 1, infile, integer_check, "SP_ddepend_move");
	bm->SP_prms[REP_id][ddepend_move_id] = readValue(bm->ecotest, 1, infile, integer_check, "REP_ddepend_move");
	bm->SP_prms[PIN_id][ddepend_move_id] = readValue(bm->ecotest, 1, infile, integer_check, "PIN_ddepend_move");
	bm->SP_prms[WDG_id][ddepend_move_id] = readValue(bm->ecotest, 1, infile, integer_check, "WDG_ddepend_move");
	bm->SP_prms[WHB_id][ddepend_move_id] = readValue(bm->ecotest, 1, infile, integer_check, "WHB_ddepend_move");
	bm->SP_prms[WHT_id][ddepend_move_id] = readValue(bm->ecotest, 1, infile, integer_check, "WHT_ddepend_move");
	bm->SP_prms[WHS_id][ddepend_move_id] = readValue(bm->ecotest, 1, infile, integer_check, "WHS_ddepend_move");
	bm->SP_prms[CEPguild_id][ddepend_move_id] = readValue(bm->ecotest, 1, infile, integer_check, "CEP_ddepend_move");
	bm->SP_prms[PWNguild_id][ddepend_move_id] = readValue(bm->ecotest, 1, infile, integer_check, "PWN_ddepend_move");
	bm->SP_prms[BMLguild_id][ddepend_move_id] = readValue(bm->ecotest, 1, infile, integer_check, "BML_ddepend_move");
	bm->SP_prms[ZLguild_id][ddepend_move_id] = readValue(bm->ecotest, 1, infile, integer_check, "ZL_ddepend_move");
	
	/* Flags for migration out of model domain */
	bm->SP_prms[ZLguild_id][num_migrate_id] = (int) readValue(bm->ecotest, 1, infile, integer_check, "flagZLMigrate"); 
	bm->SP_prms[BMLguild_id][num_migrate_id] = (int) readValue(bm->ecotest, 1, infile, integer_check, "flagBMLMigrate"); 
	bm->SP_prms[jCEPguild_id][num_migrate_id] = (int) readValue(bm->ecotest, 1, infile, integer_check, "flagjCEPMigrate"); 
	bm->SP_prms[CEPguild_id][num_migrate_id] = (int) readValue(bm->ecotest, 1, infile, integer_check, "flagCEPMigrate"); 
	bm->SP_prms[PWNguild_id][num_migrate_id] = (int) readValue(bm->ecotest, 1, infile, integer_check, "flagjPWNMigrate"); 
	bm->SP_prms[jPWNguild_id][num_migrate_id] = (int) readValue(bm->ecotest, 1, infile, integer_check, "flagPWNMigrate"); 

	bm->SP_prms[FPL_id][num_migrate_id] = (int) readValue(bm->ecotest, 1, infile, integer_check, "flagFPLMigrate"); 	
	bm->SP_prms[FPS_id][num_migrate_id] = (int) readValue(bm->ecotest, 1, infile, integer_check, "flagFPSMigrate"); 	
	bm->SP_prms[FPO_id][num_migrate_id] = (int) readValue(bm->ecotest, 1, infile, integer_check, "flagFPOMigrate"); 	
	bm->SP_prms[FVD_id][num_migrate_id] = (int) readValue(bm->ecotest, 1, infile, integer_check, "flagFVDMigrate"); 	
	bm->SP_prms[FVV_id][num_migrate_id] = (int) readValue(bm->ecotest, 1, infile, integer_check, "flagFVVMigrate"); 	
	bm->SP_prms[FVS_id][num_migrate_id] = (int) readValue(bm->ecotest, 1, infile, integer_check, "flagFVSMigrate"); 	
	bm->SP_prms[FVB_id][num_migrate_id] = (int) readValue(bm->ecotest, 1, infile, integer_check, "flagFVBMigrate"); 	
	bm->SP_prms[FVT_id][num_migrate_id] = (int) readValue(bm->ecotest, 1, infile, integer_check, "flagFVTMigrate"); 	
	bm->SP_prms[FVO_id][num_migrate_id] = (int) readValue(bm->ecotest, 1, infile, integer_check, "flagFVOMigrate"); 
	bm->SP_prms[FMM_id][num_migrate_id] = (int) readValue(bm->ecotest, 1, infile, integer_check, "flagFMMMigrate"); 	
	bm->SP_prms[FMN_id][num_migrate_id] = (int) readValue(bm->ecotest, 1, infile, integer_check, "flagFMNMigrate"); 	
	bm->SP_prms[FBP_id][num_migrate_id] = (int) readValue(bm->ecotest, 1, infile, integer_check, "flagFBPMigrate"); 	
	bm->SP_prms[FDD_id][num_migrate_id] = (int) readValue(bm->ecotest, 1, infile, integer_check, "flagFDDMigrate"); 	
	bm->SP_prms[FDS_id][num_migrate_id] = (int) readValue(bm->ecotest, 1, infile, integer_check, "flagFDSMigrate"); 	
	bm->SP_prms[FDB_id][num_migrate_id] = (int) readValue(bm->ecotest, 1, infile, integer_check, "flagFDBMigrate"); 	
	bm->SP_prms[FDC_id][num_migrate_id] = (int) readValue(bm->ecotest, 1, infile, integer_check, "flagFDCMigrate"); 	
	bm->SP_prms[FDO_id][num_migrate_id] = (int) readValue(bm->ecotest, 1, infile, integer_check, "flagFDOMigrate"); 	
	bm->SP_prms[FDE_id][num_migrate_id] = (int) readValue(bm->ecotest, 1, infile, integer_check, "flagFDEMigrate"); 	
	bm->SP_prms[FDF_id][num_migrate_id] = (int) readValue(bm->ecotest, 1, infile, integer_check, "flagFDFMigrate"); 	
	bm->SP_prms[FDM_id][num_migrate_id] = (int) readValue(bm->ecotest, 1, infile, integer_check, "flagFDMMigrate"); 	
	bm->SP_prms[FDP_id][num_migrate_id] = (int) readValue(bm->ecotest, 1, infile, integer_check, "flagFDPMigrate"); 	
	bm->SP_prms[SHD_id][num_migrate_id] = (int) readValue(bm->ecotest, 1, infile, integer_check, "flagSHDMigrate"); 	
	bm->SP_prms[SHC_id][num_migrate_id] = (int) readValue(bm->ecotest, 1, infile, integer_check, "flagSHCMigrate"); 	
	bm->SP_prms[SHP_id][num_migrate_id] = (int) readValue(bm->ecotest, 1, infile, integer_check, "flagSHPMigrate"); 	
	bm->SP_prms[SHB_id][num_migrate_id] = (int) readValue(bm->ecotest, 1, infile, integer_check, "flagSHBMigrate"); 	
	bm->SP_prms[SHR_id][num_migrate_id] = (int) readValue(bm->ecotest, 1, infile, integer_check, "flagSHRMigrate"); 	
	bm->SP_prms[SSK_id][num_migrate_id] = (int) readValue(bm->ecotest, 1, infile, integer_check, "flagSSKMigrate"); 	
	bm->SP_prms[SB_id][num_migrate_id] = (int) readValue(bm->ecotest, 1, infile, integer_check, "flagSBMigrate"); 
	bm->SP_prms[SP_id][num_migrate_id] = (int) readValue(bm->ecotest, 1, infile, integer_check, "flagSPMigrate"); 	
	bm->SP_prms[REP_id][num_migrate_id] = (int) readValue(bm->ecotest, 1, infile, integer_check, "flagREPMigrate"); 	
	bm->SP_prms[PIN_id][num_migrate_id] = (int) readValue(bm->ecotest, 1, infile, integer_check, "flagPINMigrate"); 	
	bm->SP_prms[WDG_id][num_migrate_id] = (int) readValue(bm->ecotest, 1, infile, integer_check, "flagWDGMigrate"); 	
	bm->SP_prms[WHB_id][num_migrate_id] = (int) readValue(bm->ecotest, 1, infile, integer_check, "flagWHBMigrate"); 
	bm->SP_prms[WHT_id][num_migrate_id] = (int) readValue(bm->ecotest, 1, infile, integer_check, "flagWHTMigrate"); 
	bm->SP_prms[WHS_id][num_migrate_id] = (int) readValue(bm->ecotest, 1, infile, integer_check, "flagWHSMigrate"); 
	
	bm->K_num_migout = K_max_num_mig;
    if(bm->SP_prms[ZLguild_id][num_migrate_id] > bm->K_num_migout)
		bm->K_num_migout = (int)(bm->SP_prms[ZLguild_id][num_migrate_id]); 
	if(bm->SP_prms[BMLguild_id][num_migrate_id] > bm->K_num_migout)
		bm->K_num_migout = (int)(bm->SP_prms[BMLguild_id][num_migrate_id]); 
	if(bm->SP_prms[jCEPguild_id][num_migrate_id] > bm->K_num_migout)
		bm->K_num_migout = (int)(bm->SP_prms[jCEPguild_id][num_migrate_id]); 
	if(bm->SP_prms[CEPguild_id][num_migrate_id] > bm->K_num_migout)
		bm->K_num_migout = (int)(bm->SP_prms[CEPguild_id][num_migrate_id]); 
	if(bm->SP_prms[jPWNguild_id][num_migrate_id] > bm->K_num_migout)
		bm->K_num_migout = (int)(bm->SP_prms[jPWNguild_id][num_migrate_id]); 
	if(bm->SP_prms[PWNguild_id][num_migrate_id] > bm->K_num_migout)
		bm->K_num_migout = (int)(bm->SP_prms[PWNguild_id][num_migrate_id]); 
	for(sp=0; sp<bm->K_num_vert_sp; sp++){
		if(bm->SP_prms[sp][num_migrate_id] > bm->K_num_migout)
			bm->K_num_migout = (int)(bm->SP_prms[sp][num_migrate_id]); 
	}

	/* Array check */
	if(bm->K_num_migout > 3)
		quit("Code assumes maximum number of migrations is 3 per age group\n");
	
	for(sp=0; sp<bm->K_num_vert_sp; sp++){
		
		switch(sp){
		case FPL_id:
		case FPS_id:
		case FPO_id:
		case FVD_id:
		case FVV_id:
		case FVS_id:
		case FMM_id:
		case FMN_id:
		case FBP_id:
		case FDD_id:
		case FDS_id:
		case FDB_id:
		case FDC_id:
		case FDO_id:
		case FDE_id:
		case FDF_id:
		case FDP_id:
		case FDM_id:
		case SHD_id:
		case SHC_id:
		case SHB_id:
		case SHR_id:
		case SSK_id:
		case SB_id:
		case SP_id:
		case WDG_id:
		case WHS_id:
			if(bm->SP_prms[sp][num_migrate_id] > 1)
				quit("Code assumes only one migration in/out of model domain for %s, reset or recode\n", bm->spNAME[sp]);
			break;
		case FVT_id:
		case PIN_id:
		case FVB_id:
		case SHP_id:
		case REP_id:
		case WHB_id:
		case WHT_id:
			if(bm->SP_prms[sp][num_migrate_id] > 2)
				quit("Code assumes a maximum of 2 migrations in/out of model domain for %s, reset or recode\n", bm->spNAME[sp]);
			break;
		case FVO_id:
			if(bm->SP_prms[sp][num_migrate_id] > 3)
				quit("Code assumes a maximum of 3 migrations in/out of model domain for %s, reset or recode\n", bm->spNAME[sp]);
			break;
		default:
			quit("No such species defined - how did it get here in the read-in?\n");
			break;
		}
	}

	if(bm->SP_prms[ZLguild_id][num_migrate_id] > 1)
		quit("Code assumes only one migration in/out of model domain for ZL, reset or recode\n");
	if(bm->SP_prms[BMLguild_id][num_migrate_id] > 1)
		quit("Code assumes only one migration in/out of model domain for BML, reset or recode\n");
	if(bm->SP_prms[jCEPguild_id][num_migrate_id] > 1)
		quit("Code assumes only one migration in/out of model domain for jCEP, reset or recode\n");
	if(bm->SP_prms[CEPguild_id][num_migrate_id] > 1)
		quit("Code assumes only one migration in/out of model domain for CEP, reset or recode\n");
	if(bm->SP_prms[jPWNguild_id][num_migrate_id] > 1)
		quit("Code assumes only one migration in/out of model domain for jPWN, reset or recode\n");
	if(bm->SP_prms[PWNguild_id][num_migrate_id] > 1)
		quit("Code assumes only one migration in/out of model domain for PWN, reset or recode\n");

	/* Predation formulation switches */
	bm->SP_prms[ZGguild_id][predcase_id] = readValue(bm->ecotest, 1, infile, integer_check, "predcase_ZG");
	bm->SP_prms[ZLguild_id][predcase_id] = readValue(bm->ecotest, 1, infile, integer_check, "predcase_ZL");
	bm->SP_prms[ZMguild_id][predcase_id] = readValue(bm->ecotest, 1, infile, integer_check, "predcase_ZM");
	bm->SP_prms[ZSguild_id][predcase_id] = readValue(bm->ecotest, 1, infile, integer_check, "predcase_ZS");
	bm->SP_prms[CEPguild_id][predcase_id] = readValue(bm->ecotest, 1, infile, integer_check, "predcase_CEP");
	bm->SP_prms[PWNguild_id][predcase_id] = readValue(bm->ecotest, 1, infile, integer_check, "predcase_PWN");
	bm->SP_prms[BOguild_id][predcase_id] = readValue(bm->ecotest, 1, infile, integer_check, "predcase_BO");
	bm->SP_prms[BDguild_id][predcase_id] = readValue(bm->ecotest, 1, infile, integer_check, "predcase_BD");
	bm->SP_prms[BCguild_id][predcase_id] = readValue(bm->ecotest, 1, infile, integer_check, "predcase_BC");
	bm->SP_prms[BFSguild_id][predcase_id] = readValue(bm->ecotest, 1, infile, integer_check, "predcase_BFS");
	bm->SP_prms[BFDguild_id][predcase_id] = readValue(bm->ecotest, 1, infile, integer_check, "predcase_BFD");
	bm->SP_prms[BFFguild_id][predcase_id] = readValue(bm->ecotest, 1, infile, integer_check, "predcase_BFF");
	bm->SP_prms[BMSguild_id][predcase_id] = readValue(bm->ecotest, 1, infile, integer_check, "predcase_BMS");
	bm->SP_prms[BMLguild_id][predcase_id] = readValue(bm->ecotest, 1, infile, integer_check, "predcase_BML");
	bm->SP_prms[BMDguild_id][predcase_id] = readValue(bm->ecotest, 1, infile, integer_check, "predcase_BMD");
	bm->SP_prms[BGguild_id][predcase_id] = readValue(bm->ecotest, 1, infile, integer_check, "predcase_BG");
	bm->SP_prms[FPS_id][predcase_id] = readValue(bm->ecotest, 1, infile, integer_check, "predcase_FPS");
	bm->SP_prms[FPL_id][predcase_id] = readValue(bm->ecotest, 1, infile, integer_check, "predcase_FPL");
	bm->SP_prms[FPO_id][predcase_id] = readValue(bm->ecotest, 1, infile, integer_check, "predcase_FPO");
	bm->SP_prms[FVS_id][predcase_id] = readValue(bm->ecotest, 1, infile, integer_check, "predcase_FVS");
	bm->SP_prms[FVD_id][predcase_id] = readValue(bm->ecotest, 1, infile, integer_check, "predcase_FVD");
	bm->SP_prms[FVV_id][predcase_id] = readValue(bm->ecotest, 1, infile, integer_check, "predcase_FVV");
	bm->SP_prms[FVT_id][predcase_id] = readValue(bm->ecotest, 1, infile, integer_check, "predcase_FVT");
	bm->SP_prms[FVO_id][predcase_id] = readValue(bm->ecotest, 1, infile, integer_check, "predcase_FVO");
	bm->SP_prms[FVB_id][predcase_id] = readValue(bm->ecotest, 1, infile, integer_check, "predcase_FVB");
	bm->SP_prms[FMM_id][predcase_id] = readValue(bm->ecotest, 1, infile, integer_check, "predcase_FMM");
	bm->SP_prms[FMN_id][predcase_id] = readValue(bm->ecotest, 1, infile, integer_check, "predcase_FMN");
	bm->SP_prms[FBP_id][predcase_id] = readValue(bm->ecotest, 1, infile, integer_check, "predcase_FBP");
	bm->SP_prms[FDS_id][predcase_id] = readValue(bm->ecotest, 1, infile, integer_check, "predcase_FDS");
	bm->SP_prms[FDD_id][predcase_id] = readValue(bm->ecotest, 1, infile, integer_check, "predcase_FDD");
	bm->SP_prms[FDB_id][predcase_id] = readValue(bm->ecotest, 1, infile, integer_check, "predcase_FDB");
	bm->SP_prms[FDC_id][predcase_id] = readValue(bm->ecotest, 1, infile, integer_check, "predcase_FDC");
	bm->SP_prms[FDO_id][predcase_id] = readValue(bm->ecotest, 1, infile, integer_check, "predcase_FDO");
	bm->SP_prms[FDF_id][predcase_id] = readValue(bm->ecotest, 1, infile, integer_check, "predcase_FDF");
	bm->SP_prms[FDE_id][predcase_id] = readValue(bm->ecotest, 1, infile, integer_check, "predcase_FDE");
	bm->SP_prms[FDP_id][predcase_id] = readValue(bm->ecotest, 1, infile, integer_check, "predcase_FDP");
	bm->SP_prms[FDM_id][predcase_id] = readValue(bm->ecotest, 1, infile, integer_check, "predcase_FDM");
	bm->SP_prms[SHD_id][predcase_id] = readValue(bm->ecotest, 1, infile, integer_check, "predcase_SHD");
	bm->SP_prms[SHC_id][predcase_id] = readValue(bm->ecotest, 1, infile, integer_check, "predcase_SHC");
	bm->SP_prms[SHP_id][predcase_id] = readValue(bm->ecotest, 1, infile, integer_check, "predcase_SHP");
	bm->SP_prms[SHB_id][predcase_id] = readValue(bm->ecotest, 1, infile, integer_check, "predcase_SHB");
	bm->SP_prms[SHR_id][predcase_id] = readValue(bm->ecotest, 1, infile, integer_check, "predcase_SHR");
	bm->SP_prms[SSK_id][predcase_id] = readValue(bm->ecotest, 1, infile, integer_check, "predcase_SSK");
	bm->SP_prms[SB_id][predcase_id] = readValue(bm->ecotest, 1, infile, integer_check, "predcase_SB");
	bm->SP_prms[SP_id][predcase_id] = readValue(bm->ecotest, 1, infile, integer_check, "predcase_SP");
	bm->SP_prms[REP_id][predcase_id] = readValue(bm->ecotest, 1, infile, integer_check, "predcase_REP");
	bm->SP_prms[PIN_id][predcase_id] = readValue(bm->ecotest, 1, infile, integer_check, "predcase_PIN");
	bm->SP_prms[WDG_id][predcase_id] = readValue(bm->ecotest, 1, infile, integer_check, "predcase_WDG");
	bm->SP_prms[WHB_id][predcase_id] = readValue(bm->ecotest, 1, infile, integer_check, "predcase_WHB");
	bm->SP_prms[WHT_id][predcase_id] = readValue(bm->ecotest, 1, infile, integer_check, "predcase_WHT");
	bm->SP_prms[WHS_id][predcase_id] = readValue(bm->ecotest, 1, infile, integer_check, "predcase_WHS");

	bm->SP_prms[PIN_id][catcheater_id] = readValue(bm->ecotest, 1, infile, integer_check, "PIN_catcheater"); 
	bm->SP_prms[WHT_id][catcheater_id] = readValue(bm->ecotest, 1, infile, integer_check, "WHT_catcheater"); 
	bm->SP_prms[WHS_id][catcheater_id] = readValue(bm->ecotest, 1, infile, integer_check, "WHS_catcheater"); 

	/* Period of activity for consumer groups */
	bm->SP_prms[ZGguild_id][flagactive_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagZGday");
	bm->SP_prms[ZLguild_id][flagactive_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagZLday");
	bm->SP_prms[ZMguild_id][flagactive_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagZMday");
	bm->SP_prms[ZSguild_id][flagactive_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagZSday");
	bm->SP_prms[FPS_id][flagactive_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagFPSday");
	bm->SP_prms[FPL_id][flagactive_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagFPLday");
	bm->SP_prms[FPO_id][flagactive_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagFPOday");
	bm->SP_prms[FVS_id][flagactive_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagFVSday");
	bm->SP_prms[FVD_id][flagactive_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagFVDday");
	bm->SP_prms[FVV_id][flagactive_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagFVVday");
	bm->SP_prms[FVT_id][flagactive_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagFVTday");
	bm->SP_prms[FVO_id][flagactive_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagFVOday");	
	bm->SP_prms[FVB_id][flagactive_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagFVBday");	
	bm->SP_prms[FMM_id][flagactive_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagFMMday");
	bm->SP_prms[FMN_id][flagactive_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagFMNday");
	bm->SP_prms[FBP_id][flagactive_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagFBPday");
	bm->SP_prms[FDD_id][flagactive_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagFDDday");
	bm->SP_prms[FDS_id][flagactive_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagFDSday");
	bm->SP_prms[FDB_id][flagactive_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagFDBday");
	bm->SP_prms[FDC_id][flagactive_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagFDCday");
	bm->SP_prms[FDO_id][flagactive_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagFDOday");
	bm->SP_prms[FDF_id][flagactive_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagFDFday");
	bm->SP_prms[FDE_id][flagactive_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagFDEday");
	bm->SP_prms[FDP_id][flagactive_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagFDPday");
	bm->SP_prms[FDM_id][flagactive_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagFDMday");
	bm->SP_prms[SHD_id][flagactive_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagSHDday");
	bm->SP_prms[SHC_id][flagactive_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagSHCday");
	bm->SP_prms[SHP_id][flagactive_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagSHPday");
	bm->SP_prms[SHB_id][flagactive_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagSHBday");
	bm->SP_prms[SHR_id][flagactive_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagSHRday");
	bm->SP_prms[SSK_id][flagactive_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagSSKday");
	bm->SP_prms[SB_id][flagactive_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagSBday");
	bm->SP_prms[SP_id][flagactive_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagSPday");
	bm->SP_prms[REP_id][flagactive_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagREPday");
	bm->SP_prms[PIN_id][flagactive_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagPINday");
	bm->SP_prms[WDG_id][flagactive_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagWDGday");
	bm->SP_prms[WHB_id][flagactive_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagWHBday");
	bm->SP_prms[WHT_id][flagactive_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagWHTday");
	bm->SP_prms[WHS_id][flagactive_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagWHSday");
	bm->SP_prms[BOguild_id][flagactive_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagBOday");
	bm->SP_prms[BDguild_id][flagactive_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagBDday");
	bm->SP_prms[BCguild_id][flagactive_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagBCday");
	bm->SP_prms[BFSguild_id][flagactive_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagBFSday");
	bm->SP_prms[BFFguild_id][flagactive_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagBFFday");
	bm->SP_prms[BFDguild_id][flagactive_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagBFDday");
	bm->SP_prms[BGguild_id][flagactive_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagBGday");
	bm->SP_prms[BMSguild_id][flagactive_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagBMSday");
	bm->SP_prms[BMLguild_id][flagactive_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagBMLday");
	bm->SP_prms[BMDguild_id][flagactive_id] = readValue(bm->ecotest, 1, infile, integer_check, "flagBMDday");
	bm->SP_prms[CEPguild_id][flagactive_id] =readValue(bm->ecotest, 1, infile, integer_check, "flagCEPday");
	bm->SP_prms[jCEPguild_id][flagactive_id] =readValue(bm->ecotest, 1, infile, integer_check, "flagjCEPday");
	bm->SP_prms[PWNguild_id][flagactive_id] =readValue(bm->ecotest, 1, infile, integer_check, "flagPWNday");
	bm->SP_prms[jPWNguild_id][flagactive_id] =readValue(bm->ecotest, 1, infile, integer_check, "flagjPWNday");

	printf("**");

	/** Biophysical constants ****************************************************************************************/

/* Bioturbation */
	Enviro_turb = readValue(bm->ecotest, 1, infile, no_checking, "Enviro_turb")/numsec;
	K_TUR = readValue(bm->ecotest, 1, infile, no_checking, "K_TUR")/numsec;
	KTUR_BC = readValue(bm->ecotest, 1, infile, no_checking, "KTUR_BC");
	KTUR_BD = readValue(bm->ecotest, 1, infile, no_checking, "KTUR_BD");
	KTUR_BMS = readValue(bm->ecotest, 1, infile, no_checking, "KTUR_BMS");
	KTUR_BML = readValue(bm->ecotest, 1, infile, no_checking, "KTUR_BML");
	KTUR_BMD = readValue(bm->ecotest, 1, infile, no_checking, "KTUR_BMD");
	KTUR_BG = readValue(bm->ecotest, 1, infile, no_checking, "KTUR_BG");
	K_TUR_DEP = readValue(bm->ecotest, 1, infile, no_checking, "K_TUR_DEP");
	K_MAX_TUR = readValue(bm->ecotest, 1, infile, no_checking, "K_MAX_TUR");
	
/* Bioirrigation */
	K_IRR = readValue(bm->ecotest, 1, infile, no_checking, "K_IRR")/numsec;
	KIRR_BC = readValue(bm->ecotest, 1, infile, no_checking, "KIRR_BC");
	KIRR_BD = readValue(bm->ecotest, 1, infile, no_checking, "KIRR_BD");
	KIRR_BO = readValue(bm->ecotest, 1, infile, no_checking, "KIRR_BO");
	K_MAX_IRR = readValue(bm->ecotest, 1, infile, no_checking, "K_MAX_IRR");
	K_MIN_IRR = readValue(bm->ecotest, 1, infile, no_checking, "K_MIN_IRR");

/* Detrital breakdown */
	r_DC_T15 = readValue(bm->ecotest, 1, infile, no_checking, "r_DC_T15")/numsec;
	r_DL_T15 = readValue(bm->ecotest, 1, infile, no_checking, "r_DL_T15")/numsec;
	r_DR_T15 = readValue(bm->ecotest, 1, infile, no_checking, "r_DR_T15")/numsec;
	r_DON_T15 = readValue(bm->ecotest, 1, infile, no_checking, "r_DON_T15")/numsec;
	r_DSi_T15 = readValue(bm->ecotest, 1, infile, no_checking, "r_DSi_T15")/numsec;

	FDR_DC = readValue(bm->ecotest, 1, infile, no_checking, "FDR_DC");
	FDR_DL = readValue(bm->ecotest, 1, infile, no_checking, "FDR_DL");
	FDON_D = readValue(bm->ecotest, 1, infile, no_checking, "FDON_D");

/* Nitrification and denitrification */
	R_0_T15 = readValue(bm->ecotest, 1, infile, no_checking, "R_0_T15")/numsec;
	R_D_T15 = readValue(bm->ecotest, 1, infile, no_checking, "R_D_T15")/numsec;

	Dmax = readValue(bm->ecotest, 1, infile, no_checking, "Dmax");

	K_nit_T15 = readValue(bm->ecotest, 1, infile, no_checking, "K_nit_T15")/numsec;
	K_conc = readValue(bm->ecotest, 1, infile, no_checking, "K_conc");
	
/* Adsorption */
	p_NH_anad = readValue(bm->ecotest, 1, infile, no_checking, "p_NH_anad");

/* Redfield */
	X_ON = readValue(bm->ecotest, 1, infile, no_checking, "X_ON");
	X_CN = readValue(bm->ecotest, 1, infile, no_checking, "X_CN");
	X_CHLN = readValue(bm->ecotest, 1, infile, no_checking, "X_CHLN");
	X_SiN = readValue(bm->ecotest, 1, infile, no_checking, "X_SiN");
	X_FeN = readValue(bm->ecotest, 1, infile, no_checking, "X_FeN");

	k_wetdry = readValue(bm->ecotest, 1, infile, no_checking, "k_wetdry");

/* Light penetration through the water column. Note that the coastal-ocean split
depth is multipled by -1 as depths must be negative and program reads in positives */
	k_w_cdepth = -1.0 * readValue(bm->ecotest, 1, infile, no_checking, "k_w_cdepth");
	k_w_depth = -1.0 * readValue(bm->ecotest, 1, infile, no_checking, "k_w_depth");
	k_w_deep = readValue(bm->ecotest, 1, infile, no_checking, "k_w_deep");
	k_w_shallow = readValue(bm->ecotest, 1, infile, no_checking, "k_w_shallow");
	k_PN  = readValue(bm->ecotest, 1, infile, no_checking, "k_PN");
	k_DON = readValue(bm->ecotest, 1, infile, no_checking, "k_DON");
	k_DL = readValue(bm->ecotest, 1, infile, no_checking, "k_DL");
	k_IS = readValue(bm->ecotest, 1, infile, no_checking, "k_IS");
	KIOP_min = readValue(bm->ecotest, 1, infile, no_checking, "KIOP_min");
	KIOP_shift = readValue(bm->ecotest, 1, infile, no_checking, "KIOP_shift")/numsec;
	KI_avail = readValue(bm->ecotest, 1, infile, no_checking, "KI_avail");
	K_addepth = readValue(bm->ecotest, 1, infile, no_checking, "K_addepth");

/* Temperature effects */
	Q10 = readValue(bm->ecotest, 1, infile, no_checking, "Q10");

	Tchange_max_num = (int) readValue(bm->ecotest, 1, infile, no_checking, "Tchange_max_num");
	counter = Tchange_max_num;
	readkeyprm_darray_checked(infile, no_checking, Tchange_start, &Tchange_starti, &counter, Tchange_max_num);
	readkeyprm_darray_checked(infile, no_checking, Tchange_period, &Tchange_periodi, &counter, Tchange_max_num);
	readkeyprm_darray_checked(infile, no_checking, Tchange_mult, &Tchange_multi, &counter, Tchange_max_num);
	
/* Salinity effects */
	Schange_max_num = (int) readValue(bm->ecotest, 1, infile, no_checking, "Schange_max_num");
	counter = Schange_max_num;
	readkeyprm_darray_checked(infile, no_checking, Schange_start, &Schange_starti, &counter, Schange_max_num);
	readkeyprm_darray_checked(infile, no_checking, Schange_period, &Schange_periodi, &counter, Schange_max_num);
	readkeyprm_darray_checked(infile, no_checking, Schange_mult, &Schange_multi, &counter, Schange_max_num);

/* Vertical differential in temperature and salinity scaling */
	Vchange_max_num = Schange_max_num;
	if(Tchange_max_num > Vchange_max_num)
		Vchange_max_num = Tchange_max_num;
	counter = Vchange_max_num * bm->wcnz;
	verifcounter = -2;
	readkeyprm_darray_checked(infile, no_checking, vertTchange_mult, &vertTchange_multi, &counter, verifcounter);
	base = Vchange_max_num * bm->wcnz;
	nset = counter / 1.0;
	diff = fabs(base - nset);
	if(diff > 0){
		quit("Incomplete set of entries for vertTchange_mult (says there are %f entries instead of %e = %d * %d (Vchange_num * wcnz)\n", 
			nset, base, Vchange_max_num, bm->wcnz);
	}

	readkeyprm_darray_checked(infile, no_checking, vertSchange_mult, &vertSchange_multi, &counter, verifcounter);
	nset = counter / bm->wcnz;
	base = floor(nset);
	diff = fabs(base - nset);
	if(diff > 0){
		quit("Incomplete set of entries for vertSchange_mult (says there are %f entries instead of %d = %d * %d (Vchange_num * wcnz)\n", 
			nset, Vchange_max_num * bm->wcnz, Vchange_max_num, bm->wcnz);
	}

/* Tolerances and boundaries */
	RelTol = readValue(bm->ecotest, 1, infile, no_checking, "RelTol");
	Flux_tol = readValue(bm->ecotest, 1, infile, no_checking, "Flux_tol");
	bm->min_pool = readValue(bm->ecotest, 1, infile, no_checking, "min_pool");
	bm->min_dens = readValue(bm->ecotest, 1, infile, no_checking, "min_dens");

	/** Microfauna and primary producers *****************************************************************************/

/* Primary producer growth */
	mum_PL_T15 = readValue(bm->ecotest, 1, infile, no_checking, "mum_PL_T15")/numsec;
	mum_PS_T15 = readValue(bm->ecotest, 1, infile, no_checking, "mum_PS_T15")/numsec;
	mum_DF_T15 = readValue(bm->ecotest, 1, infile, no_checking, "mum_DF_T15")/numsec;
	mum_MA_T15 = readValue(bm->ecotest, 1, infile, no_checking, "mum_MA_T15")/numsec;
	mum_SG_T15 = readValue(bm->ecotest, 1, infile, no_checking, "mum_SG_T15")/numsec;	
	mum_MB_T15 = readValue(bm->ecotest, 1, infile, no_checking, "mum_MB_T15")/numsec;

	MB_wc = readValue(bm->ecotest, 1, infile, no_checking, "MB_wc");
	
/* Primary producer light requirements */
	KI_PL_T15 = readValue(bm->ecotest, 1, infile, no_checking, "KI_PL_T15");
	KI_PS_T15 = readValue(bm->ecotest, 1, infile, no_checking, "KI_PS_T15");
	KI_DF_T15 = readValue(bm->ecotest, 1, infile, no_checking, "KI_DF_T15");
	KI_MA_T15 = readValue(bm->ecotest, 1, infile, no_checking, "KI_MA_T15");
	KI_SG_T15 = readValue(bm->ecotest, 1, infile, no_checking, "KI_SG_T15");
	KI_MB_T15 = readValue(bm->ecotest, 1, infile, no_checking, "KI_MB_T15");
	
	bm->eddy_scale = readValue(bm->ecotest, 1, infile, no_checking, "eddy_scale");
/* Primary producer nutrient requirements */
	KN_PL = readValue(bm->ecotest, 1, infile, no_checking, "KN_PL");
	KN_PS = readValue(bm->ecotest, 1, infile, no_checking, "KN_PS");
	KN_DF = readValue(bm->ecotest, 1, infile, no_checking, "KN_DF");
	KN_MA = readValue(bm->ecotest, 1, infile, no_checking, "KN_MA");
	KN_SG = readValue(bm->ecotest, 1, infile, no_checking, "KN_SG");
	KN_MB = readValue(bm->ecotest, 1, infile, no_checking, "KN_MB");
	
	KS_PL = readValue(bm->ecotest, 1, infile, no_checking, "KS_PL");
	KS_PS = readValue(bm->ecotest, 1, infile, no_checking, "KS_PS");
	KS_DF = readValue(bm->ecotest, 1, infile, no_checking, "KS_DF");
	KS_MB = readValue(bm->ecotest, 1, infile, no_checking, "KS_MB");

	KF_PL = readValue(bm->ecotest, 1, infile, no_checking, "KF_PL");
	KF_PS = readValue(bm->ecotest, 1, infile, no_checking, "KF_PS");
	KF_DF = readValue(bm->ecotest, 1, infile, no_checking, "KF_DF");
	KF_MB = readValue(bm->ecotest, 1, infile, no_checking, "KF_MB");

	printf("**");

/* Bacterial nutrient requirements */
	KN_BB = readValue(bm->ecotest, 1, infile, no_checking, "KN_BB");
	
/* Bacterial population parameters (how much bacterial biomass detritus can support) */
	XPB_DL = readValue(bm->ecotest, 1, infile, no_checking, "XPB_DL");
	XBB_DL = readValue(bm->ecotest, 1, infile, no_checking, "XBB_DL");
	
	XPB_DR = readValue(bm->ecotest, 1, infile, no_checking, "XPB_DR");
	XBB_DR = readValue(bm->ecotest, 1, infile, no_checking, "XBB_DR");
	
	k_PB = readValue(bm->ecotest, 1, infile, no_checking, "k_PB");
	k_BB = readValue(bm->ecotest, 1, infile, no_checking, "k_BB");

	BBthresh = readValue(bm->ecotest, 1, infile, no_checking, "BBthresh");
	BBdamp = readValue(bm->ecotest, 1, infile, no_checking, "BBdamp");
	
	/** Habitat **********************************************************************************************/

/* Space restrictions for sedentary (epibenthic) groups and deposit feeders */
	MAmax = readValue(bm->ecotest, 1, infile, no_checking, "MAmax");
	SGmax = readValue(bm->ecotest, 1, infile, no_checking, "SGmax");
	MBmax = readValue(bm->ecotest, 1, infile, no_checking, "MBmax");

	BGmax = readValue(bm->ecotest, 1, infile, no_checking, "BGmax");
	BDmax = readValue(bm->ecotest, 1, infile, no_checking, "BDmax");
	BOmax = readValue(bm->ecotest, 1, infile, no_checking, "BOmax");

	BFSmax = readValue(bm->ecotest, 1, infile, no_checking, "BFSmax");
	BFFmax = readValue(bm->ecotest, 1, infile, no_checking, "BFFmax");
	BFDmax = readValue(bm->ecotest, 1, infile, no_checking, "BFDmax");
	
	BFS_low = readValue(bm->ecotest, 1, infile, no_checking, "BFS_low");
	BFS_sat = readValue(bm->ecotest, 1, infile, no_checking, "BFS_sat");
	BFSthresh = readValue(bm->ecotest, 1, infile, no_checking, "BFSthresh");

	BFD_low = readValue(bm->ecotest, 1, infile, no_checking, "BFD_low");
	BFD_sat = readValue(bm->ecotest, 1, infile, no_checking, "BFD_sat");
	BFDthresh = readValue(bm->ecotest, 1, infile, no_checking, "BFDthresh");

	BFF_low = readValue(bm->ecotest, 1, infile, no_checking, "BFF_low");
	BFF_sat = readValue(bm->ecotest, 1, infile, no_checking, "BFF_sat");
	BFFthresh = readValue(bm->ecotest, 1, infile, no_checking, "BFFthresh");

/* Vertebrate habitat dependency parameters */
	counter = bm->K_num_cover_types;
	readkeyprm_darray_checked(infile, binary_check, habitat_BFS, &habitat_BFSi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, habitat_BFF, &habitat_BFFi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, habitat_BFD, &habitat_BFDi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, habitat_BG, &habitat_BGi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, habitat_BMS, &habitat_BMSi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, habitat_BML, &habitat_BMLi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, habitat_BMD, &habitat_BMDi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, habitat_ZL, &habitat_ZLi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, habitat_ZG, &habitat_ZGi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, habitat_BC, &habitat_BCi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, habitat_BD, &habitat_BDi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, habitat_MA, &habitat_MAi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, habitat_SG, &habitat_SGi, &counter, bm->K_num_cover_types);

	readkeyprm_darray_checked(infile, binary_check, juv_habitat_CEP, &juv_habitat_CEPi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, juv_habitat_PWN, &juv_habitat_PWNi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, juv_habitat_FPS, &juv_habitat_FPSi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, juv_habitat_FPL, &juv_habitat_FPLi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, juv_habitat_FPO, &juv_habitat_FPOi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, juv_habitat_FVS, &juv_habitat_FVSi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, juv_habitat_FVD, &juv_habitat_FVDi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, juv_habitat_FVV, &juv_habitat_FVVi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, juv_habitat_FVT, &juv_habitat_FVTi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, juv_habitat_FVO, &juv_habitat_FVOi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, juv_habitat_FVB, &juv_habitat_FVBi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, juv_habitat_FMM, &juv_habitat_FMMi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, juv_habitat_FMN, &juv_habitat_FMNi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, juv_habitat_FBP, &juv_habitat_FBPi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, juv_habitat_FDS, &juv_habitat_FDSi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, juv_habitat_FDD, &juv_habitat_FDDi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, juv_habitat_FDB, &juv_habitat_FDBi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, juv_habitat_FDC, &juv_habitat_FDCi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, juv_habitat_FDO, &juv_habitat_FDOi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, juv_habitat_FDE, &juv_habitat_FDEi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, juv_habitat_FDF, &juv_habitat_FDFi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, juv_habitat_FDP, &juv_habitat_FDPi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, juv_habitat_FDM, &juv_habitat_FDMi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, juv_habitat_SHD, &juv_habitat_SHDi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, juv_habitat_SHC, &juv_habitat_SHCi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, juv_habitat_SHP, &juv_habitat_SHPi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, juv_habitat_SHB, &juv_habitat_SHBi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, juv_habitat_SHR, &juv_habitat_SHRi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, juv_habitat_SSK, &juv_habitat_SSKi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, juv_habitat_SB, &juv_habitat_SBi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, juv_habitat_SP, &juv_habitat_SPi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, juv_habitat_REP, &juv_habitat_REPi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, juv_habitat_PIN, &juv_habitat_PINi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, juv_habitat_WDG, &juv_habitat_WDGi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, juv_habitat_WHB, &juv_habitat_WHBi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, juv_habitat_WHT, &juv_habitat_WHTi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, juv_habitat_WHS, &juv_habitat_WHSi, &counter, bm->K_num_cover_types);

	printf("**");

	readkeyprm_darray_checked(infile, binary_check, ad_habitat_CEP, &ad_habitat_CEPi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, ad_habitat_PWN, &ad_habitat_PWNi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, ad_habitat_FPS, &ad_habitat_FPSi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, ad_habitat_FPL, &ad_habitat_FPLi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, ad_habitat_FPO, &ad_habitat_FPOi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, ad_habitat_FVS, &ad_habitat_FVSi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, ad_habitat_FVD, &ad_habitat_FVDi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, ad_habitat_FVV, &ad_habitat_FVVi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, ad_habitat_FVT, &ad_habitat_FVTi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, ad_habitat_FVO, &ad_habitat_FVOi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, ad_habitat_FVB, &ad_habitat_FVBi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, ad_habitat_FMM, &ad_habitat_FMMi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, ad_habitat_FMN, &ad_habitat_FMNi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, ad_habitat_FBP, &ad_habitat_FBPi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, ad_habitat_FDS, &ad_habitat_FDSi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, ad_habitat_FDD, &ad_habitat_FDDi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, ad_habitat_FDB, &ad_habitat_FDBi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, ad_habitat_FDC, &ad_habitat_FDCi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, ad_habitat_FDO, &ad_habitat_FDOi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, ad_habitat_FDE, &ad_habitat_FDEi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, ad_habitat_FDF, &ad_habitat_FDFi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, ad_habitat_FDP, &ad_habitat_FDPi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, ad_habitat_FDM, &ad_habitat_FDMi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, ad_habitat_SHD, &ad_habitat_SHDi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, ad_habitat_SHC, &ad_habitat_SHCi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, ad_habitat_SHP, &ad_habitat_SHPi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, ad_habitat_SHB, &ad_habitat_SHBi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, ad_habitat_SHR, &ad_habitat_SHRi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, ad_habitat_SSK, &ad_habitat_SSKi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, ad_habitat_SB, &ad_habitat_SBi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, ad_habitat_SP, &ad_habitat_SPi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, ad_habitat_REP, &ad_habitat_REPi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, ad_habitat_PIN, &ad_habitat_PINi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, ad_habitat_WDG, &ad_habitat_WDGi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, ad_habitat_WHB, &ad_habitat_WHBi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, ad_habitat_WHT, &ad_habitat_WHTi, &counter, bm->K_num_cover_types);
	readkeyprm_darray_checked(infile, binary_check, ad_habitat_WHS, &ad_habitat_WHSi, &counter, bm->K_num_cover_types);

	bm->SP_prms[FPL_id][Kcov_juv_id] = readValue(bm->ecotest, 1, infile, no_checking, "Kcov_juv_FPL");
	bm->SP_prms[FPS_id][Kcov_juv_id] = readValue(bm->ecotest, 1, infile, no_checking, "Kcov_juv_FPS");
	bm->SP_prms[FPO_id][Kcov_juv_id] = readValue(bm->ecotest, 1, infile, no_checking, "Kcov_juv_FPO");
	bm->SP_prms[FVS_id][Kcov_juv_id] = readValue(bm->ecotest, 1, infile, no_checking, "Kcov_juv_FVS");
	bm->SP_prms[FVD_id][Kcov_juv_id] = readValue(bm->ecotest, 1, infile, no_checking, "Kcov_juv_FVD");
	bm->SP_prms[FVV_id][Kcov_juv_id] = readValue(bm->ecotest, 1, infile, no_checking, "Kcov_juv_FVV");
	bm->SP_prms[FVT_id][Kcov_juv_id] = readValue(bm->ecotest, 1, infile, no_checking, "Kcov_juv_FVT");
	bm->SP_prms[FVO_id][Kcov_juv_id] = readValue(bm->ecotest, 1, infile, no_checking, "Kcov_juv_FVO");
	bm->SP_prms[FVB_id][Kcov_juv_id] = readValue(bm->ecotest, 1, infile, no_checking, "Kcov_juv_FVB");
	bm->SP_prms[FMM_id][Kcov_juv_id] = readValue(bm->ecotest, 1, infile, no_checking, "Kcov_juv_FMM");
	bm->SP_prms[FMN_id][Kcov_juv_id] = readValue(bm->ecotest, 1, infile, no_checking, "Kcov_juv_FMN");
	bm->SP_prms[FBP_id][Kcov_juv_id] = readValue(bm->ecotest, 1, infile, no_checking, "Kcov_juv_FBP");
	bm->SP_prms[FDS_id][Kcov_juv_id] = readValue(bm->ecotest, 1, infile, no_checking, "Kcov_juv_FDS");
	bm->SP_prms[FDD_id][Kcov_juv_id] = readValue(bm->ecotest, 1, infile, no_checking, "Kcov_juv_FDD");
	bm->SP_prms[FDC_id][Kcov_juv_id] = readValue(bm->ecotest, 1, infile, no_checking, "Kcov_juv_FDC");
	bm->SP_prms[FDB_id][Kcov_juv_id] = readValue(bm->ecotest, 1, infile, no_checking, "Kcov_juv_FDB");
	bm->SP_prms[FDO_id][Kcov_juv_id] = readValue(bm->ecotest, 1, infile, no_checking, "Kcov_juv_FDO");
	bm->SP_prms[FDE_id][Kcov_juv_id] = readValue(bm->ecotest, 1, infile, no_checking, "Kcov_juv_FDE");
	bm->SP_prms[FDF_id][Kcov_juv_id] = readValue(bm->ecotest, 1, infile, no_checking, "Kcov_juv_FDF");
	bm->SP_prms[FDP_id][Kcov_juv_id] = readValue(bm->ecotest, 1, infile, no_checking, "Kcov_juv_FDP");
	bm->SP_prms[FDM_id][Kcov_juv_id] = readValue(bm->ecotest, 1, infile, no_checking, "Kcov_juv_FDM");
	bm->SP_prms[SHD_id][Kcov_juv_id] = readValue(bm->ecotest, 1, infile, no_checking, "Kcov_juv_SHD");
	bm->SP_prms[SHC_id][Kcov_juv_id] = readValue(bm->ecotest, 1, infile, no_checking, "Kcov_juv_SHC");
	bm->SP_prms[SHB_id][Kcov_juv_id] = readValue(bm->ecotest, 1, infile, no_checking, "Kcov_juv_SHB");
	bm->SP_prms[SHP_id][Kcov_juv_id] = readValue(bm->ecotest, 1, infile, no_checking, "Kcov_juv_SHP");
	bm->SP_prms[SHR_id][Kcov_juv_id] = readValue(bm->ecotest, 1, infile, no_checking, "Kcov_juv_SHR");
	bm->SP_prms[SSK_id][Kcov_juv_id] = readValue(bm->ecotest, 1, infile, no_checking, "Kcov_juv_SSK");
	bm->SP_prms[SB_id][Kcov_juv_id] = readValue(bm->ecotest, 1, infile, no_checking, "Kcov_juv_SB");
	bm->SP_prms[SP_id][Kcov_juv_id] = readValue(bm->ecotest, 1, infile, no_checking, "Kcov_juv_SP");
	bm->SP_prms[REP_id][Kcov_juv_id] = readValue(bm->ecotest, 1, infile, no_checking, "Kcov_juv_REP");
	bm->SP_prms[PIN_id][Kcov_juv_id] = readValue(bm->ecotest, 1, infile, no_checking, "Kcov_juv_PIN");
	bm->SP_prms[WDG_id][Kcov_juv_id] = readValue(bm->ecotest, 1, infile, no_checking, "Kcov_juv_WDG");
	bm->SP_prms[WHB_id][Kcov_juv_id] = readValue(bm->ecotest, 1, infile, no_checking, "Kcov_juv_WHB");
	bm->SP_prms[WHT_id][Kcov_juv_id] = readValue(bm->ecotest, 1, infile, no_checking, "Kcov_juv_WHT");
	bm->SP_prms[WHS_id][Kcov_juv_id] = readValue(bm->ecotest, 1, infile, no_checking, "Kcov_juv_WHS");
	
	bm->SP_prms[FPL_id][Bcov_juv_id] = readValue(bm->ecotest, 1, infile, no_checking, "Bcov_juv_FPL");
	bm->SP_prms[FPS_id][Bcov_juv_id] = readValue(bm->ecotest, 1, infile, no_checking, "Bcov_juv_FPS");
	bm->SP_prms[FPO_id][Bcov_juv_id] = readValue(bm->ecotest, 1, infile, no_checking, "Bcov_juv_FPO");
	bm->SP_prms[FVS_id][Bcov_juv_id] = readValue(bm->ecotest, 1, infile, no_checking, "Bcov_juv_FVS");
	bm->SP_prms[FVD_id][Bcov_juv_id] = readValue(bm->ecotest, 1, infile, no_checking, "Bcov_juv_FVD");
	bm->SP_prms[FVV_id][Bcov_juv_id] = readValue(bm->ecotest, 1, infile, no_checking, "Bcov_juv_FVV");
	bm->SP_prms[FVT_id][Bcov_juv_id] = readValue(bm->ecotest, 1, infile, no_checking, "Bcov_juv_FVT");
	bm->SP_prms[FVO_id][Bcov_juv_id] = readValue(bm->ecotest, 1, infile, no_checking, "Bcov_juv_FVO");
	bm->SP_prms[FVB_id][Bcov_juv_id] = readValue(bm->ecotest, 1, infile, no_checking, "Bcov_juv_FVB");
	bm->SP_prms[FMM_id][Bcov_juv_id] = readValue(bm->ecotest, 1, infile, no_checking, "Bcov_juv_FMM");
	bm->SP_prms[FMN_id][Bcov_juv_id] = readValue(bm->ecotest, 1, infile, no_checking, "Bcov_juv_FMN");
	bm->SP_prms[FBP_id][Bcov_juv_id] = readValue(bm->ecotest, 1, infile, no_checking, "Bcov_juv_FBP");
	bm->SP_prms[FDS_id][Bcov_juv_id] = readValue(bm->ecotest, 1, infile, no_checking, "Bcov_juv_FDS");
	bm->SP_prms[FDD_id][Bcov_juv_id] = readValue(bm->ecotest, 1, infile, no_checking, "Bcov_juv_FDD");
	bm->SP_prms[FDC_id][Bcov_juv_id] = readValue(bm->ecotest, 1, infile, no_checking, "Bcov_juv_FDC");
	bm->SP_prms[FDB_id][Bcov_juv_id] = readValue(bm->ecotest, 1, infile, no_checking, "Bcov_juv_FDB");
	bm->SP_prms[FDO_id][Bcov_juv_id] = readValue(bm->ecotest, 1, infile, no_checking, "Bcov_juv_FDO");
	bm->SP_prms[FDE_id][Bcov_juv_id] = readValue(bm->ecotest, 1, infile, no_checking, "Bcov_juv_FDE");
	bm->SP_prms[FDF_id][Bcov_juv_id] = readValue(bm->ecotest, 1, infile, no_checking, "Bcov_juv_FDF");
	bm->SP_prms[FDP_id][Bcov_juv_id] = readValue(bm->ecotest, 1, infile, no_checking, "Bcov_juv_FDP");
	bm->SP_prms[FDM_id][Bcov_juv_id] = readValue(bm->ecotest, 1, infile, no_checking, "Bcov_juv_FDM");
	bm->SP_prms[SHD_id][Bcov_juv_id] = readValue(bm->ecotest, 1, infile, no_checking, "Bcov_juv_SHD");
	bm->SP_prms[SHC_id][Bcov_juv_id] = readValue(bm->ecotest, 1, infile, no_checking, "Bcov_juv_SHC");
	bm->SP_prms[SHB_id][Bcov_juv_id] = readValue(bm->ecotest, 1, infile, no_checking, "Bcov_juv_SHB");
	bm->SP_prms[SHP_id][Bcov_juv_id] = readValue(bm->ecotest, 1, infile, no_checking, "Bcov_juv_SHP");
	bm->SP_prms[SHR_id][Bcov_juv_id] = readValue(bm->ecotest, 1, infile, no_checking, "Bcov_juv_SHR");
	bm->SP_prms[SSK_id][Bcov_juv_id] = readValue(bm->ecotest, 1, infile, no_checking, "Bcov_juv_SSK");
	bm->SP_prms[SB_id][Bcov_juv_id] = readValue(bm->ecotest, 1, infile, no_checking, "Bcov_juv_SB");
	bm->SP_prms[SP_id][Bcov_juv_id] = readValue(bm->ecotest, 1, infile, no_checking, "Bcov_juv_SP");
	bm->SP_prms[REP_id][Bcov_juv_id] = readValue(bm->ecotest, 1, infile, no_checking, "Bcov_juv_REP");
	bm->SP_prms[PIN_id][Bcov_juv_id] = readValue(bm->ecotest, 1, infile, no_checking, "Bcov_juv_PIN");
	bm->SP_prms[WDG_id][Bcov_juv_id] = readValue(bm->ecotest, 1, infile, no_checking, "Bcov_juv_WDG");
	bm->SP_prms[WHB_id][Bcov_juv_id] = readValue(bm->ecotest, 1, infile, no_checking, "Bcov_juv_WHB");
	bm->SP_prms[WHT_id][Bcov_juv_id] = readValue(bm->ecotest, 1, infile, no_checking, "Bcov_juv_WHT");
	bm->SP_prms[WHS_id][Bcov_juv_id] = readValue(bm->ecotest, 1, infile, no_checking, "Bcov_juv_WHS");
	
	bm->SP_prms[FPL_id][Kcov_ad_id] = readValue(bm->ecotest, 1, infile, no_checking, "Kcov_ad_FPL");
	bm->SP_prms[FPS_id][Kcov_ad_id] = readValue(bm->ecotest, 1, infile, no_checking, "Kcov_ad_FPS");
	bm->SP_prms[FPO_id][Kcov_ad_id] = readValue(bm->ecotest, 1, infile, no_checking, "Kcov_ad_FPO");
	bm->SP_prms[FVS_id][Kcov_ad_id] = readValue(bm->ecotest, 1, infile, no_checking, "Kcov_ad_FVS");
	bm->SP_prms[FVD_id][Kcov_ad_id] = readValue(bm->ecotest, 1, infile, no_checking, "Kcov_ad_FVD");
	bm->SP_prms[FVV_id][Kcov_ad_id] = readValue(bm->ecotest, 1, infile, no_checking, "Kcov_ad_FVV");
	bm->SP_prms[FVT_id][Kcov_ad_id] = readValue(bm->ecotest, 1, infile, no_checking, "Kcov_ad_FVT");
	bm->SP_prms[FVO_id][Kcov_ad_id] = readValue(bm->ecotest, 1, infile, no_checking, "Kcov_ad_FVO");
	bm->SP_prms[FVB_id][Kcov_ad_id] = readValue(bm->ecotest, 1, infile, no_checking, "Kcov_ad_FVB");
	bm->SP_prms[FMM_id][Kcov_ad_id] = readValue(bm->ecotest, 1, infile, no_checking, "Kcov_ad_FMM");
	bm->SP_prms[FMN_id][Kcov_ad_id] = readValue(bm->ecotest, 1, infile, no_checking, "Kcov_ad_FMN");
	bm->SP_prms[FBP_id][Kcov_ad_id] = readValue(bm->ecotest, 1, infile, no_checking, "Kcov_ad_FBP");
	bm->SP_prms[FDS_id][Kcov_ad_id] = readValue(bm->ecotest, 1, infile, no_checking, "Kcov_ad_FDS");
	bm->SP_prms[FDD_id][Kcov_ad_id] = readValue(bm->ecotest, 1, infile, no_checking, "Kcov_ad_FDD");
	bm->SP_prms[FDC_id][Kcov_ad_id] = readValue(bm->ecotest, 1, infile, no_checking, "Kcov_ad_FDC");
	bm->SP_prms[FDB_id][Kcov_ad_id] = readValue(bm->ecotest, 1, infile, no_checking, "Kcov_ad_FDB");
	bm->SP_prms[FDO_id][Kcov_ad_id] = readValue(bm->ecotest, 1, infile, no_checking, "Kcov_ad_FDO");
	bm->SP_prms[FDE_id][Kcov_ad_id] = readValue(bm->ecotest, 1, infile, no_checking, "Kcov_ad_FDE");
	bm->SP_prms[FDF_id][Kcov_ad_id] = readValue(bm->ecotest, 1, infile, no_checking, "Kcov_ad_FDF");
	bm->SP_prms[FDP_id][Kcov_ad_id] = readValue(bm->ecotest, 1, infile, no_checking, "Kcov_ad_FDP");
	bm->SP_prms[FDM_id][Kcov_ad_id] = readValue(bm->ecotest, 1, infile, no_checking, "Kcov_ad_FDM");
	bm->SP_prms[SHD_id][Kcov_ad_id] = readValue(bm->ecotest, 1, infile, no_checking, "Kcov_ad_SHD");
	bm->SP_prms[SHC_id][Kcov_ad_id] = readValue(bm->ecotest, 1, infile, no_checking, "Kcov_ad_SHC");
	bm->SP_prms[SHB_id][Kcov_ad_id] = readValue(bm->ecotest, 1, infile, no_checking, "Kcov_ad_SHB");
	bm->SP_prms[SHP_id][Kcov_ad_id] = readValue(bm->ecotest, 1, infile, no_checking, "Kcov_ad_SHP");
	bm->SP_prms[SHR_id][Kcov_ad_id] = readValue(bm->ecotest, 1, infile, no_checking, "Kcov_ad_SHR");
	bm->SP_prms[SSK_id][Kcov_ad_id] = readValue(bm->ecotest, 1, infile, no_checking, "Kcov_ad_SSK");
	bm->SP_prms[SB_id][Kcov_ad_id] = readValue(bm->ecotest, 1, infile, no_checking, "Kcov_ad_SB");
	bm->SP_prms[SP_id][Kcov_ad_id] = readValue(bm->ecotest, 1, infile, no_checking, "Kcov_ad_SP");
	bm->SP_prms[REP_id][Kcov_ad_id] = readValue(bm->ecotest, 1, infile, no_checking, "Kcov_ad_REP");
	bm->SP_prms[PIN_id][Kcov_ad_id] = readValue(bm->ecotest, 1, infile, no_checking, "Kcov_ad_PIN");
	bm->SP_prms[WDG_id][Kcov_ad_id] = readValue(bm->ecotest, 1, infile, no_checking, "Kcov_ad_WDG");
	bm->SP_prms[WHB_id][Kcov_ad_id] = readValue(bm->ecotest, 1, infile, no_checking, "Kcov_ad_WHB");
	bm->SP_prms[WHT_id][Kcov_ad_id] = readValue(bm->ecotest, 1, infile, no_checking, "Kcov_ad_WHT");
	bm->SP_prms[WHS_id][Kcov_ad_id] = readValue(bm->ecotest, 1, infile, no_checking, "Kcov_ad_WHS");
	
	bm->SP_prms[FPL_id][Bcov_ad_id] = readValue(bm->ecotest, 1, infile, no_checking, "Bcov_ad_FPL");
	bm->SP_prms[FPS_id][Bcov_ad_id] = readValue(bm->ecotest, 1, infile, no_checking, "Bcov_ad_FPS");
	bm->SP_prms[FPO_id][Bcov_ad_id] = readValue(bm->ecotest, 1, infile, no_checking, "Bcov_ad_FPO");
	bm->SP_prms[FVS_id][Bcov_ad_id] = readValue(bm->ecotest, 1, infile, no_checking, "Bcov_ad_FVS");
	bm->SP_prms[FVD_id][Bcov_ad_id] = readValue(bm->ecotest, 1, infile, no_checking, "Bcov_ad_FVD");
	bm->SP_prms[FVV_id][Bcov_ad_id] = readValue(bm->ecotest, 1, infile, no_checking, "Bcov_ad_FVV");
	bm->SP_prms[FVT_id][Bcov_ad_id] = readValue(bm->ecotest, 1, infile, no_checking, "Bcov_ad_FVT");
	bm->SP_prms[FVO_id][Bcov_ad_id] = readValue(bm->ecotest, 1, infile, no_checking, "Bcov_ad_FVO");
	bm->SP_prms[FVB_id][Bcov_ad_id] = readValue(bm->ecotest, 1, infile, no_checking, "Bcov_ad_FVB");
	bm->SP_prms[FMM_id][Bcov_ad_id] = readValue(bm->ecotest, 1, infile, no_checking, "Bcov_ad_FMM");
	bm->SP_prms[FMN_id][Bcov_ad_id] = readValue(bm->ecotest, 1, infile, no_checking, "Bcov_ad_FMN");
	bm->SP_prms[FBP_id][Bcov_ad_id] = readValue(bm->ecotest, 1, infile, no_checking, "Bcov_ad_FBP");
	bm->SP_prms[FDS_id][Bcov_ad_id] = readValue(bm->ecotest, 1, infile, no_checking, "Bcov_ad_FDS");
	bm->SP_prms[FDD_id][Bcov_ad_id] = readValue(bm->ecotest, 1, infile, no_checking, "Bcov_ad_FDD");
	bm->SP_prms[FDC_id][Bcov_ad_id] = readValue(bm->ecotest, 1, infile, no_checking, "Bcov_ad_FDC");
	bm->SP_prms[FDB_id][Bcov_ad_id] = readValue(bm->ecotest, 1, infile, no_checking, "Bcov_ad_FDB");
	bm->SP_prms[FDO_id][Bcov_ad_id] = readValue(bm->ecotest, 1, infile, no_checking, "Bcov_ad_FDO");
	bm->SP_prms[FDE_id][Bcov_ad_id] = readValue(bm->ecotest, 1, infile, no_checking, "Bcov_ad_FDE");
	bm->SP_prms[FDF_id][Bcov_ad_id] = readValue(bm->ecotest, 1, infile, no_checking, "Bcov_ad_FDF");
	bm->SP_prms[FDP_id][Bcov_ad_id] = readValue(bm->ecotest, 1, infile, no_checking, "Bcov_ad_FDP");
	bm->SP_prms[FDM_id][Bcov_ad_id] = readValue(bm->ecotest, 1, infile, no_checking, "Bcov_ad_FDM");
	bm->SP_prms[SHD_id][Bcov_ad_id] = readValue(bm->ecotest, 1, infile, no_checking, "Bcov_ad_SHD");
	bm->SP_prms[SHC_id][Bcov_ad_id] = readValue(bm->ecotest, 1, infile, no_checking, "Bcov_ad_SHC");
	bm->SP_prms[SHB_id][Bcov_ad_id] = readValue(bm->ecotest, 1, infile, no_checking, "Bcov_ad_SHB");
	bm->SP_prms[SHP_id][Bcov_ad_id] = readValue(bm->ecotest, 1, infile, no_checking, "Bcov_ad_SHP");
	bm->SP_prms[SHR_id][Bcov_ad_id] = readValue(bm->ecotest, 1, infile, no_checking, "Bcov_ad_SHR");
	bm->SP_prms[SSK_id][Bcov_ad_id] = readValue(bm->ecotest, 1, infile, no_checking, "Bcov_ad_SSK");
	bm->SP_prms[SB_id][Bcov_ad_id] = readValue(bm->ecotest, 1, infile, no_checking, "Bcov_ad_SB");
	bm->SP_prms[SP_id][Bcov_ad_id] = readValue(bm->ecotest, 1, infile, no_checking, "Bcov_ad_SP");
	bm->SP_prms[REP_id][Bcov_ad_id] = readValue(bm->ecotest, 1, infile, no_checking, "Bcov_ad_REP");
	bm->SP_prms[PIN_id][Bcov_ad_id] = readValue(bm->ecotest, 1, infile, no_checking, "Bcov_ad_PIN");
	bm->SP_prms[WDG_id][Bcov_ad_id] = readValue(bm->ecotest, 1, infile, no_checking, "Bcov_ad_WDG");
	bm->SP_prms[WHB_id][Bcov_ad_id] = readValue(bm->ecotest, 1, infile, no_checking, "Bcov_ad_WHB");
	bm->SP_prms[WHT_id][Bcov_ad_id] = readValue(bm->ecotest, 1, infile, no_checking, "Bcov_ad_WHT");
	bm->SP_prms[WHS_id][Bcov_ad_id] = readValue(bm->ecotest, 1, infile, no_checking, "Bcov_ad_WHS");
	
/* Benthic depth stratification markers. Multipled by -1 as depths must be
	negative and program reads in positives */
	Bmindepth = -1.0 * readValue(bm->ecotest, 1, infile, no_checking, "Bmindepth");
	Bmaxdepth = -1.0 * readValue(bm->ecotest, 1, infile, no_checking, "Bmaxdepth");

/* Habitat degradation effects */
	REEFchange_max_num = (int) readValue(bm->ecotest, 1, infile, no_checking, "REEFchange_max_num");
	FLATchange_max_num = (int) readValue(bm->ecotest, 1, infile, no_checking, "FLATchange_max_num");
	SOFTchange_max_num = (int) readValue(bm->ecotest, 1, infile, no_checking, "SOFTchange_max_num");
	
	counter = REEFchange_max_num;
	readkeyprm_darray_checked(infile, no_checking, REEFchange_start, &REEFchange_starti, &counter, REEFchange_max_num);
	readkeyprm_darray_checked(infile, no_checking, REEFchange_period, &REEFchange_periodi, &counter, REEFchange_max_num);
	readkeyprm_darray_checked(infile, no_checking, REEFchange_mult, &REEFchange_multi, &counter, REEFchange_max_num);

	counter = FLATchange_max_num;
	readkeyprm_darray_checked(infile, no_checking, FLATchange_start, &FLATchange_starti, &counter, FLATchange_max_num);
	readkeyprm_darray_checked(infile, no_checking, FLATchange_period, &FLATchange_periodi, &counter, FLATchange_max_num);
	readkeyprm_darray_checked(infile, no_checking, FLATchange_mult, &FLATchange_multi, &counter, FLATchange_max_num);

	counter = SOFTchange_max_num;
	readkeyprm_darray_checked(infile, no_checking, SOFTchange_start, &SOFTchange_starti, &counter, SOFTchange_max_num);
	readkeyprm_darray_checked(infile, no_checking, SOFTchange_period, &SOFTchange_periodi, &counter, SOFTchange_max_num);
	readkeyprm_darray_checked(infile, no_checking, SOFTchange_mult, &SOFTchange_multi, &counter, SOFTchange_max_num);
	
	readkeyprm_darray_checked(infile, binary_check, Box_degraded, &Box_degradedi, &numbox, bm->nbox);

	/** Movement **********************************************************************************************/

/* Vertebrate movement - these can represent the total prescribed movement
	or the contribution due to spawning migration pressure */
	roc_wgt = readValue(bm->ecotest, 1, infile, no_checking, "roc_wgt");
	k_roc_food = readValue(bm->ecotest, 1, infile, no_checking, "k_roc_food");
	readkeyprm_darray_checked(infile, probability_check, FFPS_S1, &FFPS_S1i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFPS_S2, &FFPS_S2i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFPS_S3, &FFPS_S3i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFPS_S4, &FFPS_S4i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFPL_S1, &FFPL_S1i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFPL_S2, &FFPL_S2i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFPL_S3, &FFPL_S3i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFPL_S4, &FFPL_S4i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFPO_S1, &FFPO_S1i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFPO_S2, &FFPO_S2i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFPO_S3, &FFPO_S3i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFPO_S4, &FFPO_S4i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFVD_S1, &FFVD_S1i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFVD_S2, &FFVD_S2i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFVD_S3, &FFVD_S3i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFVD_S4, &FFVD_S4i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFVV_S1, &FFVV_S1i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFVV_S2, &FFVV_S2i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFVV_S3, &FFVV_S3i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFVV_S4, &FFVV_S4i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFVS_S1, &FFVS_S1i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFVS_S2, &FFVS_S2i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFVS_S3, &FFVS_S3i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFVS_S4, &FFVS_S4i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFVT_S1, &FFVT_S1i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFVT_S2, &FFVT_S2i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFVT_S3, &FFVT_S3i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFVT_S4, &FFVT_S4i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFVO_S1, &FFVO_S1i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFVO_S2, &FFVO_S2i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFVO_S3, &FFVO_S3i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFVO_S4, &FFVO_S4i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFVB_S1, &FFVB_S1i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFVB_S2, &FFVB_S2i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFVB_S3, &FFVB_S3i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFVB_S4, &FFVB_S4i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFMM_S1, &FFMM_S1i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFMM_S2, &FFMM_S2i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFMM_S3, &FFMM_S3i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFMM_S4, &FFMM_S4i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFMN_S1, &FFMN_S1i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFMN_S2, &FFMN_S2i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFMN_S3, &FFMN_S3i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFMN_S4, &FFMN_S4i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFBP_S1, &FFBP_S1i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFBP_S2, &FFBP_S2i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFBP_S3, &FFBP_S3i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFBP_S4, &FFBP_S4i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFDD_S1, &FFDD_S1i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFDD_S2, &FFDD_S2i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFDD_S3, &FFDD_S3i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFDD_S4, &FFDD_S4i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFDS_S1, &FFDS_S1i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFDS_S2, &FFDS_S2i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFDS_S3, &FFDS_S3i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFDS_S4, &FFDS_S4i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFDB_S1, &FFDB_S1i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFDB_S2, &FFDB_S2i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFDB_S3, &FFDB_S3i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFDB_S4, &FFDB_S4i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFDC_S1, &FFDC_S1i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFDC_S2, &FFDC_S2i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFDC_S3, &FFDC_S3i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFDC_S4, &FFDC_S4i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFDO_S1, &FFDO_S1i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFDO_S2, &FFDO_S2i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFDO_S3, &FFDO_S3i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFDO_S4, &FFDO_S4i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFDE_S1, &FFDE_S1i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFDE_S2, &FFDE_S2i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFDE_S3, &FFDE_S3i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFDE_S4, &FFDE_S4i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFDF_S1, &FFDF_S1i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFDF_S2, &FFDF_S2i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFDF_S3, &FFDF_S3i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFDF_S4, &FFDF_S4i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFDP_S1, &FFDP_S1i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFDP_S2, &FFDP_S2i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFDP_S3, &FFDP_S3i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFDP_S4, &FFDP_S4i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFDM_S1, &FFDM_S1i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFDM_S2, &FFDM_S2i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFDM_S3, &FFDM_S3i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFDM_S4, &FFDM_S4i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FSHD_S1, &FSHD_S1i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FSHD_S2, &FSHD_S2i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FSHD_S3, &FSHD_S3i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FSHD_S4, &FSHD_S4i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FSHC_S1, &FSHC_S1i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FSHC_S2, &FSHC_S2i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FSHC_S3, &FSHC_S3i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FSHC_S4, &FSHC_S4i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FSHP_S1, &FSHP_S1i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FSHP_S2, &FSHP_S2i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FSHP_S3, &FSHP_S3i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FSHP_S4, &FSHP_S4i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FSHB_S1, &FSHB_S1i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FSHB_S2, &FSHB_S2i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FSHB_S3, &FSHB_S3i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FSHB_S4, &FSHB_S4i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FSHR_S1, &FSHR_S1i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FSHR_S2, &FSHR_S2i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FSHR_S3, &FSHR_S3i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FSHR_S4, &FSHR_S4i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FSSK_S1, &FSSK_S1i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FSSK_S2, &FSSK_S2i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FSSK_S3, &FSSK_S3i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FSSK_S4, &FSSK_S4i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FSB_S1, &FSB_S1i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FSB_S2, &FSB_S2i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FSB_S3, &FSB_S3i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FSB_S4, &FSB_S4i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FSP_S1, &FSP_S1i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FSP_S2, &FSP_S2i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FSP_S3, &FSP_S3i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FSP_S4, &FSP_S4i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FREP_S1, &FREP_S1i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FREP_S2, &FREP_S2i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FREP_S3, &FREP_S3i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FREP_S4, &FREP_S4i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FPIN_S1, &FPIN_S1i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FPIN_S2, &FPIN_S2i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FPIN_S3, &FPIN_S3i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FPIN_S4, &FPIN_S4i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FWDG_S1, &FWDG_S1i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FWDG_S2, &FWDG_S2i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FWDG_S3, &FWDG_S3i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FWDG_S4, &FWDG_S4i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FWHB_S1, &FWHB_S1i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FWHB_S2, &FWHB_S2i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FWHB_S3, &FWHB_S3i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FWHB_S4, &FWHB_S4i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FWHT_S1, &FWHT_S1i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FWHT_S2, &FWHT_S2i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FWHT_S3, &FWHT_S3i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FWHT_S4, &FWHT_S4i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FWHS_S1, &FWHS_S1i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FWHS_S2, &FWHS_S2i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FWHS_S3, &FWHS_S3i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FWHS_S4, &FWHS_S4i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FCEP_S1, &FCEP_S1i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FCEP_S2, &FCEP_S2i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FCEP_S3, &FCEP_S3i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FCEP_S4, &FCEP_S4i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FPWN_S1, &FPWN_S1i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FPWN_S2, &FPWN_S2i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FPWN_S3, &FPWN_S3i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FPWN_S4, &FPWN_S4i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FBML_S1, &FBML_S1i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FBML_S2, &FBML_S2i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FBML_S3, &FBML_S3i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FBML_S4, &FBML_S4i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FZL_S1, &FZL_S1i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FZL_S2, &FZL_S2i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FZL_S3, &FZL_S3i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FZL_S4, &FZL_S4i, &numbox, bm->nbox);

	readkeyprm_darray_checked(infile, probability_check, FFPS_S1juv, &FFPS_S1juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFPS_S2juv, &FFPS_S2juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFPS_S3juv, &FFPS_S3juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFPS_S4juv, &FFPS_S4juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFPL_S1juv, &FFPL_S1juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFPL_S2juv, &FFPL_S2juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFPL_S3juv, &FFPL_S3juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFPL_S4juv, &FFPL_S4juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFPO_S1juv, &FFPO_S1juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFPO_S2juv, &FFPO_S2juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFPO_S3juv, &FFPO_S3juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFPO_S4juv, &FFPO_S4juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFVD_S1juv, &FFVD_S1juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFVD_S2juv, &FFVD_S2juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFVD_S3juv, &FFVD_S3juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFVD_S4juv, &FFVD_S4juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFVV_S1juv, &FFVV_S1juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFVV_S2juv, &FFVV_S2juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFVV_S3juv, &FFVV_S3juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFVV_S4juv, &FFVV_S4juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFVS_S1juv, &FFVS_S1juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFVS_S2juv, &FFVS_S2juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFVS_S3juv, &FFVS_S3juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFVS_S4juv, &FFVS_S4juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFVT_S1juv, &FFVT_S1juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFVT_S2juv, &FFVT_S2juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFVT_S3juv, &FFVT_S3juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFVT_S4juv, &FFVT_S4juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFVO_S1juv, &FFVO_S1juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFVO_S2juv, &FFVO_S2juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFVO_S3juv, &FFVO_S3juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFVO_S4juv, &FFVO_S4juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFVB_S1juv, &FFVB_S1juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFVB_S2juv, &FFVB_S2juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFVB_S3juv, &FFVB_S3juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFVB_S4juv, &FFVB_S4juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFMM_S1juv, &FFMM_S1juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFMM_S2juv, &FFMM_S2juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFMM_S3juv, &FFMM_S3juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFMM_S4juv, &FFMM_S4juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFMN_S1juv, &FFMN_S1juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFMN_S2juv, &FFMN_S2juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFMN_S3juv, &FFMN_S3juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFMN_S4juv, &FFMN_S4juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFBP_S1juv, &FFBP_S1juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFBP_S2juv, &FFBP_S2juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFBP_S3juv, &FFBP_S3juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFBP_S4juv, &FFBP_S4juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFDD_S1juv, &FFDD_S1juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFDD_S2juv, &FFDD_S2juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFDD_S3juv, &FFDD_S3juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFDD_S4juv, &FFDD_S4juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFDS_S1juv, &FFDS_S1juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFDS_S2juv, &FFDS_S2juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFDS_S3juv, &FFDS_S3juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFDS_S4juv, &FFDS_S4juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFDB_S1juv, &FFDB_S1juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFDB_S2juv, &FFDB_S2juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFDB_S3juv, &FFDB_S3juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFDB_S4juv, &FFDB_S4juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFDC_S1juv, &FFDC_S1juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFDC_S2juv, &FFDC_S2juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFDC_S3juv, &FFDC_S3juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFDC_S4juv, &FFDC_S4juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFDO_S1juv, &FFDO_S1juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFDO_S2juv, &FFDO_S2juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFDO_S3juv, &FFDO_S3juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFDO_S4juv, &FFDO_S4juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFDE_S1juv, &FFDE_S1juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFDE_S2juv, &FFDE_S2juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFDE_S3juv, &FFDE_S3juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFDE_S4juv, &FFDE_S4juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFDF_S1juv, &FFDF_S1juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFDF_S2juv, &FFDF_S2juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFDF_S3juv, &FFDF_S3juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFDF_S4juv, &FFDF_S4juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFDP_S1juv, &FFDP_S1juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFDP_S2juv, &FFDP_S2juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFDP_S3juv, &FFDP_S3juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFDP_S4juv, &FFDP_S4juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFDM_S1juv, &FFDM_S1juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFDM_S2juv, &FFDM_S2juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFDM_S3juv, &FFDM_S3juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FFDM_S4juv, &FFDM_S4juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FSHD_S1juv, &FSHD_S1juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FSHD_S2juv, &FSHD_S2juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FSHD_S3juv, &FSHD_S3juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FSHD_S4juv, &FSHD_S4juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FSHC_S1juv, &FSHC_S1juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FSHC_S2juv, &FSHC_S2juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FSHC_S3juv, &FSHC_S3juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FSHC_S4juv, &FSHC_S4juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FSHP_S1juv, &FSHP_S1juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FSHP_S2juv, &FSHP_S2juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FSHP_S3juv, &FSHP_S3juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FSHP_S4juv, &FSHP_S4juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FSHB_S1juv, &FSHB_S1juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FSHB_S2juv, &FSHB_S2juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FSHB_S3juv, &FSHB_S3juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FSHB_S4juv, &FSHB_S4juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FSHR_S1juv, &FSHR_S1juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FSHR_S2juv, &FSHR_S2juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FSHR_S3juv, &FSHR_S3juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FSHR_S4juv, &FSHR_S4juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FSSK_S1juv, &FSSK_S1juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FSSK_S2juv, &FSSK_S2juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FSSK_S3juv, &FSSK_S3juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FSSK_S4juv, &FSSK_S4juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FSB_S1juv, &FSB_S1juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FSB_S2juv, &FSB_S2juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FSB_S3juv, &FSB_S3juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FSB_S4juv, &FSB_S4juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FSP_S1juv, &FSP_S1juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FSP_S2juv, &FSP_S2juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FSP_S3juv, &FSP_S3juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FSP_S4juv, &FSP_S4juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FREP_S1juv, &FREP_S1juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FREP_S2juv, &FREP_S2juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FREP_S3juv, &FREP_S3juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FREP_S4juv, &FREP_S4juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FPIN_S1juv, &FPIN_S1juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FPIN_S2juv, &FPIN_S2juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FPIN_S3juv, &FPIN_S3juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FPIN_S4juv, &FPIN_S4juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FWDG_S1juv, &FWDG_S1juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FWDG_S2juv, &FWDG_S2juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FWDG_S3juv, &FWDG_S3juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FWDG_S4juv, &FWDG_S4juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FWHB_S1juv, &FWHB_S1juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FWHB_S2juv, &FWHB_S2juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FWHB_S3juv, &FWHB_S3juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FWHB_S4juv, &FWHB_S4juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FWHS_S1juv, &FWHS_S1juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FWHS_S2juv, &FWHS_S2juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FWHS_S3juv, &FWHS_S3juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FWHS_S4juv, &FWHS_S4juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FWHT_S1juv, &FWHT_S1juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FWHT_S2juv, &FWHT_S2juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FWHT_S3juv, &FWHT_S3juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FWHT_S4juv, &FWHT_S4juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FCEP_S1juv, &FCEP_S1juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FCEP_S2juv, &FCEP_S2juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FCEP_S3juv, &FCEP_S3juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FCEP_S4juv, &FCEP_S4juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FPWN_S1juv, &FPWN_S1juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FPWN_S2juv, &FPWN_S2juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FPWN_S3juv, &FPWN_S3juvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, probability_check, FPWN_S4juv, &FPWN_S4juvi, &numbox, bm->nbox);

	printf("**");

/* Swim speed and optimal diel depth info - remember water column layers
	start with layer zero next to the sediment and increment up to max \
	wcnz at the surface */
	readkeyprm_darray_checked(infile, probability_check, VERTday_CEP, &VERTday_CEPi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTnight_CEP, &VERTnight_CEPi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTday_PWN, &VERTday_PWNi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTnight_PWN, &VERTnight_PWNi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTday_ZG, &VERTday_ZGi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTnight_ZG, &VERTnight_ZGi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTday_ZL, &VERTday_ZLi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTnight_ZL, &VERTnight_ZLi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTday_ZM, &VERTday_ZMi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTnight_ZM, &VERTnight_ZMi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTday_ZS, &VERTday_ZSi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTnight_ZS, &VERTnight_ZSi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTday_FPS1, &VERTday_FPS1i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTnight_FPS1, &VERTnight_FPS1i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTday_FPS2, &VERTday_FPS2i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTnight_FPS2, &VERTnight_FPS2i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTday_FPL1, &VERTday_FPL1i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTnight_FPL1, &VERTnight_FPL1i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTday_FPL2, &VERTday_FPL2i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTnight_FPL2, &VERTnight_FPL2i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTday_FPO1, &VERTday_FPO1i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTnight_FPO1, &VERTnight_FPO1i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTday_FPO2, &VERTday_FPO2i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTnight_FPO2, &VERTnight_FPO2i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTday_FVS1, &VERTday_FVS1i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTnight_FVS1, &VERTnight_FVS1i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTday_FVS2, &VERTday_FVS2i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTnight_FVS2, &VERTnight_FVS2i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTday_FVD1, &VERTday_FVD1i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTnight_FVD1, &VERTnight_FVD1i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTday_FVD2, &VERTday_FVD2i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTnight_FVD2, &VERTnight_FVD2i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTday_FVV1, &VERTday_FVV1i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTnight_FVV1, &VERTnight_FVV1i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTday_FVV2, &VERTday_FVV2i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTnight_FVV2, &VERTnight_FVV2i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTday_FVT1, &VERTday_FVT1i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTnight_FVT1, &VERTnight_FVT1i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTday_FVT2, &VERTday_FVT2i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTnight_FVT2, &VERTnight_FVT2i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTday_FVO1, &VERTday_FVO1i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTnight_FVO1, &VERTnight_FVO1i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTday_FVO2, &VERTday_FVO2i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTnight_FVO2, &VERTnight_FVO2i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTday_FVB1, &VERTday_FVB1i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTnight_FVB1, &VERTnight_FVB1i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTday_FVB2, &VERTday_FVB2i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTnight_FVB2, &VERTnight_FVB2i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTday_FMM1, &VERTday_FMM1i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTnight_FMM1, &VERTnight_FMM1i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTday_FMM2, &VERTday_FMM2i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTnight_FMM2, &VERTnight_FMM2i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTday_FMN1, &VERTday_FMN1i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTnight_FMN1, &VERTnight_FMN1i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTday_FMN2, &VERTday_FMN2i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTnight_FMN2, &VERTnight_FMN2i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTday_FBP1, &VERTday_FBP1i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTnight_FBP1, &VERTnight_FBP1i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTday_FBP2, &VERTday_FBP2i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTnight_FBP2, &VERTnight_FBP2i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTday_FDD1, &VERTday_FDD1i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTnight_FDD1, &VERTnight_FDD1i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTday_FDD2, &VERTday_FDD2i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTnight_FDD2, &VERTnight_FDD2i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTday_FDS1, &VERTday_FDS1i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTnight_FDS1, &VERTnight_FDS1i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTday_FDS2, &VERTday_FDS2i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTnight_FDS2, &VERTnight_FDS2i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTday_FDB1, &VERTday_FDB1i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTnight_FDB1, &VERTnight_FDB1i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTday_FDB2, &VERTday_FDB2i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTnight_FDB2, &VERTnight_FDB2i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTday_FDC1, &VERTday_FDC1i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTnight_FDC1, &VERTnight_FDC1i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTday_FDC2, &VERTday_FDC2i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTnight_FDC2, &VERTnight_FDC2i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTday_FDO1, &VERTday_FDO1i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTnight_FDO1, &VERTnight_FDO1i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTday_FDO2, &VERTday_FDO2i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTnight_FDO2, &VERTnight_FDO2i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTday_FDE1, &VERTday_FDE1i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTnight_FDE1, &VERTnight_FDE1i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTday_FDE2, &VERTday_FDE2i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTnight_FDE2, &VERTnight_FDE2i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTday_FDF1, &VERTday_FDF1i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTnight_FDF1, &VERTnight_FDF1i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTday_FDF2, &VERTday_FDF2i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTnight_FDF2, &VERTnight_FDF2i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTday_FDP1, &VERTday_FDP1i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTnight_FDP1, &VERTnight_FDP1i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTday_FDP2, &VERTday_FDP2i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTnight_FDP2, &VERTnight_FDP2i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTday_FDM1, &VERTday_FDM1i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTnight_FDM1, &VERTnight_FDM1i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTday_FDM2, &VERTday_FDM2i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTnight_FDM2, &VERTnight_FDM2i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTday_SHD1, &VERTday_SHD1i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTnight_SHD1, &VERTnight_SHD1i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTday_SHD2, &VERTday_SHD2i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTnight_SHD2, &VERTnight_SHD2i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTday_SHC1, &VERTday_SHC1i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTnight_SHC1, &VERTnight_SHC1i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTday_SHC2, &VERTday_SHC2i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTnight_SHC2, &VERTnight_SHC2i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTday_SHP1, &VERTday_SHP1i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTnight_SHP1, &VERTnight_SHP1i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTday_SHP2, &VERTday_SHP2i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTnight_SHP2, &VERTnight_SHP2i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTday_SHB1, &VERTday_SHB1i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTnight_SHB1, &VERTnight_SHB1i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTday_SHB2, &VERTday_SHB2i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTnight_SHB2, &VERTnight_SHB2i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTday_SHR1, &VERTday_SHR1i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTnight_SHR1, &VERTnight_SHR1i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTday_SHR2, &VERTday_SHR2i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTnight_SHR2, &VERTnight_SHR2i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTday_SSK1, &VERTday_SSK1i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTnight_SSK1, &VERTnight_SSK1i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTday_SSK2, &VERTday_SSK2i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTnight_SSK2, &VERTnight_SSK2i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTday_REP1, &VERTday_REP1i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTnight_REP1, &VERTnight_REP1i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTday_REP2, &VERTday_REP2i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTnight_REP2, &VERTnight_REP2i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTday_PIN1, &VERTday_PIN1i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTnight_PIN1, &VERTnight_PIN1i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTday_PIN2, &VERTday_PIN2i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTnight_PIN2, &VERTnight_PIN2i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTday_WDG1, &VERTday_WDG1i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTnight_WDG1, &VERTnight_WDG1i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTday_WDG2, &VERTday_WDG2i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTnight_WDG2, &VERTnight_WDG2i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTday_WHB1, &VERTday_WHB1i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTnight_WHB1, &VERTnight_WHB1i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTday_WHB2, &VERTday_WHB2i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTnight_WHB2, &VERTnight_WHB2i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTday_WHT1, &VERTday_WHT1i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTnight_WHT1, &VERTnight_WHT1i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTday_WHT2, &VERTday_WHT2i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTnight_WHT2, &VERTnight_WHT2i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTday_WHS1, &VERTday_WHS1i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTnight_WHS1, &VERTnight_WHS1i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTday_WHS2, &VERTday_WHS2i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTnight_WHS2, &VERTnight_WHS2i, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTday_SB, &VERTday_SBi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTnight_SB, &VERTnight_SBi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTday_SP, &VERTday_SPi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, probability_check, VERTnight_SP, &VERTnight_SPi, &numlayer, bm->wcnz);
	
	bm->SP_prms[FPS_id][Speed_id] = readValue(bm->ecotest, 1, infile, no_checking, "Speed_FPS")/numsechr;
	bm->SP_prms[FPL_id][Speed_id] = readValue(bm->ecotest, 1, infile, no_checking, "Speed_FPL")/numsechr;
	bm->SP_prms[FPO_id][Speed_id] = readValue(bm->ecotest, 1, infile, no_checking, "Speed_FPO")/numsechr;
	bm->SP_prms[FVS_id][Speed_id] = readValue(bm->ecotest, 1, infile, no_checking, "Speed_FVS")/numsechr;
	bm->SP_prms[FVD_id][Speed_id] = readValue(bm->ecotest, 1, infile, no_checking, "Speed_FVD")/numsechr;
	bm->SP_prms[FVV_id][Speed_id] = readValue(bm->ecotest, 1, infile, no_checking, "Speed_FVV")/numsechr;
	bm->SP_prms[FVT_id][Speed_id] = readValue(bm->ecotest, 1, infile, no_checking, "Speed_FVT")/numsechr;
	bm->SP_prms[FVO_id][Speed_id] = readValue(bm->ecotest, 1, infile, no_checking, "Speed_FVO")/numsechr;
	bm->SP_prms[FVB_id][Speed_id] = readValue(bm->ecotest, 1, infile, no_checking, "Speed_FVB")/numsechr;
	bm->SP_prms[FMM_id][Speed_id] = readValue(bm->ecotest, 1, infile, no_checking, "Speed_FMM")/numsechr;
	bm->SP_prms[FMN_id][Speed_id] = readValue(bm->ecotest, 1, infile, no_checking, "Speed_FMN")/numsechr;
	bm->SP_prms[FBP_id][Speed_id] = readValue(bm->ecotest, 1, infile, no_checking, "Speed_FBP")/numsechr;
	bm->SP_prms[FDD_id][Speed_id] = readValue(bm->ecotest, 1, infile, no_checking, "Speed_FDD")/numsechr;
	bm->SP_prms[FDS_id][Speed_id] = readValue(bm->ecotest, 1, infile, no_checking, "Speed_FDS")/numsechr;	
	bm->SP_prms[FDB_id][Speed_id] = readValue(bm->ecotest, 1, infile, no_checking, "Speed_FDB")/numsechr;
	bm->SP_prms[FDC_id][Speed_id] = readValue(bm->ecotest, 1, infile, no_checking, "Speed_FDC")/numsechr;
	bm->SP_prms[FDO_id][Speed_id] = readValue(bm->ecotest, 1, infile, no_checking, "Speed_FDO")/numsechr;
	bm->SP_prms[FDE_id][Speed_id] = readValue(bm->ecotest, 1, infile, no_checking, "Speed_FDE")/numsechr;
	bm->SP_prms[FDF_id][Speed_id] = readValue(bm->ecotest, 1, infile, no_checking, "Speed_FDF")/numsechr;
	bm->SP_prms[FDP_id][Speed_id] = readValue(bm->ecotest, 1, infile, no_checking, "Speed_FDP")/numsechr;
	bm->SP_prms[FDM_id][Speed_id] = readValue(bm->ecotest, 1, infile, no_checking, "Speed_FDM")/numsechr;
	bm->SP_prms[SHD_id][Speed_id] = readValue(bm->ecotest, 1, infile, no_checking, "Speed_SHD")/numsechr;
	bm->SP_prms[SHC_id][Speed_id] = readValue(bm->ecotest, 1, infile, no_checking, "Speed_SHC")/numsechr;
	bm->SP_prms[SHP_id][Speed_id] = readValue(bm->ecotest, 1, infile, no_checking, "Speed_SHP")/numsechr;
	bm->SP_prms[SHB_id][Speed_id] = readValue(bm->ecotest, 1, infile, no_checking, "Speed_SHB")/numsechr;
	bm->SP_prms[SHR_id][Speed_id] = readValue(bm->ecotest, 1, infile, no_checking, "Speed_SHR")/numsechr;
	bm->SP_prms[SSK_id][Speed_id] = readValue(bm->ecotest, 1, infile, no_checking, "Speed_SSK")/numsechr;
	bm->SP_prms[SB_id][Speed_id] = readValue(bm->ecotest, 1, infile, no_checking, "Speed_SB")/numsechr;
	bm->SP_prms[SP_id][Speed_id] = readValue(bm->ecotest, 1, infile, no_checking, "Speed_SP")/numsechr;
	bm->SP_prms[REP_id][Speed_id] = readValue(bm->ecotest, 1, infile, no_checking, "Speed_REP")/numsechr;
	bm->SP_prms[PIN_id][Speed_id] = readValue(bm->ecotest, 1, infile, no_checking, "Speed_PIN")/numsechr;
	bm->SP_prms[WDG_id][Speed_id] = readValue(bm->ecotest, 1, infile, no_checking, "Speed_WDG")/numsechr;
	bm->SP_prms[WHB_id][Speed_id] = readValue(bm->ecotest, 1, infile, no_checking, "Speed_WHB")/numsechr;
	bm->SP_prms[WHT_id][Speed_id] = readValue(bm->ecotest, 1, infile, no_checking, "Speed_WHT")/numsechr;
	bm->SP_prms[WHS_id][Speed_id] = readValue(bm->ecotest, 1, infile, no_checking, "Speed_WHS")/numsechr;

/* Temperature dependence */
	bm->SP_prms[FPS_id][min_move_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FPS_min_move_temp");
	bm->SP_prms[FPL_id][min_move_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FPL_min_move_temp");
	bm->SP_prms[FPO_id][min_move_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FPO_min_move_temp");
	bm->SP_prms[FVS_id][min_move_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FVS_min_move_temp");
	bm->SP_prms[FVD_id][min_move_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FVD_min_move_temp");
	bm->SP_prms[FVV_id][min_move_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FVV_min_move_temp");
	bm->SP_prms[FVT_id][min_move_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FVT_min_move_temp");
	bm->SP_prms[FVO_id][min_move_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FVO_min_move_temp");
	bm->SP_prms[FVB_id][min_move_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FVB_min_move_temp");
	bm->SP_prms[FMM_id][min_move_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FMM_min_move_temp");
	bm->SP_prms[FMN_id][min_move_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FMN_min_move_temp");
	bm->SP_prms[FBP_id][min_move_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FBP_min_move_temp");
	bm->SP_prms[FDS_id][min_move_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FDS_min_move_temp");
	bm->SP_prms[FDD_id][min_move_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FDD_min_move_temp");
	bm->SP_prms[FDB_id][min_move_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FDB_min_move_temp");
	bm->SP_prms[FDC_id][min_move_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FDC_min_move_temp");
	bm->SP_prms[FDO_id][min_move_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FDO_min_move_temp");
	bm->SP_prms[FDE_id][min_move_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FDE_min_move_temp");
	bm->SP_prms[FDF_id][min_move_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FDF_min_move_temp");
	bm->SP_prms[FDP_id][min_move_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FDP_min_move_temp");
	bm->SP_prms[FDM_id][min_move_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FDM_min_move_temp");
	bm->SP_prms[SHD_id][min_move_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "SHD_min_move_temp");
	bm->SP_prms[SHC_id][min_move_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "SHC_min_move_temp");
	bm->SP_prms[SHP_id][min_move_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "SHP_min_move_temp");
	bm->SP_prms[SHB_id][min_move_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "SHB_min_move_temp");
	bm->SP_prms[SHR_id][min_move_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "SHR_min_move_temp");
	bm->SP_prms[SSK_id][min_move_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "SSK_min_move_temp");
	bm->SP_prms[SB_id][min_move_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "SB_min_move_temp");
	bm->SP_prms[SP_id][min_move_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "SP_min_move_temp");
	bm->SP_prms[REP_id][min_move_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "REP_min_move_temp");
	bm->SP_prms[PIN_id][min_move_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "PIN_min_move_temp");
	bm->SP_prms[WDG_id][min_move_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "WDG_min_move_temp");
	bm->SP_prms[WHB_id][min_move_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "WHB_min_move_temp");
	bm->SP_prms[WHT_id][min_move_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "WHT_min_move_temp");
	bm->SP_prms[WHS_id][min_move_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "WHS_min_move_temp");
	
	bm->SP_prms[FPS_id][max_move_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FPS_max_move_temp");
	bm->SP_prms[FPL_id][max_move_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FPL_max_move_temp");
	bm->SP_prms[FPO_id][max_move_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FPO_max_move_temp");
	bm->SP_prms[FVS_id][max_move_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FVS_max_move_temp");
	bm->SP_prms[FVD_id][max_move_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FVD_max_move_temp");
	bm->SP_prms[FVV_id][max_move_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FVV_max_move_temp");
	bm->SP_prms[FVT_id][max_move_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FVT_max_move_temp");
	bm->SP_prms[FVO_id][max_move_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FVO_max_move_temp");
	bm->SP_prms[FVB_id][max_move_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FVB_max_move_temp");
	bm->SP_prms[FMM_id][max_move_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FMM_max_move_temp");
	bm->SP_prms[FMN_id][max_move_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FMN_max_move_temp");
	bm->SP_prms[FBP_id][max_move_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FBP_max_move_temp");
	bm->SP_prms[FDS_id][max_move_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FDS_max_move_temp");
	bm->SP_prms[FDD_id][max_move_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FDD_max_move_temp");
	bm->SP_prms[FDB_id][max_move_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FDB_max_move_temp");
	bm->SP_prms[FDC_id][max_move_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FDC_max_move_temp");
	bm->SP_prms[FDO_id][max_move_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FDO_max_move_temp");
	bm->SP_prms[FDE_id][max_move_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FDE_max_move_temp");
	bm->SP_prms[FDF_id][max_move_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FDF_max_move_temp");
	bm->SP_prms[FDP_id][max_move_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FDP_max_move_temp");
	bm->SP_prms[FDM_id][max_move_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FDM_max_move_temp");
	bm->SP_prms[SHD_id][max_move_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "SHD_max_move_temp");
	bm->SP_prms[SHC_id][max_move_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "SHC_max_move_temp");
	bm->SP_prms[SHP_id][max_move_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "SHP_max_move_temp");
	bm->SP_prms[SHB_id][max_move_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "SHB_max_move_temp");
	bm->SP_prms[SHR_id][max_move_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "SHR_max_move_temp");
	bm->SP_prms[SSK_id][max_move_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "SSK_max_move_temp");
	bm->SP_prms[SB_id][max_move_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "SB_max_move_temp");
	bm->SP_prms[SP_id][max_move_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "SP_max_move_temp");
	bm->SP_prms[REP_id][max_move_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "REP_max_move_temp");
	bm->SP_prms[PIN_id][max_move_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "PIN_max_move_temp");
	bm->SP_prms[WDG_id][max_move_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "WDG_max_move_temp");
	bm->SP_prms[WHB_id][max_move_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "WHB_max_move_temp");
	bm->SP_prms[WHT_id][max_move_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "WHT_max_move_temp");
	bm->SP_prms[WHS_id][max_move_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "WHS_max_move_temp");
	
/* Migration dates out of model domain */	
	counter = (int)(bm->SP_prms[ZLguild_id][num_migrate_id]); 
	verifcounter = counter;
	readkeyprm_darray_checked(infile, no_checking, ZL_Migrate_Time, &ZL_Migrate_Timei, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, ZL_Migrate_Return, &ZL_Migrate_Returni, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, ZL_Migrate_Period, &ZL_Migrate_Periodi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, ZL_FSM, &ZL_FSMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, ZL_FSMG, &ZL_FSMGi, &counter, verifcounter);

	for(sp=0; sp<counter; sp++){
		if(ZL_Migrate_Time[sp] > ZL_Migrate_Return[sp])
			warn("readModelBioParameter: You have ZL leaving one year and returning the next. Note those beginning outside model domain not accounted for yet - need to add code for this.\n");
	}

	counter = (int)(bm->SP_prms[BMLguild_id][num_migrate_id]);
	verifcounter = counter; 
	readkeyprm_darray_checked(infile, no_checking, BML_Migrate_Time, &BML_Migrate_Timei, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, BML_Migrate_Return, &BML_Migrate_Returni, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, BML_Migrate_Period, &BML_Migrate_Periodi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, BML_FSM, &BML_FSMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, BML_FSMG, &BML_FSMGi, &counter, verifcounter);

	for(sp=0; sp<counter; sp++){
		if(BML_Migrate_Time[sp] > BML_Migrate_Return[sp])
			warn("readModelBioParameter: You have BML leaving one year and returning the next. Note those beginning outside model domain not accounted for yet - need to add code for this.\n");
	}
	
	counter = (int)(bm->SP_prms[FPL_id][num_migrate_id]); 
	verifcounter = counter;
	readkeyprm_darray_checked(infile, no_checking, jFPL_Migrate_Time, &jFPL_Migrate_Timei, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFPL_Migrate_Return, &jFPL_Migrate_Returni, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFPL_Migrate_Period, &jFPL_Migrate_Periodi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFPL_FSM, &jFPL_FSMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFPL_FSMG, &jFPL_FSMGi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFPL_ReturnStock, &jFPL_ReturnStocki, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FPL_Migrate_Time, &FPL_Migrate_Timei, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FPL_Migrate_Return, &FPL_Migrate_Returni, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FPL_Migrate_Period, &FPL_Migrate_Periodi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FPL_FSM, &FPL_FSMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FPL_FSMG, &FPL_FSMGi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FPL_ReturnStock, &FPL_ReturnStocki, &counter, verifcounter);

	counter = (int)(bm->SP_prms[FPS_id][num_migrate_id]); 
	verifcounter = counter;
	readkeyprm_darray_checked(infile, no_checking, jFPS_Migrate_Time, &jFPS_Migrate_Timei, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFPS_Migrate_Return, &jFPS_Migrate_Returni, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFPS_Migrate_Period, &jFPS_Migrate_Periodi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFPS_FSM, &jFPS_FSMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFPS_FSMG, &jFPS_FSMGi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFPS_ReturnStock, &jFPS_ReturnStocki, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FPS_Migrate_Time, &FPS_Migrate_Timei, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FPS_Migrate_Return, &FPS_Migrate_Returni, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FPS_Migrate_Period, &FPS_Migrate_Periodi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FPS_FSM, &FPS_FSMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FPS_FSMG, &FPS_FSMGi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FPS_ReturnStock, &FPS_ReturnStocki, &counter, verifcounter);
	
	counter = (int)(bm->SP_prms[FPO_id][num_migrate_id]); 
	verifcounter = counter;
	readkeyprm_darray_checked(infile, no_checking, jFPO_Migrate_Time, &jFPO_Migrate_Timei, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFPO_Migrate_Return, &jFPO_Migrate_Returni, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFPO_Migrate_Period, &jFPO_Migrate_Periodi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFPO_FSM, &jFPO_FSMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFPO_FSMG, &jFPO_FSMGi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFPO_ReturnStock, &jFPO_ReturnStocki, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FPO_Migrate_Time, &FPO_Migrate_Timei, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FPO_Migrate_Return, &FPO_Migrate_Returni, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FPO_Migrate_Period, &FPO_Migrate_Periodi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FPO_FSM, &FPO_FSMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FPO_FSMG, &FPO_FSMGi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FPO_ReturnStock, &FPO_ReturnStocki, &counter, verifcounter);

	counter = (int)(bm->SP_prms[FVD_id][num_migrate_id]); 
	verifcounter = counter;
	readkeyprm_darray_checked(infile, no_checking, jFVD_Migrate_Time, &jFVD_Migrate_Timei, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFVD_Migrate_Return, &jFVD_Migrate_Returni, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFVD_Migrate_Period, &jFVD_Migrate_Periodi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFVD_FSM, &jFVD_FSMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFVD_FSMG, &jFVD_FSMGi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFVD_ReturnStock, &jFVD_ReturnStocki, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FVD_Migrate_Time, &FVD_Migrate_Timei, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FVD_Migrate_Return, &FVD_Migrate_Returni, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FVD_Migrate_Period, &FVD_Migrate_Periodi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FVD_FSM, &FVD_FSMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FVD_FSMG, &FVD_FSMGi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FVD_ReturnStock, &FVD_ReturnStocki, &counter, verifcounter);
	
	counter = (int)(bm->SP_prms[FVV_id][num_migrate_id]); 
	verifcounter = counter;
	readkeyprm_darray_checked(infile, no_checking, jFVV_Migrate_Time, &jFVV_Migrate_Timei, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFVV_Migrate_Return, &jFVV_Migrate_Returni, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFVV_Migrate_Period, &jFVV_Migrate_Periodi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFVV_FSM, &jFVV_FSMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFVV_FSMG, &jFVV_FSMGi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFVV_ReturnStock, &jFVV_ReturnStocki, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FVV_Migrate_Time, &FVV_Migrate_Timei, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FVV_Migrate_Return, &FVV_Migrate_Returni, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FVV_Migrate_Period, &FVV_Migrate_Periodi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FVV_FSM, &FVV_FSMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FVV_FSMG, &FVV_FSMGi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FVV_ReturnStock, &FVV_ReturnStocki, &counter, verifcounter);
	
	counter = (int)(bm->SP_prms[FVS_id][num_migrate_id]); 
	verifcounter = counter;
	readkeyprm_darray_checked(infile, no_checking, jFVS_Migrate_Time, &jFVS_Migrate_Timei, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFVS_Migrate_Return, &jFVS_Migrate_Returni, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFVS_Migrate_Period, &jFVS_Migrate_Periodi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFVS_FSM, &jFVS_FSMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFVS_FSMG, &jFVS_FSMGi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFVS_ReturnStock, &jFVS_ReturnStocki, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FVS_Migrate_Time, &FVS_Migrate_Timei, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FVS_Migrate_Return, &FVS_Migrate_Returni, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FVS_Migrate_Period, &FVS_Migrate_Periodi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FVS_FSM, &FVS_FSMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FVS_FSMG, &FVS_FSMGi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FVS_ReturnStock, &FVS_ReturnStocki, &counter, verifcounter);

	counter = (int)(bm->SP_prms[FVB_id][num_migrate_id]); 
	verifcounter = counter;
	readkeyprm_darray_checked(infile, no_checking, jFVB_Migrate_Time, &jFVB_Migrate_Timei, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFVB_Migrate_Return, &jFVB_Migrate_Returni, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFVB_Migrate_Period, &jFVB_Migrate_Periodi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFVB_FSM, &jFVB_FSMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFVB_FSMG, &jFVB_FSMGi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFVB_ReturnStock, &jFVB_ReturnStocki, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FVB_Migrate_Time, &FVB_Migrate_Timei, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FVB_Migrate_Return, &FVB_Migrate_Returni, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FVB_Migrate_Period, &FVB_Migrate_Periodi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FVB_FSM, &FVB_FSMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FVB_FSMG, &FVB_FSMGi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FVB_ReturnStock, &FVB_ReturnStocki, &counter, verifcounter);
	
	counter = (int)(bm->SP_prms[FVT_id][num_migrate_id]); 
	verifcounter = counter;
	readkeyprm_darray_checked(infile, no_checking, jFVT_Migrate_Time, &jFVT_Migrate_Timei, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFVT_Migrate_Return, &jFVT_Migrate_Returni, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFVT_Migrate_Period, &jFVT_Migrate_Periodi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFVT_FSM, &jFVT_FSMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFVT_FSMG, &jFVT_FSMGi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFVT_ReturnStock, &jFVT_ReturnStocki, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FVT_Migrate_Time, &FVT_Migrate_Timei, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FVT_Migrate_Return, &FVT_Migrate_Returni, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FVT_Migrate_Period, &FVT_Migrate_Periodi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FVT_FSM, &FVT_FSMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FVT_FSMG, &FVT_FSMGi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FVT_ReturnStock, &FVT_ReturnStocki, &counter, verifcounter);
	
	counter = (int)(bm->SP_prms[FVO_id][num_migrate_id]); 
	verifcounter = counter;
	readkeyprm_darray_checked(infile, no_checking, jFVO_Migrate_Time, &jFVO_Migrate_Timei, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFVO_Migrate_Return, &jFVO_Migrate_Returni, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFVO_Migrate_Period, &jFVO_Migrate_Periodi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFVO_FSM, &jFVO_FSMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFVO_FSMG, &jFVO_FSMGi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFVO_ReturnStock, &jFVO_ReturnStocki, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FVO_Migrate_Time, &FVO_Migrate_Timei, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FVO_Migrate_Return, &FVO_Migrate_Returni, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FVO_Migrate_Period, &FVO_Migrate_Periodi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FVO_FSM, &FVO_FSMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FVO_FSMG, &FVO_FSMGi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FVO_ReturnStock, &FVO_ReturnStocki, &counter, verifcounter);
	
	counter = (int)(bm->SP_prms[FMM_id][num_migrate_id]); 
	verifcounter = counter;
	readkeyprm_darray_checked(infile, no_checking, jFMM_Migrate_Time, &jFMM_Migrate_Timei, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFMM_Migrate_Return, &jFMM_Migrate_Returni, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFMM_Migrate_Period, &jFMM_Migrate_Periodi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFMM_FSM, &jFMM_FSMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFMM_FSMG, &jFMM_FSMGi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFMM_ReturnStock, &jFMM_ReturnStocki, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FMM_Migrate_Time, &FMM_Migrate_Timei, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FMM_Migrate_Return, &FMM_Migrate_Returni, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FMM_Migrate_Period, &FMM_Migrate_Periodi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FMM_FSM, &FMM_FSMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FMM_FSMG, &FMM_FSMGi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FMM_ReturnStock, &FMM_ReturnStocki, &counter, verifcounter);

	counter = (int)(bm->SP_prms[FMN_id][num_migrate_id]); 
	verifcounter = counter;
	readkeyprm_darray_checked(infile, no_checking, jFMN_Migrate_Time, &jFMN_Migrate_Timei, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFMN_Migrate_Return, &jFMN_Migrate_Returni, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFMN_Migrate_Period, &jFMN_Migrate_Periodi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFMN_FSM, &jFMN_FSMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFMN_FSMG, &jFMN_FSMGi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFMN_ReturnStock, &jFMN_ReturnStocki, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FMN_Migrate_Time, &FMN_Migrate_Timei, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FMN_Migrate_Return, &FMN_Migrate_Returni, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FMN_Migrate_Period, &FMN_Migrate_Periodi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FMN_FSM, &FMN_FSMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FMN_FSMG, &FMN_FSMGi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FMN_ReturnStock, &FMN_ReturnStocki, &counter, verifcounter);
	
	counter = (int)(bm->SP_prms[FBP_id][num_migrate_id]); 
	verifcounter = counter;
	readkeyprm_darray_checked(infile, no_checking, jFBP_Migrate_Time, &jFBP_Migrate_Timei, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFBP_Migrate_Return, &jFBP_Migrate_Returni, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFBP_Migrate_Period, &jFBP_Migrate_Periodi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFBP_FSM, &jFBP_FSMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFBP_FSMG, &jFBP_FSMGi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFBP_ReturnStock, &jFBP_ReturnStocki, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FBP_Migrate_Time, &FBP_Migrate_Timei, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FBP_Migrate_Return, &FBP_Migrate_Returni, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FBP_Migrate_Period, &FBP_Migrate_Periodi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FBP_FSM, &FBP_FSMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FBP_FSMG, &FBP_FSMGi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FBP_ReturnStock, &FBP_ReturnStocki, &counter, verifcounter);

	counter = (int)(bm->SP_prms[FDD_id][num_migrate_id]); 
	verifcounter = counter;
	readkeyprm_darray_checked(infile, no_checking, jFDD_Migrate_Time, &jFDD_Migrate_Timei, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFDD_Migrate_Return, &jFDD_Migrate_Returni, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFDD_Migrate_Period, &jFDD_Migrate_Periodi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFDD_FSM, &jFDD_FSMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFDD_FSMG, &jFDD_FSMGi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFDD_ReturnStock, &jFDD_ReturnStocki, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FDD_Migrate_Time, &FDD_Migrate_Timei, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FDD_Migrate_Return, &FDD_Migrate_Returni, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FDD_Migrate_Period, &FDD_Migrate_Periodi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FDD_FSM, &FDD_FSMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FDD_FSMG, &FDD_FSMGi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FDD_ReturnStock, &FDD_ReturnStocki, &counter, verifcounter);
	
	counter = (int)(bm->SP_prms[FDS_id][num_migrate_id]); 
	verifcounter = counter;
	readkeyprm_darray_checked(infile, no_checking, jFDS_Migrate_Time, &jFDS_Migrate_Timei, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFDS_Migrate_Return, &jFDS_Migrate_Returni, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFDS_Migrate_Period, &jFDS_Migrate_Periodi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFDS_FSM, &jFDS_FSMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFDS_FSMG, &jFDS_FSMGi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFDS_ReturnStock, &jFDS_ReturnStocki, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FDS_Migrate_Time, &FDS_Migrate_Timei, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FDS_Migrate_Return, &FDS_Migrate_Returni, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FDS_Migrate_Period, &FDS_Migrate_Periodi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FDS_FSM, &FDS_FSMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FDS_FSMG, &FDS_FSMGi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FDS_ReturnStock, &FDS_ReturnStocki, &counter, verifcounter);
	
	counter = (int)(bm->SP_prms[FDB_id][num_migrate_id]); 
	verifcounter = counter;
	readkeyprm_darray_checked(infile, no_checking, jFDB_Migrate_Time, &jFDB_Migrate_Timei, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFDB_Migrate_Return, &jFDB_Migrate_Returni, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFDB_Migrate_Period, &jFDB_Migrate_Periodi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFDB_FSM, &jFDB_FSMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFDB_FSMG, &jFDB_FSMGi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFDB_ReturnStock, &jFDB_ReturnStocki, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FDB_Migrate_Time, &FDB_Migrate_Timei, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FDB_Migrate_Return, &FDB_Migrate_Returni, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FDB_Migrate_Period, &FDB_Migrate_Periodi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FDB_FSM, &FDB_FSMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FDB_FSMG, &FDB_FSMGi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FDB_ReturnStock, &FDB_ReturnStocki, &counter, verifcounter);
	
	counter = (int)(bm->SP_prms[FDC_id][num_migrate_id]); 
	verifcounter = counter;
	readkeyprm_darray_checked(infile, no_checking, jFDC_Migrate_Time, &jFDC_Migrate_Timei, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFDC_Migrate_Return, &jFDC_Migrate_Returni, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFDC_Migrate_Period, &jFDC_Migrate_Periodi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFDC_FSM, &jFDC_FSMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFDC_FSMG, &jFDC_FSMGi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFDC_ReturnStock, &jFDC_ReturnStocki, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FDC_Migrate_Time, &FDC_Migrate_Timei, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FDC_Migrate_Return, &FDC_Migrate_Returni, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FDC_Migrate_Period, &FDC_Migrate_Periodi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FDC_FSM, &FDC_FSMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FDC_FSMG, &FDC_FSMGi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FDC_ReturnStock, &FDC_ReturnStocki, &counter, verifcounter);

	counter = (int)(bm->SP_prms[FDO_id][num_migrate_id]); 
	verifcounter = counter;
	readkeyprm_darray_checked(infile, no_checking, jFDO_Migrate_Time, &jFDO_Migrate_Timei, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFDO_Migrate_Return, &jFDO_Migrate_Returni, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFDO_Migrate_Period, &jFDO_Migrate_Periodi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFDO_FSM, &jFDO_FSMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFDO_FSMG, &jFDO_FSMGi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFDO_ReturnStock, &jFDO_ReturnStocki, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FDO_Migrate_Time, &FDO_Migrate_Timei, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FDO_Migrate_Return, &FDO_Migrate_Returni, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FDO_Migrate_Period, &FDO_Migrate_Periodi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FDO_FSM, &FDO_FSMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FDO_FSMG, &FDO_FSMGi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FDO_ReturnStock, &FDO_ReturnStocki, &counter, verifcounter);
	
	counter = (int)(bm->SP_prms[FDE_id][num_migrate_id]); 
	verifcounter = counter;
	readkeyprm_darray_checked(infile, no_checking, jFDE_Migrate_Time, &jFDE_Migrate_Timei, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFDE_Migrate_Return, &jFDE_Migrate_Returni, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFDE_Migrate_Period, &jFDE_Migrate_Periodi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFDE_FSM, &jFDE_FSMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFDE_FSMG, &jFDE_FSMGi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFDE_ReturnStock, &jFDE_ReturnStocki, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FDE_Migrate_Time, &FDE_Migrate_Timei, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FDE_Migrate_Return, &FDE_Migrate_Returni, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FDE_Migrate_Period, &FDE_Migrate_Periodi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FDE_FSM, &FDE_FSMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FDE_FSMG, &FDE_FSMGi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FDE_ReturnStock, &FDE_ReturnStocki, &counter, verifcounter);

	counter = (int)(bm->SP_prms[FDF_id][num_migrate_id]); 
	verifcounter = counter;
	readkeyprm_darray_checked(infile, no_checking, jFDF_Migrate_Time, &jFDF_Migrate_Timei, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFDF_Migrate_Return, &jFDF_Migrate_Returni, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFDF_Migrate_Period, &jFDF_Migrate_Periodi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFDF_FSM, &jFDF_FSMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFDF_FSMG, &jFDF_FSMGi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFDF_ReturnStock, &jFDF_ReturnStocki, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FDF_Migrate_Time, &FDF_Migrate_Timei, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FDF_Migrate_Return, &FDF_Migrate_Returni, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FDF_Migrate_Period, &FDF_Migrate_Periodi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FDF_FSM, &FDF_FSMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FDF_FSMG, &FDF_FSMGi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FDF_ReturnStock, &FDF_ReturnStocki, &counter, verifcounter);

	counter = (int)(bm->SP_prms[FDP_id][num_migrate_id]); 
	verifcounter = counter;
	readkeyprm_darray_checked(infile, no_checking, jFDP_Migrate_Time, &jFDP_Migrate_Timei, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFDP_Migrate_Return, &jFDP_Migrate_Returni, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFDP_Migrate_Period, &jFDP_Migrate_Periodi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFDP_FSM, &jFDP_FSMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFDP_FSMG, &jFDP_FSMGi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFDP_ReturnStock, &jFDP_ReturnStocki, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FDP_Migrate_Time, &FDP_Migrate_Timei, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FDP_Migrate_Return, &FDP_Migrate_Returni, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FDP_Migrate_Period, &FDP_Migrate_Periodi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FDP_FSM, &FDP_FSMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FDP_FSMG, &FDP_FSMGi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FDP_ReturnStock, &FDP_ReturnStocki, &counter, verifcounter);

	counter = (int)(bm->SP_prms[FDM_id][num_migrate_id]); 
	verifcounter = counter;
	readkeyprm_darray_checked(infile, no_checking, jFDM_Migrate_Time, &jFDM_Migrate_Timei, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFDM_Migrate_Return, &jFDM_Migrate_Returni, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFDM_Migrate_Period, &jFDM_Migrate_Periodi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFDM_FSM, &jFDM_FSMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFDM_FSMG, &jFDM_FSMGi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jFDM_ReturnStock, &jFDM_ReturnStocki, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FDM_Migrate_Time, &FDM_Migrate_Timei, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FDM_Migrate_Return, &FDM_Migrate_Returni, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FDM_Migrate_Period, &FDM_Migrate_Periodi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FDM_FSM, &FDM_FSMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FDM_FSMG, &FDM_FSMGi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, FDM_ReturnStock, &FDM_ReturnStocki, &counter, verifcounter);

	counter = (int)(bm->SP_prms[SHD_id][num_migrate_id]); 
	verifcounter = counter;
	readkeyprm_darray_checked(infile, no_checking, jSHD_Migrate_Time, &jSHD_Migrate_Timei, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jSHD_Migrate_Return, &jSHD_Migrate_Returni, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jSHD_Migrate_Period, &jSHD_Migrate_Periodi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jSHD_FSM, &jSHD_FSMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jSHD_FSMG, &jSHD_FSMGi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jSHD_ReturnStock, &jSHD_ReturnStocki, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, SHD_Migrate_Time, &SHD_Migrate_Timei, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, SHD_Migrate_Return, &SHD_Migrate_Returni, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, SHD_Migrate_Period, &SHD_Migrate_Periodi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, SHD_FSM, &SHD_FSMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, SHD_FSMG, &SHD_FSMGi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, SHD_ReturnStock, &SHD_ReturnStocki, &counter, verifcounter);

	counter = (int)(bm->SP_prms[SHC_id][num_migrate_id]); 
	verifcounter = counter;
	readkeyprm_darray_checked(infile, no_checking, jSHC_Migrate_Time, &jSHC_Migrate_Timei, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jSHC_Migrate_Return, &jSHC_Migrate_Returni, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jSHC_Migrate_Period, &jSHC_Migrate_Periodi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jSHC_FSM, &jSHC_FSMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jSHC_FSMG, &jSHC_FSMGi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jSHC_ReturnStock, &jSHC_ReturnStocki, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, SHC_Migrate_Time, &SHC_Migrate_Timei, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, SHC_Migrate_Return, &SHC_Migrate_Returni, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, SHC_Migrate_Period, &SHC_Migrate_Periodi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, SHC_FSM, &SHC_FSMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, SHC_FSMG, &SHC_FSMGi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, SHC_ReturnStock, &SHC_ReturnStocki, &counter, verifcounter);

	counter = (int)(bm->SP_prms[SHP_id][num_migrate_id]); 
	verifcounter = counter;
	readkeyprm_darray_checked(infile, no_checking, jSHP_Migrate_Time, &jSHP_Migrate_Timei, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jSHP_Migrate_Return, &jSHP_Migrate_Returni, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jSHP_Migrate_Period, &jSHP_Migrate_Periodi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jSHP_FSM, &jSHP_FSMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jSHP_FSMG, &jSHP_FSMGi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jSHP_ReturnStock, &jSHP_ReturnStocki, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, SHP_Migrate_Time, &SHP_Migrate_Timei, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, SHP_Migrate_Return, &SHP_Migrate_Returni, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, SHP_Migrate_Period, &SHP_Migrate_Periodi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, SHP_FSM, &SHP_FSMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, SHP_FSMG, &SHP_FSMGi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, SHP_ReturnStock, &SHP_ReturnStocki, &counter, verifcounter);
	
	counter = (int)(bm->SP_prms[SHB_id][num_migrate_id]); 
	verifcounter = counter;
	readkeyprm_darray_checked(infile, no_checking, jSHB_Migrate_Time, &jSHB_Migrate_Timei, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jSHB_Migrate_Return, &jSHB_Migrate_Returni, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jSHB_Migrate_Period, &jSHB_Migrate_Periodi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jSHB_FSM, &jSHB_FSMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jSHB_FSMG, &jSHB_FSMGi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jSHB_ReturnStock, &jSHB_ReturnStocki, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, SHB_Migrate_Time, &SHB_Migrate_Timei, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, SHB_Migrate_Return, &SHB_Migrate_Returni, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, SHB_Migrate_Period, &SHB_Migrate_Periodi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, SHB_FSM, &SHB_FSMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, SHB_FSMG, &SHB_FSMGi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, SHB_ReturnStock, &SHB_ReturnStocki, &counter, verifcounter);

	counter = (int)(bm->SP_prms[SHR_id][num_migrate_id]); 
	verifcounter = counter;
	readkeyprm_darray_checked(infile, no_checking, jSHR_Migrate_Time, &jSHR_Migrate_Timei, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jSHR_Migrate_Return, &jSHR_Migrate_Returni, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jSHR_Migrate_Period, &jSHR_Migrate_Periodi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jSHR_FSM, &jSHR_FSMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jSHR_FSMG, &jSHR_FSMGi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jSHR_ReturnStock, &jSHR_ReturnStocki, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, SHR_Migrate_Time, &SHR_Migrate_Timei, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, SHR_Migrate_Return, &SHR_Migrate_Returni, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, SHR_Migrate_Period, &SHR_Migrate_Periodi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, SHR_FSM, &SHR_FSMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, SHR_FSMG, &SHR_FSMGi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, SHR_ReturnStock, &SHR_ReturnStocki, &counter, verifcounter);
	
	counter = (int)(bm->SP_prms[SSK_id][num_migrate_id]); 
	verifcounter = counter;
	readkeyprm_darray_checked(infile, no_checking, jSSK_Migrate_Time, &jSSK_Migrate_Timei, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jSSK_Migrate_Return, &jSSK_Migrate_Returni, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jSSK_Migrate_Period, &jSSK_Migrate_Periodi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jSSK_FSM, &jSSK_FSMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jSSK_FSMG, &jSSK_FSMGi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jSSK_ReturnStock, &jSSK_ReturnStocki, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, SSK_Migrate_Time, &SSK_Migrate_Timei, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, SSK_Migrate_Return, &SSK_Migrate_Returni, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, SSK_Migrate_Period, &SSK_Migrate_Periodi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, SSK_FSM, &SSK_FSMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, SSK_FSMG, &SSK_FSMGi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, SSK_ReturnStock, &SSK_ReturnStocki, &counter, verifcounter);

	counter = (int)(bm->SP_prms[SB_id][num_migrate_id]); 
	verifcounter = counter;
	readkeyprm_darray_checked(infile, no_checking, jSB_Migrate_Time, &jSB_Migrate_Timei, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jSB_Migrate_Return, &jSB_Migrate_Returni, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jSB_Migrate_Period, &jSB_Migrate_Periodi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jSB_FSM, &jSB_FSMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jSB_FSMG, &jSB_FSMGi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jSB_ReturnStock, &jSB_ReturnStocki, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, SB_Migrate_Time, &SB_Migrate_Timei, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, SB_Migrate_Return, &SB_Migrate_Returni, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, SB_Migrate_Period, &SB_Migrate_Periodi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, SB_FSM, &SB_FSMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, SB_FSMG, &SB_FSMGi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, SB_ReturnStock, &SB_ReturnStocki, &counter, verifcounter);
	
	counter = (int)(bm->SP_prms[SP_id][num_migrate_id]); 
	verifcounter = counter;
	readkeyprm_darray_checked(infile, no_checking, jSP_Migrate_Time, &jSP_Migrate_Timei, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jSP_Migrate_Return, &jSP_Migrate_Returni, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jSP_Migrate_Period, &jSP_Migrate_Periodi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jSP_FSM, &jSP_FSMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jSP_FSMG, &jSP_FSMGi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jSP_ReturnStock, &jSP_ReturnStocki, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, SP_Migrate_Time, &SP_Migrate_Timei, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, SP_Migrate_Return, &SP_Migrate_Returni, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, SP_Migrate_Period, &SP_Migrate_Periodi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, SP_FSM, &SP_FSMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, SP_FSMG, &SP_FSMGi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, SP_ReturnStock, &SP_ReturnStocki, &counter, verifcounter);

	counter = (int)(bm->SP_prms[REP_id][num_migrate_id]); 
	verifcounter = counter;
	readkeyprm_darray_checked(infile, no_checking, jREP_Migrate_Time, &jREP_Migrate_Timei, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jREP_Migrate_Return, &jREP_Migrate_Returni, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jREP_Migrate_Period, &jREP_Migrate_Periodi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jREP_FSM, &jREP_FSMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jREP_FSMG, &jREP_FSMGi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jREP_ReturnStock, &jREP_ReturnStocki, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, REP_Migrate_Time, &REP_Migrate_Timei, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, REP_Migrate_Return, &REP_Migrate_Returni, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, REP_Migrate_Period, &REP_Migrate_Periodi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, REP_FSM, &REP_FSMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, REP_FSMG, &REP_FSMGi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, REP_ReturnStock, &REP_ReturnStocki, &counter, verifcounter);
	
	counter = (int)(bm->SP_prms[PIN_id][num_migrate_id]); 
	verifcounter = counter;
	readkeyprm_darray_checked(infile, no_checking, jPIN_Migrate_Time, &jPIN_Migrate_Timei, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jPIN_Migrate_Return, &jPIN_Migrate_Returni, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jPIN_Migrate_Period, &jPIN_Migrate_Periodi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jPIN_FSM, &jPIN_FSMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jPIN_FSMG, &jPIN_FSMGi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jPIN_ReturnStock, &jPIN_ReturnStocki, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, PIN_Migrate_Time, &PIN_Migrate_Timei, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, PIN_Migrate_Return, &PIN_Migrate_Returni, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, PIN_Migrate_Period, &PIN_Migrate_Periodi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, PIN_FSM, &PIN_FSMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, PIN_FSMG, &PIN_FSMGi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, PIN_ReturnStock, &PIN_ReturnStocki, &counter, verifcounter);

	counter = (int)(bm->SP_prms[WDG_id][num_migrate_id]); 
	verifcounter = counter;
	readkeyprm_darray_checked(infile, no_checking, jWDG_Migrate_Time, &jWDG_Migrate_Timei, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jWDG_Migrate_Return, &jWDG_Migrate_Returni, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jWDG_Migrate_Period, &jWDG_Migrate_Periodi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jWDG_FSM, &jWDG_FSMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jWDG_FSMG, &jWDG_FSMGi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jWDG_ReturnStock, &jWDG_ReturnStocki, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, WDG_Migrate_Time, &WDG_Migrate_Timei, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, WDG_Migrate_Return, &WDG_Migrate_Returni, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, WDG_Migrate_Period, &WDG_Migrate_Periodi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, WDG_FSM, &WDG_FSMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, WDG_FSMG, &WDG_FSMGi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, WDG_ReturnStock, &WDG_ReturnStocki, &counter, verifcounter);
	
	counter = (int)(bm->SP_prms[WHB_id][num_migrate_id]); 
	verifcounter = counter;
	readkeyprm_darray_checked(infile, no_checking, jWHB_Migrate_Time, &jWHB_Migrate_Timei, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jWHB_Migrate_Return, &jWHB_Migrate_Returni, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jWHB_Migrate_Period, &jWHB_Migrate_Periodi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jWHB_FSM, &jWHB_FSMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jWHB_FSMG, &jWHB_FSMGi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jWHB_ReturnStock, &jWHB_ReturnStocki, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, WHB_Migrate_Time, &WHB_Migrate_Timei, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, WHB_Migrate_Return, &WHB_Migrate_Returni, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, WHB_Migrate_Period, &WHB_Migrate_Periodi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, WHB_FSM, &WHB_FSMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, WHB_FSMG, &WHB_FSMGi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, WHB_ReturnStock, &WHB_ReturnStocki, &counter, verifcounter);

	counter = (int)(bm->SP_prms[WHT_id][num_migrate_id]); 
	verifcounter = counter;
	readkeyprm_darray_checked(infile, no_checking, jWHT_Migrate_Time, &jWHT_Migrate_Timei, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jWHT_Migrate_Return, &jWHT_Migrate_Returni, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jWHT_Migrate_Period, &jWHT_Migrate_Periodi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jWHT_FSM, &jWHT_FSMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jWHT_FSMG, &jWHT_FSMGi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jWHT_ReturnStock, &jWHT_ReturnStocki, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, WHT_Migrate_Time, &WHT_Migrate_Timei, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, WHT_Migrate_Return, &WHT_Migrate_Returni, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, WHT_Migrate_Period, &WHT_Migrate_Periodi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, WHT_FSM, &WHT_FSMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, WHT_FSMG, &WHT_FSMGi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, WHT_ReturnStock, &WHT_ReturnStocki, &counter, verifcounter);
		
	counter = (int)(bm->SP_prms[WHS_id][num_migrate_id]); 
	verifcounter = counter;
	readkeyprm_darray_checked(infile, no_checking, jWHS_Migrate_Time, &jWHS_Migrate_Timei, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jWHS_Migrate_Return, &jWHS_Migrate_Returni, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jWHS_Migrate_Period, &jWHS_Migrate_Periodi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jWHS_FSM, &jWHS_FSMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jWHS_FSMG, &jWHS_FSMGi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jWHS_ReturnStock, &jWHS_ReturnStocki, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, WHS_Migrate_Time, &WHS_Migrate_Timei, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, WHS_Migrate_Return, &WHS_Migrate_Returni, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, WHS_Migrate_Period, &WHS_Migrate_Periodi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, WHS_FSM, &WHS_FSMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, WHS_FSMG, &WHS_FSMGi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, WHS_ReturnStock, &WHS_ReturnStocki, &counter, verifcounter);

	counter = (int)(bm->SP_prms[CEPguild_id][num_migrate_id]); 
	verifcounter = counter;
	readkeyprm_darray_checked(infile, no_checking, jCEP_Migrate_Time, &jCEP_Migrate_Timei, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jCEP_Migrate_Return, &jCEP_Migrate_Returni, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jCEP_Migrate_Period, &jCEP_Migrate_Periodi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jCEP_FSM, &jCEP_FSMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jCEP_FSMG, &jCEP_FSMGi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, CEP_Migrate_Time, &CEP_Migrate_Timei, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, CEP_Migrate_Return, &CEP_Migrate_Returni, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, CEP_Migrate_Period, &CEP_Migrate_Periodi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, CEP_FSM, &CEP_FSMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, CEP_FSMG, &CEP_FSMGi, &counter, verifcounter);

	for(sp=0; sp<counter; sp++){
		if(jCEP_Migrate_Time[sp] > jCEP_Migrate_Return[sp])
			warn("readModelBioParameter: You have jCEP leaving one year and returning the next. Note those beginning outside model domain not accounted for yet - need to add code for this.\n");
		if(CEP_Migrate_Time[sp] > CEP_Migrate_Return[sp])
			warn("readModelBioParameter: You have CEP leaving one year and returning the next. Note those beginning outside model domain not accounted for yet - need to add code for this.\n");
	}

	counter = (int)(bm->SP_prms[PWNguild_id][num_migrate_id]); 
	verifcounter = counter;
	readkeyprm_darray_checked(infile, no_checking, jPWN_Migrate_Time, &jPWN_Migrate_Timei, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jPWN_Migrate_Return, &jPWN_Migrate_Returni, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jPWN_Migrate_Period, &jPWN_Migrate_Periodi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jPWN_FSM, &jPWN_FSMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, jPWN_FSMG, &jPWN_FSMGi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, PWN_Migrate_Time, &PWN_Migrate_Timei, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, PWN_Migrate_Return, &PWN_Migrate_Returni, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, PWN_Migrate_Period, &PWN_Migrate_Periodi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, PWN_FSM, &PWN_FSMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, PWN_FSMG, &PWN_FSMGi, &counter, verifcounter);

	for(sp=0; sp<counter; sp++){
		if(jPWN_Migrate_Time[sp] > jPWN_Migrate_Return[sp])
			warn("readModelBioParameter: You have jPWN leaving one year and returning the next. Note those beginning outside model domain not accounted for yet - need to add code for this.\n");
		if(PWN_Migrate_Time[sp] > PWN_Migrate_Return[sp])
			warn("readModelBioParameter: You have PWN leaving one year and returning the next. Note those beginning outside model domain not accounted for yet - need to add code for this.\n");
	}
	
	k_migslow = readValue(bm->ecotest, 1, infile, no_checking, "k_migslow");
	
	printf("**");

	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_ZL, &MigIOBox_ZLi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_BML, &MigIOBox_BMLi, &numbox, bm->nbox);
	
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_FPLjuv, &MigIOBox_FPLjuvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_FPSjuv, &MigIOBox_FPSjuvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_FPOjuv, &MigIOBox_FPOjuvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_FVDjuv, &MigIOBox_FVDjuvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_FVVjuv, &MigIOBox_FVVjuvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_FVSjuv, &MigIOBox_FVSjuvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_FVBjuv, &MigIOBox_FVBjuvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_FVB2juv, &MigIOBox_FVBjuv2i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_FVTjuv, &MigIOBox_FVTjuvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_FVT2juv, &MigIOBox_FVTjuv2i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_FVOjuv, &MigIOBox_FVOjuvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_FVO2juv, &MigIOBox_FVOjuv2i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_FVO3juv, &MigIOBox_FVOjuv3i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_FMMjuv, &MigIOBox_FMMjuvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_FMNjuv, &MigIOBox_FMNjuvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_FBPjuv, &MigIOBox_FBPjuvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_FDDjuv, &MigIOBox_FDDjuvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_FDSjuv, &MigIOBox_FDSjuvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_FDBjuv, &MigIOBox_FDBjuvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_FDCjuv, &MigIOBox_FDCjuvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_FDOjuv, &MigIOBox_FDOjuvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_FDEjuv, &MigIOBox_FDEjuvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_FDFjuv, &MigIOBox_FDFjuvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_FDPjuv, &MigIOBox_FDPjuvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_FDMjuv, &MigIOBox_FDMjuvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_SHDjuv, &MigIOBox_SHDjuvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_SHCjuv, &MigIOBox_SHCjuvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_SHPjuv, &MigIOBox_SHPjuvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_SHP2juv, &MigIOBox_SHPjuv2i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_SHBjuv, &MigIOBox_SHBjuvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_SHRjuv, &MigIOBox_SHRjuvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_SSKjuv, &MigIOBox_SSKjuvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_SBjuv, &MigIOBox_SBjuvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_SPjuv, &MigIOBox_SPjuvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_REPjuv, &MigIOBox_REPjuvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_REP2juv, &MigIOBox_REPjuv2i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_PINjuv, &MigIOBox_PINjuvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_PIN2juv, &MigIOBox_PINjuv2i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_WDGjuv, &MigIOBox_WDGjuvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_WHBjuv, &MigIOBox_WHBjuvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_WHB2juv, &MigIOBox_WHBjuv2i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_WHTjuv, &MigIOBox_WHTjuvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_WHT2juv, &MigIOBox_WHTjuv2i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_WHSjuv, &MigIOBox_WHSjuvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_CEPjuv, &MigIOBox_CEPjuvi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_PWNjuv, &MigIOBox_PWNjuvi, &numbox, bm->nbox);
	
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_FPLad, &MigIOBox_FPLadi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_FPSad, &MigIOBox_FPSadi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_FPOad, &MigIOBox_FPOadi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_FVDad, &MigIOBox_FVDadi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_FVVad, &MigIOBox_FVVadi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_FVSad, &MigIOBox_FVSadi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_FVBad, &MigIOBox_FVBadi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_FVB2ad, &MigIOBox_FVBad2i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_FVTad, &MigIOBox_FVTadi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_FVT2ad, &MigIOBox_FVTad2i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_FVOad, &MigIOBox_FVOadi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_FVO2ad, &MigIOBox_FVOad2i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_FVO3ad, &MigIOBox_FVOad3i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_FMMad, &MigIOBox_FMMadi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_FMNad, &MigIOBox_FMNadi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_FBPad, &MigIOBox_FBPadi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_FDDad, &MigIOBox_FDDadi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_FDSad, &MigIOBox_FDSadi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_FDBad, &MigIOBox_FDBadi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_FDCad, &MigIOBox_FDCadi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_FDOad, &MigIOBox_FDOadi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_FDEad, &MigIOBox_FDEadi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_FDFad, &MigIOBox_FDFadi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_FDPad, &MigIOBox_FDPadi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_FDMad, &MigIOBox_FDMadi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_SHDad, &MigIOBox_SHDadi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_SHCad, &MigIOBox_SHCadi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_SHPad, &MigIOBox_SHPadi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_SHP2ad, &MigIOBox_SHPad2i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_SHBad, &MigIOBox_SHBadi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_SHRad, &MigIOBox_SHRadi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_SSKad, &MigIOBox_SSKadi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_SBad, &MigIOBox_SBadi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_SPad, &MigIOBox_SPadi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_REPad, &MigIOBox_REPadi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_REP2ad, &MigIOBox_REPad2i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_PINad, &MigIOBox_PINadi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_PIN2ad, &MigIOBox_PINad2i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_WDGad, &MigIOBox_WDGadi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_WHBad, &MigIOBox_WHBadi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_WHB2ad, &MigIOBox_WHBad2i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_WHTad, &MigIOBox_WHTadi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_WHT2ad, &MigIOBox_WHTad2i, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_WHSad, &MigIOBox_WHSadi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_CEPad, &MigIOBox_CEPadi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, MigIOBox_PWNad, &MigIOBox_PWNadi, &numbox, bm->nbox);
	
	/* Numbers of migrating groups beginning outside model domain */
	counter = K_num_inv_move;
	readkeyprm_darray_checked(infile, no_checking, KMIGa_INVERT, &KMIGa_INVERTi, &counter, K_num_inv_move);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_FPL, &KMIGa_FPLi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_FPS, &KMIGa_FPSi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_FPO, &KMIGa_FPOi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_FVD, &KMIGa_FVDi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_FVV, &KMIGa_FVVi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_FVS, &KMIGa_FVSi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_FVB, &KMIGa_FVBi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_FVT, &KMIGa_FVTi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_FVO, &KMIGa_FVOi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_FMM, &KMIGa_FMMi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_FMN, &KMIGa_FMNi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_FBP, &KMIGa_FBPi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_FDD, &KMIGa_FDDi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_FDS, &KMIGa_FDSi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_FDB, &KMIGa_FDBi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_FDC, &KMIGa_FDCi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_FDO, &KMIGa_FDOi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_FDE, &KMIGa_FDEi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_FDF, &KMIGa_FDFi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_FDP, &KMIGa_FDPi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_FDM, &KMIGa_FDMi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_SHD, &KMIGa_SHDi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_SHC, &KMIGa_SHCi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_SHP, &KMIGa_SHPi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_SHB, &KMIGa_SHBi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_SHR, &KMIGa_SHRi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_SSK, &KMIGa_SSKi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_SB, &KMIGa_SBi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_SP, &KMIGa_SPi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_REP, &KMIGa_REPi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_PIN, &KMIGa_PINi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_WDG, &KMIGa_WDGi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_WHB, &KMIGa_WHBi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_WHT, &KMIGa_WHTi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_WHS, &KMIGa_WHSi, &cohort, bm->K_num_cohorts);

	/* Reserve weight of migrating groups beginning outside model domain */
	readkeyprm_darray_checked(infile, no_checking, KMIGa_FPLrn, &KMIGa_FPLrni, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_FPSrn, &KMIGa_FPSrni, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_FPOrn, &KMIGa_FPOrni, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_FVDrn, &KMIGa_FVDrni, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_FVVrn, &KMIGa_FVVrni, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_FVSrn, &KMIGa_FVSrni, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_FVBrn, &KMIGa_FVBrni, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_FVTrn, &KMIGa_FVTrni, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_FVOrn, &KMIGa_FVOrni, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_FMMrn, &KMIGa_FMMrni, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_FMNrn, &KMIGa_FMNrni, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_FBPrn, &KMIGa_FBPrni, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_FDDrn, &KMIGa_FDDrni, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_FDSrn, &KMIGa_FDSrni, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_FDBrn, &KMIGa_FDBrni, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_FDCrn, &KMIGa_FDCrni, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_FDOrn, &KMIGa_FDOrni, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_FDErn, &KMIGa_FDErni, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_FDFrn, &KMIGa_FDFrni, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_FDPrn, &KMIGa_FDPrni, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_FDMrn, &KMIGa_FDMrni, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_SHDrn, &KMIGa_SHDrni, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_SHCrn, &KMIGa_SHCrni, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_SHPrn, &KMIGa_SHPrni, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_SHBrn, &KMIGa_SHBrni, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_SHRrn, &KMIGa_SHRrni, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_SSKrn, &KMIGa_SSKrni, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_SBrn, &KMIGa_SBrni, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_SPrn, &KMIGa_SPrni, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_REPrn, &KMIGa_REPrni, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_PINrn, &KMIGa_PINrni, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_WDGrn, &KMIGa_WDGrni, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_WHBrn, &KMIGa_WHBrni, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_WHTrn, &KMIGa_WHTrni, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_WHSrn, &KMIGa_WHSrni, &cohort, bm->K_num_cohorts);
	
	/* Structural weight of migrating groups beginning outside model domain */
	readkeyprm_darray_checked(infile, no_checking, KMIGa_FPLsn, &KMIGa_FPLsni, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_FPSsn, &KMIGa_FPSsni, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_FPOsn, &KMIGa_FPOsni, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_FVDsn, &KMIGa_FVDsni, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_FVVsn, &KMIGa_FVVsni, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_FVSsn, &KMIGa_FVSsni, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_FVBsn, &KMIGa_FVBsni, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_FVTsn, &KMIGa_FVTsni, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_FVOsn, &KMIGa_FVOsni, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_FMMsn, &KMIGa_FMMsni, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_FMNsn, &KMIGa_FMNsni, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_FBPsn, &KMIGa_FBPsni, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_FDDsn, &KMIGa_FDDsni, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_FDSsn, &KMIGa_FDSsni, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_FDBsn, &KMIGa_FDBsni, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_FDCsn, &KMIGa_FDCsni, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_FDOsn, &KMIGa_FDOsni, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_FDEsn, &KMIGa_FDEsni, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_FDFsn, &KMIGa_FDFsni, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_FDPsn, &KMIGa_FDPsni, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_FDMsn, &KMIGa_FDMsni, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_SHDsn, &KMIGa_SHDsni, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_SHCsn, &KMIGa_SHCsni, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_SHPsn, &KMIGa_SHPsni, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_SHBsn, &KMIGa_SHBsni, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_SHRsn, &KMIGa_SHRsni, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_SSKsn, &KMIGa_SSKsni, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_SBsn, &KMIGa_SBsni, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_SPsn, &KMIGa_SPsni, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_REPsn, &KMIGa_REPsni, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_PINsn, &KMIGa_PINsni, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_WDGsn, &KMIGa_WDGsni, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_WHBsn, &KMIGa_WHBsni, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_WHTsn, &KMIGa_WHTsni, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, KMIGa_WHSsn, &KMIGa_WHSsni, &cohort, bm->K_num_cohorts);
	
	/* Horizontal stock structure - integer per per indicating which stock unit is in 
	(starting from 1 and increasing to a maximum of n = bm->K_num_stocks_per_sp) */
	readkeyprm_darray_checked(infile, integer_check, FPL_stock_struct, &FPL_stock_structi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, integer_check, FPS_stock_struct, &FPS_stock_structi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, integer_check, FPO_stock_struct, &FPO_stock_structi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, integer_check, FVD_stock_struct, &FVD_stock_structi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, integer_check, FVV_stock_struct, &FVV_stock_structi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, integer_check, FVS_stock_struct, &FVS_stock_structi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, integer_check, FVT_stock_struct, &FVT_stock_structi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, integer_check, FVO_stock_struct, &FVO_stock_structi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, integer_check, FVB_stock_struct, &FVB_stock_structi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, integer_check, FMM_stock_struct, &FMM_stock_structi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, integer_check, FMN_stock_struct, &FMN_stock_structi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, integer_check, FBP_stock_struct, &FBP_stock_structi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, integer_check, FDD_stock_struct, &FDD_stock_structi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, integer_check, FDS_stock_struct, &FDS_stock_structi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, integer_check, FDB_stock_struct, &FDB_stock_structi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, integer_check, FDC_stock_struct, &FDC_stock_structi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, integer_check, FDO_stock_struct, &FDO_stock_structi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, integer_check, FDE_stock_struct, &FDE_stock_structi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, integer_check, FDF_stock_struct, &FDF_stock_structi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, integer_check, FDP_stock_struct, &FDP_stock_structi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, integer_check, FDM_stock_struct, &FDM_stock_structi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, integer_check, SHD_stock_struct, &SHD_stock_structi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, integer_check, SHC_stock_struct, &SHC_stock_structi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, integer_check, SHP_stock_struct, &SHP_stock_structi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, integer_check, SHB_stock_struct, &SHB_stock_structi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, integer_check, SHR_stock_struct, &SHR_stock_structi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, integer_check, SSK_stock_struct, &SSK_stock_structi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, integer_check, SB_stock_struct, &SB_stock_structi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, integer_check, SP_stock_struct, &SP_stock_structi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, integer_check, REP_stock_struct, &REP_stock_structi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, integer_check, PIN_stock_struct, &PIN_stock_structi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, integer_check, WDG_stock_struct, &WDG_stock_structi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, integer_check, WHB_stock_struct, &WHB_stock_structi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, integer_check, WHT_stock_struct, &WHT_stock_structi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, integer_check, WHS_stock_struct, &WHS_stock_structi, &numbox, bm->nbox);
	
	/* Vertical stock structure */
	readkeyprm_darray_checked(infile, integer_check, FPL_vert_stock_struct, &FPL_vert_stock_structi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, integer_check, FPS_vert_stock_struct, &FPS_vert_stock_structi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, integer_check, FPO_vert_stock_struct, &FPO_vert_stock_structi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, integer_check, FVD_vert_stock_struct, &FVD_vert_stock_structi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, integer_check, FVV_vert_stock_struct, &FVV_vert_stock_structi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, integer_check, FVS_vert_stock_struct, &FVS_vert_stock_structi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, integer_check, FVT_vert_stock_struct, &FVT_vert_stock_structi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, integer_check, FVO_vert_stock_struct, &FVO_vert_stock_structi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, integer_check, FVB_vert_stock_struct, &FVB_vert_stock_structi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, integer_check, FMM_vert_stock_struct, &FMM_vert_stock_structi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, integer_check, FMN_vert_stock_struct, &FMN_vert_stock_structi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, integer_check, FBP_vert_stock_struct, &FBP_vert_stock_structi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, integer_check, FDD_vert_stock_struct, &FDD_vert_stock_structi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, integer_check, FDS_vert_stock_struct, &FDS_vert_stock_structi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, integer_check, FDB_vert_stock_struct, &FDB_vert_stock_structi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, integer_check, FDC_vert_stock_struct, &FDC_vert_stock_structi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, integer_check, FDO_vert_stock_struct, &FDO_vert_stock_structi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, integer_check, FDE_vert_stock_struct, &FDE_vert_stock_structi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, integer_check, FDF_vert_stock_struct, &FDF_vert_stock_structi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, integer_check, FDP_vert_stock_struct, &FDP_vert_stock_structi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, integer_check, FDM_vert_stock_struct, &FDM_vert_stock_structi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, integer_check, SHD_vert_stock_struct, &SHD_vert_stock_structi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, integer_check, SHC_vert_stock_struct, &SHC_vert_stock_structi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, integer_check, SHP_vert_stock_struct, &SHP_vert_stock_structi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, integer_check, SHB_vert_stock_struct, &SHB_vert_stock_structi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, integer_check, SHR_vert_stock_struct, &SHR_vert_stock_structi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, integer_check, SSK_vert_stock_struct, &SSK_vert_stock_structi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, integer_check, SB_vert_stock_struct, &SB_vert_stock_structi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, integer_check, SP_vert_stock_struct, &SP_vert_stock_structi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, integer_check, REP_vert_stock_struct, &REP_vert_stock_structi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, integer_check, PIN_vert_stock_struct, &PIN_vert_stock_structi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, integer_check, WDG_vert_stock_struct, &WDG_vert_stock_structi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, integer_check, WHB_vert_stock_struct, &WHB_vert_stock_structi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, integer_check, WHT_vert_stock_struct, &WHT_vert_stock_structi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, integer_check, WHS_vert_stock_struct, &WHS_vert_stock_structi, &numlayer, bm->wcnz);

	/** Feeding and growth **********************************************************************************************/ 
	
	/* Fish body form and aging details */
	X_RS = readValue(bm->ecotest, 1, infile, no_checking, "X_RS");
	Kthresh1 = readValue(bm->ecotest, 1, infile, no_checking, "Kthresh1");
	Kthresh2 = readValue(bm->ecotest, 1, infile, no_checking, "Kthresh1");
	KHTD = readValue(bm->ecotest, 1, infile, no_checking, "KHTD");
	KHTI = readValue(bm->ecotest, 1, infile, no_checking, "KHTI");
	
/* Food preferences and availabilty */
	counter = bm->K_num_tot_sp;
	
	readkeyprm_darray_checked(infile, proportion_check, pPREY1FPS1, &pPREY1FPS1i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY2FPS1, &pPREY2FPS1i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY1FPS2, &pPREY1FPS2i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY2FPS2, &pPREY2FPS2i, &counter, bm->K_num_tot_sp);
	
	readkeyprm_darray_checked(infile, proportion_check, pPREY1FPL1, &pPREY1FPL1i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY2FPL1, &pPREY2FPL1i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY1FPL2, &pPREY1FPL2i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY2FPL2, &pPREY2FPL2i, &counter, bm->K_num_tot_sp);
	
	readkeyprm_darray_checked(infile, proportion_check, pPREY1FPO1, &pPREY1FPO1i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY2FPO1, &pPREY2FPO1i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY1FPO2, &pPREY1FPO2i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY2FPO2, &pPREY2FPO2i, &counter, bm->K_num_tot_sp);
	
	readkeyprm_darray_checked(infile, proportion_check, pPREY1FVD1, &pPREY1FVD1i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY2FVD1, &pPREY2FVD1i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY1FVD2, &pPREY1FVD2i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY2FVD2, &pPREY2FVD2i, &counter, bm->K_num_tot_sp);
	
	readkeyprm_darray_checked(infile, proportion_check, pPREY1FVV1, &pPREY1FVV1i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY2FVV1, &pPREY2FVV1i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY1FVV2, &pPREY1FVV2i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY2FVV2, &pPREY2FVV2i, &counter, bm->K_num_tot_sp);
	
	readkeyprm_darray_checked(infile, proportion_check, pPREY1FVS1, &pPREY1FVS1i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY2FVS1, &pPREY2FVS1i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY1FVS2, &pPREY1FVS2i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY2FVS2, &pPREY2FVS2i, &counter, bm->K_num_tot_sp);
	
	readkeyprm_darray_checked(infile, proportion_check, pPREY1FVT1, &pPREY1FVT1i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY2FVT1, &pPREY2FVT1i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY1FVT2, &pPREY1FVT2i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY2FVT2, &pPREY2FVT2i, &counter, bm->K_num_tot_sp);
	
	readkeyprm_darray_checked(infile, proportion_check, pPREY1FVO1, &pPREY1FVO1i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY2FVO1, &pPREY2FVO1i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY1FVO2, &pPREY1FVO2i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY2FVO2, &pPREY2FVO2i, &counter, bm->K_num_tot_sp);
	
	readkeyprm_darray_checked(infile, proportion_check, pPREY1FVB1, &pPREY1FVB1i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY2FVB1, &pPREY2FVB1i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY1FVB2, &pPREY1FVB2i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY2FVB2, &pPREY2FVB2i, &counter, bm->K_num_tot_sp);
	
	readkeyprm_darray_checked(infile, proportion_check, pPREY1FMM1, &pPREY1FMM1i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY2FMM1, &pPREY2FMM1i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY1FMM2, &pPREY1FMM2i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY2FMM2, &pPREY2FMM2i, &counter, bm->K_num_tot_sp);
	
	readkeyprm_darray_checked(infile, proportion_check, pPREY1FMN1, &pPREY1FMN1i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY2FMN1, &pPREY2FMN1i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY1FMN2, &pPREY1FMN2i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY2FMN2, &pPREY2FMN2i, &counter, bm->K_num_tot_sp);
	
	readkeyprm_darray_checked(infile, proportion_check, pPREY1FBP1, &pPREY1FBP1i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY2FBP1, &pPREY2FBP1i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY1FBP2, &pPREY1FBP2i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY2FBP2, &pPREY2FBP2i, &counter, bm->K_num_tot_sp);
		
	readkeyprm_darray_checked(infile, proportion_check, pPREY1FDD1, &pPREY1FDD1i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY2FDD1, &pPREY2FDD1i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY1FDD2, &pPREY1FDD2i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY2FDD2, &pPREY2FDD2i, &counter, bm->K_num_tot_sp);
	
	readkeyprm_darray_checked(infile, proportion_check, pPREY1FDS1, &pPREY1FDS1i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY2FDS1, &pPREY2FDS1i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY1FDS2, &pPREY1FDS2i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY2FDS2, &pPREY2FDS2i, &counter, bm->K_num_tot_sp);
	
	readkeyprm_darray_checked(infile, proportion_check, pPREY1FDB1, &pPREY1FDB1i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY2FDB1, &pPREY2FDB1i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY1FDB2, &pPREY1FDB2i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY2FDB2, &pPREY2FDB2i, &counter, bm->K_num_tot_sp);

	readkeyprm_darray_checked(infile, proportion_check, pPREY1FDC1, &pPREY1FDC1i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY2FDC1, &pPREY2FDC1i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY1FDC2, &pPREY1FDC2i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY2FDC2, &pPREY2FDC2i, &counter, bm->K_num_tot_sp);
	
	readkeyprm_darray_checked(infile, proportion_check, pPREY1FDO1, &pPREY1FDO1i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY2FDO1, &pPREY2FDO1i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY1FDO2, &pPREY1FDO2i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY2FDO2, &pPREY2FDO2i, &counter, bm->K_num_tot_sp);

	readkeyprm_darray_checked(infile, proportion_check, pPREY1FDE1, &pPREY1FDE1i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY2FDE1, &pPREY2FDE1i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY1FDE2, &pPREY1FDE2i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY2FDE2, &pPREY2FDE2i, &counter, bm->K_num_tot_sp);

	readkeyprm_darray_checked(infile, proportion_check, pPREY1FDF1, &pPREY1FDF1i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY2FDF1, &pPREY2FDF1i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY1FDF2, &pPREY1FDF2i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY2FDF2, &pPREY2FDF2i, &counter, bm->K_num_tot_sp);

	readkeyprm_darray_checked(infile, proportion_check, pPREY1FDP1, &pPREY1FDP1i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY2FDP1, &pPREY2FDP1i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY1FDP2, &pPREY1FDP2i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY2FDP2, &pPREY2FDP2i, &counter, bm->K_num_tot_sp);

	readkeyprm_darray_checked(infile, proportion_check, pPREY1FDM1, &pPREY1FDM1i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY2FDM1, &pPREY2FDM1i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY1FDM2, &pPREY1FDM2i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY2FDM2, &pPREY2FDM2i, &counter, bm->K_num_tot_sp);

	printf("**");
	
	readkeyprm_darray_checked(infile, proportion_check, pPREY1SHD1, &pPREY1SHD1i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY2SHD1, &pPREY2SHD1i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY1SHD2, &pPREY1SHD2i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY2SHD2, &pPREY2SHD2i, &counter, bm->K_num_tot_sp);
	
	readkeyprm_darray_checked(infile, proportion_check, pPREY1SHC1, &pPREY1SHC1i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY2SHC1, &pPREY2SHC1i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY1SHC2, &pPREY1SHC2i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY2SHC2, &pPREY2SHC2i, &counter, bm->K_num_tot_sp);
	
	readkeyprm_darray_checked(infile, proportion_check, pPREY1SHP1, &pPREY1SHP1i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY2SHP1, &pPREY2SHP1i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY1SHP2, &pPREY1SHP2i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY2SHP2, &pPREY2SHP2i, &counter, bm->K_num_tot_sp);
	
	readkeyprm_darray_checked(infile, proportion_check, pPREY1SHB1, &pPREY1SHB1i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY2SHB1, &pPREY2SHB1i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY1SHB2, &pPREY1SHB2i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY2SHB2, &pPREY2SHB2i, &counter, bm->K_num_tot_sp);
	
	readkeyprm_darray_checked(infile, proportion_check, pPREY1SHR1, &pPREY1SHR1i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY2SHR1, &pPREY2SHR1i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY1SHR2, &pPREY1SHR2i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY2SHR2, &pPREY2SHR2i, &counter, bm->K_num_tot_sp);
	
	readkeyprm_darray_checked(infile, proportion_check, pPREY1SSK1, &pPREY1SSK1i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY2SSK1, &pPREY2SSK1i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY1SSK2, &pPREY1SSK2i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY2SSK2, &pPREY2SSK2i, &counter, bm->K_num_tot_sp);
	
	readkeyprm_darray_checked(infile, proportion_check, pPREY1SB1, &pPREY1SB1i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY2SB1, &pPREY2SB1i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY1SB2, &pPREY1SB2i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY2SB2, &pPREY2SB2i, &counter, bm->K_num_tot_sp);
	
	readkeyprm_darray_checked(infile, proportion_check, pPREY1SP1, &pPREY1SP1i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY2SP1, &pPREY2SP1i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY1SP2, &pPREY1SP2i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY2SP2, &pPREY2SP2i, &counter, bm->K_num_tot_sp);
	
	readkeyprm_darray_checked(infile, proportion_check, pPREY1REP1, &pPREY1REP1i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY2REP1, &pPREY2REP1i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY1REP2, &pPREY1REP2i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY2REP2, &pPREY2REP2i, &counter, bm->K_num_tot_sp);
	
	readkeyprm_darray_checked(infile, proportion_check, pPREY1PIN1, &pPREY1PIN1i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY2PIN1, &pPREY2PIN1i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY1PIN2, &pPREY1PIN2i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY2PIN2, &pPREY2PIN2i, &counter, bm->K_num_tot_sp);
	
	readkeyprm_darray_checked(infile, proportion_check, pPREY1WHB1, &pPREY1WHB1i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY2WHB1, &pPREY2WHB1i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY1WHB2, &pPREY1WHB2i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY2WHB2, &pPREY2WHB2i, &counter, bm->K_num_tot_sp);
	
	readkeyprm_darray_checked(infile, proportion_check, pPREY1WHT1, &pPREY1WHT1i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY2WHT1, &pPREY2WHT1i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY1WHT2, &pPREY1WHT2i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY2WHT2, &pPREY2WHT2i, &counter, bm->K_num_tot_sp);
	
	readkeyprm_darray_checked(infile, proportion_check, pPREY1WHS1, &pPREY1WHS1i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY2WHS1, &pPREY2WHS1i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY1WHS2, &pPREY1WHS2i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY2WHS2, &pPREY2WHS2i, &counter, bm->K_num_tot_sp);

	readkeyprm_darray_checked(infile, proportion_check, pPREY1WDG1, &pPREY1WDG1i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY2WDG1, &pPREY2WDG1i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY1WDG2, &pPREY1WDG2i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREY2WDG2, &pPREY2WDG2i, &counter, bm->K_num_tot_sp);
	
	printf("**");
	
	readkeyprm_darray_checked(infile, proportion_check, pPREYZG, &pPREYZGi, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREYZL, &pPREYZLi, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREYZM, &pPREYZMi, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREYZS, &pPREYZSi, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREYDF, &pPREYDFi, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREYBD, &pPREYBDi, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREYBO, &pPREYBOi, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREYBC, &pPREYBCi, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREYBFS, &pPREYBFSi, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREYBFF, &pPREYBFFi, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREYBFD, &pPREYBFDi, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREYBMS, &pPREYBMSi, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREYBML, &pPREYBMLi, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREYBMD, &pPREYBMDi, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREYBG, &pPREYBGi, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREYCEP1, &pPREYCEP1i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREYCEP2, &pPREYCEP2i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREYPWN1, &pPREYPWN1i, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pPREYPWN2, &pPREYPWN2i, &counter, bm->K_num_tot_sp);
	
	readkeyprm_darray_checked(infile, proportion_check, p_ZGFVD, &p_ZGFVDi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_ZLFVD, &p_ZLFVDi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_ZMFVD, &p_ZMFVDi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BCFVD, &p_BCFVDi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BDFVD, &p_BDFVDi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BFFVD, &p_BFFVDi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BFSFVD, &p_BFSFVDi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BGFVD, &p_BGFVDi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BMFVD, &p_BMFVDi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BMLFVD, &p_BMLFVDi, &cohort, bm->K_num_cohorts);
	
	readkeyprm_darray_checked(infile, proportion_check, p_ZGFVV, &p_ZGFVVi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_ZLFVV, &p_ZLFVVi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_ZMFVV, &p_ZMFVVi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BCFVV, &p_BCFVVi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BDFVV, &p_BDFVVi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BFFVV, &p_BFFVVi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BFSFVV, &p_BFSFVVi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BGFVV, &p_BGFVVi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BMFVV, &p_BMFVVi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BMLFVV, &p_BMLFVVi, &cohort, bm->K_num_cohorts);
	
	readkeyprm_darray_checked(infile, proportion_check, p_ZGFVS, &p_ZGFVSi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_ZLFVS, &p_ZLFVSi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_ZMFVS, &p_ZMFVSi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BCFVS, &p_BCFVSi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BDFVS, &p_BDFVSi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BFFVS, &p_BFFVSi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BFSFVS, &p_BFSFVSi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BGFVS, &p_BGFVSi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BMFVS, &p_BMFVSi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BMLFVS, &p_BMLFVSi, &cohort, bm->K_num_cohorts);
	
	readkeyprm_darray_checked(infile, proportion_check, p_ZGFVB, &p_ZGFVBi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_ZLFVB, &p_ZLFVBi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_ZMFVB, &p_ZMFVBi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BCFVB, &p_BCFVBi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BDFVB, &p_BDFVBi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BFFVB, &p_BFFVBi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BFSFVB, &p_BFSFVBi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BGFVB, &p_BGFVBi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BMFVB, &p_BMFVBi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BMLFVB, &p_BMLFVBi, &cohort, bm->K_num_cohorts);
	
	readkeyprm_darray_checked(infile, proportion_check, p_ZGFVT, &p_ZGFVTi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_ZLFVT, &p_ZLFVTi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_ZMFVT, &p_ZMFVTi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BCFVT, &p_BCFVTi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BDFVT, &p_BDFVTi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BFFVT, &p_BFFVTi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BFSFVT, &p_BFSFVTi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BGFVT, &p_BGFVTi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BMFVT, &p_BMFVTi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BMLFVT, &p_BMLFVTi, &cohort, bm->K_num_cohorts);
	
	readkeyprm_darray_checked(infile, proportion_check, p_ZGFVO, &p_ZGFVOi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_ZLFVO, &p_ZLFVOi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_ZMFVO, &p_ZMFVOi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BCFVO, &p_BCFVOi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BDFVO, &p_BDFVOi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BFFVO, &p_BFFVOi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BFSFVO, &p_BFSFVOi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BGFVO, &p_BGFVOi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BMFVO, &p_BMFVOi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BMLFVO, &p_BMLFVOi, &cohort, bm->K_num_cohorts);
	
	readkeyprm_darray_checked(infile, proportion_check, p_ZGFMM, &p_ZGFMMi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_ZLFMM, &p_ZLFMMi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_ZMFMM, &p_ZMFMMi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BCFMM, &p_BCFMMi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BDFMM, &p_BDFMMi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BFFMM, &p_BFFMMi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BFSFMM, &p_BFSFMMi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BGFMM, &p_BGFMMi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BMFMM, &p_BMFMMi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BMLFMM, &p_BMLFMMi, &cohort, bm->K_num_cohorts);
	
	readkeyprm_darray_checked(infile, proportion_check, p_ZGFDD, &p_ZGFDDi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_ZLFDD, &p_ZLFDDi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_ZMFDD, &p_ZMFDDi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BCFDD, &p_BCFDDi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BDFDD, &p_BDFDDi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BFFDD, &p_BFFDDi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BFSFDD, &p_BFSFDDi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BGFDD, &p_BGFDDi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BMFDD, &p_BMFDDi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BMLFDD, &p_BMLFDDi, &cohort, bm->K_num_cohorts);
	
	readkeyprm_darray_checked(infile, proportion_check, p_ZGFDS, &p_ZGFDSi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_ZLFDS, &p_ZLFDSi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_ZMFDS, &p_ZMFDSi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BCFDS, &p_BCFDSi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BDFDS, &p_BDFDSi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BFFDS, &p_BFFDSi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BFSFDS, &p_BFSFDSi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BGFDS, &p_BGFDSi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BMFDS, &p_BMFDSi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BMLFDS, &p_BMLFDSi, &cohort, bm->K_num_cohorts);
	
	readkeyprm_darray_checked(infile, proportion_check, p_ZGFDB, &p_ZGFDBi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_ZLFDB, &p_ZLFDBi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_ZMFDB, &p_ZMFDBi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BCFDB, &p_BCFDBi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BDFDB, &p_BDFDBi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BFFDB, &p_BFFDBi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BFSFDB, &p_BFSFDBi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BGFDB, &p_BGFDBi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BMFDB, &p_BMFDBi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BMLFDB, &p_BMLFDBi, &cohort, bm->K_num_cohorts);
	
	readkeyprm_darray_checked(infile, proportion_check, p_ZGFDC, &p_ZGFDCi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_ZLFDC, &p_ZLFDCi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_ZMFDC, &p_ZMFDCi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BCFDC, &p_BCFDCi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BDFDC, &p_BDFDCi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BFFDC, &p_BFFDCi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BFSFDC, &p_BFSFDCi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BGFDC, &p_BGFDCi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BMFDC, &p_BMFDCi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BMLFDC, &p_BMLFDCi, &cohort, bm->K_num_cohorts);
	
	readkeyprm_darray_checked(infile, proportion_check, p_ZGFDO, &p_ZGFDOi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_ZLFDO, &p_ZLFDOi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_ZMFDO, &p_ZMFDOi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BCFDO, &p_BCFDOi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BDFDO, &p_BDFDOi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BFFDO, &p_BFFDOi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BFSFDO, &p_BFSFDOi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BGFDO, &p_BGFDOi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BMFDO, &p_BMFDOi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BMLFDO, &p_BMLFDOi, &cohort, bm->K_num_cohorts);
	
	readkeyprm_darray_checked(infile, proportion_check, p_ZGFDE, &p_ZGFDEi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_ZLFDE, &p_ZLFDEi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_ZMFDE, &p_ZMFDEi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BCFDE, &p_BCFDEi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BDFDE, &p_BDFDEi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BFFDE, &p_BFFDEi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BFSFDE, &p_BFSFDEi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BGFDE, &p_BGFDEi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BMFDE, &p_BMFDEi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BMLFDE, &p_BMLFDEi, &cohort, bm->K_num_cohorts);
	
	readkeyprm_darray_checked(infile, proportion_check, p_ZGFDF, &p_ZGFDFi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_ZLFDF, &p_ZLFDFi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_ZMFDF, &p_ZMFDFi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BCFDF, &p_BCFDFi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BDFDF, &p_BDFDFi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BFFDF, &p_BFFDFi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BFSFDF, &p_BFSFDFi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BGFDF, &p_BGFDFi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BMFDF, &p_BMFDFi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BMLFDF, &p_BMLFDFi, &cohort, bm->K_num_cohorts);
	
	readkeyprm_darray_checked(infile, proportion_check, p_ZGSHD, &p_ZGSHDi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_ZLSHD, &p_ZLSHDi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_ZMSHD, &p_ZMSHDi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BCSHD, &p_BCSHDi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BDSHD, &p_BDSHDi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BFSHD, &p_BFSHDi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BFSSHD, &p_BFSSHDi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BGSHD, &p_BGSHDi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BMSHD, &p_BMSHDi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BMLSHD, &p_BMLSHDi, &cohort, bm->K_num_cohorts);
	
	readkeyprm_darray_checked(infile, proportion_check, p_ZGSHC, &p_ZGSHCi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_ZLSHC, &p_ZLSHCi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_ZMSHC, &p_ZMSHCi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BCSHC, &p_BCSHCi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BDSHC, &p_BDSHCi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BFSHC, &p_BFSHCi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BFSSHC, &p_BFSSHCi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BGSHC, &p_BGSHCi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BMSHC, &p_BMSHCi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BMLSHC, &p_BMLSHCi, &cohort, bm->K_num_cohorts);
	
	readkeyprm_darray_checked(infile, proportion_check, p_ZGSHB, &p_ZGSHBi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_ZLSHB, &p_ZLSHBi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_ZMSHB, &p_ZMSHBi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BCSHB, &p_BCSHBi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BDSHB, &p_BDSHBi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BFSHB, &p_BFSHBi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BFSSHB, &p_BFSSHBi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BGSHB, &p_BGSHBi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BMSHB, &p_BMSHBi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BMLSHB, &p_BMLSHBi, &cohort, bm->K_num_cohorts);
	
	readkeyprm_darray_checked(infile, proportion_check, p_ZGSHP, &p_ZGSHPi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_ZLSHP, &p_ZLSHPi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_ZMSHP, &p_ZMSHPi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BCSHP, &p_BCSHPi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BDSHP, &p_BDSHPi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BFSHP, &p_BFSHPi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BFSSHP, &p_BFSSHPi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BGSHP, &p_BGSHPi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BMSHP, &p_BMSHPi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BMLSHP, &p_BMLSHPi, &cohort, bm->K_num_cohorts);
	
	readkeyprm_darray_checked(infile, proportion_check, p_ZGSHR, &p_ZGSHRi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_ZLSHR, &p_ZLSHRi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_ZMSHR, &p_ZMSHRi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BCSHR, &p_BCSHRi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BDSHR, &p_BDSHRi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BFSHR, &p_BFSHRi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BFSSHR, &p_BFSSHRi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BGSHR, &p_BGSHRi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BMSHR, &p_BMSHRi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, p_BMLSHR, &p_BMLSHRi, &cohort, bm->K_num_cohorts);

	/* Stock specific scalars for feeding relationships */
	counter = bm->K_num_stocks_per_sp;
	verifcounter = -2;
	readkeyprm_darray_checked(infile, no_checking, pSTOCK_FPL, &pSTOCK_FPLi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, pSTOCK_FPS, &pSTOCK_FPSi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, pSTOCK_FPO, &pSTOCK_FPOi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, pSTOCK_FVD, &pSTOCK_FVDi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, pSTOCK_FVV, &pSTOCK_FVVi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, pSTOCK_FVS, &pSTOCK_FVSi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, pSTOCK_FVT, &pSTOCK_FVTi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, pSTOCK_FVO, &pSTOCK_FVOi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, pSTOCK_FVB, &pSTOCK_FVBi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, pSTOCK_FMM, &pSTOCK_FMMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, pSTOCK_FMN, &pSTOCK_FMNi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, pSTOCK_FBP, &pSTOCK_FBPi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, pSTOCK_FDD, &pSTOCK_FDDi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, pSTOCK_FDS, &pSTOCK_FDSi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, pSTOCK_FDB, &pSTOCK_FDBi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, pSTOCK_FDC, &pSTOCK_FDCi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, pSTOCK_FDO, &pSTOCK_FDOi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, pSTOCK_FDE, &pSTOCK_FDEi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, pSTOCK_FDF, &pSTOCK_FDFi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, pSTOCK_FDP, &pSTOCK_FDPi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, pSTOCK_FDM, &pSTOCK_FDMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, pSTOCK_SHD, &pSTOCK_SHDi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, pSTOCK_SHC, &pSTOCK_SHCi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, pSTOCK_SHP, &pSTOCK_SHPi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, pSTOCK_SHB, &pSTOCK_SHBi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, pSTOCK_SHR, &pSTOCK_SHRi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, pSTOCK_SSK, &pSTOCK_SSKi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, pSTOCK_SB, &pSTOCK_SBi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, pSTOCK_SP, &pSTOCK_SPi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, pSTOCK_REP, &pSTOCK_REPi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, pSTOCK_PIN, &pSTOCK_PINi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, pSTOCK_WDG, &pSTOCK_WDGi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, pSTOCK_WHB, &pSTOCK_WHBi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, pSTOCK_WHT, &pSTOCK_WHTi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, pSTOCK_WHS, &pSTOCK_WHSi, &counter, verifcounter);

	readkeyprm_darray_checked(infile, no_checking, pSTOCK_jFPL, &pSTOCK_jFPLi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, pSTOCK_jFPS, &pSTOCK_jFPSi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, pSTOCK_jFPO, &pSTOCK_jFPOi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, pSTOCK_jFVD, &pSTOCK_jFVDi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, pSTOCK_jFVV, &pSTOCK_jFVVi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, pSTOCK_jFVS, &pSTOCK_jFVSi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, pSTOCK_jFVT, &pSTOCK_jFVTi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, pSTOCK_jFVO, &pSTOCK_jFVOi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, pSTOCK_jFVB, &pSTOCK_jFVBi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, pSTOCK_jFMM, &pSTOCK_jFMMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, pSTOCK_jFMN, &pSTOCK_jFMNi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, pSTOCK_jFBP, &pSTOCK_jFBPi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, pSTOCK_jFDD, &pSTOCK_jFDDi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, pSTOCK_jFDS, &pSTOCK_jFDSi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, pSTOCK_jFDB, &pSTOCK_jFDBi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, pSTOCK_jFDC, &pSTOCK_jFDCi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, pSTOCK_jFDO, &pSTOCK_jFDOi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, pSTOCK_jFDE, &pSTOCK_jFDEi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, pSTOCK_jFDF, &pSTOCK_jFDFi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, pSTOCK_jFDP, &pSTOCK_jFDPi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, pSTOCK_jFDM, &pSTOCK_jFDMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, pSTOCK_jSHD, &pSTOCK_jSHDi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, pSTOCK_jSHC, &pSTOCK_jSHCi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, pSTOCK_jSHP, &pSTOCK_jSHPi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, pSTOCK_jSHB, &pSTOCK_jSHBi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, pSTOCK_jSHR, &pSTOCK_jSHRi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, pSTOCK_jSSK, &pSTOCK_jSSKi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, pSTOCK_jSB, &pSTOCK_jSBi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, pSTOCK_jSP, &pSTOCK_jSPi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, pSTOCK_jREP, &pSTOCK_jREPi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, pSTOCK_jPIN, &pSTOCK_jPINi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, pSTOCK_jWDG, &pSTOCK_jWDGi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, pSTOCK_jWHB, &pSTOCK_jWHBi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, pSTOCK_jWHT, &pSTOCK_jWHTi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, pSTOCK_jWHS, &pSTOCK_jWHSi, &counter, verifcounter);
	
	printf("**");
	
	p_linePIN = readValue(bm->ecotest, 1, infile, proportion_check, "p_linePIN"); 
	p_netPIN = readValue(bm->ecotest, 1, infile, proportion_check, "p_netPIN"); 
	p_trawlPIN = readValue(bm->ecotest, 1, infile, proportion_check, "p_trawlPIN"); 
	p_mtrawlPIN = readValue(bm->ecotest, 1, infile, proportion_check, "p_mtrawlPIN"); 
	
	p_lineWHT = readValue(bm->ecotest, 1, infile, proportion_check, "p_lineWHT"); 
	p_lineWHS = readValue(bm->ecotest, 1, infile, proportion_check, "p_lineWHS"); 

	readkeyprm_darray_checked(infile, proportion_check, pFCPIN, &pFCPINi, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pFCWHT, &pFCWHTi, &counter, bm->K_num_tot_sp);
	readkeyprm_darray_checked(infile, proportion_check, pFCWHS, &pFCWHSi, &counter, bm->K_num_tot_sp);
		
/* Availability of bacteria being cleaned from ingested detritus is done on
	a general medium rather than group based level */
	p_BBfish = readValue(bm->ecotest, 1, infile, proportion_check, "p_BBfish");
	p_BBben = readValue(bm->ecotest, 1, infile, proportion_check, "p_BBben");
	p_PBwc = readValue(bm->ecotest, 1, infile, proportion_check, "p_PBwc");
	p_PBben = readValue(bm->ecotest, 1, infile, proportion_check, "p_PBben");

	for(sp=0; sp<bm->K_num_vert_sp; sp++){
		if(bm->SP_prms[sp][flagdem_id])
			bm->SP_prms[sp][PBscale_id] = p_PBben;
		else
			bm->SP_prms[sp][PBscale_id] = p_PBwc;
		bm->SP_prms[sp][BBscale_id] = p_BBfish;
	}
	
	printf("**");

/* Gape size for vertebrates, to determine available prey fish groups */
	KLP_fish = readValue(bm->ecotest, 1, infile, proportion_check, "KLP_fish");
	KLP_deepfish = readValue(bm->ecotest, 1, infile, proportion_check, "KLP_deepfish");
	KLP_otherfish = readValue(bm->ecotest, 1, infile, proportion_check, "KLP_otherfish");
	KLP_tuna = readValue(bm->ecotest, 1, infile, proportion_check, "KLP_tuna");
	KLP_shark = readValue(bm->ecotest, 1, infile, proportion_check, "KLP_shark");
	KLP_bird = readValue(bm->ecotest, 1, infile, proportion_check, "KLP_bird");
	KLP_baleen = readValue(bm->ecotest, 1, infile, proportion_check, "KLP_baleen");
	KLP_whale = readValue(bm->ecotest, 1, infile, proportion_check, "KLP_whale");
	KLP_mammal = readValue(bm->ecotest, 1, infile, proportion_check, "KLP_mammal");
	KLP_CEP = readValue(bm->ecotest, 1, infile, proportion_check, "KLP_CEP");
	KLP_ZG = readValue(bm->ecotest, 1, infile, proportion_check, "KLP_ZG");

	bm->SP_prms[ZGguild_id][KLP_id] = KLP_ZG;
	bm->SP_prms[CEPguild_id][KLP_id] = KLP_CEP;

	for(sp=0; sp<bm->K_num_vert_sp; sp++){
		if(bm->SP_prms[sp][isfish_id] > 0)
			bm->SP_prms[sp][KLP_id] = KLP_fish;
		else if(bm->SP_prms[sp][isshark_id] > 0)
			bm->SP_prms[sp][KLP_id] = KLP_shark;
		else if(bm->SP_prms[sp][isbird_id] > 0)
			bm->SP_prms[sp][KLP_id] = KLP_bird;
		else 
			bm->SP_prms[sp][KLP_id] = KLP_mammal;
	}
	bm->SP_prms[FVT_id][KLP_id] = KLP_tuna;
	bm->SP_prms[FVO_id][KLP_id] = KLP_tuna;
	bm->SP_prms[FDD_id][KLP_id] = KLP_otherfish;
	bm->SP_prms[FMN_id][KLP_id] = KLP_deepfish;
	bm->SP_prms[FDO_id][KLP_id] = KLP_deepfish;
	bm->SP_prms[WHB_id][KLP_id] = KLP_baleen;
	bm->SP_prms[WHT_id][KLP_id] = KLP_whale;
	bm->SP_prms[WHS_id][KLP_id] = KLP_whale;
	
	KUP_fish = readValue(bm->ecotest, 1, infile, no_checking, "KUP_fish");
	KUP_deepfish = readValue(bm->ecotest, 1, infile, no_checking, "KUP_deepfish");
	KUP_otherfish = readValue(bm->ecotest, 1, infile, no_checking, "KUP_otherfish");
	KUP_mesopelag = readValue(bm->ecotest, 1, infile, no_checking, "KUP_mesopelag");
	KUP_shark = readValue(bm->ecotest, 1, infile, no_checking, "KUP_shark");
	KUP_bird = readValue(bm->ecotest, 1, infile, no_checking, "KUP_bird");
	KUP_baleen = readValue(bm->ecotest, 1, infile, no_checking, "KUP_baleen");
	KUP_whale = readValue(bm->ecotest, 1, infile, no_checking, "KUP_whale");
	KUP_mammal = readValue(bm->ecotest, 1, infile, no_checking, "KUP_mammal");
	KUP_CEP = readValue(bm->ecotest, 1, infile, no_checking, "KUP_CEP");
	KUP_ZG = readValue(bm->ecotest, 1, infile, no_checking, "KUP_ZG");

	bm->SP_prms[ZGguild_id][KUP_id] = KUP_ZG;
	bm->SP_prms[CEPguild_id][KUP_id] = KUP_CEP;
	
	for(sp=0; sp<bm->K_num_vert_sp; sp++){
		if(bm->SP_prms[sp][isfish_id] > 0)
			bm->SP_prms[sp][KUP_id] = KUP_fish;
		else if(bm->SP_prms[sp][isshark_id] > 0)
			bm->SP_prms[sp][KUP_id] = KUP_shark;
		else if(bm->SP_prms[sp][isbird_id] > 0)
			bm->SP_prms[sp][KUP_id] = KUP_bird;
		else 
			bm->SP_prms[sp][KUP_id] = KUP_mammal;
	}
	
	bm->SP_prms[FMM_id][KUP_id] = KUP_mesopelag;
	bm->SP_prms[FMN_id][KUP_id] = KUP_mesopelag;
	bm->SP_prms[FDD_id][KUP_id] = KUP_otherfish;
	bm->SP_prms[FDO_id][KUP_id] = KUP_deepfish;
	bm->SP_prms[WHB_id][KUP_id] = KUP_baleen;
	bm->SP_prms[WHT_id][KUP_id] = KUP_whale;
	bm->SP_prms[WHS_id][KUP_id] = KUP_whale;

	bm->CEP_sn = readValue(bm->ecotest, 1, infile, no_checking, "CEP_sn");
	bm->jCEP_sn = readValue(bm->ecotest, 1, infile, no_checking, "jCEP_sn");
	bm->ZG_sn = readValue(bm->ecotest, 1, infile, no_checking, "ZG_sn");
	bm->BML_sn = readValue(bm->ecotest, 1, infile, no_checking, "BML_sn");
	bm->BMS_sn = readValue(bm->ecotest, 1, infile, no_checking, "BMS_sn");
	bm->BMD_sn = readValue(bm->ecotest, 1, infile, no_checking, "BMD_sn");
	bm->PWN_sn = readValue(bm->ecotest, 1, infile, no_checking, "BMD_sn");

/* Detritus handling parameters (transfer rates to sediment by filter feeders,
and reference levels for omnivores supplementing on detritus) */
	k_trans = readValue(bm->ecotest, 1, infile, no_checking, "k_trans");
	k_refDL = readValue(bm->ecotest, 1, infile, no_checking, "k_refDL");
	k_refDR = readValue(bm->ecotest, 1, infile, no_checking, "k_refDR");
	k_refsDL = readValue(bm->ecotest, 1, infile, no_checking, "k_refsDL");

/* Clearance rates for consumers */
	C_DF_T15 = readValue(bm->ecotest, 1, infile, no_checking, "C_DF_T15")/numsec;
	C_ZG_T15 = readValue(bm->ecotest, 1, infile, no_checking, "C_ZG_T15")/numsec;
	C_ZL_T15 = readValue(bm->ecotest, 1, infile, no_checking, "C_ZL_T15")/numsec;
	C_ZM_T15 = readValue(bm->ecotest, 1, infile, no_checking, "C_ZM_T15")/numsec;
	C_ZS_T15 = readValue(bm->ecotest, 1, infile, no_checking, "C_ZS_T15")/numsec;
	C_BFS_T15 = readValue(bm->ecotest, 1, infile, no_checking, "C_BFS_T15")/numsec;
	C_BFD_T15 = readValue(bm->ecotest, 1, infile, no_checking, "C_BFD_T15")/numsec;
	C_BFF_T15 = readValue(bm->ecotest, 1, infile, no_checking, "C_BFF_T15")/numsec;
	C_BD_T15 = readValue(bm->ecotest, 1, infile, no_checking, "C_BD_T15")/numsec;
	C_BC_T15 = readValue(bm->ecotest, 1, infile, no_checking, "C_BC_T15")/numsec;
	C_BG_T15 = readValue(bm->ecotest, 1, infile, no_checking, "C_BG_T15")/numsec;
	C_BMS_T15 = readValue(bm->ecotest, 1, infile, no_checking, "C_BMS_T15")/numsec;
	C_BML_T15 = readValue(bm->ecotest, 1, infile, no_checking, "C_BML_T15")/numsec;
	C_BMD_T15 = readValue(bm->ecotest, 1, infile, no_checking, "C_BMD_T15")/numsec;
	C_BO_T15 = readValue(bm->ecotest, 1, infile, no_checking, "C_BO_T15")/numsec;
	C_CEP_T15 = readValue(bm->ecotest, 1, infile, no_checking, "C_CEP_T15")/numsec;
	C_jCEP_T15 = readValue(bm->ecotest, 1, infile, no_checking, "C_jCEP_T15")/numsec;
	C_PWN_T15 = readValue(bm->ecotest, 1, infile, no_checking, "C_PWN_T15")/numsec;
	C_jPWN_T15 = readValue(bm->ecotest, 1, infile, no_checking, "C_jPWN_T15")/numsec;
		
	bm->flagfishrates = (int) readValue(bm->ecotest, 1, infile, no_checking, "flagfishrates");

	readkeyprm_darray_checked(infile, no_checking, C_FPL, &C_FPLi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, C_FPS, &C_FPSi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, C_FPO, &C_FPOi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, C_FVS, &C_FVSi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, C_FVD, &C_FVDi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, C_FVV, &C_FVVi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, C_FVT, &C_FVTi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, C_FVO, &C_FVOi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, C_FVB, &C_FVBi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, C_FMM, &C_FMMi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, C_FMN, &C_FMNi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, C_FBP, &C_FBPi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, C_FDD, &C_FDDi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, C_FDS, &C_FDSi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, C_FDB, &C_FDBi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, C_FDC, &C_FDCi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, C_FDO, &C_FDOi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, C_FDE, &C_FDEi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, C_FDF, &C_FDFi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, C_FDP, &C_FDPi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, C_FDM, &C_FDMi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, C_SHD, &C_SHDi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, C_SHC, &C_SHCi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, C_SHP, &C_SHPi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, C_SHB, &C_SHBi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, C_SHR, &C_SHRi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, C_SSK, &C_SSKi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, C_SB, &C_SBi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, C_SP, &C_SPi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, C_REP, &C_REPi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, C_PIN, &C_PINi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, C_WDG, &C_WDGi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, C_WHB, &C_WHBi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, C_WHT, &C_WHTi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, C_WHS, &C_WHSi, &cohort, bm->K_num_cohorts);

/* Consumer growth */
	mum_ZG_T15 = readValue(bm->ecotest, 1, infile, no_checking, "mum_ZG_T15")/numsec;
	mum_ZL_T15 = readValue(bm->ecotest, 1, infile, no_checking, "mum_ZL_T15")/numsec;
	mum_ZM_T15 = readValue(bm->ecotest, 1, infile, no_checking, "mum_ZM_T15")/numsec;
	mum_ZS_T15 = readValue(bm->ecotest, 1, infile, no_checking, "mum_ZS_T15")/numsec;
	mum_BFS_T15 = readValue(bm->ecotest, 1, infile, no_checking, "mum_BFS_T15")/numsec;
	mum_BFD_T15 = readValue(bm->ecotest, 1, infile, no_checking, "mum_BFD_T15")/numsec;
	mum_BFF_T15 = readValue(bm->ecotest, 1, infile, no_checking, "mum_BFF_T15")/numsec;
	mum_BD_T15 = readValue(bm->ecotest, 1, infile, no_checking, "mum_BD_T15")/numsec;
	mum_BC_T15 = readValue(bm->ecotest, 1, infile, no_checking, "mum_BC_T15")/numsec;
	mum_BG_T15 = readValue(bm->ecotest, 1, infile, no_checking, "mum_BG_T15")/numsec;
	mum_BMS_T15 = readValue(bm->ecotest, 1, infile, no_checking, "mum_BMS_T15")/numsec;
	mum_BML_T15 = readValue(bm->ecotest, 1, infile, no_checking, "mum_BML_T15")/numsec;
	mum_BMD_T15 = readValue(bm->ecotest, 1, infile, no_checking, "mum_BMD_T15")/numsec;
	mum_BO_T15 = readValue(bm->ecotest, 1, infile, no_checking, "mum_BO_T15")/numsec;
	mum_PB_T15 = readValue(bm->ecotest, 1, infile, no_checking, "mum_PB_T15")/numsec;
	mum_BB_T15 = readValue(bm->ecotest, 1, infile, no_checking, "mum_BB_T15")/numsec;
	mum_CEP_T15 = readValue(bm->ecotest, 1, infile, no_checking, "mum_CEP_T15")/numsec;
	mum_jCEP_T15 = readValue(bm->ecotest, 1, infile, no_checking, "mum_jCEP_T15")/numsec;
	mum_PWN_T15 = readValue(bm->ecotest, 1, infile, no_checking, "mum_PWN_T15")/numsec;
	mum_jPWN_T15 = readValue(bm->ecotest, 1, infile, no_checking, "mum_jPWN_T15")/numsec;
	
	readkeyprm_darray_checked(infile, no_checking, mum_FPS, &mum_FPSi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, mum_FPL, &mum_FPLi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, mum_FPO, &mum_FPOi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, mum_FVS, &mum_FVSi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, mum_FVD, &mum_FVDi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, mum_FVV, &mum_FVVi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, mum_FVT, &mum_FVTi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, mum_FVO, &mum_FVOi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, mum_FVB, &mum_FVBi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, mum_FMM, &mum_FMMi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, mum_FMN, &mum_FMNi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, mum_FBP, &mum_FBPi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, mum_FDD, &mum_FDDi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, mum_FDS, &mum_FDSi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, mum_FDB, &mum_FDBi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, mum_FDC, &mum_FDCi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, mum_FDO, &mum_FDOi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, mum_FDE, &mum_FDEi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, mum_FDF, &mum_FDFi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, mum_FDP, &mum_FDPi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, mum_FDM, &mum_FDMi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, mum_SHD, &mum_SHDi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, mum_SHC, &mum_SHCi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, mum_SHP, &mum_SHPi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, mum_SHB, &mum_SHBi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, mum_SHR, &mum_SHRi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, mum_SSK, &mum_SSKi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, mum_SB, &mum_SBi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, mum_SP, &mum_SPi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, mum_REP, &mum_REPi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, mum_PIN, &mum_PINi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, mum_WDG, &mum_WDGi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, mum_WHB, &mum_WHBi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, mum_WHT, &mum_WHTi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, no_checking, mum_WHS, &mum_WHSi, &cohort, bm->K_num_cohorts);
	
/* Seed bank/population refuge based on consumer intake, 
if available food below this feeding slows/stops so can't
eat out all food */
	KL_DF = readValue(bm->ecotest, 1, infile, no_checking, "KL_DF");
	KL_ZG = readValue(bm->ecotest, 1, infile, no_checking, "KL_ZG");
	KL_ZL = readValue(bm->ecotest, 1, infile, no_checking, "KL_ZL");
	KL_ZM = readValue(bm->ecotest, 1, infile, no_checking, "KL_ZM");
	KL_ZS = readValue(bm->ecotest, 1, infile, no_checking, "KL_ZS");
	KL_BO = readValue(bm->ecotest, 1, infile, no_checking, "KL_BO");
	KL_BD = readValue(bm->ecotest, 1, infile, no_checking, "KL_BD");
	KL_BC = readValue(bm->ecotest, 1, infile, no_checking, "KL_BC");
	KL_BFS = readValue(bm->ecotest, 1, infile, no_checking, "KL_BFS");
	KL_BFD = readValue(bm->ecotest, 1, infile, no_checking, "KL_BFD");
	KL_BFF = readValue(bm->ecotest, 1, infile, no_checking, "KL_BFF");
	KL_BG = readValue(bm->ecotest, 1, infile, no_checking, "KL_BG");
	KL_BMS = readValue(bm->ecotest, 1, infile, no_checking, "KL_BMS");
	KL_BML = readValue(bm->ecotest, 1, infile, no_checking, "KL_BML");
	KL_BMD = readValue(bm->ecotest, 1, infile, no_checking, "KL_BMD");
	KL_CEP = readValue(bm->ecotest, 1, infile, no_checking, "KL_CEP");
	KL_PWN = readValue(bm->ecotest, 1, infile, no_checking, "KL_PWN");
	bm->SP_prms[FPS_id][KL_id] = readValue(bm->ecotest, 1, infile, no_checking, "KL_FPS");  
	bm->SP_prms[FPL_id][KL_id] = readValue(bm->ecotest, 1, infile, no_checking, "KL_FPL");  
	bm->SP_prms[FPO_id][KL_id] = readValue(bm->ecotest, 1, infile, no_checking, "KL_FPO");  
	bm->SP_prms[FVS_id][KL_id] = readValue(bm->ecotest, 1, infile, no_checking, "KL_FVS");
	bm->SP_prms[FVD_id][KL_id] = readValue(bm->ecotest, 1, infile, no_checking, "KL_FVD");
	bm->SP_prms[FVV_id][KL_id] = readValue(bm->ecotest, 1, infile, no_checking, "KL_FVV");
	bm->SP_prms[FVT_id][KL_id] = readValue(bm->ecotest, 1, infile, no_checking, "KL_FVT");
	bm->SP_prms[FVO_id][KL_id] = readValue(bm->ecotest, 1, infile, no_checking, "KL_FVO");
	bm->SP_prms[FVB_id][KL_id] = readValue(bm->ecotest, 1, infile, no_checking, "KL_FVB");
	bm->SP_prms[FMM_id][KL_id] = readValue(bm->ecotest, 1, infile, no_checking, "KL_FMM");
	bm->SP_prms[FMN_id][KL_id] = readValue(bm->ecotest, 1, infile, no_checking, "KL_FMN");
	bm->SP_prms[FBP_id][KL_id] = readValue(bm->ecotest, 1, infile, no_checking, "KL_FBP");
	bm->SP_prms[FDS_id][KL_id] = readValue(bm->ecotest, 1, infile, no_checking, "KL_FDS");
	bm->SP_prms[FDD_id][KL_id] = readValue(bm->ecotest, 1, infile, no_checking, "KL_FDD");
	bm->SP_prms[FDB_id][KL_id] = readValue(bm->ecotest, 1, infile, no_checking, "KL_FDB");
	bm->SP_prms[FDC_id][KL_id] = readValue(bm->ecotest, 1, infile, no_checking, "KL_FDC");
	bm->SP_prms[FDO_id][KL_id] = readValue(bm->ecotest, 1, infile, no_checking, "KL_FDO");
	bm->SP_prms[FDE_id][KL_id] = readValue(bm->ecotest, 1, infile, no_checking, "KL_FDE");
	bm->SP_prms[FDF_id][KL_id] = readValue(bm->ecotest, 1, infile, no_checking, "KL_FDF");
	bm->SP_prms[FDP_id][KL_id] = readValue(bm->ecotest, 1, infile, no_checking, "KL_FDP");
	bm->SP_prms[FDM_id][KL_id] = readValue(bm->ecotest, 1, infile, no_checking, "KL_FDM");
	bm->SP_prms[SHD_id][KL_id] = readValue(bm->ecotest, 1, infile, no_checking, "KL_SHD");
	bm->SP_prms[SHC_id][KL_id] = readValue(bm->ecotest, 1, infile, no_checking, "KL_SHC");
	bm->SP_prms[SHP_id][KL_id] = readValue(bm->ecotest, 1, infile, no_checking, "KL_SHP");
	bm->SP_prms[SHB_id][KL_id] = readValue(bm->ecotest, 1, infile, no_checking, "KL_SHB");
	bm->SP_prms[SHR_id][KL_id] = readValue(bm->ecotest, 1, infile, no_checking, "KL_SHR");
	bm->SP_prms[SSK_id][KL_id] = readValue(bm->ecotest, 1, infile, no_checking, "KL_SSK");
	bm->SP_prms[SB_id][KL_id] = readValue(bm->ecotest, 1, infile, no_checking, "KL_SB");  
	bm->SP_prms[SP_id][KL_id] = readValue(bm->ecotest, 1, infile, no_checking, "KL_SP");  
	bm->SP_prms[REP_id][KL_id] = readValue(bm->ecotest, 1, infile, no_checking, "KL_REP");
	bm->SP_prms[PIN_id][KL_id] = readValue(bm->ecotest, 1, infile, no_checking, "KL_PIN");
	bm->SP_prms[WDG_id][KL_id] = readValue(bm->ecotest, 1, infile, no_checking, "KL_WDG");
	bm->SP_prms[WHB_id][KL_id] = readValue(bm->ecotest, 1, infile, no_checking, "KL_WHB");
	bm->SP_prms[WHT_id][KL_id] = readValue(bm->ecotest, 1, infile, no_checking, "KL_WHT");
	bm->SP_prms[WHS_id][KL_id] = readValue(bm->ecotest, 1, infile, no_checking, "KL_WHS");
	
/* Saturation levels for consumer food intake */
	KU_DF = readValue(bm->ecotest, 1, infile, no_checking, "KU_DF");
	KU_ZG = readValue(bm->ecotest, 1, infile, no_checking, "KU_ZG");
	KU_ZL = readValue(bm->ecotest, 1, infile, no_checking, "KU_ZL");
	KU_ZM = readValue(bm->ecotest, 1, infile, no_checking, "KU_ZM");
	KU_ZS = readValue(bm->ecotest, 1, infile, no_checking, "KU_ZS");
	KU_BO = readValue(bm->ecotest, 1, infile, no_checking, "KU_BO");
	KU_BD = readValue(bm->ecotest, 1, infile, no_checking, "KU_BD");
	KU_BC = readValue(bm->ecotest, 1, infile, no_checking, "KU_BC");
	KU_BFS = readValue(bm->ecotest, 1, infile, no_checking, "KU_BFS");
	KU_BFD = readValue(bm->ecotest, 1, infile, no_checking, "KU_BFD");
	KU_BFF = readValue(bm->ecotest, 1, infile, no_checking, "KU_BFF");
	KU_BG = readValue(bm->ecotest, 1, infile, no_checking, "KU_BG");
	KU_BMS = readValue(bm->ecotest, 1, infile, no_checking, "KU_BMS");
	KU_BML = readValue(bm->ecotest, 1, infile, no_checking, "KU_BML");
	KU_BMD = readValue(bm->ecotest, 1, infile, no_checking, "KU_BMD");
	KU_CEP = readValue(bm->ecotest, 1, infile, no_checking, "KU_CEP");
	KU_PWN = readValue(bm->ecotest, 1, infile, no_checking, "KU_PWN");
	bm->SP_prms[FPS_id][KU_id] = readValue(bm->ecotest, 1, infile, no_checking, "KU_FPS");  
	bm->SP_prms[FPL_id][KU_id] = readValue(bm->ecotest, 1, infile, no_checking, "KU_FPL");  
	bm->SP_prms[FPO_id][KU_id] = readValue(bm->ecotest, 1, infile, no_checking, "KU_FPO");  
	bm->SP_prms[FVS_id][KU_id] = readValue(bm->ecotest, 1, infile, no_checking, "KU_FVS");
	bm->SP_prms[FVD_id][KU_id] = readValue(bm->ecotest, 1, infile, no_checking, "KU_FVD");
	bm->SP_prms[FVV_id][KU_id] = readValue(bm->ecotest, 1, infile, no_checking, "KU_FVV");
	bm->SP_prms[FVT_id][KU_id] = readValue(bm->ecotest, 1, infile, no_checking, "KU_FVT");
	bm->SP_prms[FVO_id][KU_id] = readValue(bm->ecotest, 1, infile, no_checking, "KU_FVO");
	bm->SP_prms[FVB_id][KU_id] = readValue(bm->ecotest, 1, infile, no_checking, "KU_FVB");
	bm->SP_prms[FMM_id][KU_id] = readValue(bm->ecotest, 1, infile, no_checking, "KU_FMM");
	bm->SP_prms[FMN_id][KU_id] = readValue(bm->ecotest, 1, infile, no_checking, "KU_FMN");
	bm->SP_prms[FBP_id][KU_id] = readValue(bm->ecotest, 1, infile, no_checking, "KU_FBP");
	bm->SP_prms[FDS_id][KU_id] = readValue(bm->ecotest, 1, infile, no_checking, "KU_FDS");
	bm->SP_prms[FDD_id][KU_id] = readValue(bm->ecotest, 1, infile, no_checking, "KU_FDD");
	bm->SP_prms[FDB_id][KU_id] = readValue(bm->ecotest, 1, infile, no_checking, "KU_FDB");
	bm->SP_prms[FDC_id][KU_id] = readValue(bm->ecotest, 1, infile, no_checking, "KU_FDC");
	bm->SP_prms[FDO_id][KU_id] = readValue(bm->ecotest, 1, infile, no_checking, "KU_FDO");
	bm->SP_prms[FDE_id][KU_id] = readValue(bm->ecotest, 1, infile, no_checking, "KU_FDE");
	bm->SP_prms[FDF_id][KU_id] = readValue(bm->ecotest, 1, infile, no_checking, "KU_FDF");
	bm->SP_prms[FDP_id][KU_id] = readValue(bm->ecotest, 1, infile, no_checking, "KU_FDP");
	bm->SP_prms[FDM_id][KU_id] = readValue(bm->ecotest, 1, infile, no_checking, "KU_FDM");
	bm->SP_prms[SHD_id][KU_id] = readValue(bm->ecotest, 1, infile, no_checking, "KU_SHD");
	bm->SP_prms[SHC_id][KU_id] = readValue(bm->ecotest, 1, infile, no_checking, "KU_SHC");
	bm->SP_prms[SHP_id][KU_id] = readValue(bm->ecotest, 1, infile, no_checking, "KU_SHP");
	bm->SP_prms[SHB_id][KU_id] = readValue(bm->ecotest, 1, infile, no_checking, "KU_SHB");
	bm->SP_prms[SHR_id][KU_id] = readValue(bm->ecotest, 1, infile, no_checking, "KU_SHR");
	bm->SP_prms[SSK_id][KU_id] = readValue(bm->ecotest, 1, infile, no_checking, "KU_SSK");
	bm->SP_prms[SB_id][KU_id] = readValue(bm->ecotest, 1, infile, no_checking, "KU_SB");  
	bm->SP_prms[SP_id][KU_id] = readValue(bm->ecotest, 1, infile, no_checking, "KU_SP");  
	bm->SP_prms[REP_id][KU_id] = readValue(bm->ecotest, 1, infile, no_checking, "KU_REP");
	bm->SP_prms[PIN_id][KU_id] = readValue(bm->ecotest, 1, infile, no_checking, "KU_PIN");
	bm->SP_prms[WDG_id][KU_id] = readValue(bm->ecotest, 1, infile, no_checking, "KU_WDG");
	bm->SP_prms[WHB_id][KU_id] = readValue(bm->ecotest, 1, infile, no_checking, "KU_WHB");
	bm->SP_prms[WHT_id][KU_id] = readValue(bm->ecotest, 1, infile, no_checking, "KU_WHT");
	bm->SP_prms[WHS_id][KU_id] = readValue(bm->ecotest, 1, infile, no_checking, "KU_WHS");

	printf("**");

/* Search volume */
	vl_DF = readValue(bm->ecotest, 1, infile, no_checking, "vl_DF")/numsec;
	vl_ZG = readValue(bm->ecotest, 1, infile, no_checking, "vl_ZG")/numsec;
	vl_ZL = readValue(bm->ecotest, 1, infile, no_checking, "vl_ZL")/numsec;
	vl_ZM = readValue(bm->ecotest, 1, infile, no_checking, "vl_ZM")/numsec;
	vl_ZS = readValue(bm->ecotest, 1, infile, no_checking, "vl_ZS")/numsec;
	vl_BFS = readValue(bm->ecotest, 1, infile, no_checking, "vl_BFS")/numsec;
	vl_BFF = readValue(bm->ecotest, 1, infile, no_checking, "vl_BFF")/numsec;
	vl_BFD = readValue(bm->ecotest, 1, infile, no_checking, "vl_BFD")/numsec;
	vl_BD = readValue(bm->ecotest, 1, infile, no_checking, "vl_BD")/numsec;
	vl_BC = readValue(bm->ecotest, 1, infile, no_checking, "vl_BC")/numsec;
	vl_BG = readValue(bm->ecotest, 1, infile, no_checking, "vl_BG")/numsec;
	vl_BMS = readValue(bm->ecotest, 1, infile, no_checking, "vl_BMS")/numsec;
	vl_BML = readValue(bm->ecotest, 1, infile, no_checking, "vl_BML")/numsec;
	vl_BMD = readValue(bm->ecotest, 1, infile, no_checking, "vl_BMD")/numsec;
	vl_BO = readValue(bm->ecotest, 1, infile, no_checking, "vl_BO")/numsec;
	vl_CEP = readValue(bm->ecotest, 1, infile, no_checking, "vl_CEP")/numsec;
	vl_PWN = readValue(bm->ecotest, 1, infile, no_checking, "vl_PWN")/numsec;

	/* Corrected to seconds in Determine_Feeding_Prms() */
	bm->SP_prms[FPS_id][vla_T15_id] = readValue(bm->ecotest, 1, infile, no_checking, "vla_FPS_T15");  
	bm->SP_prms[FPL_id][vla_T15_id] = readValue(bm->ecotest, 1, infile, no_checking, "vla_FPL_T15");  
	bm->SP_prms[FPO_id][vla_T15_id] = readValue(bm->ecotest, 1, infile, no_checking, "vla_FPO_T15");  
	bm->SP_prms[FVS_id][vla_T15_id] = readValue(bm->ecotest, 1, infile, no_checking, "vla_FVS_T15");
	bm->SP_prms[FVD_id][vla_T15_id] = readValue(bm->ecotest, 1, infile, no_checking, "vla_FVD_T15");
	bm->SP_prms[FVV_id][vla_T15_id] = readValue(bm->ecotest, 1, infile, no_checking, "vla_FVV_T15");
	bm->SP_prms[FVT_id][vla_T15_id] = readValue(bm->ecotest, 1, infile, no_checking, "vla_FVT_T15");  
	bm->SP_prms[FVO_id][vla_T15_id] = readValue(bm->ecotest, 1, infile, no_checking, "vla_FVO_T15");
	bm->SP_prms[FVB_id][vla_T15_id] = readValue(bm->ecotest, 1, infile, no_checking, "vla_FVB_T15");
	bm->SP_prms[FMM_id][vla_T15_id] = readValue(bm->ecotest, 1, infile, no_checking, "vla_FMM_T15");
	bm->SP_prms[FMN_id][vla_T15_id] = readValue(bm->ecotest, 1, infile, no_checking, "vla_FMN_T15");  
	bm->SP_prms[FBP_id][vla_T15_id] = readValue(bm->ecotest, 1, infile, no_checking, "vla_FBP_T15");  
	bm->SP_prms[FDS_id][vla_T15_id] = readValue(bm->ecotest, 1, infile, no_checking, "vla_FDS_T15");
	bm->SP_prms[FDD_id][vla_T15_id] = readValue(bm->ecotest, 1, infile, no_checking, "vla_FDD_T15");
	bm->SP_prms[FDB_id][vla_T15_id] = readValue(bm->ecotest, 1, infile, no_checking, "vla_FDB_T15");
	bm->SP_prms[FDC_id][vla_T15_id] = readValue(bm->ecotest, 1, infile, no_checking, "vla_FDC_T15");  
	bm->SP_prms[FDO_id][vla_T15_id] = readValue(bm->ecotest, 1, infile, no_checking, "vla_FDO_T15");
	bm->SP_prms[FDE_id][vla_T15_id] = readValue(bm->ecotest, 1, infile, no_checking, "vla_FDE_T15");
	bm->SP_prms[FDF_id][vla_T15_id] = readValue(bm->ecotest, 1, infile, no_checking, "vla_FDF_T15");
	bm->SP_prms[FDP_id][vla_T15_id] = readValue(bm->ecotest, 1, infile, no_checking, "vla_FDP_T15");
	bm->SP_prms[FDM_id][vla_T15_id] = readValue(bm->ecotest, 1, infile, no_checking, "vla_FDM_T15");
	bm->SP_prms[SHD_id][vla_T15_id] = readValue(bm->ecotest, 1, infile, no_checking, "vla_SHD_T15");
	bm->SP_prms[SHC_id][vla_T15_id] = readValue(bm->ecotest, 1, infile, no_checking, "vla_SHC_T15");
	bm->SP_prms[SHP_id][vla_T15_id] = readValue(bm->ecotest, 1, infile, no_checking, "vla_SHP_T15");
	bm->SP_prms[SHB_id][vla_T15_id] = readValue(bm->ecotest, 1, infile, no_checking, "vla_SHB_T15");
	bm->SP_prms[SHR_id][vla_T15_id] = readValue(bm->ecotest, 1, infile, no_checking, "vla_SHR_T15");
	bm->SP_prms[SSK_id][vla_T15_id] = readValue(bm->ecotest, 1, infile, no_checking, "vla_SSK_T15");
	bm->SP_prms[SB_id][vla_T15_id] = readValue(bm->ecotest, 1, infile, no_checking, "vla_SB_T15");  
	bm->SP_prms[SP_id][vla_T15_id] = readValue(bm->ecotest, 1, infile, no_checking, "vla_SP_T15");  
	bm->SP_prms[REP_id][vla_T15_id] = readValue(bm->ecotest, 1, infile, no_checking, "vla_REP_T15");
	bm->SP_prms[PIN_id][vla_T15_id] = readValue(bm->ecotest, 1, infile, no_checking, "vla_PIN_T15");
	bm->SP_prms[WDG_id][vla_T15_id] = readValue(bm->ecotest, 1, infile, no_checking, "vla_WDG_T15");
	bm->SP_prms[WHB_id][vla_T15_id] = readValue(bm->ecotest, 1, infile, no_checking, "vla_WHB_T15");
	bm->SP_prms[WHT_id][vla_T15_id] = readValue(bm->ecotest, 1, infile, no_checking, "vla_WHT_T15");  
	bm->SP_prms[WHS_id][vla_T15_id] = readValue(bm->ecotest, 1, infile, no_checking, "vla_WHS_T15");  
	
	bm->SP_prms[FPS_id][vlb_id] = readValue(bm->ecotest, 1, infile, no_checking, "vlb_FPS");  
	bm->SP_prms[FPL_id][vlb_id] = readValue(bm->ecotest, 1, infile, no_checking, "vlb_FPL");  
	bm->SP_prms[FPO_id][vlb_id] = readValue(bm->ecotest, 1, infile, no_checking, "vlb_FPO");  
	bm->SP_prms[FVS_id][vlb_id] = readValue(bm->ecotest, 1, infile, no_checking, "vlb_FVS");
	bm->SP_prms[FVD_id][vlb_id] = readValue(bm->ecotest, 1, infile, no_checking, "vlb_FVD");
	bm->SP_prms[FVV_id][vlb_id] = readValue(bm->ecotest, 1, infile, no_checking, "vlb_FVV");
	bm->SP_prms[FVT_id][vlb_id] = readValue(bm->ecotest, 1, infile, no_checking, "vlb_FVT");  
	bm->SP_prms[FVO_id][vlb_id] = readValue(bm->ecotest, 1, infile, no_checking, "vlb_FVO");
	bm->SP_prms[FVB_id][vlb_id] = readValue(bm->ecotest, 1, infile, no_checking, "vlb_FVB");
	bm->SP_prms[FMM_id][vlb_id] = readValue(bm->ecotest, 1, infile, no_checking, "vlb_FMM");
	bm->SP_prms[FMN_id][vlb_id] = readValue(bm->ecotest, 1, infile, no_checking, "vlb_FMN");  
	bm->SP_prms[FBP_id][vlb_id] = readValue(bm->ecotest, 1, infile, no_checking, "vlb_FBP");  
	bm->SP_prms[FDS_id][vlb_id] = readValue(bm->ecotest, 1, infile, no_checking, "vlb_FDS");
	bm->SP_prms[FDD_id][vlb_id] = readValue(bm->ecotest, 1, infile, no_checking, "vlb_FDD");
	bm->SP_prms[FDB_id][vlb_id] = readValue(bm->ecotest, 1, infile, no_checking, "vlb_FDB");
	bm->SP_prms[FDC_id][vlb_id] = readValue(bm->ecotest, 1, infile, no_checking, "vlb_FDC");  
	bm->SP_prms[FDO_id][vlb_id] = readValue(bm->ecotest, 1, infile, no_checking, "vlb_FDO");
	bm->SP_prms[FDE_id][vlb_id] = readValue(bm->ecotest, 1, infile, no_checking, "vlb_FDE");
	bm->SP_prms[FDF_id][vlb_id] = readValue(bm->ecotest, 1, infile, no_checking, "vlb_FDF");
	bm->SP_prms[FDP_id][vlb_id] = readValue(bm->ecotest, 1, infile, no_checking, "vlb_FDP");
	bm->SP_prms[FDM_id][vlb_id] = readValue(bm->ecotest, 1, infile, no_checking, "vlb_FDM");
	bm->SP_prms[SB_id][vlb_id] = readValue(bm->ecotest, 1, infile, no_checking, "vlb_SB");  
	bm->SP_prms[SP_id][vlb_id] = readValue(bm->ecotest, 1, infile, no_checking, "vlb_SP");  
	bm->SP_prms[SHD_id][vlb_id] = readValue(bm->ecotest, 1, infile, no_checking, "vlb_SHD");
	bm->SP_prms[SHC_id][vlb_id] = readValue(bm->ecotest, 1, infile, no_checking, "vlb_SHC");
	bm->SP_prms[SHP_id][vlb_id] = readValue(bm->ecotest, 1, infile, no_checking, "vlb_SHP");
	bm->SP_prms[SHB_id][vlb_id] = readValue(bm->ecotest, 1, infile, no_checking, "vlb_SHB");
	bm->SP_prms[SHR_id][vlb_id] = readValue(bm->ecotest, 1, infile, no_checking, "vlb_SHR");
	bm->SP_prms[SSK_id][vlb_id] = readValue(bm->ecotest, 1, infile, no_checking, "vlb_SSK");
	bm->SP_prms[REP_id][vlb_id] = readValue(bm->ecotest, 1, infile, no_checking, "vlb_REP");
	bm->SP_prms[PIN_id][vlb_id] = readValue(bm->ecotest, 1, infile, no_checking, "vlb_PIN");
	bm->SP_prms[WDG_id][vlb_id] = readValue(bm->ecotest, 1, infile, no_checking, "vlb_WDG");
	bm->SP_prms[WHB_id][vlb_id] = readValue(bm->ecotest, 1, infile, no_checking, "vlb_WHB");
	bm->SP_prms[WHT_id][vlb_id] = readValue(bm->ecotest, 1, infile, no_checking, "vlb_WHT");  
	bm->SP_prms[WHS_id][vlb_id] = readValue(bm->ecotest, 1, infile, no_checking, "vlb_WHS");  
	
/* Handling time */
	ht_DF = readValue(bm->ecotest, 1, infile, no_checking, "ht_DF")*numsec;
	ht_ZG = readValue(bm->ecotest, 1, infile, no_checking, "ht_ZG")*numsec;
	ht_ZL = readValue(bm->ecotest, 1, infile, no_checking, "ht_ZL")*numsec;
	ht_ZM = readValue(bm->ecotest, 1, infile, no_checking, "ht_ZM")*numsec;
	ht_ZS = readValue(bm->ecotest, 1, infile, no_checking, "ht_ZS")*numsec;
	ht_BFS = readValue(bm->ecotest, 1, infile, no_checking, "ht_BFS")*numsec;
	ht_BFF = readValue(bm->ecotest, 1, infile, no_checking, "ht_BFF")*numsec;
	ht_BFD = readValue(bm->ecotest, 1, infile, no_checking, "ht_BFD")*numsec;
	ht_BD = readValue(bm->ecotest, 1, infile, no_checking, "ht_BD")*numsec;
	ht_BC = readValue(bm->ecotest, 1, infile, no_checking, "ht_BC")*numsec;
	ht_BG = readValue(bm->ecotest, 1, infile, no_checking, "ht_BG")*numsec;
	ht_BMS = readValue(bm->ecotest, 1, infile, no_checking, "ht_BMS")*numsec;
	ht_BML = readValue(bm->ecotest, 1, infile, no_checking, "ht_BML")*numsec;
	ht_BMD = readValue(bm->ecotest, 1, infile, no_checking, "ht_BMD")*numsec;
	ht_BO = readValue(bm->ecotest, 1, infile, no_checking, "ht_BO")*numsec;	
	ht_CEP = readValue(bm->ecotest, 1, infile, no_checking, "ht_CEP")*numsec;
	ht_PWN = readValue(bm->ecotest, 1, infile, no_checking, "ht_PWN")*numsec;
	
	/* Corrected to seconds in Determine_Feeding_Prms() */
	bm->SP_prms[FPS_id][hta_id] = readValue(bm->ecotest, 1, infile, no_checking, "hta_FPS");  
	bm->SP_prms[FPL_id][hta_id] = readValue(bm->ecotest, 1, infile, no_checking, "hta_FPL");  
	bm->SP_prms[FPO_id][hta_id] = readValue(bm->ecotest, 1, infile, no_checking, "hta_FPO");  
	bm->SP_prms[FVS_id][hta_id] = readValue(bm->ecotest, 1, infile, no_checking, "hta_FVS");
	bm->SP_prms[FVD_id][hta_id] = readValue(bm->ecotest, 1, infile, no_checking, "hta_FVD");
	bm->SP_prms[FVV_id][hta_id] = readValue(bm->ecotest, 1, infile, no_checking, "hta_FVV");
	bm->SP_prms[FVT_id][hta_id] = readValue(bm->ecotest, 1, infile, no_checking, "hta_FVT");
	bm->SP_prms[FVO_id][hta_id] = readValue(bm->ecotest, 1, infile, no_checking, "hta_FVO");
	bm->SP_prms[FVB_id][hta_id] = readValue(bm->ecotest, 1, infile, no_checking, "hta_FVB");
	bm->SP_prms[FMM_id][hta_id] = readValue(bm->ecotest, 1, infile, no_checking, "hta_FMM");
	bm->SP_prms[FMN_id][hta_id] = readValue(bm->ecotest, 1, infile, no_checking, "hta_FMN");
	bm->SP_prms[FBP_id][hta_id] = readValue(bm->ecotest, 1, infile, no_checking, "hta_FBP");
	bm->SP_prms[FDS_id][hta_id] = readValue(bm->ecotest, 1, infile, no_checking, "hta_FDS");
	bm->SP_prms[FDD_id][hta_id] = readValue(bm->ecotest, 1, infile, no_checking, "hta_FDD");
	bm->SP_prms[FDB_id][hta_id] = readValue(bm->ecotest, 1, infile, no_checking, "hta_FDB");
	bm->SP_prms[FDC_id][hta_id] = readValue(bm->ecotest, 1, infile, no_checking, "hta_FDC");
	bm->SP_prms[FDO_id][hta_id] = readValue(bm->ecotest, 1, infile, no_checking, "hta_FDO");
	bm->SP_prms[FDE_id][hta_id] = readValue(bm->ecotest, 1, infile, no_checking, "hta_FDE");
	bm->SP_prms[FDF_id][hta_id] = readValue(bm->ecotest, 1, infile, no_checking, "hta_FDF");
	bm->SP_prms[FDP_id][hta_id] = readValue(bm->ecotest, 1, infile, no_checking, "hta_FDP");
	bm->SP_prms[FDM_id][hta_id] = readValue(bm->ecotest, 1, infile, no_checking, "hta_FDM");
	bm->SP_prms[SHD_id][hta_id] = readValue(bm->ecotest, 1, infile, no_checking, "hta_SHD");
	bm->SP_prms[SHC_id][hta_id] = readValue(bm->ecotest, 1, infile, no_checking, "hta_SHC");
	bm->SP_prms[SHP_id][hta_id] = readValue(bm->ecotest, 1, infile, no_checking, "hta_SHP");
	bm->SP_prms[SHB_id][hta_id] = readValue(bm->ecotest, 1, infile, no_checking, "hta_SHB");
	bm->SP_prms[SHR_id][hta_id] = readValue(bm->ecotest, 1, infile, no_checking, "hta_SHR");
	bm->SP_prms[SSK_id][hta_id] = readValue(bm->ecotest, 1, infile, no_checking, "hta_SSK");
	bm->SP_prms[SB_id][hta_id] = readValue(bm->ecotest, 1, infile, no_checking, "hta_SB");  
	bm->SP_prms[SP_id][hta_id] = readValue(bm->ecotest, 1, infile, no_checking, "hta_SP");  
	bm->SP_prms[REP_id][hta_id] = readValue(bm->ecotest, 1, infile, no_checking, "hta_REP");
	bm->SP_prms[PIN_id][hta_id] = readValue(bm->ecotest, 1, infile, no_checking, "hta_PIN");
	bm->SP_prms[WDG_id][hta_id] = readValue(bm->ecotest, 1, infile, no_checking, "hta_WDG");
	bm->SP_prms[WHB_id][hta_id] = readValue(bm->ecotest, 1, infile, no_checking, "hta_WHB");
	bm->SP_prms[WHT_id][hta_id] = readValue(bm->ecotest, 1, infile, no_checking, "hta_WHT");
	bm->SP_prms[WHS_id][hta_id] = readValue(bm->ecotest, 1, infile, no_checking, "hta_WHS");

	bm->SP_prms[FPS_id][htb_id] = readValue(bm->ecotest, 1, infile, no_checking, "htb_FPS");  
	bm->SP_prms[FPL_id][htb_id] = readValue(bm->ecotest, 1, infile, no_checking, "htb_FPL");  
	bm->SP_prms[FPO_id][htb_id] = readValue(bm->ecotest, 1, infile, no_checking, "htb_FPO");  
	bm->SP_prms[FVS_id][htb_id] = readValue(bm->ecotest, 1, infile, no_checking, "htb_FVS");
	bm->SP_prms[FVD_id][htb_id] = readValue(bm->ecotest, 1, infile, no_checking, "htb_FVD");
	bm->SP_prms[FVV_id][htb_id] = readValue(bm->ecotest, 1, infile, no_checking, "htb_FVV");
	bm->SP_prms[FVT_id][htb_id] = readValue(bm->ecotest, 1, infile, no_checking, "htb_FVT");
	bm->SP_prms[FVO_id][htb_id] = readValue(bm->ecotest, 1, infile, no_checking, "htb_FVO");
	bm->SP_prms[FVB_id][htb_id] = readValue(bm->ecotest, 1, infile, no_checking, "htb_FVB");
	bm->SP_prms[FMM_id][htb_id] = readValue(bm->ecotest, 1, infile, no_checking, "htb_FMM");
	bm->SP_prms[FMN_id][htb_id] = readValue(bm->ecotest, 1, infile, no_checking, "htb_FMN");
	bm->SP_prms[FBP_id][htb_id] = readValue(bm->ecotest, 1, infile, no_checking, "htb_FBP");
	bm->SP_prms[FDS_id][htb_id] = readValue(bm->ecotest, 1, infile, no_checking, "htb_FDS");
	bm->SP_prms[FDD_id][htb_id] = readValue(bm->ecotest, 1, infile, no_checking, "htb_FDD");
	bm->SP_prms[FDB_id][htb_id] = readValue(bm->ecotest, 1, infile, no_checking, "htb_FDB");
	bm->SP_prms[FDC_id][htb_id] = readValue(bm->ecotest, 1, infile, no_checking, "htb_FDC");
	bm->SP_prms[FDO_id][htb_id] = readValue(bm->ecotest, 1, infile, no_checking, "htb_FDO");
	bm->SP_prms[FDE_id][htb_id] = readValue(bm->ecotest, 1, infile, no_checking, "htb_FDE");
	bm->SP_prms[FDF_id][htb_id] = readValue(bm->ecotest, 1, infile, no_checking, "htb_FDF");
	bm->SP_prms[FDP_id][htb_id] = readValue(bm->ecotest, 1, infile, no_checking, "htb_FDP");
	bm->SP_prms[FDM_id][htb_id] = readValue(bm->ecotest, 1, infile, no_checking, "htb_FDM");
	bm->SP_prms[SHD_id][htb_id] = readValue(bm->ecotest, 1, infile, no_checking, "htb_SHD");
	bm->SP_prms[SHC_id][htb_id] = readValue(bm->ecotest, 1, infile, no_checking, "htb_SHC");
	bm->SP_prms[SHP_id][htb_id] = readValue(bm->ecotest, 1, infile, no_checking, "htb_SHP");
	bm->SP_prms[SHB_id][htb_id] = readValue(bm->ecotest, 1, infile, no_checking, "htb_SHB");
	bm->SP_prms[SHR_id][htb_id] = readValue(bm->ecotest, 1, infile, no_checking, "htb_SHR");
	bm->SP_prms[SSK_id][htb_id] = readValue(bm->ecotest, 1, infile, no_checking, "htb_SSK");
	bm->SP_prms[SB_id][htb_id] = readValue(bm->ecotest, 1, infile, no_checking, "htb_SB");  
	bm->SP_prms[SP_id][htb_id] = readValue(bm->ecotest, 1, infile, no_checking, "htb_SP");  
	bm->SP_prms[REP_id][htb_id] = readValue(bm->ecotest, 1, infile, no_checking, "htb_REP");
	bm->SP_prms[PIN_id][htb_id] = readValue(bm->ecotest, 1, infile, no_checking, "htb_PIN");
	bm->SP_prms[WDG_id][htb_id] = readValue(bm->ecotest, 1, infile, no_checking, "htb_WDG");
	bm->SP_prms[WHB_id][htb_id] = readValue(bm->ecotest, 1, infile, no_checking, "htb_WHB");
	bm->SP_prms[WHT_id][htb_id] = readValue(bm->ecotest, 1, infile, no_checking, "htb_WHT");
	bm->SP_prms[WHS_id][htb_id] = readValue(bm->ecotest, 1, infile, no_checking, "htb_WHS");

/* Fish preference for rebuilding reserves over structure */
	bm->SP_prms[FPS_id][pR_id] = readValue(bm->ecotest, 1, infile, no_checking, "pR_FPS");  
	bm->SP_prms[FPL_id][pR_id] = readValue(bm->ecotest, 1, infile, no_checking, "pR_FPL");  
	bm->SP_prms[FPO_id][pR_id] = readValue(bm->ecotest, 1, infile, no_checking, "pR_FPO");  
	bm->SP_prms[FVS_id][pR_id] = readValue(bm->ecotest, 1, infile, no_checking, "pR_FVS");
	bm->SP_prms[FVD_id][pR_id] = readValue(bm->ecotest, 1, infile, no_checking, "pR_FVD");
	bm->SP_prms[FVV_id][pR_id] = readValue(bm->ecotest, 1, infile, no_checking, "pR_FVV");
	bm->SP_prms[FVT_id][pR_id] = readValue(bm->ecotest, 1, infile, no_checking, "pR_FVT");
	bm->SP_prms[FVO_id][pR_id] = readValue(bm->ecotest, 1, infile, no_checking, "pR_FVO");
	bm->SP_prms[FVB_id][pR_id] = readValue(bm->ecotest, 1, infile, no_checking, "pR_FVB");
	bm->SP_prms[FMM_id][pR_id] = readValue(bm->ecotest, 1, infile, no_checking, "pR_FMM");
	bm->SP_prms[FMN_id][pR_id] = readValue(bm->ecotest, 1, infile, no_checking, "pR_FMN");
	bm->SP_prms[FBP_id][pR_id] = readValue(bm->ecotest, 1, infile, no_checking, "pR_FBP");
	bm->SP_prms[FDS_id][pR_id] = readValue(bm->ecotest, 1, infile, no_checking, "pR_FDS");
	bm->SP_prms[FDD_id][pR_id] = readValue(bm->ecotest, 1, infile, no_checking, "pR_FDD");
	bm->SP_prms[FDB_id][pR_id] = readValue(bm->ecotest, 1, infile, no_checking, "pR_FDB");
	bm->SP_prms[FDC_id][pR_id] = readValue(bm->ecotest, 1, infile, no_checking, "pR_FDC");
	bm->SP_prms[FDO_id][pR_id] = readValue(bm->ecotest, 1, infile, no_checking, "pR_FDO");
	bm->SP_prms[FDE_id][pR_id] = readValue(bm->ecotest, 1, infile, no_checking, "pR_FDE");
	bm->SP_prms[FDF_id][pR_id] = readValue(bm->ecotest, 1, infile, no_checking, "pR_FDF");
	bm->SP_prms[FDP_id][pR_id] = readValue(bm->ecotest, 1, infile, no_checking, "pR_FDP");
	bm->SP_prms[FDM_id][pR_id] = readValue(bm->ecotest, 1, infile, no_checking, "pR_FDM");
	bm->SP_prms[SHD_id][pR_id] = readValue(bm->ecotest, 1, infile, no_checking, "pR_SHD");
	bm->SP_prms[SHC_id][pR_id] = readValue(bm->ecotest, 1, infile, no_checking, "pR_SHC");
	bm->SP_prms[SHP_id][pR_id] = readValue(bm->ecotest, 1, infile, no_checking, "pR_SHP");
	bm->SP_prms[SHB_id][pR_id] = readValue(bm->ecotest, 1, infile, no_checking, "pR_SHB");
	bm->SP_prms[SHR_id][pR_id] = readValue(bm->ecotest, 1, infile, no_checking, "pR_SHR");
	bm->SP_prms[SSK_id][pR_id] = readValue(bm->ecotest, 1, infile, no_checking, "pR_SSK");
	bm->SP_prms[SB_id][pR_id] = readValue(bm->ecotest, 1, infile, no_checking, "pR_SB");  
	bm->SP_prms[SP_id][pR_id] = readValue(bm->ecotest, 1, infile, no_checking, "pR_SP");  
	bm->SP_prms[REP_id][pR_id] = readValue(bm->ecotest, 1, infile, no_checking, "pR_REP");
	bm->SP_prms[PIN_id][pR_id] = readValue(bm->ecotest, 1, infile, no_checking, "pR_PIN");
	bm->SP_prms[WDG_id][pR_id] = readValue(bm->ecotest, 1, infile, no_checking, "pR_WDG");
	bm->SP_prms[WHB_id][pR_id] = readValue(bm->ecotest, 1, infile, no_checking, "pR_WHB");
	bm->SP_prms[WHT_id][pR_id] = readValue(bm->ecotest, 1, infile, no_checking, "pR_WHT");
	bm->SP_prms[WHS_id][pR_id] = readValue(bm->ecotest, 1, infile, no_checking, "pR_WHS");

	printf("**");

/* Length - weight parameters */
	bm->SP_prms[FPS_id][li_a_id] = readValue(bm->ecotest, 1, infile, no_checking, "li_a_FPS");
	bm->SP_prms[FPL_id][li_a_id] = readValue(bm->ecotest, 1, infile, no_checking, "li_a_FPL");
	bm->SP_prms[FPO_id][li_a_id] = readValue(bm->ecotest, 1, infile, no_checking, "li_a_FPO");
	bm->SP_prms[FVS_id][li_a_id] = readValue(bm->ecotest, 1, infile, no_checking, "li_a_FVS");
	bm->SP_prms[FVD_id][li_a_id] = readValue(bm->ecotest, 1, infile, no_checking, "li_a_FVD");
	bm->SP_prms[FVV_id][li_a_id] = readValue(bm->ecotest, 1, infile, no_checking, "li_a_FVV");
	bm->SP_prms[FVT_id][li_a_id] = readValue(bm->ecotest, 1, infile, no_checking, "li_a_FVT");
	bm->SP_prms[FVO_id][li_a_id] = readValue(bm->ecotest, 1, infile, no_checking, "li_a_FVO");
	bm->SP_prms[FVB_id][li_a_id] = readValue(bm->ecotest, 1, infile, no_checking, "li_a_FVB");
	bm->SP_prms[FMM_id][li_a_id] = readValue(bm->ecotest, 1, infile, no_checking, "li_a_FMM");
	bm->SP_prms[FMN_id][li_a_id] = readValue(bm->ecotest, 1, infile, no_checking, "li_a_FMN");
	bm->SP_prms[FBP_id][li_a_id] = readValue(bm->ecotest, 1, infile, no_checking, "li_a_FBP");
	bm->SP_prms[FDS_id][li_a_id] = readValue(bm->ecotest, 1, infile, no_checking, "li_a_FDS");
	bm->SP_prms[FDD_id][li_a_id] = readValue(bm->ecotest, 1, infile, no_checking, "li_a_FDD");
	bm->SP_prms[FDB_id][li_a_id] = readValue(bm->ecotest, 1, infile, no_checking, "li_a_FDB");
	bm->SP_prms[FDC_id][li_a_id] = readValue(bm->ecotest, 1, infile, no_checking, "li_a_FDC");
	bm->SP_prms[FDO_id][li_a_id] = readValue(bm->ecotest, 1, infile, no_checking, "li_a_FDO");
	bm->SP_prms[FDE_id][li_a_id] = readValue(bm->ecotest, 1, infile, no_checking, "li_a_FDE");
	bm->SP_prms[FDF_id][li_a_id] = readValue(bm->ecotest, 1, infile, no_checking, "li_a_FDF");
	bm->SP_prms[FDP_id][li_a_id] = readValue(bm->ecotest, 1, infile, no_checking, "li_a_FDP");
	bm->SP_prms[FDM_id][li_a_id] = readValue(bm->ecotest, 1, infile, no_checking, "li_a_FDM");
	bm->SP_prms[SHD_id][li_a_id] = readValue(bm->ecotest, 1, infile, no_checking, "li_a_SHD");
	bm->SP_prms[SHC_id][li_a_id] = readValue(bm->ecotest, 1, infile, no_checking, "li_a_SHC");
	bm->SP_prms[SHP_id][li_a_id] = readValue(bm->ecotest, 1, infile, no_checking, "li_a_SHP");
	bm->SP_prms[SHB_id][li_a_id] = readValue(bm->ecotest, 1, infile, no_checking, "li_a_SHB");
	bm->SP_prms[SHR_id][li_a_id] = readValue(bm->ecotest, 1, infile, no_checking, "li_a_SHR");
	bm->SP_prms[SSK_id][li_a_id] = readValue(bm->ecotest, 1, infile, no_checking, "li_a_SSK");
	bm->SP_prms[SB_id][li_a_id] = readValue(bm->ecotest, 1, infile, no_checking, "li_a_SB");
	bm->SP_prms[SP_id][li_a_id] = readValue(bm->ecotest, 1, infile, no_checking, "li_a_SP");
	bm->SP_prms[REP_id][li_a_id] = readValue(bm->ecotest, 1, infile, no_checking, "li_a_REP");
	bm->SP_prms[PIN_id][li_a_id] = readValue(bm->ecotest, 1, infile, no_checking, "li_a_PIN");
	bm->SP_prms[WDG_id][li_a_id] = readValue(bm->ecotest, 1, infile, no_checking, "li_a_WDG");
	bm->SP_prms[WHB_id][li_a_id] = readValue(bm->ecotest, 1, infile, no_checking, "li_a_WHB");
	bm->SP_prms[WHT_id][li_a_id] = readValue(bm->ecotest, 1, infile, no_checking, "li_a_WHT");
	bm->SP_prms[WHS_id][li_a_id] = readValue(bm->ecotest, 1, infile, no_checking, "li_a_WHS");
	
	bm->SP_prms[FPS_id][li_b_id] = readValue(bm->ecotest, 1, infile, no_checking, "li_b_FPS");
	bm->SP_prms[FPL_id][li_b_id] = readValue(bm->ecotest, 1, infile, no_checking, "li_b_FPL");
	bm->SP_prms[FPO_id][li_b_id] = readValue(bm->ecotest, 1, infile, no_checking, "li_b_FPO");
	bm->SP_prms[FVS_id][li_b_id] = readValue(bm->ecotest, 1, infile, no_checking, "li_b_FVS");
	bm->SP_prms[FVD_id][li_b_id] = readValue(bm->ecotest, 1, infile, no_checking, "li_b_FVD");
	bm->SP_prms[FVV_id][li_b_id] = readValue(bm->ecotest, 1, infile, no_checking, "li_b_FVV");
	bm->SP_prms[FVT_id][li_b_id] = readValue(bm->ecotest, 1, infile, no_checking, "li_b_FVT");
	bm->SP_prms[FVO_id][li_b_id] = readValue(bm->ecotest, 1, infile, no_checking, "li_b_FVO");
	bm->SP_prms[FVB_id][li_b_id] = readValue(bm->ecotest, 1, infile, no_checking, "li_b_FVB");
	bm->SP_prms[FMM_id][li_b_id] = readValue(bm->ecotest, 1, infile, no_checking, "li_b_FMM");
	bm->SP_prms[FMN_id][li_b_id] = readValue(bm->ecotest, 1, infile, no_checking, "li_b_FMN");
	bm->SP_prms[FBP_id][li_b_id] = readValue(bm->ecotest, 1, infile, no_checking, "li_b_FBP");
	bm->SP_prms[FDS_id][li_b_id] = readValue(bm->ecotest, 1, infile, no_checking, "li_b_FDS");
	bm->SP_prms[FDD_id][li_b_id] = readValue(bm->ecotest, 1, infile, no_checking, "li_b_FDD");
	bm->SP_prms[FDB_id][li_b_id] = readValue(bm->ecotest, 1, infile, no_checking, "li_b_FDB");
	bm->SP_prms[FDC_id][li_b_id] = readValue(bm->ecotest, 1, infile, no_checking, "li_b_FDC");
	bm->SP_prms[FDO_id][li_b_id] = readValue(bm->ecotest, 1, infile, no_checking, "li_b_FDO");
	bm->SP_prms[FDE_id][li_b_id] = readValue(bm->ecotest, 1, infile, no_checking, "li_b_FDE");
	bm->SP_prms[FDF_id][li_b_id] = readValue(bm->ecotest, 1, infile, no_checking, "li_b_FDF");
	bm->SP_prms[FDP_id][li_b_id] = readValue(bm->ecotest, 1, infile, no_checking, "li_b_FDP");
	bm->SP_prms[FDM_id][li_b_id] = readValue(bm->ecotest, 1, infile, no_checking, "li_b_FDM");
	bm->SP_prms[SHD_id][li_b_id] = readValue(bm->ecotest, 1, infile, no_checking, "li_b_SHD");
	bm->SP_prms[SHC_id][li_b_id] = readValue(bm->ecotest, 1, infile, no_checking, "li_b_SHC");
	bm->SP_prms[SHP_id][li_b_id] = readValue(bm->ecotest, 1, infile, no_checking, "li_b_SHP");
	bm->SP_prms[SHB_id][li_b_id] = readValue(bm->ecotest, 1, infile, no_checking, "li_b_SHB");
	bm->SP_prms[SHR_id][li_b_id] = readValue(bm->ecotest, 1, infile, no_checking, "li_b_SHR");
	bm->SP_prms[SSK_id][li_b_id] = readValue(bm->ecotest, 1, infile, no_checking, "li_b_SSK");
	bm->SP_prms[SB_id][li_b_id] = readValue(bm->ecotest, 1, infile, no_checking, "li_b_SB");
	bm->SP_prms[SP_id][li_b_id] = readValue(bm->ecotest, 1, infile, no_checking, "li_b_SP");
	bm->SP_prms[REP_id][li_b_id] = readValue(bm->ecotest, 1, infile, no_checking, "li_b_REP");
	bm->SP_prms[PIN_id][li_b_id] = readValue(bm->ecotest, 1, infile, no_checking, "li_b_PIN");
	bm->SP_prms[WDG_id][li_b_id] = readValue(bm->ecotest, 1, infile, no_checking, "li_b_WDG");
	bm->SP_prms[WHB_id][li_b_id] = readValue(bm->ecotest, 1, infile, no_checking, "li_b_WHB");
	bm->SP_prms[WHT_id][li_b_id] = readValue(bm->ecotest, 1, infile, no_checking, "li_b_WHT");
	bm->SP_prms[WHS_id][li_b_id] = readValue(bm->ecotest, 1, infile, no_checking, "li_b_WHS");
	
/* Depth consumers can dig into, are found down to in the sediment */
	KDEP_BFS = readValue(bm->ecotest, 1, infile, no_checking, "KDEP_BFS");
	KDEP_BFF = readValue(bm->ecotest, 1, infile, no_checking, "KDEP_BFF");
	KDEP_BFD = readValue(bm->ecotest, 1, infile, no_checking, "KDEP_BFD");
	KDEP_BD = readValue(bm->ecotest, 1, infile, no_checking, "KDEP_BD");
	KDEP_BC = readValue(bm->ecotest, 1, infile, no_checking, "KDEP_BC");
	KDEP_BG = readValue(bm->ecotest, 1, infile, no_checking, "KDEP_BG");
	KDEP_BMS = readValue(bm->ecotest, 1, infile, no_checking, "KDEP_BMS");
	KDEP_BML = readValue(bm->ecotest, 1, infile, no_checking, "KDEP_BML");
	KDEP_BMD = readValue(bm->ecotest, 1, infile, no_checking, "KDEP_BMD");
	KDEP_BO = readValue(bm->ecotest, 1, infile, no_checking, "KDEP_BO");
	KDEP_CEP = readValue(bm->ecotest, 1, infile, no_checking, "KDEP_CEP");
	KDEP_PWN = readValue(bm->ecotest, 1, infile, no_checking, "KDEP_PWN");
	KDEP_Demfish = readValue(bm->ecotest, 1, infile, no_checking, "KDEP_Demfish");
	KDEP_Pelfish = readValue(bm->ecotest, 1, infile, no_checking, "KDEP_Pelfish");
	bm->SP_prms[SB_id][KDEP_id] = readValue(bm->ecotest, 1, infile, no_checking, "KDEP_SB");
	bm->SP_prms[SHD_id][KDEP_id] = readValue(bm->ecotest, 1, infile, no_checking, "KDEP_SHD");
	bm->SP_prms[PIN_id][KDEP_id] = readValue(bm->ecotest, 1, infile, no_checking, "KDEP_PIN");

	for(sp=0; sp<bm->K_num_vert_sp; sp++){
		if(bm->SP_prms[sp][isfish_id] > 0){
			if(bm->SP_prms[sp][flagdem_id] > 0)
				bm->SP_prms[sp][KDEP_id] = KDEP_Demfish;
			else
				bm->SP_prms[sp][KDEP_id] = KDEP_Pelfish;
		}
		else if(bm->SP_prms[sp][isshark_id] > 0)
			bm->SP_prms[sp][KDEP_id] = bm->SP_prms[SHD_id][KDEP_id];
		else if(bm->SP_prms[sp][isbird_id] > 0)
			bm->SP_prms[sp][KDEP_id] = bm->SP_prms[SB_id][KDEP_id];
		else 
			bm->SP_prms[sp][KDEP_id] = bm->SP_prms[PIN_id][KDEP_id];
	}

	
/* Assimilation efficiency of invertebrate consumers on live food */
	E_ZG = readValue(bm->ecotest, 1, infile, proportion_check, "E_ZG");
	E_ZL = readValue(bm->ecotest, 1, infile, proportion_check, "E_ZL");
	E_ZM = readValue(bm->ecotest, 1, infile, proportion_check, "E_ZM");
	E_ZS = readValue(bm->ecotest, 1, infile, proportion_check, "E_ZS");
	E_DF = readValue(bm->ecotest, 1, infile, proportion_check, "E_DF");
	E_BFS = readValue(bm->ecotest, 1, infile, proportion_check, "E_BFS");
	E_BFF = readValue(bm->ecotest, 1, infile, proportion_check, "E_BFF");
	E_BFD = readValue(bm->ecotest, 1, infile, proportion_check, "E_BFD");
	E_BD = readValue(bm->ecotest, 1, infile, proportion_check, "E_BD");
	E_BC = readValue(bm->ecotest, 1, infile, proportion_check, "E_BC");
	E_BG = readValue(bm->ecotest, 1, infile, proportion_check, "E_BG");
	E_BMS = readValue(bm->ecotest, 1, infile, proportion_check, "E_BMS");
	E_BML = readValue(bm->ecotest, 1, infile, proportion_check, "E_BML");
	E_BMD = readValue(bm->ecotest, 1, infile, proportion_check, "E_BMD");
	E_BO = readValue(bm->ecotest, 1, infile, proportion_check, "E_BO");
	E_CEP = readValue(bm->ecotest, 1, infile, proportion_check, "E_CEP");
	E_PWN = readValue(bm->ecotest, 1, infile, proportion_check, "E_PWN");
	
/* Assimilation efficiency of invertebrate consumers on labile detritus */
	EDL_BB = readValue(bm->ecotest, 1, infile, proportion_check, "EDL_BB");
	EDL_BD = readValue(bm->ecotest, 1, infile, proportion_check, "EDL_BD");
	EDL_BC = readValue(bm->ecotest, 1, infile, proportion_check, "EDL_BC");
	EDL_BO = readValue(bm->ecotest, 1, infile, proportion_check, "EDL_BO");
	EDL_BG = readValue(bm->ecotest, 1, infile, proportion_check, "EDL_BG");
	EDL_BMS = readValue(bm->ecotest, 1, infile, proportion_check, "EDL_BMS");
	EDL_BML = readValue(bm->ecotest, 1, infile, proportion_check, "EDL_BML");
	EDL_BMD = readValue(bm->ecotest, 1, infile, proportion_check, "EDL_BMD");
	EDL_BFS = readValue(bm->ecotest, 1, infile, proportion_check, "EDL_BFS");
	EDL_BFF = readValue(bm->ecotest, 1, infile, proportion_check, "EDL_BFF");
	EDL_BFD = readValue(bm->ecotest, 1, infile, proportion_check, "EDL_BFD");
	EDL_BO = readValue(bm->ecotest, 1, infile, proportion_check, "EDL_BO");
	EDL_ZS = readValue(bm->ecotest, 1, infile, proportion_check, "EDL_ZS");
	EDL_ZM = readValue(bm->ecotest, 1, infile, proportion_check, "EDL_ZM");
	EDL_ZL = readValue(bm->ecotest, 1, infile, proportion_check, "EDL_ZL");
	EDL_ZG = readValue(bm->ecotest, 1, infile, proportion_check, "EDL_ZG");
	EDL_PB = readValue(bm->ecotest, 1, infile, proportion_check, "EDL_PB");
	EDL_CEP = readValue(bm->ecotest, 1, infile, proportion_check, "EDL_CEP");
	EDL_PWN = readValue(bm->ecotest, 1, infile, proportion_check, "EDL_PWN");
	
/* Assimilation efficiency of invertebrate consumers on refractory detritus */
	EDR_ZS = readValue(bm->ecotest, 1, infile, proportion_check, "EDR_ZS");
	EDR_ZM = readValue(bm->ecotest, 1, infile, proportion_check, "EDR_ZM");
	EDR_ZL = readValue(bm->ecotest, 1, infile, proportion_check, "EDR_ZL");
	EDR_ZG = readValue(bm->ecotest, 1, infile, proportion_check, "EDR_ZG");
	EDR_PB = readValue(bm->ecotest, 1, infile, proportion_check, "EDR_PB");
	EDR_BB = readValue(bm->ecotest, 1, infile, proportion_check, "EDR_BB");
	EDR_BD = readValue(bm->ecotest, 1, infile, proportion_check, "EDR_BD");
	EDR_BC = readValue(bm->ecotest, 1, infile, proportion_check, "EDR_BC");
	EDR_BO = readValue(bm->ecotest, 1, infile, proportion_check, "EDR_BO");
	EDR_CEP = readValue(bm->ecotest, 1, infile, proportion_check, "EDR_CEP");
	EDR_PWN = readValue(bm->ecotest, 1, infile, proportion_check, "EDR_PWN");
	EDR_BFS = readValue(bm->ecotest, 1, infile, proportion_check, "EDR_BFS");
	EDR_BFD = readValue(bm->ecotest, 1, infile, proportion_check, "EDR_BFD");
	EDR_BFF = readValue(bm->ecotest, 1, infile, proportion_check, "EDR_BFF");
	EDR_BML = readValue(bm->ecotest, 1, infile, proportion_check, "EDR_BML");
	EDR_BMD = readValue(bm->ecotest, 1, infile, proportion_check, "EDR_BMD");
	EDR_BMS = readValue(bm->ecotest, 1, infile, proportion_check, "EDR_BMS");
	EDR_BG = readValue(bm->ecotest, 1, infile, proportion_check, "EDR_BG");
	
/* Assimilation efficiencies of vertebrate consumers */
	bm->SP_prms[FPL_id][E1_id] = readValue(bm->ecotest, 1, infile, proportion_check, "E_FPL");
	bm->SP_prms[FPS_id][E1_id] = readValue(bm->ecotest, 1, infile, proportion_check, "E_FPS");
	bm->SP_prms[FPO_id][E1_id] = readValue(bm->ecotest, 1, infile, proportion_check, "E_FPO");
	bm->SP_prms[FVD_id][E1_id] = readValue(bm->ecotest, 1, infile, proportion_check, "E_FVD");
	bm->SP_prms[FVV_id][E1_id] = readValue(bm->ecotest, 1, infile, proportion_check, "E_FVV");
	bm->SP_prms[FVS_id][E1_id] = readValue(bm->ecotest, 1, infile, proportion_check, "E_FVS");
	bm->SP_prms[FVT_id][E1_id] = readValue(bm->ecotest, 1, infile, proportion_check, "E_FVT");
	bm->SP_prms[FVO_id][E1_id] = readValue(bm->ecotest, 1, infile, proportion_check, "E_FVO");
	bm->SP_prms[FVB_id][E1_id] = readValue(bm->ecotest, 1, infile, proportion_check, "E_FVB");
	bm->SP_prms[FMM_id][E1_id] = readValue(bm->ecotest, 1, infile, proportion_check, "E_FMM");
	bm->SP_prms[FMN_id][E1_id] = readValue(bm->ecotest, 1, infile, proportion_check, "E_FMN");
	bm->SP_prms[FBP_id][E1_id] = readValue(bm->ecotest, 1, infile, proportion_check, "E_FBP");
	bm->SP_prms[FDD_id][E1_id] = readValue(bm->ecotest, 1, infile, proportion_check, "E_FDD");
	bm->SP_prms[FDS_id][E1_id] = readValue(bm->ecotest, 1, infile, proportion_check, "E_FDS");
	bm->SP_prms[FDB_id][E1_id] = readValue(bm->ecotest, 1, infile, proportion_check, "E_FDB");
	bm->SP_prms[FDC_id][E1_id] = readValue(bm->ecotest, 1, infile, proportion_check, "E_FDC");
	bm->SP_prms[FDO_id][E1_id] = readValue(bm->ecotest, 1, infile, proportion_check, "E_FDO");
	bm->SP_prms[FDE_id][E1_id] = readValue(bm->ecotest, 1, infile, proportion_check, "E_FDE");
	bm->SP_prms[FDF_id][E1_id] = readValue(bm->ecotest, 1, infile, proportion_check, "E_FDF");
	bm->SP_prms[FDP_id][E1_id] = readValue(bm->ecotest, 1, infile, proportion_check, "E_FDP");
	bm->SP_prms[FDM_id][E1_id] = readValue(bm->ecotest, 1, infile, proportion_check, "E_FDM");
	bm->SP_prms[SHD_id][E1_id] = readValue(bm->ecotest, 1, infile, proportion_check, "E_SHD");
	bm->SP_prms[SHC_id][E1_id] = readValue(bm->ecotest, 1, infile, proportion_check, "E_SHC");
	bm->SP_prms[SHP_id][E1_id] = readValue(bm->ecotest, 1, infile, proportion_check, "E_SHP");
	bm->SP_prms[SHB_id][E1_id] = readValue(bm->ecotest, 1, infile, proportion_check, "E_SHB");
	bm->SP_prms[SHR_id][E1_id] = readValue(bm->ecotest, 1, infile, proportion_check, "E_SHR");
	bm->SP_prms[SSK_id][E1_id] = readValue(bm->ecotest, 1, infile, proportion_check, "E_SSK");
	bm->SP_prms[SB_id][E1_id] = readValue(bm->ecotest, 1, infile, proportion_check, "E_SB");
	bm->SP_prms[SP_id][E1_id] = readValue(bm->ecotest, 1, infile, proportion_check, "E_SP");
	bm->SP_prms[REP_id][E1_id] = readValue(bm->ecotest, 1, infile, proportion_check, "E_REP");
	bm->SP_prms[PIN_id][E1_id] = readValue(bm->ecotest, 1, infile, proportion_check, "E_PIN");
	bm->SP_prms[WDG_id][E1_id] = readValue(bm->ecotest, 1, infile, proportion_check, "E_WDG");
	bm->SP_prms[WHB_id][E1_id] = readValue(bm->ecotest, 1, infile, proportion_check, "E_WHB");
	bm->SP_prms[WHT_id][E1_id] = readValue(bm->ecotest, 1, infile, proportion_check, "E_WHT");
	bm->SP_prms[WHS_id][E1_id] = readValue(bm->ecotest, 1, infile, proportion_check, "E_WHS");

	bm->SP_prms[FPL_id][E2_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EPlant_FPL");
	bm->SP_prms[FPS_id][E2_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EPlant_FPS");
	bm->SP_prms[FPO_id][E2_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EPlant_FPO");
	bm->SP_prms[FVD_id][E2_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EPlant_FVD");
	bm->SP_prms[FVV_id][E2_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EPlant_FVV");
	bm->SP_prms[FVS_id][E2_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EPlant_FVS");
	bm->SP_prms[FVT_id][E2_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EPlant_FVT");
	bm->SP_prms[FVO_id][E2_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EPlant_FVO");
	bm->SP_prms[FVB_id][E2_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EPlant_FVB");
	bm->SP_prms[FMM_id][E2_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EPlant_FMM");
	bm->SP_prms[FMN_id][E2_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EPlant_FMN");
	bm->SP_prms[FBP_id][E2_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EPlant_FBP");
	bm->SP_prms[FDD_id][E2_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EPlant_FDD");
	bm->SP_prms[FDS_id][E2_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EPlant_FDS");
	bm->SP_prms[FDB_id][E2_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EPlant_FDB");
	bm->SP_prms[FDC_id][E2_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EPlant_FDC");
	bm->SP_prms[FDO_id][E2_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EPlant_FDO");
	bm->SP_prms[FDE_id][E2_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EPlant_FDE");
	bm->SP_prms[FDF_id][E2_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EPlant_FDF");
	bm->SP_prms[FDP_id][E2_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EPlant_FDP");
	bm->SP_prms[FDM_id][E2_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EPlant_FDM");
	bm->SP_prms[SHD_id][E2_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EPlant_SHD");
	bm->SP_prms[SHC_id][E2_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EPlant_SHC");
	bm->SP_prms[SHP_id][E2_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EPlant_SHP");
	bm->SP_prms[SHB_id][E2_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EPlant_SHB");
	bm->SP_prms[SHR_id][E2_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EPlant_SHR");
	bm->SP_prms[SSK_id][E2_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EPlant_SSK");
	bm->SP_prms[SB_id][E2_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EPlant_SB");
	bm->SP_prms[SP_id][E2_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EPlant_SP");
	bm->SP_prms[REP_id][E2_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EPlant_REP");
	bm->SP_prms[PIN_id][E2_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EPlant_PIN");
	bm->SP_prms[WDG_id][E2_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EPlant_WDG");
	bm->SP_prms[WHB_id][E2_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EPlant_WHB");
	bm->SP_prms[WHT_id][E2_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EPlant_WHT");
	bm->SP_prms[WHS_id][E2_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EPlant_WHS");

	bm->SP_prms[FPL_id][E3_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EDL_FPL");
	bm->SP_prms[FPS_id][E3_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EDL_FPS");
	bm->SP_prms[FPO_id][E3_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EDL_FPO");
	bm->SP_prms[FVD_id][E3_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EDL_FVD");
	bm->SP_prms[FVV_id][E3_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EDL_FVV");
	bm->SP_prms[FVS_id][E3_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EDL_FVS");
	bm->SP_prms[FVT_id][E3_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EDL_FVT");
	bm->SP_prms[FVO_id][E3_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EDL_FVO");
	bm->SP_prms[FVB_id][E3_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EDL_FVB");
	bm->SP_prms[FMM_id][E3_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EDL_FMM");
	bm->SP_prms[FMN_id][E3_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EDL_FMN");
	bm->SP_prms[FBP_id][E3_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EDL_FBP");
	bm->SP_prms[FDD_id][E3_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EDL_FDD");
	bm->SP_prms[FDS_id][E3_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EDL_FDS");
	bm->SP_prms[FDB_id][E3_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EDL_FDB");
	bm->SP_prms[FDC_id][E3_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EDL_FDC");
	bm->SP_prms[FDO_id][E3_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EDL_FDO");
	bm->SP_prms[FDE_id][E3_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EDL_FDE");
	bm->SP_prms[FDF_id][E3_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EDL_FDF");
	bm->SP_prms[FDP_id][E3_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EDL_FDP");
	bm->SP_prms[FDM_id][E3_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EDL_FDM");
	bm->SP_prms[SHD_id][E3_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EDL_SHD");
	bm->SP_prms[SHC_id][E3_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EDL_SHC");
	bm->SP_prms[SHP_id][E3_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EDL_SHP");
	bm->SP_prms[SHB_id][E3_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EDL_SHB");
	bm->SP_prms[SHR_id][E3_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EDL_SHR");
	bm->SP_prms[SSK_id][E3_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EDL_SSK");
	bm->SP_prms[SB_id][E3_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EDL_SB");
	bm->SP_prms[SP_id][E3_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EDL_SP");
	bm->SP_prms[REP_id][E3_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EDL_REP");
	bm->SP_prms[PIN_id][E3_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EDL_PIN");
	bm->SP_prms[WDG_id][E3_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EDL_WDG");
	bm->SP_prms[WHB_id][E3_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EDL_WHB");
	bm->SP_prms[WHT_id][E3_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EDL_WHT");
	bm->SP_prms[WHS_id][E3_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EDL_WHS");

	bm->SP_prms[FPL_id][E4_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EDR_FPL");
	bm->SP_prms[FPS_id][E4_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EDR_FPS");
	bm->SP_prms[FPO_id][E4_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EDR_FPO");
	bm->SP_prms[FVD_id][E4_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EDR_FVD");
	bm->SP_prms[FVV_id][E4_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EDR_FVV");
	bm->SP_prms[FVS_id][E4_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EDR_FVS");
	bm->SP_prms[FVT_id][E4_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EDR_FVT");
	bm->SP_prms[FVO_id][E4_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EDR_FVO");
	bm->SP_prms[FVB_id][E4_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EDR_FVB");
	bm->SP_prms[FMM_id][E4_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EDR_FMM");
	bm->SP_prms[FMN_id][E4_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EDR_FMN");
	bm->SP_prms[FBP_id][E4_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EDR_FBP");
	bm->SP_prms[FDD_id][E4_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EDR_FDD");
	bm->SP_prms[FDS_id][E4_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EDR_FDS");
	bm->SP_prms[FDB_id][E4_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EDR_FDB");
	bm->SP_prms[FDC_id][E4_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EDR_FDC");
	bm->SP_prms[FDO_id][E4_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EDR_FDO");
	bm->SP_prms[FDE_id][E4_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EDR_FDE");
	bm->SP_prms[FDF_id][E4_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EDR_FDF");
	bm->SP_prms[FDP_id][E4_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EDR_FDP");
	bm->SP_prms[FDM_id][E4_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EDR_FDM");
	bm->SP_prms[SHD_id][E4_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EDR_SHD");
	bm->SP_prms[SHC_id][E4_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EDR_SHC");
	bm->SP_prms[SHP_id][E4_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EDR_SHP");
	bm->SP_prms[SHB_id][E4_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EDR_SHB");
	bm->SP_prms[SHR_id][E4_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EDR_SHR");
	bm->SP_prms[SSK_id][E4_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EDR_SSK");
	bm->SP_prms[SB_id][E4_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EDR_SB");
	bm->SP_prms[SP_id][E4_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EDR_SP");
	bm->SP_prms[REP_id][E4_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EDR_REP");
	bm->SP_prms[PIN_id][E4_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EDR_PIN");
	bm->SP_prms[WDG_id][E4_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EDR_WDG");
	bm->SP_prms[WHB_id][E4_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EDR_WHB");
	bm->SP_prms[WHT_id][E4_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EDR_WHT");
	bm->SP_prms[WHS_id][E4_id] = readValue(bm->ecotest, 1, infile, proportion_check, "EDR_WHS");
	
	/* In case need temperature dependent efficiencies store original values */
	for(sp=0; sp<bm->K_num_vert_sp; sp++){
		bm->SP_prms[sp][E1orig_id] = bm->SP_prms[sp][E1_id];
		bm->SP_prms[sp][E2orig_id] = bm->SP_prms[sp][E2_id];
		bm->SP_prms[sp][E3orig_id] = bm->SP_prms[sp][E3_id];
		bm->SP_prms[sp][E4orig_id] = bm->SP_prms[sp][E4_id];
	}

/* Fish respiration */
	bm->SP_prms[FPS_id][KA_id] = readValue(bm->ecotest, 1, infile, no_checking, "KA_FPS");  
	bm->SP_prms[FPL_id][KA_id] = readValue(bm->ecotest, 1, infile, no_checking, "KA_FPL");  
	bm->SP_prms[FPO_id][KA_id] = readValue(bm->ecotest, 1, infile, no_checking, "KA_FPO");  
	bm->SP_prms[FVS_id][KA_id] = readValue(bm->ecotest, 1, infile, no_checking, "KA_FVS");
	bm->SP_prms[FVD_id][KA_id] = readValue(bm->ecotest, 1, infile, no_checking, "KA_FVD");
	bm->SP_prms[FVV_id][KA_id] = readValue(bm->ecotest, 1, infile, no_checking, "KA_FVV");
	bm->SP_prms[FVT_id][KA_id] = readValue(bm->ecotest, 1, infile, no_checking, "KA_FVT");
	bm->SP_prms[FVO_id][KA_id] = readValue(bm->ecotest, 1, infile, no_checking, "KA_FVO");
	bm->SP_prms[FVB_id][KA_id] = readValue(bm->ecotest, 1, infile, no_checking, "KA_FVB");
	bm->SP_prms[FMM_id][KA_id] = readValue(bm->ecotest, 1, infile, no_checking, "KA_FMM");
	bm->SP_prms[FMN_id][KA_id] = readValue(bm->ecotest, 1, infile, no_checking, "KA_FMN");
	bm->SP_prms[FBP_id][KA_id] = readValue(bm->ecotest, 1, infile, no_checking, "KA_FBP");
	bm->SP_prms[FDS_id][KA_id] = readValue(bm->ecotest, 1, infile, no_checking, "KA_FDS");
	bm->SP_prms[FDD_id][KA_id] = readValue(bm->ecotest, 1, infile, no_checking, "KA_FDD");
	bm->SP_prms[FDB_id][KA_id] = readValue(bm->ecotest, 1, infile, no_checking, "KA_FDB");
	bm->SP_prms[FDC_id][KA_id] = readValue(bm->ecotest, 1, infile, no_checking, "KA_FDC");
	bm->SP_prms[FDO_id][KA_id] = readValue(bm->ecotest, 1, infile, no_checking, "KA_FDO");
	bm->SP_prms[FDE_id][KA_id] = readValue(bm->ecotest, 1, infile, no_checking, "KA_FDE");
	bm->SP_prms[FDF_id][KA_id] = readValue(bm->ecotest, 1, infile, no_checking, "KA_FDF");
	bm->SP_prms[FDP_id][KA_id] = readValue(bm->ecotest, 1, infile, no_checking, "KA_FDP");
	bm->SP_prms[FDM_id][KA_id] = readValue(bm->ecotest, 1, infile, no_checking, "KA_FDM");
	bm->SP_prms[SHD_id][KA_id] = readValue(bm->ecotest, 1, infile, no_checking, "KA_SHD");
	bm->SP_prms[SHC_id][KA_id] = readValue(bm->ecotest, 1, infile, no_checking, "KA_SHC");
	bm->SP_prms[SHP_id][KA_id] = readValue(bm->ecotest, 1, infile, no_checking, "KA_SHP");
	bm->SP_prms[SHB_id][KA_id] = readValue(bm->ecotest, 1, infile, no_checking, "KA_SHB");
	bm->SP_prms[SHR_id][KA_id] = readValue(bm->ecotest, 1, infile, no_checking, "KA_SHR");
	bm->SP_prms[SSK_id][KA_id] = readValue(bm->ecotest, 1, infile, no_checking, "KA_SSK");
	bm->SP_prms[SB_id][KA_id] = readValue(bm->ecotest, 1, infile, no_checking, "KA_SB");  
	bm->SP_prms[SP_id][KA_id] = readValue(bm->ecotest, 1, infile, no_checking, "KA_SP");  
	bm->SP_prms[REP_id][KA_id] = readValue(bm->ecotest, 1, infile, no_checking, "KA_REP");
	bm->SP_prms[PIN_id][KA_id] = readValue(bm->ecotest, 1, infile, no_checking, "KA_PIN");
	bm->SP_prms[WDG_id][KA_id] = readValue(bm->ecotest, 1, infile, no_checking, "KA_WDG");
	bm->SP_prms[WHB_id][KA_id] = readValue(bm->ecotest, 1, infile, no_checking, "KA_WHB");
	bm->SP_prms[WHT_id][KA_id] = readValue(bm->ecotest, 1, infile, no_checking, "KA_WHT");
	bm->SP_prms[WHS_id][KA_id] = readValue(bm->ecotest, 1, infile, no_checking, "KA_WHS");
	
	bm->SP_prms[FPS_id][KB_id] = readValue(bm->ecotest, 1, infile, no_checking, "KB_FPS");  
	bm->SP_prms[FPL_id][KB_id] = readValue(bm->ecotest, 1, infile, no_checking, "KB_FPL");  
	bm->SP_prms[FPO_id][KB_id] = readValue(bm->ecotest, 1, infile, no_checking, "KB_FPO");  
	bm->SP_prms[FVS_id][KB_id] = readValue(bm->ecotest, 1, infile, no_checking, "KB_FVS");
	bm->SP_prms[FVD_id][KB_id] = readValue(bm->ecotest, 1, infile, no_checking, "KB_FVD");
	bm->SP_prms[FVV_id][KB_id] = readValue(bm->ecotest, 1, infile, no_checking, "KB_FVV");
	bm->SP_prms[FVT_id][KB_id] = readValue(bm->ecotest, 1, infile, no_checking, "KB_FVT");
	bm->SP_prms[FVO_id][KB_id] = readValue(bm->ecotest, 1, infile, no_checking, "KB_FVO");
	bm->SP_prms[FVB_id][KB_id] = readValue(bm->ecotest, 1, infile, no_checking, "KB_FVB");
	bm->SP_prms[FMM_id][KB_id] = readValue(bm->ecotest, 1, infile, no_checking, "KB_FMM");
	bm->SP_prms[FMN_id][KB_id] = readValue(bm->ecotest, 1, infile, no_checking, "KB_FMN");
	bm->SP_prms[FBP_id][KB_id] = readValue(bm->ecotest, 1, infile, no_checking, "KB_FBP");
	bm->SP_prms[FDS_id][KB_id] = readValue(bm->ecotest, 1, infile, no_checking, "KB_FDS");
	bm->SP_prms[FDD_id][KB_id] = readValue(bm->ecotest, 1, infile, no_checking, "KB_FDD");
	bm->SP_prms[FDB_id][KB_id] = readValue(bm->ecotest, 1, infile, no_checking, "KB_FDB");
	bm->SP_prms[FDC_id][KB_id] = readValue(bm->ecotest, 1, infile, no_checking, "KB_FDC");
	bm->SP_prms[FDO_id][KB_id] = readValue(bm->ecotest, 1, infile, no_checking, "KB_FDO");
	bm->SP_prms[FDE_id][KB_id] = readValue(bm->ecotest, 1, infile, no_checking, "KB_FDE");
	bm->SP_prms[FDF_id][KB_id] = readValue(bm->ecotest, 1, infile, no_checking, "KB_FDF");
	bm->SP_prms[FDP_id][KB_id] = readValue(bm->ecotest, 1, infile, no_checking, "KB_FDP");
	bm->SP_prms[FDM_id][KB_id] = readValue(bm->ecotest, 1, infile, no_checking, "KB_FDM");
	bm->SP_prms[SHD_id][KB_id] = readValue(bm->ecotest, 1, infile, no_checking, "KB_SHD");
	bm->SP_prms[SHC_id][KB_id] = readValue(bm->ecotest, 1, infile, no_checking, "KB_SHC");
	bm->SP_prms[SHP_id][KB_id] = readValue(bm->ecotest, 1, infile, no_checking, "KB_SHP");
	bm->SP_prms[SHB_id][KB_id] = readValue(bm->ecotest, 1, infile, no_checking, "KB_SHB");
	bm->SP_prms[SHR_id][KB_id] = readValue(bm->ecotest, 1, infile, no_checking, "KB_SHR");
	bm->SP_prms[SSK_id][KB_id] = readValue(bm->ecotest, 1, infile, no_checking, "KB_SSK");
	bm->SP_prms[SB_id][KB_id] = readValue(bm->ecotest, 1, infile, no_checking, "KB_SB");  
	bm->SP_prms[SP_id][KB_id] = readValue(bm->ecotest, 1, infile, no_checking, "KB_SP");  
	bm->SP_prms[REP_id][KB_id] = readValue(bm->ecotest, 1, infile, no_checking, "KB_REP");
	bm->SP_prms[PIN_id][KB_id] = readValue(bm->ecotest, 1, infile, no_checking, "KB_PIN");
	bm->SP_prms[WDG_id][KB_id] = readValue(bm->ecotest, 1, infile, no_checking, "KB_WDG");
	bm->SP_prms[WHB_id][KB_id] = readValue(bm->ecotest, 1, infile, no_checking, "KB_WHB");
	bm->SP_prms[WHT_id][KB_id] = readValue(bm->ecotest, 1, infile, no_checking, "KB_WHT");
	bm->SP_prms[WHS_id][KB_id] = readValue(bm->ecotest, 1, infile, no_checking, "KB_WHS");
	
	printf("**");

	KST_fish = readValue(bm->ecotest, 1, infile, no_checking, "KST_fish");  
	KST_shark = readValue(bm->ecotest, 1, infile, no_checking, "KST_shark");
	KST_bird = readValue(bm->ecotest, 1, infile, no_checking, "KST_bird");  
	KST_mammal = readValue(bm->ecotest, 1, infile, no_checking, "KST_mammal");

	for(sp=0; sp<bm->K_num_vert_sp; sp++){
		if(bm->SP_prms[sp][isfish_id] > 0)
			bm->SP_prms[sp][KST_id] = KST_fish;
		else if(bm->SP_prms[sp][isshark_id] > 0)
			bm->SP_prms[sp][KST_id] = KST_shark;
		else if(bm->SP_prms[sp][isbird_id] > 0)
			bm->SP_prms[sp][KST_id] = KST_bird;
		else 
			bm->SP_prms[sp][KST_id] = KST_mammal;
	}
	
	Ktmp_fish = readValue(bm->ecotest, 1, infile, no_checking, "Ktmp_fish"); 	
	Ktmp_shark = readValue(bm->ecotest, 1, infile, no_checking, "Ktmp_shark");
	Ktmp_bird = readValue(bm->ecotest, 1, infile, no_checking, "Ktmp_bird");  
	Ktmp_mammal = readValue(bm->ecotest, 1, infile, no_checking, "Ktmp_mammal");
	
	for(sp=0; sp<bm->K_num_vert_sp; sp++){
		if(bm->SP_prms[sp][isfish_id] > 0)
			bm->SP_prms[sp][Ktmp_id] = Ktmp_fish;
		else if(bm->SP_prms[sp][isshark_id] > 0)
			bm->SP_prms[sp][Ktmp_id] = Ktmp_shark;
		else if(bm->SP_prms[sp][isbird_id] > 0)
			bm->SP_prms[sp][Ktmp_id] = Ktmp_bird;
		else 
			bm->SP_prms[sp][Ktmp_id] = Ktmp_mammal;
	}

	/** Mortality **********************************************************************************************/ 
	
/* Lysis rate of microalgaes */
	KLYS_PL = readValue(bm->ecotest, 1, infile, proportion_check, "KLYS_PL")/numsec;
	KLYS_PS = readValue(bm->ecotest, 1, infile, proportion_check, "KLYS_PS")/numsec;
	KLYS_MB = readValue(bm->ecotest, 1, infile, proportion_check, "KLYS_MB")/numsec;
	KLYS_DF = readValue(bm->ecotest, 1, infile, proportion_check, "KLYS_DF")/numsec;
	
/* Linear mortality */
	bm->SP_prms[PLguild_id][mL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mL_PL_T15")/numsec;
	bm->SP_prms[PSguild_id][mL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mL_PS_T15")/numsec;
	bm->SP_prms[MBguild_id][mL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mL_MB_T15")/numsec;
	bm->SP_prms[DFguild_id][mL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mL_DF_T15")/numsec;
	bm->SP_prms[MAguild_id][mL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mL_MA_T15")/numsec;
	bm->SP_prms[SGguild_id][mL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mL_SG_T15")/numsec;
	bm->SP_prms[ZGguild_id][mL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mL_ZG_T15")/numsec;
	bm->SP_prms[ZLguild_id][mL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mL_ZL_T15")/numsec;
	bm->SP_prms[ZMguild_id][mL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mL_ZM_T15")/numsec;
	bm->SP_prms[ZSguild_id][mL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mL_ZS_T15")/numsec;
	bm->SP_prms[BFSguild_id][mL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mL_BFS_T15")/numsec;
	bm->SP_prms[BFFguild_id][mL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mL_BFF_T15")/numsec;
	bm->SP_prms[BFDguild_id][mL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mL_BFD_T15")/numsec;
	bm->SP_prms[BDguild_id][mL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mL_BD_T15")/numsec;
	bm->SP_prms[BCguild_id][mL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mL_BC_T15")/numsec;
	bm->SP_prms[BGguild_id][mL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mL_BG_T15")/numsec;
	bm->SP_prms[BMSguild_id][mL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mL_BMS_T15")/numsec;
	bm->SP_prms[BMLguild_id][mL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mL_BML_T15")/numsec;
	bm->SP_prms[BMDguild_id][mL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mL_BMD_T15")/numsec;
	bm->SP_prms[BOguild_id][mL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mL_BO_T15")/numsec;
	bm->SP_prms[PBguild_id][mL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mL_PB_T15")/numsec;
	bm->SP_prms[BBguild_id][mL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mL_BB_T15")/numsec;
	
	bm->SP_prms[CEPguild_id][mL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mL_CEP_T15")/numsec;
	bm->SP_prms[jCEPguild_id][mL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mL_jCEP_T15")/numsec;
	bm->SP_prms[jCEPguild_id][jmL_T15_id] = bm->SP_prms[jCEPguild_id][mL_T15_id];
	bm->SP_prms[PWNguild_id][mL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mL_PWN_T15")/numsec;
	bm->SP_prms[jPWNguild_id][mL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mL_jPWN_T15")/numsec;
	bm->SP_prms[jPWNguild_id][jmL_T15_id] = bm->SP_prms[jPWNguild_id][mL_T15_id];
	
	bm->SP_prms[FPS_id][mL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mL_FPS_T15")/numsec;
	bm->SP_prms[FPL_id][mL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mL_FPL_T15")/numsec;
	bm->SP_prms[FPO_id][mL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mL_FPO_T15")/numsec;
	bm->SP_prms[FVS_id][mL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mL_FVS_T15")/numsec;
	bm->SP_prms[FVD_id][mL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mL_FVD_T15")/numsec;
	bm->SP_prms[FVV_id][mL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mL_FVV_T15")/numsec;
	bm->SP_prms[FVT_id][mL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mL_FVT_T15")/numsec;
	bm->SP_prms[FVO_id][mL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mL_FVO_T15")/numsec;
	bm->SP_prms[FVB_id][mL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mL_FVB_T15")/numsec;
	bm->SP_prms[FMM_id][mL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mL_FMM_T15")/numsec;
	bm->SP_prms[FMN_id][mL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mL_FMN_T15")/numsec;
	bm->SP_prms[FBP_id][mL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mL_FBP_T15")/numsec;
	bm->SP_prms[FDS_id][mL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mL_FDS_T15")/numsec;
	bm->SP_prms[FDD_id][mL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mL_FDD_T15")/numsec;
	bm->SP_prms[FDB_id][mL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mL_FDB_T15")/numsec;
	bm->SP_prms[FDC_id][mL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mL_FDC_T15")/numsec;
	bm->SP_prms[FDO_id][mL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mL_FDO_T15")/numsec;
	bm->SP_prms[FDE_id][mL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mL_FDE_T15")/numsec;
	bm->SP_prms[FDF_id][mL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mL_FDF_T15")/numsec;
	bm->SP_prms[FDP_id][mL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mL_FDP_T15")/numsec;
	bm->SP_prms[FDM_id][mL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mL_FDM_T15")/numsec;
	bm->SP_prms[SHD_id][mL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mL_SHD_T15")/numsec;
	bm->SP_prms[SHC_id][mL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mL_SHC_T15")/numsec;
	bm->SP_prms[SHP_id][mL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mL_SHP_T15")/numsec;
	bm->SP_prms[SHB_id][mL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mL_SHB_T15")/numsec;
	bm->SP_prms[SHR_id][mL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mL_SHR_T15")/numsec;
	bm->SP_prms[SSK_id][mL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mL_SSK_T15")/numsec;
	bm->SP_prms[SB_id][mL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mL_SB_T15")/numsec;
	bm->SP_prms[SP_id][mL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mL_SP_T15")/numsec;
	bm->SP_prms[REP_id][mL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mL_REP_T15")/numsec;
	bm->SP_prms[PIN_id][mL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mL_PIN_T15")/numsec;
	bm->SP_prms[WDG_id][mL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mL_WDG_T15")/numsec;
	bm->SP_prms[WHB_id][mL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mL_WHB_T15")/numsec;
	bm->SP_prms[WHT_id][mL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mL_WHT_T15")/numsec;
	bm->SP_prms[WHS_id][mL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mL_WHS_T15")/numsec;
	
	bm->SP_prms[FPS_id][jmL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "jmL_FPS_T15")/numsec;
	bm->SP_prms[FPL_id][jmL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "jmL_FPL_T15")/numsec;
	bm->SP_prms[FPO_id][jmL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "jmL_FPO_T15")/numsec;
	bm->SP_prms[FVS_id][jmL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "jmL_FVS_T15")/numsec;
	bm->SP_prms[FVD_id][jmL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "jmL_FVD_T15")/numsec;
	bm->SP_prms[FVV_id][jmL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "jmL_FVV_T15")/numsec;
	bm->SP_prms[FVT_id][jmL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "jmL_FVT_T15")/numsec;
	bm->SP_prms[FVO_id][jmL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "jmL_FVO_T15")/numsec;
	bm->SP_prms[FVB_id][jmL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "jmL_FVB_T15")/numsec;
	bm->SP_prms[FMM_id][jmL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "jmL_FMM_T15")/numsec;
	bm->SP_prms[FMN_id][jmL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "jmL_FMN_T15")/numsec;
	bm->SP_prms[FBP_id][jmL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "jmL_FBP_T15")/numsec;
	bm->SP_prms[FDS_id][jmL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "jmL_FDS_T15")/numsec;
	bm->SP_prms[FDD_id][jmL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "jmL_FDD_T15")/numsec;
	bm->SP_prms[FDB_id][jmL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "jmL_FDB_T15")/numsec;
	bm->SP_prms[FDC_id][jmL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "jmL_FDC_T15")/numsec;
	bm->SP_prms[FDO_id][jmL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "jmL_FDO_T15")/numsec;
	bm->SP_prms[FDE_id][jmL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "jmL_FDE_T15")/numsec;
	bm->SP_prms[FDF_id][jmL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "jmL_FDF_T15")/numsec;
	bm->SP_prms[FDP_id][jmL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "jmL_FDP_T15")/numsec;
	bm->SP_prms[FDM_id][jmL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "jmL_FDM_T15")/numsec;
	bm->SP_prms[SHD_id][jmL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "jmL_SHD_T15")/numsec;
	bm->SP_prms[SHC_id][jmL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "jmL_SHC_T15")/numsec;
	bm->SP_prms[SHP_id][jmL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "jmL_SHP_T15")/numsec;
	bm->SP_prms[SHB_id][jmL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "jmL_SHB_T15")/numsec;
	bm->SP_prms[SHR_id][jmL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "jmL_SHR_T15")/numsec;
	bm->SP_prms[SSK_id][jmL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "jmL_SSK_T15")/numsec;
	bm->SP_prms[SB_id][jmL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "jmL_SB_T15")/numsec;
	bm->SP_prms[SP_id][jmL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "jmL_SP_T15")/numsec;
	bm->SP_prms[REP_id][jmL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "jmL_REP_T15")/numsec;
	bm->SP_prms[PIN_id][jmL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "jmL_PIN_T15")/numsec;
	bm->SP_prms[WDG_id][jmL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "jmL_WDG_T15")/numsec;
	bm->SP_prms[WHB_id][jmL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "jmL_WHB_T15")/numsec;
	bm->SP_prms[WHT_id][jmL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "jmL_WHT_T15")/numsec;
	bm->SP_prms[WHS_id][jmL_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "jmL_WHS_T15")/numsec;
		
/* Quadratic mortality */
	bm->SP_prms[ZGguild_id][mQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mQ_ZG_T15")/numsec;
	bm->SP_prms[ZLguild_id][mQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mQ_ZL_T15")/numsec;
	bm->SP_prms[ZMguild_id][mQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mQ_ZM_T15")/numsec;
	bm->SP_prms[ZSguild_id][mQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mQ_ZS_T15")/numsec;
	bm->SP_prms[BCguild_id][mQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mQ_BC_T15")/numsec;
	bm->SP_prms[BDguild_id][mQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mQ_BD_T15")/numsec;
	bm->SP_prms[BOguild_id][mQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mQ_BO_T15")/numsec;
	bm->SP_prms[BFSguild_id][mQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mQ_BFS_T15")/numsec;
	bm->SP_prms[BFFguild_id][mQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mQ_BFF_T15")/numsec;
	bm->SP_prms[BFDguild_id][mQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mQ_BFD_T15")/numsec;
	bm->SP_prms[BMSguild_id][mQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mQ_BMS_T15")/numsec;
	bm->SP_prms[BMLguild_id][mQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mQ_BML_T15")/numsec;
	bm->SP_prms[BMDguild_id][mQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mQ_BMD_T15")/numsec;
	bm->SP_prms[BGguild_id][mQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mQ_BG_T15")/numsec;
	
	bm->SP_prms[CEPguild_id][mQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mQ_CEP_T15")/numsec;
	bm->SP_prms[jCEPguild_id][mQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mQ_jCEP_T15")/numsec;
	bm->SP_prms[jCEPguild_id][jmQ_T15_id] = bm->SP_prms[jCEPguild_id][mQ_T15_id];
	bm->SP_prms[PWNguild_id][mQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mQ_PWN_T15")/numsec;
	bm->SP_prms[jPWNguild_id][mQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mQ_jPWN_T15")/numsec;
	bm->SP_prms[jPWNguild_id][jmQ_T15_id] = bm->SP_prms[jPWNguild_id][mQ_T15_id];
	
	bm->SP_prms[FPS_id][mQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mQ_FPS_T15")/numsec;
	bm->SP_prms[FPL_id][mQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mQ_FPL_T15")/numsec;
	bm->SP_prms[FPO_id][mQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mQ_FPO_T15")/numsec;
	bm->SP_prms[FVS_id][mQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mQ_FVS_T15")/numsec;
	bm->SP_prms[FVD_id][mQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mQ_FVD_T15")/numsec;
	bm->SP_prms[FVV_id][mQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mQ_FVV_T15")/numsec;
	bm->SP_prms[FVT_id][mQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mQ_FVT_T15")/numsec;
	bm->SP_prms[FVO_id][mQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mQ_FVO_T15")/numsec;
	bm->SP_prms[FVB_id][mQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mQ_FVB_T15")/numsec;
	bm->SP_prms[FMM_id][mQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mQ_FMM_T15")/numsec;
	bm->SP_prms[FMN_id][mQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mQ_FMN_T15")/numsec;
	bm->SP_prms[FBP_id][mQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mQ_FBP_T15")/numsec;
	bm->SP_prms[FDS_id][mQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mQ_FDS_T15")/numsec;
	bm->SP_prms[FDD_id][mQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mQ_FDD_T15")/numsec;
	bm->SP_prms[FDB_id][mQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mQ_FDB_T15")/numsec;
	bm->SP_prms[FDC_id][mQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mQ_FDC_T15")/numsec;
	bm->SP_prms[FDO_id][mQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mQ_FDO_T15")/numsec;
	bm->SP_prms[FDE_id][mQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mQ_FDE_T15")/numsec;
	bm->SP_prms[FDF_id][mQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mQ_FDF_T15")/numsec;
	bm->SP_prms[FDP_id][mQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mQ_FDP_T15")/numsec;
	bm->SP_prms[FDM_id][mQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mQ_FDM_T15")/numsec;
	bm->SP_prms[SHD_id][mQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mQ_SHD_T15")/numsec;
	bm->SP_prms[SHC_id][mQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mQ_SHC_T15")/numsec;
	bm->SP_prms[SHP_id][mQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mQ_SHP_T15")/numsec;
	bm->SP_prms[SHB_id][mQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mQ_SHB_T15")/numsec;
	bm->SP_prms[SHR_id][mQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mQ_SHR_T15")/numsec;
	bm->SP_prms[SSK_id][mQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mQ_SSK_T15")/numsec;
	bm->SP_prms[SB_id][mQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mQ_SB_T15")/numsec;
	bm->SP_prms[SP_id][mQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mQ_SP_T15")/numsec;
	bm->SP_prms[REP_id][mQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mQ_REP_T15")/numsec;
	bm->SP_prms[PIN_id][mQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mQ_PIN_T15")/numsec;
	bm->SP_prms[WDG_id][mQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mQ_WDG_T15")/numsec;
	bm->SP_prms[WHB_id][mQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mQ_WHB_T15")/numsec;
	bm->SP_prms[WHT_id][mQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mQ_WHT_T15")/numsec;
	bm->SP_prms[WHS_id][mQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "mQ_WHS_T15")/numsec;
	
	bm->SP_prms[FPS_id][jmQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "jmQ_FPS_T15")/numsec;
	bm->SP_prms[FPL_id][jmQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "jmQ_FPL_T15")/numsec;
	bm->SP_prms[FPO_id][jmQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "jmQ_FPO_T15")/numsec;
	bm->SP_prms[FVS_id][jmQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "jmQ_FVS_T15")/numsec;
	bm->SP_prms[FVD_id][jmQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "jmQ_FVD_T15")/numsec;
	bm->SP_prms[FVV_id][jmQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "jmQ_FVV_T15")/numsec;
	bm->SP_prms[FVT_id][jmQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "jmQ_FVT_T15")/numsec;
	bm->SP_prms[FVO_id][jmQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "jmQ_FVO_T15")/numsec;
	bm->SP_prms[FVB_id][jmQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "jmQ_FVB_T15")/numsec;
	bm->SP_prms[FMM_id][jmQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "jmQ_FMM_T15")/numsec;
	bm->SP_prms[FMN_id][jmQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "jmQ_FMN_T15")/numsec;
	bm->SP_prms[FBP_id][jmQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "jmQ_FBP_T15")/numsec;
	bm->SP_prms[FDS_id][jmQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "jmQ_FDS_T15")/numsec;
	bm->SP_prms[FDD_id][jmQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "jmQ_FDD_T15")/numsec;
	bm->SP_prms[FDB_id][jmQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "jmQ_FDB_T15")/numsec;
	bm->SP_prms[FDC_id][jmQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "jmQ_FDC_T15")/numsec;
	bm->SP_prms[FDO_id][jmQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "jmQ_FDO_T15")/numsec;
	bm->SP_prms[FDE_id][jmQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "jmQ_FDE_T15")/numsec;
	bm->SP_prms[FDF_id][jmQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "jmQ_FDF_T15")/numsec;
	bm->SP_prms[FDP_id][jmQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "jmQ_FDP_T15")/numsec;
	bm->SP_prms[FDM_id][jmQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "jmQ_FDM_T15")/numsec;
	bm->SP_prms[SHD_id][jmQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "jmQ_SHD_T15")/numsec;
	bm->SP_prms[SHC_id][jmQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "jmQ_SHC_T15")/numsec;
	bm->SP_prms[SHP_id][jmQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "jmQ_SHP_T15")/numsec;
	bm->SP_prms[SHB_id][jmQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "jmQ_SHB_T15")/numsec;
	bm->SP_prms[SHR_id][jmQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "jmQ_SHR_T15")/numsec;
	bm->SP_prms[SSK_id][jmQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "jmQ_SSK_T15")/numsec;
	bm->SP_prms[SB_id][jmQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "jmQ_SB_T15")/numsec;
	bm->SP_prms[SP_id][jmQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "jmQ_SP_T15")/numsec;
	bm->SP_prms[REP_id][jmQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "jmQ_REP_T15")/numsec;
	bm->SP_prms[PIN_id][jmQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "jmQ_PIN_T15")/numsec;
	bm->SP_prms[WDG_id][jmQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "jmQ_WDG_T15")/numsec;
	bm->SP_prms[WHB_id][jmQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "jmQ_WHB_T15")/numsec;
	bm->SP_prms[WHT_id][jmQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "jmQ_WHT_T15")/numsec;
	bm->SP_prms[WHS_id][jmQ_T15_id] = readValue(bm->ecotest, 1, infile, proportion_check, "jmQ_WHS_T15")/numsec;
	
/* Extra macrophyte mortality (based on physical environment)*/
	mS_MA_T15 = readValue(bm->ecotest, 1, infile, proportion_check, "mS_MA_T15")/numsec;
	mS_SG_T15 = readValue(bm->ecotest, 1, infile, proportion_check, "mS_SG_T15")/numsec;

/* Starvation mortality for fish (based on condition) */
	mStarve = readValue(bm->ecotest, 1, infile, proportion_check, "mStarve")/numsec;
	Kthreshm = readValue(bm->ecotest, 1, infile, proportion_check, "Kthreshm");
		
/* Oxygen mortality (based on depth and the oxygen horizon) */
	mD_BB = readValue(bm->ecotest, 1, infile, proportion_check, "mD_BB")/numsec;
	mD_BO = readValue(bm->ecotest, 1, infile, proportion_check, "mD_BO")/numsec;
	mD_BD = readValue(bm->ecotest, 1, infile, proportion_check, "mD_BD")/numsec;
	mD_BC = readValue(bm->ecotest, 1, infile, proportion_check, "mD_BC")/numsec;
	mD_BMS = readValue(bm->ecotest, 1, infile, proportion_check, "mD_BMS")/numsec;
	mD_BML = readValue(bm->ecotest, 1, infile, proportion_check, "mD_BML")/numsec;
	mD_BMD = readValue(bm->ecotest, 1, infile, proportion_check, "mD_BMD")/numsec;
	mD_BG = readValue(bm->ecotest, 1, infile, proportion_check, "mD_BG")/numsec;
	mD_BFS = readValue(bm->ecotest, 1, infile, proportion_check, "mD_BFS")/numsec;
	mD_BFF = readValue(bm->ecotest, 1, infile, proportion_check, "mD_BFF")/numsec;
	mD_BFD = readValue(bm->ecotest, 1, infile, proportion_check, "mD_BFD")/numsec;

/* Oxygen mortality based on ambient oxygen */
	mO_PB = readValue(bm->ecotest, 1, infile, proportion_check, "mO_PB")/numsec;
	mO_BB = readValue(bm->ecotest, 1, infile, proportion_check, "mO_BB")/numsec;
	mO_BO = readValue(bm->ecotest, 1, infile, proportion_check, "mO_BO")/numsec;
	mO_BD = readValue(bm->ecotest, 1, infile, proportion_check, "mO_BD")/numsec;
	mO_BC = readValue(bm->ecotest, 1, infile, proportion_check, "mO_BC")/numsec;
	mO_BMS = readValue(bm->ecotest, 1, infile, proportion_check, "mO_BMS")/numsec;
	mO_BML = readValue(bm->ecotest, 1, infile, proportion_check, "mO_BML")/numsec;
	mO_BMD = readValue(bm->ecotest, 1, infile, proportion_check, "mO_BMD")/numsec;
	mO_BG = readValue(bm->ecotest, 1, infile, proportion_check, "mO_BG")/numsec;
	mO_BFS = readValue(bm->ecotest, 1, infile, proportion_check, "mO_BFS")/numsec;
	mO_BFF = readValue(bm->ecotest, 1, infile, proportion_check, "mO_BFF")/numsec;
	mO_BFD = readValue(bm->ecotest, 1, infile, proportion_check, "mO_BFD")/numsec;
	
	KO2_PB = readValue(bm->ecotest, 1, infile, no_checking, "KO2_PB");
	KO2_BO = readValue(bm->ecotest, 1, infile, no_checking, "KO2_BO");
	KO2_BD = readValue(bm->ecotest, 1, infile, no_checking, "KO2_BD");
	KO2_BC = readValue(bm->ecotest, 1, infile, no_checking, "KO2_BC");
	KO2_BMS = readValue(bm->ecotest, 1, infile, no_checking, "KO2_BMS");
	KO2_BML = readValue(bm->ecotest, 1, infile, no_checking, "KO2_BML");
	KO2_BMD = readValue(bm->ecotest, 1, infile, no_checking, "KO2_BMD");
	KO2_BG = readValue(bm->ecotest, 1, infile, no_checking, "KO2_BG");
	KO2_BFS = readValue(bm->ecotest, 1, infile, no_checking, "KO2_BFS");
	KO2_BFF = readValue(bm->ecotest, 1, infile, no_checking, "KO2_BFF");
	KO2_BFD = readValue(bm->ecotest, 1, infile, no_checking, "KO2_BFD");

	KO2LIM_BO = readValue(bm->ecotest, 1, infile, no_checking, "KO2LIM_BO");
	KO2LIM_BD = readValue(bm->ecotest, 1, infile, no_checking, "KO2LIM_BD");
	KO2LIM_BC = readValue(bm->ecotest, 1, infile, no_checking, "KO2LIM_BC");
	KO2LIM_BMS = readValue(bm->ecotest, 1, infile, no_checking, "KO2LIM_BMS");
	KO2LIM_BML = readValue(bm->ecotest, 1, infile, no_checking, "KO2LIM_BML");
	KO2LIM_BMD = readValue(bm->ecotest, 1, infile, no_checking, "KO2LIM_BMD");
	KO2LIM_BG = readValue(bm->ecotest, 1, infile, no_checking, "KO2LIM_BG");
	KO2LIM_BFS = readValue(bm->ecotest, 1, infile, no_checking, "KO2LIM_BFS");	
	KO2LIM_BFF = readValue(bm->ecotest, 1, infile, no_checking, "KO2LIM_BFF");
	KO2LIM_BFD = readValue(bm->ecotest, 1, infile, no_checking, "KO2LIM_BFD");

	printf("**");

/* Static demersal fish induced mortality on fish */
	readkeyprm_darray_checked(infile, no_checking, mS_FDFPL, &mS_FDFPLi, &quarters, 4);
	readkeyprm_darray_checked(infile, no_checking, mS_FDFPS, &mS_FDFPSi, &quarters, 4);
	readkeyprm_darray_checked(infile, no_checking, mS_FDFPO, &mS_FDFPOi, &quarters, 4);
	readkeyprm_darray_checked(infile, no_checking, mS_FDFVD, &mS_FDFVDi, &quarters, 4);
	readkeyprm_darray_checked(infile, no_checking, mS_FDFVV, &mS_FDFVVi, &quarters, 4);
	readkeyprm_darray_checked(infile, no_checking, mS_FDFVS, &mS_FDFVSi, &quarters, 4);
	readkeyprm_darray_checked(infile, no_checking, mS_FDFVT, &mS_FDFVTi, &quarters, 4);
	readkeyprm_darray_checked(infile, no_checking, mS_FDFVO, &mS_FDFVOi, &quarters, 4);
	readkeyprm_darray_checked(infile, no_checking, mS_FDFVB, &mS_FDFVBi, &quarters, 4);
	readkeyprm_darray_checked(infile, no_checking, mS_FDFMM, &mS_FDFMMi, &quarters, 4);
	readkeyprm_darray_checked(infile, no_checking, mS_FDFMN, &mS_FDFMNi, &quarters, 4);
	readkeyprm_darray_checked(infile, no_checking, mS_FDFBP, &mS_FDFBPi, &quarters, 4);
	readkeyprm_darray_checked(infile, no_checking, mS_FDFDD, &mS_FDFDDi, &quarters, 4);
	readkeyprm_darray_checked(infile, no_checking, mS_FDFDS, &mS_FDFDSi, &quarters, 4);
	readkeyprm_darray_checked(infile, no_checking, mS_FDFDB, &mS_FDFDBi, &quarters, 4);
	readkeyprm_darray_checked(infile, no_checking, mS_FDFDC, &mS_FDFDCi, &quarters, 4);
	readkeyprm_darray_checked(infile, no_checking, mS_FDFDO, &mS_FDFDOi, &quarters, 4);
	readkeyprm_darray_checked(infile, no_checking, mS_FDFDE, &mS_FDFDEi, &quarters, 4);
	readkeyprm_darray_checked(infile, no_checking, mS_FDFDF, &mS_FDFDFi, &quarters, 4);
	readkeyprm_darray_checked(infile, no_checking, mS_FDSHB, &mS_FDSHBi, &quarters, 4);
	
/* Static seabird and mammal induced mortality on fish */
	readkeyprm_darray_checked(infile, no_checking, mS_SBFPS, &mS_SBFPSi, &quarters, 4);
	readkeyprm_darray_checked(infile, no_checking, mS_SBFPL, &mS_SBFPLi, &quarters, 4);
	readkeyprm_darray_checked(infile, no_checking, mS_SBFPO, &mS_SBFPOi, &quarters, 4);
	readkeyprm_darray_checked(infile, no_checking, mS_SBFBP, &mS_SBFBPi, &quarters, 4);
	readkeyprm_darray_checked(infile, no_checking, mS_SBFVS, &mS_SBFVSi, &quarters, 4);
	readkeyprm_darray_checked(infile, no_checking, mS_SBFVT, &mS_SBFVTi, &quarters, 4);
	readkeyprm_darray_checked(infile, no_checking, mS_SBFVB, &mS_SBFVBi, &quarters, 4);
	readkeyprm_darray_checked(infile, no_checking, mS_SBFDS, &mS_SBFDSi, &quarters, 4);
	readkeyprm_darray_checked(infile, no_checking, mS_SBFDE, &mS_SBFDEi, &quarters, 4);
	readkeyprm_darray_checked(infile, no_checking, mS_SBFDB, &mS_SBFDBi, &quarters, 4);
	
	/** Waste related **********************************************************************************************/ 
	
/* Seabird sloppy feeding */
	bm->SP_prms[FPS_id][FSBDR_id] = readValue(bm->ecotest, 1, infile, no_checking, "FSBDR_FPS");
	bm->SP_prms[FPL_id][FSBDR_id] = readValue(bm->ecotest, 1, infile, no_checking, "FSBDR_FPL");
	bm->SP_prms[FPO_id][FSBDR_id] = readValue(bm->ecotest, 1, infile, no_checking, "FSBDR_FPO");
	bm->SP_prms[FVS_id][FSBDR_id] = readValue(bm->ecotest, 1, infile, no_checking, "FSBDR_FVS");
	bm->SP_prms[FVT_id][FSBDR_id] = readValue(bm->ecotest, 1, infile, no_checking, "FSBDR_FVT");
	bm->SP_prms[FVB_id][FSBDR_id] = readValue(bm->ecotest, 1, infile, no_checking, "FSBDR_FVB");
	bm->SP_prms[FDS_id][FSBDR_id] = readValue(bm->ecotest, 1, infile, no_checking, "FSBDR_FDS");
	bm->SP_prms[FDB_id][FSBDR_id] = readValue(bm->ecotest, 1, infile, no_checking, "FSBDR_FDB");
	bm->SP_prms[FDE_id][FSBDR_id] = readValue(bm->ecotest, 1, infile, no_checking, "FSBDR_FDE");
	
/* Demersal fish sloppy feeding */
	FFDDR = readValue(bm->ecotest, 1, infile, no_checking, "FFDDR");
	
/* Fraction of non-assimilate lost to detritus */
	FDG_ZG = readValue(bm->ecotest, 1, infile, proportion_check, "FDG_ZG");
	FDG_ZL = readValue(bm->ecotest, 1, infile, proportion_check, "FDG_ZL");
	FDG_ZM = readValue(bm->ecotest, 1, infile, proportion_check, "FDG_ZM");
	FDG_ZS = readValue(bm->ecotest, 1, infile, proportion_check, "FDG_ZS");
	FDG_BFS = readValue(bm->ecotest, 1, infile, proportion_check, "FDG_BFS");
	FDG_BFF = readValue(bm->ecotest, 1, infile, proportion_check, "FDG_BFF");
	FDG_BFD = readValue(bm->ecotest, 1, infile, proportion_check, "FDG_BFD");
	FDG_BD = readValue(bm->ecotest, 1, infile, proportion_check, "FDG_BD");
	FDG_BC = readValue(bm->ecotest, 1, infile, proportion_check, "FDG_BC");
	FDG_BG = readValue(bm->ecotest, 1, infile, proportion_check, "FDG_BG");
	FDG_BMS = readValue(bm->ecotest, 1, infile, proportion_check, "FDG_BMS");
	FDG_BML = readValue(bm->ecotest, 1, infile, proportion_check, "FDG_BML");
	FDG_BMD = readValue(bm->ecotest, 1, infile, proportion_check, "FDG_BMD");
	FDG_BO = readValue(bm->ecotest, 1, infile, proportion_check, "FDG_BO");
	FDG_CEP = readValue(bm->ecotest, 1, infile, proportion_check, "FDG_CEP");
	FDG_PWN = readValue(bm->ecotest, 1, infile, proportion_check, "FDG_PWN");
	bm->SP_prms[FPS_id][FDG_id] = readValue(bm->ecotest, 1, infile, proportion_check, "FDG_FPS");
	bm->SP_prms[FPL_id][FDG_id] = readValue(bm->ecotest, 1, infile, proportion_check, "FDG_FPL");
	bm->SP_prms[FPO_id][FDG_id] = readValue(bm->ecotest, 1, infile, proportion_check, "FDG_FPO");
	bm->SP_prms[FVS_id][FDG_id] = readValue(bm->ecotest, 1, infile, proportion_check, "FDG_FVS");
	bm->SP_prms[FVD_id][FDG_id] = readValue(bm->ecotest, 1, infile, proportion_check, "FDG_FVD");
	bm->SP_prms[FVV_id][FDG_id] = readValue(bm->ecotest, 1, infile, proportion_check, "FDG_FVV");
	bm->SP_prms[FVT_id][FDG_id] = readValue(bm->ecotest, 1, infile, proportion_check, "FDG_FVT");
	bm->SP_prms[FVO_id][FDG_id] = readValue(bm->ecotest, 1, infile, proportion_check, "FDG_FVO");
	bm->SP_prms[FVB_id][FDG_id] = readValue(bm->ecotest, 1, infile, proportion_check, "FDG_FVB");
	bm->SP_prms[FMM_id][FDG_id] = readValue(bm->ecotest, 1, infile, proportion_check, "FDG_FMM");
	bm->SP_prms[FMN_id][FDG_id] = readValue(bm->ecotest, 1, infile, proportion_check, "FDG_FMN");
	bm->SP_prms[FBP_id][FDG_id] = readValue(bm->ecotest, 1, infile, proportion_check, "FDG_FBP");
	bm->SP_prms[FDS_id][FDG_id] = readValue(bm->ecotest, 1, infile, proportion_check, "FDG_FDS");
	bm->SP_prms[FDD_id][FDG_id] = readValue(bm->ecotest, 1, infile, proportion_check, "FDG_FDD");
	bm->SP_prms[FDB_id][FDG_id] = readValue(bm->ecotest, 1, infile, proportion_check, "FDG_FDB");
	bm->SP_prms[FDC_id][FDG_id] = readValue(bm->ecotest, 1, infile, proportion_check, "FDG_FDC");
	bm->SP_prms[FDO_id][FDG_id] = readValue(bm->ecotest, 1, infile, proportion_check, "FDG_FDO");
	bm->SP_prms[FDE_id][FDG_id] = readValue(bm->ecotest, 1, infile, proportion_check, "FDG_FDE");
	bm->SP_prms[FDF_id][FDG_id] = readValue(bm->ecotest, 1, infile, proportion_check, "FDG_FDF");
	bm->SP_prms[FDP_id][FDG_id] = readValue(bm->ecotest, 1, infile, proportion_check, "FDG_FDP");
	bm->SP_prms[FDM_id][FDG_id] = readValue(bm->ecotest, 1, infile, proportion_check, "FDG_FDM");
	bm->SP_prms[SHD_id][FDG_id] = readValue(bm->ecotest, 1, infile, proportion_check, "FDG_SHD");
	bm->SP_prms[SHC_id][FDG_id] = readValue(bm->ecotest, 1, infile, proportion_check, "FDG_SHC");
	bm->SP_prms[SHP_id][FDG_id] = readValue(bm->ecotest, 1, infile, proportion_check, "FDG_SHP");
	bm->SP_prms[SHB_id][FDG_id] = readValue(bm->ecotest, 1, infile, proportion_check, "FDG_SHB");
	bm->SP_prms[SHR_id][FDG_id] = readValue(bm->ecotest, 1, infile, proportion_check, "FDG_SHR");
	bm->SP_prms[SSK_id][FDG_id] = readValue(bm->ecotest, 1, infile, proportion_check, "FDG_SSK");
	bm->SP_prms[SB_id][FDG_id] = readValue(bm->ecotest, 1, infile, proportion_check, "FDG_SB");
	bm->SP_prms[SP_id][FDG_id] = readValue(bm->ecotest, 1, infile, proportion_check, "FDG_SP");
	bm->SP_prms[REP_id][FDG_id] = readValue(bm->ecotest, 1, infile, proportion_check, "FDG_REP");
	bm->SP_prms[PIN_id][FDG_id] = readValue(bm->ecotest, 1, infile, proportion_check, "FDG_PIN");
	bm->SP_prms[WDG_id][FDG_id] = readValue(bm->ecotest, 1, infile, proportion_check, "FDG_WDG");
	bm->SP_prms[WHB_id][FDG_id] = readValue(bm->ecotest, 1, infile, proportion_check, "FDG_WHB");
	bm->SP_prms[WHT_id][FDG_id] = readValue(bm->ecotest, 1, infile, proportion_check, "FDG_WHT");
	bm->SP_prms[WHS_id][FDG_id] = readValue(bm->ecotest, 1, infile, proportion_check, "FDG_WHS");
		
/* Fraction of non-assimilate from labile detrital food lost to detritus */
	FDGDL_ZS = readValue(bm->ecotest, 1, infile, proportion_check, "FDGDL_ZS");
	FDGDL_ZM = readValue(bm->ecotest, 1, infile, proportion_check, "FDGDL_ZM");
	FDGDL_ZL = readValue(bm->ecotest, 1, infile, proportion_check, "FDGDL_ZL");
	FDGDL_ZG = readValue(bm->ecotest, 1, infile, proportion_check, "FDGDL_ZG");
	FDGDL_CEP = readValue(bm->ecotest, 1, infile, proportion_check, "FDGDL_CEP");
	FDGDL_PWN = readValue(bm->ecotest, 1, infile, proportion_check, "FDGDL_PWN");
	FDGDL_BFS = readValue(bm->ecotest, 1, infile, proportion_check, "FDGDL_BFS");
	FDGDL_BFF = readValue(bm->ecotest, 1, infile, proportion_check, "FDGDL_BFF");
	FDGDL_BFD = readValue(bm->ecotest, 1, infile, proportion_check, "FDGDL_BFD");
	FDGDL_BD = readValue(bm->ecotest, 1, infile, proportion_check, "FDGDL_BD");
	FDGDL_BO = readValue(bm->ecotest, 1, infile, proportion_check, "FDGDL_BO");
	FDGDL_BC = readValue(bm->ecotest, 1, infile, proportion_check, "FDGDL_BC");
	FDGDL_BG = readValue(bm->ecotest, 1, infile, proportion_check, "FDGDL_BG");
	FDGDL_BMS = readValue(bm->ecotest, 1, infile, proportion_check, "FDGDL_BMS");
	FDGDL_BML = readValue(bm->ecotest, 1, infile, proportion_check, "FDGDL_BML");
	FDGDL_BMD = readValue(bm->ecotest, 1, infile, proportion_check, "FDGDL_BMD");
	FDGDL_FDS = readValue(bm->ecotest, 1, infile, proportion_check, "FDGDL_FDS");
	bm->SP_prms[FDS_id][FDGDL_id] = FDGDL_FDS;
	
/* Fraction of non-assimilate from refractory detrital food lost to detritus */
	FDGDR_ZS = readValue(bm->ecotest, 1, infile, proportion_check, "FDGDR_ZS");
	FDGDR_ZM = readValue(bm->ecotest, 1, infile, proportion_check, "FDGDR_ZM");
	FDGDR_ZL = readValue(bm->ecotest, 1, infile, proportion_check, "FDGDR_ZL");
	FDGDR_ZG = readValue(bm->ecotest, 1, infile, proportion_check, "FDGDR_ZG");
	FDGDR_CEP = readValue(bm->ecotest, 1, infile, proportion_check, "FDGDR_CEP");
	FDGDR_PWN = readValue(bm->ecotest, 1, infile, proportion_check, "FDGDR_PWN");
	FDGDR_BC = readValue(bm->ecotest, 1, infile, proportion_check, "FDGDR_BC");
	FDGDR_BD = readValue(bm->ecotest, 1, infile, proportion_check, "FDGDR_BD");
	FDGDR_BO = readValue(bm->ecotest, 1, infile, proportion_check, "FDGDR_BO");
	FDGDR_BFS = readValue(bm->ecotest, 1, infile, proportion_check, "FDGDR_BFS");
	FDGDR_BFD = readValue(bm->ecotest, 1, infile, proportion_check, "FDGDR_BFD");
	FDGDR_BFF = readValue(bm->ecotest, 1, infile, proportion_check, "FDGDR_BFF");
	FDGDR_BML = readValue(bm->ecotest, 1, infile, proportion_check, "FDGDR_BML");
	FDGDR_BMS = readValue(bm->ecotest, 1, infile, proportion_check, "FDGDR_BMS");
	FDGDR_BMD = readValue(bm->ecotest, 1, infile, proportion_check, "FDGDR_BMD");
	FDGDR_BG = readValue(bm->ecotest, 1, infile, proportion_check, "FDGDR_BG");
	
/* Fraction of mortality products lost to detritus */
	FDM_ZG = readValue(bm->ecotest, 1, infile, proportion_check, "FDM_ZG");
	FDM_ZL = readValue(bm->ecotest, 1, infile, proportion_check, "FDM_ZL");
	FDM_ZM = readValue(bm->ecotest, 1, infile, proportion_check, "FDM_ZM");
	FDM_ZS = readValue(bm->ecotest, 1, infile, proportion_check, "FDM_ZS");
	FDM_BFS = readValue(bm->ecotest, 1, infile, proportion_check, "FDM_BFS");
	FDM_BFF = readValue(bm->ecotest, 1, infile, proportion_check, "FDM_BFF");
	FDM_BFD = readValue(bm->ecotest, 1, infile, proportion_check, "FDM_BFD");
	FDM_BD = readValue(bm->ecotest, 1, infile, proportion_check, "FDM_BD");
	FDM_BC = readValue(bm->ecotest, 1, infile, proportion_check, "FDM_BC");
	FDM_BG = readValue(bm->ecotest, 1, infile, proportion_check, "FDM_BG");
	FDM_BMS = readValue(bm->ecotest, 1, infile, proportion_check, "FDM_BMS");
	FDM_BML = readValue(bm->ecotest, 1, infile, proportion_check, "FDM_BML");
	FDM_BMD = readValue(bm->ecotest, 1, infile, proportion_check, "FDM_BMD");
	FDM_BO = readValue(bm->ecotest, 1, infile, proportion_check, "FDM_BO");
	FDM_PB = readValue(bm->ecotest, 1, infile, proportion_check, "FDM_PB");
	FDM_BB = readValue(bm->ecotest, 1, infile, proportion_check, "FDM_BB");
	FDM_CEP = readValue(bm->ecotest, 1, infile, proportion_check, "FDM_CEP");
	FDM_PWN = readValue(bm->ecotest, 1, infile, proportion_check, "FDM_PWN");
	bm->SP_prms[FPS_id][FDMort_id] = readValue(bm->ecotest, 1, infile, proportion_check, "FDM_FPS");
	bm->SP_prms[FPL_id][FDMort_id] = readValue(bm->ecotest, 1, infile, proportion_check, "FDM_FPL");
	bm->SP_prms[FPO_id][FDMort_id] = readValue(bm->ecotest, 1, infile, proportion_check, "FDM_FPO");
	bm->SP_prms[FVS_id][FDMort_id] = readValue(bm->ecotest, 1, infile, proportion_check, "FDM_FVS");
	bm->SP_prms[FVD_id][FDMort_id] = readValue(bm->ecotest, 1, infile, proportion_check, "FDM_FVD");
	bm->SP_prms[FVV_id][FDMort_id] = readValue(bm->ecotest, 1, infile, proportion_check, "FDM_FVV");
	bm->SP_prms[FVT_id][FDMort_id] = readValue(bm->ecotest, 1, infile, proportion_check, "FDM_FVT");
	bm->SP_prms[FVO_id][FDMort_id] = readValue(bm->ecotest, 1, infile, proportion_check, "FDM_FVO");
	bm->SP_prms[FVB_id][FDMort_id] = readValue(bm->ecotest, 1, infile, proportion_check, "FDM_FVB");
	bm->SP_prms[FMM_id][FDMort_id] = readValue(bm->ecotest, 1, infile, proportion_check, "FDM_FMM");
	bm->SP_prms[FMN_id][FDMort_id] = readValue(bm->ecotest, 1, infile, proportion_check, "FDM_FMN");
	bm->SP_prms[FBP_id][FDMort_id] = readValue(bm->ecotest, 1, infile, proportion_check, "FDM_FBP");
	bm->SP_prms[FDS_id][FDMort_id] = readValue(bm->ecotest, 1, infile, proportion_check, "FDM_FDS");
	bm->SP_prms[FDD_id][FDMort_id] = readValue(bm->ecotest, 1, infile, proportion_check, "FDM_FDD");
	bm->SP_prms[FDB_id][FDMort_id] = readValue(bm->ecotest, 1, infile, proportion_check, "FDM_FDB");
	bm->SP_prms[FDC_id][FDMort_id] = readValue(bm->ecotest, 1, infile, proportion_check, "FDM_FDC");
	bm->SP_prms[FDO_id][FDMort_id] = readValue(bm->ecotest, 1, infile, proportion_check, "FDM_FDO");
	bm->SP_prms[FDE_id][FDMort_id] = readValue(bm->ecotest, 1, infile, proportion_check, "FDM_FDE");
	bm->SP_prms[FDF_id][FDMort_id] = readValue(bm->ecotest, 1, infile, proportion_check, "FDM_FDF");
	bm->SP_prms[FDP_id][FDMort_id] = readValue(bm->ecotest, 1, infile, proportion_check, "FDM_FDP");
	bm->SP_prms[FDM_id][FDMort_id] = readValue(bm->ecotest, 1, infile, proportion_check, "FDM_FDM");
	bm->SP_prms[SHD_id][FDMort_id] = readValue(bm->ecotest, 1, infile, proportion_check, "FDM_SHD");
	bm->SP_prms[SHC_id][FDMort_id] = readValue(bm->ecotest, 1, infile, proportion_check, "FDM_SHC");
	bm->SP_prms[SHP_id][FDMort_id] = readValue(bm->ecotest, 1, infile, proportion_check, "FDM_SHP");
	bm->SP_prms[SHB_id][FDMort_id] = readValue(bm->ecotest, 1, infile, proportion_check, "FDM_SHB");
	bm->SP_prms[SHR_id][FDMort_id] = readValue(bm->ecotest, 1, infile, proportion_check, "FDM_SHR");
	bm->SP_prms[SSK_id][FDMort_id] = readValue(bm->ecotest, 1, infile, proportion_check, "FDM_SSK");
	bm->SP_prms[SB_id][FDMort_id] = readValue(bm->ecotest, 1, infile, proportion_check, "FDM_SB");
	bm->SP_prms[SP_id][FDMort_id] = readValue(bm->ecotest, 1, infile, proportion_check, "FDM_SP");
	bm->SP_prms[REP_id][FDMort_id] = readValue(bm->ecotest, 1, infile, proportion_check, "FDM_REP");
	bm->SP_prms[PIN_id][FDMort_id] = readValue(bm->ecotest, 1, infile, proportion_check, "FDM_PIN");
	bm->SP_prms[WDG_id][FDMort_id] = readValue(bm->ecotest, 1, infile, proportion_check, "FDM_WDG");
	bm->SP_prms[WHB_id][FDMort_id] = readValue(bm->ecotest, 1, infile, proportion_check, "FDM_WHB");
	bm->SP_prms[WHT_id][FDMort_id] = readValue(bm->ecotest, 1, infile, proportion_check, "FDM_WHT");
	bm->SP_prms[WHS_id][FDMort_id] = readValue(bm->ecotest, 1, infile, proportion_check, "FDM_WHS");
	
/* Split up of losses to detritus between labile and refractory detritus */
	FDL_fish = readValue(bm->ecotest, 1, infile, proportion_check, "FDL_fish");
	FDL_benth = readValue(bm->ecotest, 1, infile, proportion_check, "FDL_benth");
	FDL_top = readValue(bm->ecotest, 1, infile, proportion_check, "FDL_top");
	FDL_wc = readValue(bm->ecotest, 1, infile, proportion_check, "FDL_wc");

	for(sp=0; sp<bm->K_num_vert_sp; sp++){
		if((bm->SP_prms[sp][isfish_id] > 0) || (bm->SP_prms[sp][isshark_id] > 0))
			bm->SP_prms[sp][FDL_id] = FDL_fish;
		else 
			bm->SP_prms[sp][FDL_id] = FDL_top;
	}

/* Fraction of bacterial losses sent to detritus */
	FPB_DR = readValue(bm->ecotest, 1, infile, proportion_check, "FPB_DR");
	FBB_DR = readValue(bm->ecotest, 1, infile, proportion_check, "FBB_DR");
	
/* Fraction of bacterial losses sent to DON */
	FPB_DON = readValue(bm->ecotest, 1, infile, proportion_check, "FPB_DON");
	FBB_DON = readValue(bm->ecotest, 1, infile, proportion_check, "FBB_DON");

/* Fraction of infaunal NH involved in denitrification */
	Fben_den = readValue(bm->ecotest, 1, infile, proportion_check, "Fben_den");

	/** Vertebrate aging and reproduction ********************************************************************/ 
	
/* Age class size */
	bm->SP_prms[FPL_id][AgeClassSize_id] = readValue(bm->ecotest, 1, infile, no_checking, "FPL_AgeClassSize");
	bm->SP_prms[FPS_id][AgeClassSize_id] = readValue(bm->ecotest, 1, infile, no_checking, "FPS_AgeClassSize");
	bm->SP_prms[FPO_id][AgeClassSize_id] = readValue(bm->ecotest, 1, infile, no_checking, "FPO_AgeClassSize");
	bm->SP_prms[FVD_id][AgeClassSize_id] = readValue(bm->ecotest, 1, infile, no_checking, "FVD_AgeClassSize");
	bm->SP_prms[FVV_id][AgeClassSize_id] = readValue(bm->ecotest, 1, infile, no_checking, "FVV_AgeClassSize");
	bm->SP_prms[FVS_id][AgeClassSize_id] = readValue(bm->ecotest, 1, infile, no_checking, "FVS_AgeClassSize");
	bm->SP_prms[FVT_id][AgeClassSize_id] = readValue(bm->ecotest, 1, infile, no_checking, "FVT_AgeClassSize");
	bm->SP_prms[FVO_id][AgeClassSize_id] = readValue(bm->ecotest, 1, infile, no_checking, "FVO_AgeClassSize");
	bm->SP_prms[FVB_id][AgeClassSize_id] = readValue(bm->ecotest, 1, infile, no_checking, "FVB_AgeClassSize");
	bm->SP_prms[FMM_id][AgeClassSize_id] = readValue(bm->ecotest, 1, infile, no_checking, "FMM_AgeClassSize");
	bm->SP_prms[FMN_id][AgeClassSize_id] = readValue(bm->ecotest, 1, infile, no_checking, "FMN_AgeClassSize");
	bm->SP_prms[FBP_id][AgeClassSize_id] = readValue(bm->ecotest, 1, infile, no_checking, "FBP_AgeClassSize");
	bm->SP_prms[FDD_id][AgeClassSize_id] = readValue(bm->ecotest, 1, infile, no_checking, "FDD_AgeClassSize");
	bm->SP_prms[FDS_id][AgeClassSize_id] = readValue(bm->ecotest, 1, infile, no_checking, "FDS_AgeClassSize");
	bm->SP_prms[FDB_id][AgeClassSize_id] = readValue(bm->ecotest, 1, infile, no_checking, "FDB_AgeClassSize");
	bm->SP_prms[FDC_id][AgeClassSize_id] = readValue(bm->ecotest, 1, infile, no_checking, "FDC_AgeClassSize");
	bm->SP_prms[FDO_id][AgeClassSize_id] = readValue(bm->ecotest, 1, infile, no_checking, "FDO_AgeClassSize");
	bm->SP_prms[FDE_id][AgeClassSize_id] = readValue(bm->ecotest, 1, infile, no_checking, "FDE_AgeClassSize");
	bm->SP_prms[FDF_id][AgeClassSize_id] = readValue(bm->ecotest, 1, infile, no_checking, "FDF_AgeClassSize");
	bm->SP_prms[FDP_id][AgeClassSize_id] = readValue(bm->ecotest, 1, infile, no_checking, "FDP_AgeClassSize");
	bm->SP_prms[FDM_id][AgeClassSize_id] = readValue(bm->ecotest, 1, infile, no_checking, "FDM_AgeClassSize");
	bm->SP_prms[SHD_id][AgeClassSize_id] = readValue(bm->ecotest, 1, infile, no_checking, "SHD_AgeClassSize");
	bm->SP_prms[SHC_id][AgeClassSize_id] = readValue(bm->ecotest, 1, infile, no_checking, "SHC_AgeClassSize");
	bm->SP_prms[SHP_id][AgeClassSize_id] = readValue(bm->ecotest, 1, infile, no_checking, "SHP_AgeClassSize");
	bm->SP_prms[SHB_id][AgeClassSize_id] = readValue(bm->ecotest, 1, infile, no_checking, "SHB_AgeClassSize");
	bm->SP_prms[SHR_id][AgeClassSize_id] = readValue(bm->ecotest, 1, infile, no_checking, "SHR_AgeClassSize");
	bm->SP_prms[SSK_id][AgeClassSize_id] = readValue(bm->ecotest, 1, infile, no_checking, "SSK_AgeClassSize");
	bm->SP_prms[SB_id][AgeClassSize_id] = readValue(bm->ecotest, 1, infile, no_checking, "SB_AgeClassSize");
	bm->SP_prms[SP_id][AgeClassSize_id] = readValue(bm->ecotest, 1, infile, no_checking, "SP_AgeClassSize");
	bm->SP_prms[REP_id][AgeClassSize_id] = readValue(bm->ecotest, 1, infile, no_checking, "REP_AgeClassSize");
	bm->SP_prms[PIN_id][AgeClassSize_id] = readValue(bm->ecotest, 1, infile, no_checking, "PIN_AgeClassSize");
	bm->SP_prms[WDG_id][AgeClassSize_id] = readValue(bm->ecotest, 1, infile, no_checking, "WDG_AgeClassSize");
	bm->SP_prms[WHB_id][AgeClassSize_id] = readValue(bm->ecotest, 1, infile, no_checking, "WHB_AgeClassSize");
	bm->SP_prms[WHT_id][AgeClassSize_id] = readValue(bm->ecotest, 1, infile, no_checking, "WHT_AgeClassSize");
	bm->SP_prms[WHS_id][AgeClassSize_id] = readValue(bm->ecotest, 1, infile, no_checking, "WHS_AgeClassSize");

	printf("**");

/* Age class of maturity */
	bm->SP_prms[FPL_id][age_mat_id] = readValue(bm->ecotest, 1, infile, integer_check, "FPL_age_mat");
	bm->SP_prms[FPS_id][age_mat_id] = readValue(bm->ecotest, 1, infile, integer_check, "FPS_age_mat");
	bm->SP_prms[FPO_id][age_mat_id] = readValue(bm->ecotest, 1, infile, integer_check, "FPO_age_mat");
	bm->SP_prms[FVD_id][age_mat_id] = readValue(bm->ecotest, 1, infile, integer_check, "FVD_age_mat");
	bm->SP_prms[FVS_id][age_mat_id] = readValue(bm->ecotest, 1, infile, integer_check, "FVS_age_mat");
	bm->SP_prms[FVV_id][age_mat_id] = readValue(bm->ecotest, 1, infile, integer_check, "FVV_age_mat");
	bm->SP_prms[FVT_id][age_mat_id] = readValue(bm->ecotest, 1, infile, integer_check, "FVT_age_mat");
	bm->SP_prms[FVO_id][age_mat_id] = readValue(bm->ecotest, 1, infile, integer_check, "FVO_age_mat");
	bm->SP_prms[FVB_id][age_mat_id] = readValue(bm->ecotest, 1, infile, integer_check, "FVB_age_mat");
	bm->SP_prms[FMM_id][age_mat_id] = readValue(bm->ecotest, 1, infile, integer_check, "FMM_age_mat");
	bm->SP_prms[FMN_id][age_mat_id] = readValue(bm->ecotest, 1, infile, integer_check, "FMN_age_mat");
	bm->SP_prms[FBP_id][age_mat_id] = readValue(bm->ecotest, 1, infile, integer_check, "FBP_age_mat");
	bm->SP_prms[FDS_id][age_mat_id] = readValue(bm->ecotest, 1, infile, integer_check, "FDS_age_mat");
	bm->SP_prms[FDD_id][age_mat_id] = readValue(bm->ecotest, 1, infile, integer_check, "FDD_age_mat");
	bm->SP_prms[FDB_id][age_mat_id] = readValue(bm->ecotest, 1, infile, integer_check, "FDB_age_mat");
	bm->SP_prms[FDC_id][age_mat_id] = readValue(bm->ecotest, 1, infile, integer_check, "FDC_age_mat");
	bm->SP_prms[FDO_id][age_mat_id] = readValue(bm->ecotest, 1, infile, integer_check, "FDO_age_mat");
	bm->SP_prms[FDE_id][age_mat_id] = readValue(bm->ecotest, 1, infile, integer_check, "FDE_age_mat");
	bm->SP_prms[FDF_id][age_mat_id] = readValue(bm->ecotest, 1, infile, integer_check, "FDF_age_mat");
	bm->SP_prms[FDP_id][age_mat_id] = readValue(bm->ecotest, 1, infile, integer_check, "FDP_age_mat");
	bm->SP_prms[FDM_id][age_mat_id] = readValue(bm->ecotest, 1, infile, integer_check, "FDM_age_mat");
	bm->SP_prms[SHD_id][age_mat_id] = readValue(bm->ecotest, 1, infile, integer_check, "SHD_age_mat");
	bm->SP_prms[SHC_id][age_mat_id] = readValue(bm->ecotest, 1, infile, integer_check, "SHC_age_mat");
	bm->SP_prms[SHP_id][age_mat_id] = readValue(bm->ecotest, 1, infile, integer_check, "SHP_age_mat");
	bm->SP_prms[SHB_id][age_mat_id] = readValue(bm->ecotest, 1, infile, integer_check, "SHB_age_mat");
	bm->SP_prms[SHR_id][age_mat_id] = readValue(bm->ecotest, 1, infile, integer_check, "SHR_age_mat");
	bm->SP_prms[SSK_id][age_mat_id] = readValue(bm->ecotest, 1, infile, integer_check, "SSK_age_mat");
	bm->SP_prms[SB_id][age_mat_id] = readValue(bm->ecotest, 1, infile, integer_check, "SB_age_mat");
	bm->SP_prms[SP_id][age_mat_id] = readValue(bm->ecotest, 1, infile, integer_check, "SP_age_mat");
	bm->SP_prms[REP_id][age_mat_id] = readValue(bm->ecotest, 1, infile, integer_check, "REP_age_mat");
	bm->SP_prms[PIN_id][age_mat_id] = readValue(bm->ecotest, 1, infile, integer_check, "PIN_age_mat");
	bm->SP_prms[WDG_id][age_mat_id] = readValue(bm->ecotest, 1, infile, integer_check, "WDG_age_mat");
	bm->SP_prms[WHB_id][age_mat_id] = readValue(bm->ecotest, 1, infile, integer_check, "WHB_age_mat");
	bm->SP_prms[WHT_id][age_mat_id] = readValue(bm->ecotest, 1, infile, integer_check, "WHT_age_mat");
	bm->SP_prms[WHS_id][age_mat_id] = readValue(bm->ecotest, 1, infile, integer_check, "WHS_age_mat");

	bm->SP_prms[CEPguild_id][age_mat_id]  = 1;
	bm->SP_prms[PWNguild_id][age_mat_id]  = 1;
	bm->SP_prms[BFSguild_id][age_mat_id]  = 1;
	bm->SP_prms[BFFguild_id][age_mat_id]  = 1;
	bm->SP_prms[BFDguild_id][age_mat_id]  = 1;
	bm->SP_prms[BGguild_id][age_mat_id]  = 1;
	bm->SP_prms[BMSguild_id][age_mat_id]  = 1;
	bm->SP_prms[BMLguild_id][age_mat_id]  = 1;
	bm->SP_prms[BMDguild_id][age_mat_id]  = 1;
	bm->SP_prms[BCguild_id][age_mat_id]  = 1;
	bm->SP_prms[MAguild_id][age_mat_id]  = 1;
	bm->SP_prms[ZGguild_id][age_mat_id]  = 1;
	bm->SP_prms[BDguild_id][age_mat_id]  = 1;
	bm->SP_prms[SGguild_id][age_mat_id]  = 1;

	readkeyprm_darray_checked(infile, no_checking, Time_Age_CEP, &Time_Age_CEPi, &invcohort, bm->K_num_invcohorts);
	readkeyprm_darray_checked(infile, no_checking, Time_Age_PWN, &Time_Age_PWNi, &invcohort, bm->K_num_invcohorts);

/* Spawning season */
	bm->SP_prms[FPL_id][Time_Spawn_id] = readValue(bm->ecotest, 1, infile, integer_check, "FPL_Time_Spawn");
	bm->SP_prms[FPS_id][Time_Spawn_id] = readValue(bm->ecotest, 1, infile, integer_check, "FPS_Time_Spawn");
	bm->SP_prms[FPO_id][Time_Spawn_id] = readValue(bm->ecotest, 1, infile, integer_check, "FPO_Time_Spawn");
	bm->SP_prms[FVD_id][Time_Spawn_id] = readValue(bm->ecotest, 1, infile, integer_check, "FVD_Time_Spawn");
	bm->SP_prms[FVV_id][Time_Spawn_id] = readValue(bm->ecotest, 1, infile, integer_check, "FVV_Time_Spawn");
	bm->SP_prms[FVS_id][Time_Spawn_id] = readValue(bm->ecotest, 1, infile, integer_check, "FVS_Time_Spawn");
	bm->SP_prms[FVT_id][Time_Spawn_id] = readValue(bm->ecotest, 1, infile, integer_check, "FVT_Time_Spawn");
	bm->SP_prms[FVO_id][Time_Spawn_id] = readValue(bm->ecotest, 1, infile, integer_check, "FVO_Time_Spawn");
	bm->SP_prms[FVB_id][Time_Spawn_id] = readValue(bm->ecotest, 1, infile, integer_check, "FVB_Time_Spawn");
	bm->SP_prms[FMM_id][Time_Spawn_id] = readValue(bm->ecotest, 1, infile, integer_check, "FMM_Time_Spawn");
	bm->SP_prms[FMN_id][Time_Spawn_id] = readValue(bm->ecotest, 1, infile, integer_check, "FMN_Time_Spawn");
	bm->SP_prms[FBP_id][Time_Spawn_id] = readValue(bm->ecotest, 1, infile, integer_check, "FBP_Time_Spawn");
	bm->SP_prms[FDD_id][Time_Spawn_id] = readValue(bm->ecotest, 1, infile, integer_check, "FDD_Time_Spawn");
	bm->SP_prms[FDS_id][Time_Spawn_id] = readValue(bm->ecotest, 1, infile, integer_check, "FDS_Time_Spawn");
	bm->SP_prms[FDB_id][Time_Spawn_id] = readValue(bm->ecotest, 1, infile, integer_check, "FDB_Time_Spawn");
	bm->SP_prms[FDC_id][Time_Spawn_id] = readValue(bm->ecotest, 1, infile, integer_check, "FDC_Time_Spawn");
	bm->SP_prms[FDO_id][Time_Spawn_id] = readValue(bm->ecotest, 1, infile, integer_check, "FDO_Time_Spawn");
	bm->SP_prms[FDE_id][Time_Spawn_id] = readValue(bm->ecotest, 1, infile, integer_check, "FDE_Time_Spawn");
	bm->SP_prms[FDF_id][Time_Spawn_id] = readValue(bm->ecotest, 1, infile, integer_check, "FDF_Time_Spawn");
	bm->SP_prms[FDP_id][Time_Spawn_id] = readValue(bm->ecotest, 1, infile, integer_check, "FDP_Time_Spawn");
	bm->SP_prms[FDM_id][Time_Spawn_id] = readValue(bm->ecotest, 1, infile, integer_check, "FDM_Time_Spawn");
	bm->SP_prms[SHD_id][Time_Spawn_id] = readValue(bm->ecotest, 1, infile, integer_check, "SHD_Time_Spawn");
	bm->SP_prms[SHC_id][Time_Spawn_id] = readValue(bm->ecotest, 1, infile, integer_check, "SHC_Time_Spawn");
	bm->SP_prms[SHP_id][Time_Spawn_id] = readValue(bm->ecotest, 1, infile, integer_check, "SHP_Time_Spawn");
	bm->SP_prms[SHB_id][Time_Spawn_id] = readValue(bm->ecotest, 1, infile, integer_check, "SHB_Time_Spawn");
	bm->SP_prms[SHR_id][Time_Spawn_id] = readValue(bm->ecotest, 1, infile, integer_check, "SHR_Time_Spawn");
	bm->SP_prms[SSK_id][Time_Spawn_id] = readValue(bm->ecotest, 1, infile, integer_check, "SSK_Time_Spawn");
	bm->SP_prms[SB_id][Time_Spawn_id] = readValue(bm->ecotest, 1, infile, integer_check, "SB_Time_Spawn");
	bm->SP_prms[SP_id][Time_Spawn_id] = readValue(bm->ecotest, 1, infile, integer_check, "SP_Time_Spawn");
	bm->SP_prms[REP_id][Time_Spawn_id] = readValue(bm->ecotest, 1, infile, integer_check, "REP_Time_Spawn");
	bm->SP_prms[PIN_id][Time_Spawn_id] = readValue(bm->ecotest, 1, infile, integer_check, "PIN_Time_Spawn");
	bm->SP_prms[WDG_id][Time_Spawn_id] = readValue(bm->ecotest, 1, infile, integer_check, "WDG_Time_Spawn");
	bm->SP_prms[WHB_id][Time_Spawn_id] = readValue(bm->ecotest, 1, infile, integer_check, "WHB_Time_Spawn");
	bm->SP_prms[WHT_id][Time_Spawn_id] = readValue(bm->ecotest, 1, infile, integer_check, "WHT_Time_Spawn");
	bm->SP_prms[WHS_id][Time_Spawn_id] = readValue(bm->ecotest, 1, infile, integer_check, "WHS_Time_Spawn");

	readkeyprm_darray_checked(infile, integer_check, Time_Spawn_CEP, &Time_Spawn_CEPi, &invcohort, bm->K_num_invcohorts);
	readkeyprm_darray_checked(infile, integer_check, Time_Spawn_PWN, &Time_Spawn_PWNi, &invcohort, bm->K_num_invcohorts);

	bm->SP_prms[FPL_id][spawn_period_id] = readValue(bm->ecotest, 1, infile, integer_check, "FPL_spawn_period");
	bm->SP_prms[FPS_id][spawn_period_id] = readValue(bm->ecotest, 1, infile, integer_check, "FPS_spawn_period");
	bm->SP_prms[FPO_id][spawn_period_id] = readValue(bm->ecotest, 1, infile, integer_check, "FPO_spawn_period");
	bm->SP_prms[FVD_id][spawn_period_id] = readValue(bm->ecotest, 1, infile, integer_check, "FVD_spawn_period");
	bm->SP_prms[FVV_id][spawn_period_id] = readValue(bm->ecotest, 1, infile, integer_check, "FVV_spawn_period");
	bm->SP_prms[FVS_id][spawn_period_id] = readValue(bm->ecotest, 1, infile, integer_check, "FVS_spawn_period");
	bm->SP_prms[FVT_id][spawn_period_id] = readValue(bm->ecotest, 1, infile, integer_check, "FVT_spawn_period");
	bm->SP_prms[FVO_id][spawn_period_id] = readValue(bm->ecotest, 1, infile, integer_check, "FVO_spawn_period");
	bm->SP_prms[FVB_id][spawn_period_id] = readValue(bm->ecotest, 1, infile, integer_check, "FVB_spawn_period");
	bm->SP_prms[FMM_id][spawn_period_id] = readValue(bm->ecotest, 1, infile, integer_check, "FMM_spawn_period");
	bm->SP_prms[FMN_id][spawn_period_id] = readValue(bm->ecotest, 1, infile, integer_check, "FMN_spawn_period");
	bm->SP_prms[FBP_id][spawn_period_id] = readValue(bm->ecotest, 1, infile, integer_check, "FBP_spawn_period");
	bm->SP_prms[FDD_id][spawn_period_id] = readValue(bm->ecotest, 1, infile, integer_check, "FDD_spawn_period");
	bm->SP_prms[FDS_id][spawn_period_id] = readValue(bm->ecotest, 1, infile, integer_check, "FDS_spawn_period");
	bm->SP_prms[FDB_id][spawn_period_id] = readValue(bm->ecotest, 1, infile, integer_check, "FDB_spawn_period");
	bm->SP_prms[FDC_id][spawn_period_id] = readValue(bm->ecotest, 1, infile, integer_check, "FDC_spawn_period");
	bm->SP_prms[FDO_id][spawn_period_id] = readValue(bm->ecotest, 1, infile, integer_check, "FDO_spawn_period");
	bm->SP_prms[FDE_id][spawn_period_id] = readValue(bm->ecotest, 1, infile, integer_check, "FDE_spawn_period");
	bm->SP_prms[FDF_id][spawn_period_id] = readValue(bm->ecotest, 1, infile, integer_check, "FDF_spawn_period");
	bm->SP_prms[FDP_id][spawn_period_id] = readValue(bm->ecotest, 1, infile, integer_check, "FDP_spawn_period");
	bm->SP_prms[FDM_id][spawn_period_id] = readValue(bm->ecotest, 1, infile, integer_check, "FDM_spawn_period");
	bm->SP_prms[SHD_id][spawn_period_id] = readValue(bm->ecotest, 1, infile, integer_check, "SHD_spawn_period");
	bm->SP_prms[SHC_id][spawn_period_id] = readValue(bm->ecotest, 1, infile, integer_check, "SHC_spawn_period");
	bm->SP_prms[SHP_id][spawn_period_id] = readValue(bm->ecotest, 1, infile, integer_check, "SHP_spawn_period");
	bm->SP_prms[SHB_id][spawn_period_id] = readValue(bm->ecotest, 1, infile, integer_check, "SHB_spawn_period");
	bm->SP_prms[SHR_id][spawn_period_id] = readValue(bm->ecotest, 1, infile, integer_check, "SHR_spawn_period");
	bm->SP_prms[SSK_id][spawn_period_id] = readValue(bm->ecotest, 1, infile, integer_check, "SSK_spawn_period");
	bm->SP_prms[SB_id][spawn_period_id] = readValue(bm->ecotest, 1, infile, integer_check, "SB_spawn_period");
	bm->SP_prms[SP_id][spawn_period_id] = readValue(bm->ecotest, 1, infile, integer_check, "SP_spawn_period");
	bm->SP_prms[REP_id][spawn_period_id] = readValue(bm->ecotest, 1, infile, integer_check, "REP_spawn_period");
	bm->SP_prms[PIN_id][spawn_period_id] = readValue(bm->ecotest, 1, infile, integer_check, "PIN_spawn_period");
	bm->SP_prms[WDG_id][spawn_period_id] = readValue(bm->ecotest, 1, infile, integer_check, "WDG_spawn_period");
	bm->SP_prms[WHB_id][spawn_period_id] = readValue(bm->ecotest, 1, infile, integer_check, "WHB_spawn_period");
	bm->SP_prms[WHT_id][spawn_period_id] = readValue(bm->ecotest, 1, infile, integer_check, "WHT_spawn_period");
	bm->SP_prms[WHS_id][spawn_period_id] = readValue(bm->ecotest, 1, infile, integer_check, "WHS_spawn_period");

	bm->SP_prms[CEPguild_id][spawn_period_id] = readValue(bm->ecotest, 1, infile, integer_check, "CEP_spawn_period");
	bm->SP_prms[PWNguild_id][spawn_period_id] = readValue(bm->ecotest, 1, infile, integer_check, "PWN_spawn_period");

/* Age of recruitment */
	bm->SP_prms[FPL_id][Recruit_Time_id] = readValue(bm->ecotest, 1, infile, integer_check, "FPL_Recruit_Time");
	bm->SP_prms[FPS_id][Recruit_Time_id] = readValue(bm->ecotest, 1, infile, integer_check, "FPS_Recruit_Time");
	bm->SP_prms[FPO_id][Recruit_Time_id] = readValue(bm->ecotest, 1, infile, integer_check, "FPO_Recruit_Time");
	bm->SP_prms[FVD_id][Recruit_Time_id] = readValue(bm->ecotest, 1, infile, integer_check, "FVD_Recruit_Time");
	bm->SP_prms[FVV_id][Recruit_Time_id] = readValue(bm->ecotest, 1, infile, integer_check, "FVV_Recruit_Time");
	bm->SP_prms[FVS_id][Recruit_Time_id] = readValue(bm->ecotest, 1, infile, integer_check, "FVS_Recruit_Time");
	bm->SP_prms[FVT_id][Recruit_Time_id] = readValue(bm->ecotest, 1, infile, integer_check, "FVT_Recruit_Time");
	bm->SP_prms[FVO_id][Recruit_Time_id] = readValue(bm->ecotest, 1, infile, integer_check, "FVO_Recruit_Time");
	bm->SP_prms[FVB_id][Recruit_Time_id] = readValue(bm->ecotest, 1, infile, integer_check, "FVB_Recruit_Time");
	bm->SP_prms[FMM_id][Recruit_Time_id] = readValue(bm->ecotest, 1, infile, integer_check, "FMM_Recruit_Time");
	bm->SP_prms[FMN_id][Recruit_Time_id] = readValue(bm->ecotest, 1, infile, integer_check, "FMN_Recruit_Time");
	bm->SP_prms[FBP_id][Recruit_Time_id] = readValue(bm->ecotest, 1, infile, integer_check, "FBP_Recruit_Time");
	bm->SP_prms[FDD_id][Recruit_Time_id] = readValue(bm->ecotest, 1, infile, integer_check, "FDD_Recruit_Time");
	bm->SP_prms[FDS_id][Recruit_Time_id] = readValue(bm->ecotest, 1, infile, integer_check, "FDS_Recruit_Time");
	bm->SP_prms[FDB_id][Recruit_Time_id] = readValue(bm->ecotest, 1, infile, integer_check, "FDB_Recruit_Time");
	bm->SP_prms[FDC_id][Recruit_Time_id] = readValue(bm->ecotest, 1, infile, integer_check, "FDC_Recruit_Time");
	bm->SP_prms[FDO_id][Recruit_Time_id] = readValue(bm->ecotest, 1, infile, integer_check, "FDO_Recruit_Time");
	bm->SP_prms[FDE_id][Recruit_Time_id] = readValue(bm->ecotest, 1, infile, integer_check, "FDE_Recruit_Time");
	bm->SP_prms[FDF_id][Recruit_Time_id] = readValue(bm->ecotest, 1, infile, integer_check, "FDF_Recruit_Time");
	bm->SP_prms[FDP_id][Recruit_Time_id] = readValue(bm->ecotest, 1, infile, integer_check, "FDP_Recruit_Time");
	bm->SP_prms[FDM_id][Recruit_Time_id] = readValue(bm->ecotest, 1, infile, integer_check, "FDM_Recruit_Time");
	bm->SP_prms[SHD_id][Recruit_Time_id] = readValue(bm->ecotest, 1, infile, integer_check, "SHD_Recruit_Time");
	bm->SP_prms[SHC_id][Recruit_Time_id] = readValue(bm->ecotest, 1, infile, integer_check, "SHC_Recruit_Time");
	bm->SP_prms[SHP_id][Recruit_Time_id] = readValue(bm->ecotest, 1, infile, integer_check, "SHP_Recruit_Time");
	bm->SP_prms[SHB_id][Recruit_Time_id] = readValue(bm->ecotest, 1, infile, integer_check, "SHB_Recruit_Time");
	bm->SP_prms[SHR_id][Recruit_Time_id] = readValue(bm->ecotest, 1, infile, integer_check, "SHR_Recruit_Time");
	bm->SP_prms[SSK_id][Recruit_Time_id] = readValue(bm->ecotest, 1, infile, integer_check, "SSK_Recruit_Time");
	bm->SP_prms[SB_id][Recruit_Time_id] = readValue(bm->ecotest, 1, infile, integer_check, "SB_Recruit_Time");
	bm->SP_prms[SP_id][Recruit_Time_id] = readValue(bm->ecotest, 1, infile, integer_check, "SP_Recruit_Time");
	bm->SP_prms[REP_id][Recruit_Time_id] = readValue(bm->ecotest, 1, infile, integer_check, "REP_Recruit_Time");
	bm->SP_prms[PIN_id][Recruit_Time_id] = readValue(bm->ecotest, 1, infile, integer_check, "PIN_Recruit_Time");
	bm->SP_prms[WDG_id][Recruit_Time_id] = readValue(bm->ecotest, 1, infile, integer_check, "WDG_Recruit_Time");
	bm->SP_prms[WHB_id][Recruit_Time_id] = readValue(bm->ecotest, 1, infile, integer_check, "WHB_Recruit_Time");
	bm->SP_prms[WHT_id][Recruit_Time_id] = readValue(bm->ecotest, 1, infile, integer_check, "WHT_Recruit_Time");
	bm->SP_prms[WHS_id][Recruit_Time_id] = readValue(bm->ecotest, 1, infile, integer_check, "WHS_Recruit_Time");

/* Recruitment window */
	bm->SP_prms[FPL_id][Recruit_Period_id] = readValue(bm->ecotest, 1, infile, integer_check, "Recruit_Period_FPL"); 
	bm->SP_prms[FPS_id][Recruit_Period_id] = readValue(bm->ecotest, 1, infile, integer_check, "Recruit_Period_FPS"); 
	bm->SP_prms[FPO_id][Recruit_Period_id] = readValue(bm->ecotest, 1, infile, integer_check, "Recruit_Period_FPO"); 
	bm->SP_prms[FVD_id][Recruit_Period_id] = readValue(bm->ecotest, 1, infile, integer_check, "Recruit_Period_FVD"); 
	bm->SP_prms[FVV_id][Recruit_Period_id] = readValue(bm->ecotest, 1, infile, integer_check, "Recruit_Period_FVV"); 
	bm->SP_prms[FVS_id][Recruit_Period_id] = readValue(bm->ecotest, 1, infile, integer_check, "Recruit_Period_FVS"); 
	bm->SP_prms[FVT_id][Recruit_Period_id] = readValue(bm->ecotest, 1, infile, integer_check, "Recruit_Period_FVT"); 
	bm->SP_prms[FVO_id][Recruit_Period_id] = readValue(bm->ecotest, 1, infile, integer_check, "Recruit_Period_FVO"); 
	bm->SP_prms[FVB_id][Recruit_Period_id] = readValue(bm->ecotest, 1, infile, integer_check, "Recruit_Period_FVB"); 
	bm->SP_prms[FMM_id][Recruit_Period_id] = readValue(bm->ecotest, 1, infile, integer_check, "Recruit_Period_FMM"); 
	bm->SP_prms[FMN_id][Recruit_Period_id] = readValue(bm->ecotest, 1, infile, integer_check, "Recruit_Period_FMN"); 
	bm->SP_prms[FBP_id][Recruit_Period_id] = readValue(bm->ecotest, 1, infile, integer_check, "Recruit_Period_FBP"); 
	bm->SP_prms[FDD_id][Recruit_Period_id] = readValue(bm->ecotest, 1, infile, integer_check, "Recruit_Period_FDD"); 
	bm->SP_prms[FDS_id][Recruit_Period_id] = readValue(bm->ecotest, 1, infile, integer_check, "Recruit_Period_FDS"); 
	bm->SP_prms[FDB_id][Recruit_Period_id] = readValue(bm->ecotest, 1, infile, integer_check, "Recruit_Period_FDB"); 
	bm->SP_prms[FDC_id][Recruit_Period_id] = readValue(bm->ecotest, 1, infile, integer_check, "Recruit_Period_FDC"); 
	bm->SP_prms[FDO_id][Recruit_Period_id] = readValue(bm->ecotest, 1, infile, integer_check, "Recruit_Period_FDO"); 
	bm->SP_prms[FDE_id][Recruit_Period_id] = readValue(bm->ecotest, 1, infile, integer_check, "Recruit_Period_FDE"); 
	bm->SP_prms[FDF_id][Recruit_Period_id] = readValue(bm->ecotest, 1, infile, integer_check, "Recruit_Period_FDF"); 
	bm->SP_prms[FDP_id][Recruit_Period_id] = readValue(bm->ecotest, 1, infile, integer_check, "Recruit_Period_FDP"); 
	bm->SP_prms[FDM_id][Recruit_Period_id] = readValue(bm->ecotest, 1, infile, integer_check, "Recruit_Period_FDM"); 
	bm->SP_prms[SHD_id][Recruit_Period_id] = readValue(bm->ecotest, 1, infile, integer_check, "Recruit_Period_SHD"); 
	bm->SP_prms[SHC_id][Recruit_Period_id] = readValue(bm->ecotest, 1, infile, integer_check, "Recruit_Period_SHC"); 
	bm->SP_prms[SHP_id][Recruit_Period_id] = readValue(bm->ecotest, 1, infile, integer_check, "Recruit_Period_SHP"); 
	bm->SP_prms[SHB_id][Recruit_Period_id] = readValue(bm->ecotest, 1, infile, integer_check, "Recruit_Period_SHB"); 
	bm->SP_prms[SHR_id][Recruit_Period_id] = readValue(bm->ecotest, 1, infile, integer_check, "Recruit_Period_SHR"); 
	bm->SP_prms[SSK_id][Recruit_Period_id] = readValue(bm->ecotest, 1, infile, integer_check, "Recruit_Period_SSK"); 
	bm->SP_prms[SB_id][Recruit_Period_id] = readValue(bm->ecotest, 1, infile, integer_check, "Recruit_Period_SB"); 
	bm->SP_prms[SP_id][Recruit_Period_id] = readValue(bm->ecotest, 1, infile, integer_check, "Recruit_Period_SP"); 
	bm->SP_prms[REP_id][Recruit_Period_id] = readValue(bm->ecotest, 1, infile, integer_check, "Recruit_Period_REP"); 
	bm->SP_prms[PIN_id][Recruit_Period_id] = readValue(bm->ecotest, 1, infile, integer_check, "Recruit_Period_PIN"); 
	bm->SP_prms[WDG_id][Recruit_Period_id] = readValue(bm->ecotest, 1, infile, integer_check, "Recruit_Period_WDG"); 
	bm->SP_prms[WHB_id][Recruit_Period_id] = readValue(bm->ecotest, 1, infile, integer_check, "Recruit_Period_WHB"); 
	bm->SP_prms[WHT_id][Recruit_Period_id] = readValue(bm->ecotest, 1, infile, integer_check, "Recruit_Period_WHT"); 
	bm->SP_prms[WHS_id][Recruit_Period_id] = readValue(bm->ecotest, 1, infile, integer_check, "Recruit_Period_WHS"); 

/* Spawn production */
	bm->SP_prms[FPS_id][KSPA_id] = readValue(bm->ecotest, 1, infile, no_checking, "KSPA_FPS");  
	bm->SP_prms[FPL_id][KSPA_id] = readValue(bm->ecotest, 1, infile, no_checking, "KSPA_FPL");  
	bm->SP_prms[FPO_id][KSPA_id] = readValue(bm->ecotest, 1, infile, no_checking, "KSPA_FPO");  
	bm->SP_prms[FVS_id][KSPA_id] = readValue(bm->ecotest, 1, infile, no_checking, "KSPA_FVS");
	bm->SP_prms[FVD_id][KSPA_id] = readValue(bm->ecotest, 1, infile, no_checking, "KSPA_FVD");
	bm->SP_prms[FVV_id][KSPA_id] = readValue(bm->ecotest, 1, infile, no_checking, "KSPA_FVV");
	bm->SP_prms[FVT_id][KSPA_id] = readValue(bm->ecotest, 1, infile, no_checking, "KSPA_FVT");
	bm->SP_prms[FVO_id][KSPA_id] = readValue(bm->ecotest, 1, infile, no_checking, "KSPA_FVO");
	bm->SP_prms[FVB_id][KSPA_id] = readValue(bm->ecotest, 1, infile, no_checking, "KSPA_FVB");
	bm->SP_prms[FMM_id][KSPA_id] = readValue(bm->ecotest, 1, infile, no_checking, "KSPA_FMM");
	bm->SP_prms[FMN_id][KSPA_id] = readValue(bm->ecotest, 1, infile, no_checking, "KSPA_FMN");
	bm->SP_prms[FBP_id][KSPA_id] = readValue(bm->ecotest, 1, infile, no_checking, "KSPA_FBP");
	bm->SP_prms[FDS_id][KSPA_id] = readValue(bm->ecotest, 1, infile, no_checking, "KSPA_FDS");
	bm->SP_prms[FDD_id][KSPA_id] = readValue(bm->ecotest, 1, infile, no_checking, "KSPA_FDD");
	bm->SP_prms[FDB_id][KSPA_id] = readValue(bm->ecotest, 1, infile, no_checking, "KSPA_FDB");
	bm->SP_prms[FDC_id][KSPA_id] = readValue(bm->ecotest, 1, infile, no_checking, "KSPA_FDC");
	bm->SP_prms[FDO_id][KSPA_id] = readValue(bm->ecotest, 1, infile, no_checking, "KSPA_FDO");
	bm->SP_prms[FDE_id][KSPA_id] = readValue(bm->ecotest, 1, infile, no_checking, "KSPA_FDE");
	bm->SP_prms[FDF_id][KSPA_id] = readValue(bm->ecotest, 1, infile, no_checking, "KSPA_FDF");
	bm->SP_prms[FDP_id][KSPA_id] = readValue(bm->ecotest, 1, infile, no_checking, "KSPA_FDP");
	bm->SP_prms[FDM_id][KSPA_id] = readValue(bm->ecotest, 1, infile, no_checking, "KSPA_FDM");
	bm->SP_prms[SHD_id][KSPA_id] = readValue(bm->ecotest, 1, infile, no_checking, "KSPA_SHD");
	bm->SP_prms[SHC_id][KSPA_id] = readValue(bm->ecotest, 1, infile, no_checking, "KSPA_SHC");
	bm->SP_prms[SHP_id][KSPA_id] = readValue(bm->ecotest, 1, infile, no_checking, "KSPA_SHP");
	bm->SP_prms[SHB_id][KSPA_id] = readValue(bm->ecotest, 1, infile, no_checking, "KSPA_SHB");
	bm->SP_prms[SHR_id][KSPA_id] = readValue(bm->ecotest, 1, infile, no_checking, "KSPA_SHR");
	bm->SP_prms[SSK_id][KSPA_id] = readValue(bm->ecotest, 1, infile, no_checking, "KSPA_SSK");
	bm->SP_prms[SB_id][KSPA_id] = readValue(bm->ecotest, 1, infile, no_checking, "KSPA_SB");  
	bm->SP_prms[SP_id][KSPA_id] = readValue(bm->ecotest, 1, infile, no_checking, "KSPA_SP");  
	bm->SP_prms[REP_id][KSPA_id] = readValue(bm->ecotest, 1, infile, no_checking, "KSPA_REP");
	bm->SP_prms[PIN_id][KSPA_id] = readValue(bm->ecotest, 1, infile, no_checking, "KSPA_PIN");
	bm->SP_prms[WDG_id][KSPA_id] = readValue(bm->ecotest, 1, infile, no_checking, "KSPA_WDG");
	bm->SP_prms[WHB_id][KSPA_id] = readValue(bm->ecotest, 1, infile, no_checking, "KSPA_WHB");
	bm->SP_prms[WHT_id][KSPA_id] = readValue(bm->ecotest, 1, infile, no_checking, "KSPA_WHT");
	bm->SP_prms[WHS_id][KSPA_id] = readValue(bm->ecotest, 1, infile, no_checking, "KSPA_WHS");
	
	bm->SP_prms[FPL_id][FSP_id] = readValue(bm->ecotest, 1, infile, no_checking, "FSP_FPL");
	bm->SP_prms[FPS_id][FSP_id] = readValue(bm->ecotest, 1, infile, no_checking, "FSP_FPS");
	bm->SP_prms[FPO_id][FSP_id] = readValue(bm->ecotest, 1, infile, no_checking, "FSP_FPO");
	bm->SP_prms[FVD_id][FSP_id] = readValue(bm->ecotest, 1, infile, no_checking, "FSP_FVD");
	bm->SP_prms[FVV_id][FSP_id] = readValue(bm->ecotest, 1, infile, no_checking, "FSP_FVV");
	bm->SP_prms[FVS_id][FSP_id] = readValue(bm->ecotest, 1, infile, no_checking, "FSP_FVS");
	bm->SP_prms[FVT_id][FSP_id] = readValue(bm->ecotest, 1, infile, no_checking, "FSP_FVT");
	bm->SP_prms[FVO_id][FSP_id] = readValue(bm->ecotest, 1, infile, no_checking, "FSP_FVO");
	bm->SP_prms[FVB_id][FSP_id] = readValue(bm->ecotest, 1, infile, no_checking, "FSP_FVB");
	bm->SP_prms[FMM_id][FSP_id] = readValue(bm->ecotest, 1, infile, no_checking, "FSP_FMM");
	bm->SP_prms[FMN_id][FSP_id] = readValue(bm->ecotest, 1, infile, no_checking, "FSP_FMN");
	bm->SP_prms[FBP_id][FSP_id] = readValue(bm->ecotest, 1, infile, no_checking, "FSP_FBP");
	bm->SP_prms[FDD_id][FSP_id] = readValue(bm->ecotest, 1, infile, no_checking, "FSP_FDD");
	bm->SP_prms[FDS_id][FSP_id] = readValue(bm->ecotest, 1, infile, no_checking, "FSP_FDS");
	bm->SP_prms[FDB_id][FSP_id] = readValue(bm->ecotest, 1, infile, no_checking, "FSP_FDB");
	bm->SP_prms[FDC_id][FSP_id] = readValue(bm->ecotest, 1, infile, no_checking, "FSP_FDC");
	bm->SP_prms[FDO_id][FSP_id] = readValue(bm->ecotest, 1, infile, no_checking, "FSP_FDO");
	bm->SP_prms[FDE_id][FSP_id] = readValue(bm->ecotest, 1, infile, no_checking, "FSP_FDE");
	bm->SP_prms[FDF_id][FSP_id] = readValue(bm->ecotest, 1, infile, no_checking, "FSP_FDF");
	bm->SP_prms[FDP_id][FSP_id] = readValue(bm->ecotest, 1, infile, no_checking, "FSP_FDP");
	bm->SP_prms[FDM_id][FSP_id] = readValue(bm->ecotest, 1, infile, no_checking, "FSP_FDM");
	bm->SP_prms[SHD_id][FSP_id] = readValue(bm->ecotest, 1, infile, no_checking, "FSP_SHD");
	bm->SP_prms[SHC_id][FSP_id] = readValue(bm->ecotest, 1, infile, no_checking, "FSP_SHC");
	bm->SP_prms[SHP_id][FSP_id] = readValue(bm->ecotest, 1, infile, no_checking, "FSP_SHP");
	bm->SP_prms[SHB_id][FSP_id] = readValue(bm->ecotest, 1, infile, no_checking, "FSP_SHB");
	bm->SP_prms[SHR_id][FSP_id] = readValue(bm->ecotest, 1, infile, no_checking, "FSP_SHR");
	bm->SP_prms[SSK_id][FSP_id] = readValue(bm->ecotest, 1, infile, no_checking, "FSP_SSK");
	bm->SP_prms[SB_id][FSP_id] = readValue(bm->ecotest, 1, infile, no_checking, "FSP_SB");
	bm->SP_prms[SP_id][FSP_id] = readValue(bm->ecotest, 1, infile, no_checking, "FSP_SP");
	bm->SP_prms[REP_id][FSP_id] = readValue(bm->ecotest, 1, infile, no_checking, "FSP_REP");
	bm->SP_prms[PIN_id][FSP_id] = readValue(bm->ecotest, 1, infile, no_checking, "FSP_PIN");
	bm->SP_prms[WDG_id][FSP_id] = readValue(bm->ecotest, 1, infile, no_checking, "FSP_WDG");
	bm->SP_prms[WHB_id][FSP_id] = readValue(bm->ecotest, 1, infile, no_checking, "FSP_WHB");
	bm->SP_prms[WHT_id][FSP_id] = readValue(bm->ecotest, 1, infile, no_checking, "FSP_WHT");
	bm->SP_prms[WHS_id][FSP_id] = readValue(bm->ecotest, 1, infile, no_checking, "FSP_WHS");
	
/* Proportion of the population (per age) spawning */
	readkeyprm_darray_checked(infile, proportion_check, FSPB_FPL, &FSPB_FPLi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, FSPB_FPS, &FSPB_FPSi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, FSPB_FPO, &FSPB_FPOi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, FSPB_FVD, &FSPB_FVDi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, FSPB_FVV, &FSPB_FVVi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, FSPB_FVS, &FSPB_FVSi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, FSPB_FVT, &FSPB_FVTi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, FSPB_FVO, &FSPB_FVOi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, FSPB_FVB, &FSPB_FVBi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, FSPB_FMM, &FSPB_FMMi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, FSPB_FMN, &FSPB_FMNi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, FSPB_FBP, &FSPB_FBPi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, FSPB_FDD, &FSPB_FDDi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, FSPB_FDS, &FSPB_FDSi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, FSPB_FDB, &FSPB_FDBi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, FSPB_FDC, &FSPB_FDCi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, FSPB_FDO, &FSPB_FDOi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, FSPB_FDE, &FSPB_FDEi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, FSPB_FDF, &FSPB_FDFi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, FSPB_FDP, &FSPB_FDPi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, FSPB_FDM, &FSPB_FDMi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, FSPB_SHD, &FSPB_SHDi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, FSPB_SHC, &FSPB_SHCi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, FSPB_SHP, &FSPB_SHPi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, FSPB_SHB, &FSPB_SHBi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, FSPB_SHR, &FSPB_SHRi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, FSPB_SSK, &FSPB_SSKi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, FSPB_SB, &FSPB_SBi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, FSPB_SP, &FSPB_SPi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, FSPB_REP, &FSPB_REPi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, FSPB_PIN, &FSPB_PINi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, FSPB_WDG, &FSPB_WDGi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, FSPB_WHB, &FSPB_WHBi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, FSPB_WHT, &FSPB_WHTi, &cohort, bm->K_num_cohorts);
	readkeyprm_darray_checked(infile, proportion_check, FSPB_WHS, &FSPB_WHSi, &cohort, bm->K_num_cohorts);
	
/* Recruit location spatial distibutions */
	readkeyprm_darray_checked(infile, proportion_check, FPL_recruit_hdistrib, &FPL_recruit_hdistribi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, FPS_recruit_hdistrib, &FPS_recruit_hdistribi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, FPO_recruit_hdistrib, &FPO_recruit_hdistribi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, FVD_recruit_hdistrib, &FVD_recruit_hdistribi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, FVV_recruit_hdistrib, &FVV_recruit_hdistribi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, FVS_recruit_hdistrib, &FVS_recruit_hdistribi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, FVT_recruit_hdistrib, &FVT_recruit_hdistribi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, FVO_recruit_hdistrib, &FVO_recruit_hdistribi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, FVB_recruit_hdistrib, &FVB_recruit_hdistribi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, FMM_recruit_hdistrib, &FMM_recruit_hdistribi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, FMN_recruit_hdistrib, &FMN_recruit_hdistribi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, FBP_recruit_hdistrib, &FBP_recruit_hdistribi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, FDD_recruit_hdistrib, &FDD_recruit_hdistribi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, FDS_recruit_hdistrib, &FDS_recruit_hdistribi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, FDB_recruit_hdistrib, &FDB_recruit_hdistribi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, FDC_recruit_hdistrib, &FDC_recruit_hdistribi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, FDO_recruit_hdistrib, &FDO_recruit_hdistribi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, FDE_recruit_hdistrib, &FDE_recruit_hdistribi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, FDF_recruit_hdistrib, &FDF_recruit_hdistribi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, FDP_recruit_hdistrib, &FDP_recruit_hdistribi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, FDM_recruit_hdistrib, &FDM_recruit_hdistribi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, SHD_recruit_hdistrib, &SHD_recruit_hdistribi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, SHC_recruit_hdistrib, &SHC_recruit_hdistribi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, SHP_recruit_hdistrib, &SHP_recruit_hdistribi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, SHB_recruit_hdistrib, &SHB_recruit_hdistribi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, SHR_recruit_hdistrib, &SHR_recruit_hdistribi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, SSK_recruit_hdistrib, &SSK_recruit_hdistribi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, SB_recruit_hdistrib, &SB_recruit_hdistribi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, SP_recruit_hdistrib, &SP_recruit_hdistribi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, REP_recruit_hdistrib, &REP_recruit_hdistribi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, PIN_recruit_hdistrib, &PIN_recruit_hdistribi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, WDG_recruit_hdistrib, &WDG_recruit_hdistribi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, WHB_recruit_hdistrib, &WHB_recruit_hdistribi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, WHT_recruit_hdistrib, &WHT_recruit_hdistribi, &numbox, bm->nbox);
	readkeyprm_darray_checked(infile, proportion_check, WHS_recruit_hdistrib, &WHS_recruit_hdistribi, &numbox, bm->nbox);

/* Recruit location vertical distibutions */
	readkeyprm_darray_checked(infile, proportion_check, FPL_recruit_vdistrib, &FPL_recruit_vdistribi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, proportion_check, FPS_recruit_vdistrib, &FPS_recruit_vdistribi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, proportion_check, FPO_recruit_vdistrib, &FPO_recruit_vdistribi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, proportion_check, FVD_recruit_vdistrib, &FVD_recruit_vdistribi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, proportion_check, FVV_recruit_vdistrib, &FVV_recruit_vdistribi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, proportion_check, FVS_recruit_vdistrib, &FVS_recruit_vdistribi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, proportion_check, FVT_recruit_vdistrib, &FVT_recruit_vdistribi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, proportion_check, FVO_recruit_vdistrib, &FVO_recruit_vdistribi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, proportion_check, FVB_recruit_vdistrib, &FVB_recruit_vdistribi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, proportion_check, FMM_recruit_vdistrib, &FMM_recruit_vdistribi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, proportion_check, FMN_recruit_vdistrib, &FMN_recruit_vdistribi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, proportion_check, FBP_recruit_vdistrib, &FBP_recruit_vdistribi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, proportion_check, FDD_recruit_vdistrib, &FDD_recruit_vdistribi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, proportion_check, FDS_recruit_vdistrib, &FDS_recruit_vdistribi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, proportion_check, FDB_recruit_vdistrib, &FDB_recruit_vdistribi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, proportion_check, FDC_recruit_vdistrib, &FDC_recruit_vdistribi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, proportion_check, FDO_recruit_vdistrib, &FDO_recruit_vdistribi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, proportion_check, FDE_recruit_vdistrib, &FDE_recruit_vdistribi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, proportion_check, FDF_recruit_vdistrib, &FDF_recruit_vdistribi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, proportion_check, FDP_recruit_vdistrib, &FDP_recruit_vdistribi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, proportion_check, FDM_recruit_vdistrib, &FDM_recruit_vdistribi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, proportion_check, SHD_recruit_vdistrib, &SHD_recruit_vdistribi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, proportion_check, SHC_recruit_vdistrib, &SHC_recruit_vdistribi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, proportion_check, SHP_recruit_vdistrib, &SHP_recruit_vdistribi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, proportion_check, SHB_recruit_vdistrib, &SHB_recruit_vdistribi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, proportion_check, SHR_recruit_vdistrib, &SHR_recruit_vdistribi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, proportion_check, SSK_recruit_vdistrib, &SSK_recruit_vdistribi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, proportion_check, SB_recruit_vdistrib, &SB_recruit_vdistribi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, proportion_check, SP_recruit_vdistrib, &SP_recruit_vdistribi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, proportion_check, REP_recruit_vdistrib, &REP_recruit_vdistribi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, proportion_check, PIN_recruit_vdistrib, &PIN_recruit_vdistribi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, proportion_check, WDG_recruit_vdistrib, &WDG_recruit_vdistribi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, proportion_check, WHB_recruit_vdistrib, &WHB_recruit_vdistribi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, proportion_check, WHT_recruit_vdistrib, &WHT_recruit_vdistribi, &numlayer, bm->wcnz);
	readkeyprm_darray_checked(infile, proportion_check, WHS_recruit_vdistrib, &WHS_recruit_vdistribi, &numlayer, bm->wcnz);

/* Distribution of recruits within recruitment period */
	rec_m = readValue(bm->ecotest, 1, infile, no_checking, "rec_m");
	rec_sigma = readValue(bm->ecotest, 1, infile, no_checking, "rec_sigma");

	bm->recruitRange = readValue(bm->ecotest, 1, infile, no_checking, "recruitRange");
	bm->recruitRangeFlat = readValue(bm->ecotest, 1, infile, no_checking, "recruitRangeFlat");

/* Density of new recruits */	
	counter = bm->K_num_stocks_per_sp;
	verifcounter = -2;
	readkeyprm_darray_checked(infile, no_checking, KDENR_FPL, &KDENR_FPLi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, KDENR_FPS, &KDENR_FPSi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, KDENR_FPO, &KDENR_FPOi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, KDENR_FVD, &KDENR_FVDi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, KDENR_FVV, &KDENR_FVVi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, KDENR_FVS, &KDENR_FVSi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, KDENR_FVT, &KDENR_FVTi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, KDENR_FVO, &KDENR_FVOi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, KDENR_FVB, &KDENR_FVBi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, KDENR_FMM, &KDENR_FMMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, KDENR_FMN, &KDENR_FMNi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, KDENR_FBP, &KDENR_FBPi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, KDENR_FDD, &KDENR_FDDi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, KDENR_FDS, &KDENR_FDSi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, KDENR_FDB, &KDENR_FDBi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, KDENR_FDC, &KDENR_FDCi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, KDENR_FDO, &KDENR_FDOi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, KDENR_FDE, &KDENR_FDEi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, KDENR_FDF, &KDENR_FDFi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, KDENR_FDP, &KDENR_FDPi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, KDENR_FDM, &KDENR_FDMi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, KDENR_SHD, &KDENR_SHDi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, KDENR_SHC, &KDENR_SHCi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, KDENR_SHP, &KDENR_SHPi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, KDENR_SHB, &KDENR_SHBi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, KDENR_SHR, &KDENR_SHRi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, KDENR_SSK, &KDENR_SSKi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, KDENR_SB, &KDENR_SBi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, KDENR_SP, &KDENR_SPi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, KDENR_REP, &KDENR_REPi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, KDENR_PIN, &KDENR_PINi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, KDENR_WDG, &KDENR_WDGi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, KDENR_WHB, &KDENR_WHBi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, KDENR_WHT, &KDENR_WHTi, &counter, verifcounter);
	readkeyprm_darray_checked(infile, no_checking, KDENR_WHS, &KDENR_WHSi, &counter, verifcounter);

	bm->SP_prms[CEPguild_id][KDENR_id] = readValue(bm->ecotest, 1, infile, no_checking, "KDENR_CEP");
	bm->SP_prms[PWNguild_id][KDENR_id] = readValue(bm->ecotest, 1, infile, no_checking, "KDENR_PWN");
	
	printf("**");

/* Primary production dependent recruitment */
	bm->SP_prms[FPS_id][PP_id] = readValue(bm->ecotest, 1, infile, no_checking, "PP_FPS");  
	bm->SP_prms[FPL_id][PP_id] = readValue(bm->ecotest, 1, infile, no_checking, "PP_FPL");  
	bm->SP_prms[FPO_id][PP_id] = readValue(bm->ecotest, 1, infile, no_checking, "PP_FPO");  
	bm->SP_prms[FVS_id][PP_id] = readValue(bm->ecotest, 1, infile, no_checking, "PP_FVS");
	bm->SP_prms[FVD_id][PP_id] = readValue(bm->ecotest, 1, infile, no_checking, "PP_FVD");
	bm->SP_prms[FVV_id][PP_id] = readValue(bm->ecotest, 1, infile, no_checking, "PP_FVV");
	bm->SP_prms[FVT_id][PP_id] = readValue(bm->ecotest, 1, infile, no_checking, "PP_FVT");
	bm->SP_prms[FVO_id][PP_id] = readValue(bm->ecotest, 1, infile, no_checking, "PP_FVO");
	bm->SP_prms[FVB_id][PP_id] = readValue(bm->ecotest, 1, infile, no_checking, "PP_FVB");
	bm->SP_prms[FMM_id][PP_id] = readValue(bm->ecotest, 1, infile, no_checking, "PP_FMM");
	bm->SP_prms[FMN_id][PP_id] = readValue(bm->ecotest, 1, infile, no_checking, "PP_FMN");
	bm->SP_prms[FBP_id][PP_id] = readValue(bm->ecotest, 1, infile, no_checking, "PP_FBP");
	bm->SP_prms[FDS_id][PP_id] = readValue(bm->ecotest, 1, infile, no_checking, "PP_FDS");
	bm->SP_prms[FDD_id][PP_id] = readValue(bm->ecotest, 1, infile, no_checking, "PP_FDD");
	bm->SP_prms[FDB_id][PP_id] = readValue(bm->ecotest, 1, infile, no_checking, "PP_FDB");
	bm->SP_prms[FDC_id][PP_id] = readValue(bm->ecotest, 1, infile, no_checking, "PP_FDC");
	bm->SP_prms[FDO_id][PP_id] = readValue(bm->ecotest, 1, infile, no_checking, "PP_FDO");
	bm->SP_prms[FDE_id][PP_id] = readValue(bm->ecotest, 1, infile, no_checking, "PP_FDE");
	bm->SP_prms[FDF_id][PP_id] = readValue(bm->ecotest, 1, infile, no_checking, "PP_FDF");
	bm->SP_prms[FDP_id][PP_id] = readValue(bm->ecotest, 1, infile, no_checking, "PP_FDP");
	bm->SP_prms[FDM_id][PP_id] = readValue(bm->ecotest, 1, infile, no_checking, "PP_FDM");
	bm->SP_prms[SHD_id][PP_id] = readValue(bm->ecotest, 1, infile, no_checking, "PP_SHD");
	bm->SP_prms[SHC_id][PP_id] = readValue(bm->ecotest, 1, infile, no_checking, "PP_SHC");
	bm->SP_prms[SHP_id][PP_id] = readValue(bm->ecotest, 1, infile, no_checking, "PP_SHP");
	bm->SP_prms[SHB_id][PP_id] = readValue(bm->ecotest, 1, infile, no_checking, "PP_SHB");
	bm->SP_prms[SHR_id][PP_id] = readValue(bm->ecotest, 1, infile, no_checking, "PP_SHR");
	bm->SP_prms[SSK_id][PP_id] = readValue(bm->ecotest, 1, infile, no_checking, "PP_SSK");
	bm->SP_prms[SB_id][PP_id] = readValue(bm->ecotest, 1, infile, no_checking, "PP_SB");  
	bm->SP_prms[SP_id][PP_id] = readValue(bm->ecotest, 1, infile, no_checking, "PP_SP");  
	bm->SP_prms[REP_id][PP_id] = readValue(bm->ecotest, 1, infile, no_checking, "PP_REP");
	bm->SP_prms[PIN_id][PP_id] = readValue(bm->ecotest, 1, infile, no_checking, "PP_PIN");
	bm->SP_prms[WDG_id][PP_id] = readValue(bm->ecotest, 1, infile, no_checking, "PP_WDG");
	bm->SP_prms[WHB_id][PP_id] = readValue(bm->ecotest, 1, infile, no_checking, "PP_WHB");
	bm->SP_prms[WHT_id][PP_id] = readValue(bm->ecotest, 1, infile, no_checking, "PP_WHT");
	bm->SP_prms[WHS_id][PP_id] = readValue(bm->ecotest, 1, infile, no_checking, "PP_WHS");
	
	bm->SP_prms[CEPguild_id][PP_id] = readValue(bm->ecotest, 1, infile, no_checking, "PP_CEP");
	bm->SP_prms[PWNguild_id][PP_id] = readValue(bm->ecotest, 1, infile, no_checking, "PP_PWN");

	ref_chl = readValue(bm->ecotest, 1, infile, no_checking, "ref_chl");
	
/* Ricker recruitment */
	bm->SP_prms[FPL_id][Ralpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "Ralpha_FPL");
	bm->SP_prms[FPS_id][Ralpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "Ralpha_FPS");
	bm->SP_prms[FPO_id][Ralpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "Ralpha_FPO");
	bm->SP_prms[FVD_id][Ralpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "Ralpha_FVD");
	bm->SP_prms[FVV_id][Ralpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "Ralpha_FVV");
	bm->SP_prms[FVS_id][Ralpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "Ralpha_FVS");
	bm->SP_prms[FVT_id][Ralpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "Ralpha_FVT");
	bm->SP_prms[FVO_id][Ralpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "Ralpha_FVO");
	bm->SP_prms[FVB_id][Ralpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "Ralpha_FVB");
	bm->SP_prms[FMM_id][Ralpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "Ralpha_FMM");
	bm->SP_prms[FMN_id][Ralpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "Ralpha_FMN");
	bm->SP_prms[FBP_id][Ralpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "Ralpha_FBP");
	bm->SP_prms[FDD_id][Ralpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "Ralpha_FDD");
	bm->SP_prms[FDS_id][Ralpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "Ralpha_FDS");
	bm->SP_prms[FDB_id][Ralpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "Ralpha_FDB");
	bm->SP_prms[FDC_id][Ralpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "Ralpha_FDC");
	bm->SP_prms[FDO_id][Ralpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "Ralpha_FDO");
	bm->SP_prms[FDE_id][Ralpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "Ralpha_FDE");
	bm->SP_prms[FDF_id][Ralpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "Ralpha_FDF");
	bm->SP_prms[FDP_id][Ralpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "Ralpha_FDP");
	bm->SP_prms[FDM_id][Ralpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "Ralpha_FDM");
	bm->SP_prms[SHD_id][Ralpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "Ralpha_SHD");
	bm->SP_prms[SHC_id][Ralpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "Ralpha_SHC");
	bm->SP_prms[SHP_id][Ralpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "Ralpha_SHP");
	bm->SP_prms[SHB_id][Ralpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "Ralpha_SHB");
	bm->SP_prms[SHR_id][Ralpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "Ralpha_SHR");
	bm->SP_prms[SSK_id][Ralpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "Ralpha_SSK");
	bm->SP_prms[SB_id][Ralpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "Ralpha_SB");
	bm->SP_prms[SP_id][Ralpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "Ralpha_SP");
	bm->SP_prms[REP_id][Ralpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "Ralpha_REP");
	bm->SP_prms[PIN_id][Ralpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "Ralpha_PIN");
	bm->SP_prms[WDG_id][Ralpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "Ralpha_WDG");
	bm->SP_prms[WHB_id][Ralpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "Ralpha_WHB");
	bm->SP_prms[WHT_id][Ralpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "Ralpha_WHT");
	bm->SP_prms[WHS_id][Ralpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "Ralpha_WHS");

	bm->SP_prms[CEPguild_id][Ralpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "Ralpha_CEP");
	bm->SP_prms[PWNguild_id][Ralpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "Ralpha_PWN");
	
	bm->SP_prms[FPL_id][Rbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "Rbeta_FPL");
	bm->SP_prms[FPS_id][Rbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "Rbeta_FPS");
	bm->SP_prms[FPO_id][Rbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "Rbeta_FPO");
	bm->SP_prms[FVD_id][Rbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "Rbeta_FVD");
	bm->SP_prms[FVV_id][Rbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "Rbeta_FVV");
	bm->SP_prms[FVS_id][Rbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "Rbeta_FVS");
	bm->SP_prms[FVT_id][Rbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "Rbeta_FVT");
	bm->SP_prms[FVO_id][Rbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "Rbeta_FVO");
	bm->SP_prms[FVB_id][Rbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "Rbeta_FVB");
	bm->SP_prms[FMM_id][Rbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "Rbeta_FMM");
	bm->SP_prms[FMN_id][Rbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "Rbeta_FMN");
	bm->SP_prms[FBP_id][Rbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "Rbeta_FBP");
	bm->SP_prms[FDD_id][Rbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "Rbeta_FDD");
	bm->SP_prms[FDS_id][Rbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "Rbeta_FDS");
	bm->SP_prms[FDB_id][Rbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "Rbeta_FDB");
	bm->SP_prms[FDC_id][Rbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "Rbeta_FDC");
	bm->SP_prms[FDO_id][Rbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "Rbeta_FDO");
	bm->SP_prms[FDE_id][Rbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "Rbeta_FDE");
	bm->SP_prms[FDF_id][Rbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "Rbeta_FDF");
	bm->SP_prms[FDP_id][Rbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "Rbeta_FDP");
	bm->SP_prms[FDM_id][Rbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "Rbeta_FDM");
	bm->SP_prms[SHD_id][Rbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "Rbeta_SHD");
	bm->SP_prms[SHC_id][Rbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "Rbeta_SHC");
	bm->SP_prms[SHP_id][Rbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "Rbeta_SHP");
	bm->SP_prms[SHB_id][Rbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "Rbeta_SHB");
	bm->SP_prms[SHR_id][Rbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "Rbeta_SHR");
	bm->SP_prms[SSK_id][Rbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "Rbeta_SSK");
	bm->SP_prms[SB_id][Rbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "Rbeta_SB");
	bm->SP_prms[SP_id][Rbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "Rbeta_SP");
	bm->SP_prms[REP_id][Rbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "Rbeta_REP");
	bm->SP_prms[PIN_id][Rbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "Rbeta_PIN");
	bm->SP_prms[WDG_id][Rbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "Rbeta_WDG");
	bm->SP_prms[WHB_id][Rbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "Rbeta_WHB");
	bm->SP_prms[WHT_id][Rbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "Rbeta_WHT");
	bm->SP_prms[WHS_id][Rbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "Rbeta_WHS");

	bm->SP_prms[CEPguild_id][Rbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "Rbeta_CEP");
	bm->SP_prms[PWNguild_id][Rbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "Rbeta_PWN");

/* Beverton-Holt recruitment */
	bm->SP_prms[FPL_id][BHalpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHalpha_FPL");
	bm->SP_prms[FPS_id][BHalpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHalpha_FPS");
	bm->SP_prms[FPO_id][BHalpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHalpha_FPO");
	bm->SP_prms[FVD_id][BHalpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHalpha_FVD");
	bm->SP_prms[FVV_id][BHalpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHalpha_FVV");
	bm->SP_prms[FVS_id][BHalpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHalpha_FVS");
	bm->SP_prms[FVT_id][BHalpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHalpha_FVT");
	bm->SP_prms[FVO_id][BHalpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHalpha_FVO");
	bm->SP_prms[FVB_id][BHalpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHalpha_FVB");
	bm->SP_prms[FMM_id][BHalpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHalpha_FMM");
	bm->SP_prms[FMN_id][BHalpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHalpha_FMN");
	bm->SP_prms[FBP_id][BHalpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHalpha_FBP");
	bm->SP_prms[FDD_id][BHalpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHalpha_FDD");
	bm->SP_prms[FDS_id][BHalpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHalpha_FDS");
	bm->SP_prms[FDB_id][BHalpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHalpha_FDB");
	bm->SP_prms[FDC_id][BHalpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHalpha_FDC");
	bm->SP_prms[FDO_id][BHalpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHalpha_FDO");
	bm->SP_prms[FDE_id][BHalpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHalpha_FDE");
	bm->SP_prms[FDF_id][BHalpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHalpha_FDF");
	bm->SP_prms[FDP_id][BHalpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHalpha_FDP");
	bm->SP_prms[FDM_id][BHalpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHalpha_FDM");
	bm->SP_prms[SHD_id][BHalpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHalpha_SHD");
	bm->SP_prms[SHC_id][BHalpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHalpha_SHC");
	bm->SP_prms[SHP_id][BHalpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHalpha_SHP");
	bm->SP_prms[SHB_id][BHalpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHalpha_SHB");
	bm->SP_prms[SHR_id][BHalpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHalpha_SHR");
	bm->SP_prms[SSK_id][BHalpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHalpha_SSK");
	bm->SP_prms[SB_id][BHalpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHalpha_SB");
	bm->SP_prms[SP_id][BHalpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHalpha_SP");
	bm->SP_prms[REP_id][BHalpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHalpha_REP");
	bm->SP_prms[PIN_id][BHalpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHalpha_PIN");
	bm->SP_prms[WDG_id][BHalpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHalpha_WDG");
	bm->SP_prms[WHB_id][BHalpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHalpha_WHB");
	bm->SP_prms[WHT_id][BHalpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHalpha_WHT");
	bm->SP_prms[WHS_id][BHalpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHalpha_WHS");

	bm->SP_prms[CEPguild_id][BHalpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHalpha_CEP");
	bm->SP_prms[PWNguild_id][BHalpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHalpha_PWN");
	
	bm->SP_prms[FPL_id][BHbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHbeta_FPL");
	bm->SP_prms[FPS_id][BHbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHbeta_FPS");
	bm->SP_prms[FPO_id][BHbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHbeta_FPO");
	bm->SP_prms[FVD_id][BHbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHbeta_FVD");
	bm->SP_prms[FVV_id][BHbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHbeta_FVV");
	bm->SP_prms[FVS_id][BHbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHbeta_FVS");
	bm->SP_prms[FVT_id][BHbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHbeta_FVT");
	bm->SP_prms[FVO_id][BHbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHbeta_FVO");
	bm->SP_prms[FVB_id][BHbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHbeta_FVB");
	bm->SP_prms[FMM_id][BHbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHbeta_FMM");
	bm->SP_prms[FMN_id][BHbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHbeta_FMN");
	bm->SP_prms[FBP_id][BHbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHbeta_FBP");
	bm->SP_prms[FDD_id][BHbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHbeta_FDD");
	bm->SP_prms[FDS_id][BHbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHbeta_FDS");
	bm->SP_prms[FDB_id][BHbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHbeta_FDB");
	bm->SP_prms[FDC_id][BHbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHbeta_FDC");
	bm->SP_prms[FDO_id][BHbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHbeta_FDO");
	bm->SP_prms[FDE_id][BHbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHbeta_FDE");
	bm->SP_prms[FDF_id][BHbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHbeta_FDF");
	bm->SP_prms[FDP_id][BHbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHbeta_FDP");
	bm->SP_prms[FDM_id][BHbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHbeta_FDM");
	bm->SP_prms[SHD_id][BHbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHbeta_SHD");
	bm->SP_prms[SHC_id][BHbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHbeta_SHC");
	bm->SP_prms[SHP_id][BHbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHbeta_SHP");
	bm->SP_prms[SHB_id][BHbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHbeta_SHB");
	bm->SP_prms[SHR_id][BHbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHbeta_SHR");
	bm->SP_prms[SSK_id][BHbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHbeta_SSK");
	bm->SP_prms[SB_id][BHbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHbeta_SB");
	bm->SP_prms[SP_id][BHbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHbeta_SP");
	bm->SP_prms[REP_id][BHbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHbeta_REP");
	bm->SP_prms[PIN_id][BHbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHbeta_PIN");
	bm->SP_prms[WDG_id][BHbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHbeta_WDG");
	bm->SP_prms[WHB_id][BHbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHbeta_WHB");
	bm->SP_prms[WHT_id][BHbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHbeta_WHT");
	bm->SP_prms[WHS_id][BHbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHbeta_WHS");
	
	bm->SP_prms[CEPguild_id][BHbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHbeta_CEP");
	bm->SP_prms[PWNguild_id][BHbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHbeta_PWN");

	bm->SP_prms[FPS_id][recover_mult_id] = readValue(bm->ecotest, 1, infile, no_checking, "recover_mult_FPS");  
	bm->SP_prms[FPL_id][recover_mult_id] = readValue(bm->ecotest, 1, infile, no_checking, "recover_mult_FPL");  
	bm->SP_prms[FPO_id][recover_mult_id] = readValue(bm->ecotest, 1, infile, no_checking, "recover_mult_FPO");  
	bm->SP_prms[FVS_id][recover_mult_id] = readValue(bm->ecotest, 1, infile, no_checking, "recover_mult_FVS");
	bm->SP_prms[FVD_id][recover_mult_id] = readValue(bm->ecotest, 1, infile, no_checking, "recover_mult_FVD");
	bm->SP_prms[FVV_id][recover_mult_id] = readValue(bm->ecotest, 1, infile, no_checking, "recover_mult_FVV");
	bm->SP_prms[FVT_id][recover_mult_id] = readValue(bm->ecotest, 1, infile, no_checking, "recover_mult_FVT");
	bm->SP_prms[FVO_id][recover_mult_id] = readValue(bm->ecotest, 1, infile, no_checking, "recover_mult_FVO");
	bm->SP_prms[FVB_id][recover_mult_id] = readValue(bm->ecotest, 1, infile, no_checking, "recover_mult_FVB");
	bm->SP_prms[FMM_id][recover_mult_id] = readValue(bm->ecotest, 1, infile, no_checking, "recover_mult_FMM");
	bm->SP_prms[FMN_id][recover_mult_id] = readValue(bm->ecotest, 1, infile, no_checking, "recover_mult_FMN");
	bm->SP_prms[FBP_id][recover_mult_id] = readValue(bm->ecotest, 1, infile, no_checking, "recover_mult_FBP");
	bm->SP_prms[FDS_id][recover_mult_id] = readValue(bm->ecotest, 1, infile, no_checking, "recover_mult_FDS");
	bm->SP_prms[FDD_id][recover_mult_id] = readValue(bm->ecotest, 1, infile, no_checking, "recover_mult_FDD");
	bm->SP_prms[FDB_id][recover_mult_id] = readValue(bm->ecotest, 1, infile, no_checking, "recover_mult_FDB");
	bm->SP_prms[FDC_id][recover_mult_id] = readValue(bm->ecotest, 1, infile, no_checking, "recover_mult_FDC");
	bm->SP_prms[FDO_id][recover_mult_id] = readValue(bm->ecotest, 1, infile, no_checking, "recover_mult_FDO");
	bm->SP_prms[FDE_id][recover_mult_id] = readValue(bm->ecotest, 1, infile, no_checking, "recover_mult_FDE");
	bm->SP_prms[FDF_id][recover_mult_id] = readValue(bm->ecotest, 1, infile, no_checking, "recover_mult_FDF");
	bm->SP_prms[FDP_id][recover_mult_id] = readValue(bm->ecotest, 1, infile, no_checking, "recover_mult_FDP");
	bm->SP_prms[FDM_id][recover_mult_id] = readValue(bm->ecotest, 1, infile, no_checking, "recover_mult_FDM");
	bm->SP_prms[SHD_id][recover_mult_id] = readValue(bm->ecotest, 1, infile, no_checking, "recover_mult_SHD");
	bm->SP_prms[SHC_id][recover_mult_id] = readValue(bm->ecotest, 1, infile, no_checking, "recover_mult_SHC");
	bm->SP_prms[SHP_id][recover_mult_id] = readValue(bm->ecotest, 1, infile, no_checking, "recover_mult_SHP");
	bm->SP_prms[SHB_id][recover_mult_id] = readValue(bm->ecotest, 1, infile, no_checking, "recover_mult_SHB");
	bm->SP_prms[SHR_id][recover_mult_id] = readValue(bm->ecotest, 1, infile, no_checking, "recover_mult_SHR");
	bm->SP_prms[SSK_id][recover_mult_id] = readValue(bm->ecotest, 1, infile, no_checking, "recover_mult_SSK");
	bm->SP_prms[SB_id][recover_mult_id] = readValue(bm->ecotest, 1, infile, no_checking, "recover_mult_SB");  
	bm->SP_prms[SP_id][recover_mult_id] = readValue(bm->ecotest, 1, infile, no_checking, "recover_mult_SP");  
	bm->SP_prms[REP_id][recover_mult_id] = readValue(bm->ecotest, 1, infile, no_checking, "recover_mult_REP");
	bm->SP_prms[PIN_id][recover_mult_id] = readValue(bm->ecotest, 1, infile, no_checking, "recover_mult_PIN");
	bm->SP_prms[WDG_id][recover_mult_id] = readValue(bm->ecotest, 1, infile, no_checking, "recover_mult_WDG");
	bm->SP_prms[WHB_id][recover_mult_id] = readValue(bm->ecotest, 1, infile, no_checking, "recover_mult_WHB");
	bm->SP_prms[WHT_id][recover_mult_id] = readValue(bm->ecotest, 1, infile, no_checking, "recover_mult_WHT");
	bm->SP_prms[WHS_id][recover_mult_id] = readValue(bm->ecotest, 1, infile, no_checking, "recover_mult_WHS");
	
	recover_trigger = readValue(bm->ecotest, 1, infile, no_checking, "recover_trigger");
	recover_span = readValue(bm->ecotest, 1, infile, no_checking, "recover_span");
	recover_subseq = readValue(bm->ecotest, 1, infile, no_checking, "recover_subseq");

	printf("**");

/* Prescribed recovery start time */
	bm->SP_prms[FPS_id][recover_start_id] = readValue(bm->ecotest, 1, infile, integer_check, "recover_start_FPS");  
	bm->SP_prms[FPL_id][recover_start_id] = readValue(bm->ecotest, 1, infile, integer_check, "recover_start_FPL");  
	bm->SP_prms[FPO_id][recover_start_id] = readValue(bm->ecotest, 1, infile, integer_check, "recover_start_FPO");  
	bm->SP_prms[FVS_id][recover_start_id] = readValue(bm->ecotest, 1, infile, integer_check, "recover_start_FVS");
	bm->SP_prms[FVD_id][recover_start_id] = readValue(bm->ecotest, 1, infile, integer_check, "recover_start_FVD");
	bm->SP_prms[FVV_id][recover_start_id] = readValue(bm->ecotest, 1, infile, integer_check, "recover_start_FVV");
	bm->SP_prms[FVT_id][recover_start_id] = readValue(bm->ecotest, 1, infile, integer_check, "recover_start_FVT");
	bm->SP_prms[FVB_id][recover_start_id] = readValue(bm->ecotest, 1, infile, integer_check, "recover_start_FVB");
	bm->SP_prms[FMM_id][recover_start_id] = readValue(bm->ecotest, 1, infile, integer_check, "recover_start_FMM");
	bm->SP_prms[FMN_id][recover_start_id] = readValue(bm->ecotest, 1, infile, integer_check, "recover_start_FMN");
	bm->SP_prms[FBP_id][recover_start_id] = readValue(bm->ecotest, 1, infile, integer_check, "recover_start_FBP");
	bm->SP_prms[FDS_id][recover_start_id] = readValue(bm->ecotest, 1, infile, integer_check, "recover_start_FDS");
	bm->SP_prms[FDD_id][recover_start_id] = readValue(bm->ecotest, 1, infile, integer_check, "recover_start_FDD");
	bm->SP_prms[FDB_id][recover_start_id] = readValue(bm->ecotest, 1, infile, integer_check, "recover_start_FDB");
	bm->SP_prms[FDC_id][recover_start_id] = readValue(bm->ecotest, 1, infile, integer_check, "recover_start_FDC");
	bm->SP_prms[FDO_id][recover_start_id] = readValue(bm->ecotest, 1, infile, integer_check, "recover_start_FDO");
	bm->SP_prms[FDE_id][recover_start_id] = readValue(bm->ecotest, 1, infile, integer_check, "recover_start_FDE");
	bm->SP_prms[FDF_id][recover_start_id] = readValue(bm->ecotest, 1, infile, integer_check, "recover_start_FDF");
	bm->SP_prms[FDP_id][recover_start_id] = readValue(bm->ecotest, 1, infile, integer_check, "recover_start_FDP");
	bm->SP_prms[FDM_id][recover_start_id] = readValue(bm->ecotest, 1, infile, integer_check, "recover_start_FDM");
	bm->SP_prms[SHD_id][recover_start_id] = readValue(bm->ecotest, 1, infile, integer_check, "recover_start_SHD");
	bm->SP_prms[SHC_id][recover_start_id] = readValue(bm->ecotest, 1, infile, integer_check, "recover_start_SHC");
	bm->SP_prms[SHP_id][recover_start_id] = readValue(bm->ecotest, 1, infile, integer_check, "recover_start_SHP");
	bm->SP_prms[SHB_id][recover_start_id] = readValue(bm->ecotest, 1, infile, integer_check, "recover_start_SHB");
	bm->SP_prms[SHR_id][recover_start_id] = readValue(bm->ecotest, 1, infile, integer_check, "recover_start_SHR");
	bm->SP_prms[SSK_id][recover_start_id] = readValue(bm->ecotest, 1, infile, integer_check, "recover_start_SSK");
	bm->SP_prms[SB_id][recover_start_id] = readValue(bm->ecotest, 1, infile, integer_check, "recover_start_SB");
	bm->SP_prms[SP_id][recover_start_id] = readValue(bm->ecotest, 1, infile, integer_check, "recover_start_SP");
	bm->SP_prms[REP_id][recover_start_id] = readValue(bm->ecotest, 1, infile, integer_check, "recover_start_REP");
	bm->SP_prms[PIN_id][recover_start_id] = readValue(bm->ecotest, 1, infile, integer_check, "recover_start_PIN");
	bm->SP_prms[WDG_id][recover_start_id] = readValue(bm->ecotest, 1, infile, integer_check, "recover_start_WDG");
	bm->SP_prms[WHB_id][recover_start_id] = readValue(bm->ecotest, 1, infile, integer_check, "recover_start_WHB");
	bm->SP_prms[WHT_id][recover_start_id] = readValue(bm->ecotest, 1, infile, integer_check, "recover_start_WHT");
	bm->SP_prms[WHS_id][recover_start_id] = readValue(bm->ecotest, 1, infile, integer_check, "recover_start_WHS");
	
/* Log-normal random recruitment */
	lognorm_mu = readValue(bm->ecotest, 1, infile, no_checking, "lognorm_mu");
	lognorm_sigma = readValue(bm->ecotest, 1, infile, no_checking, "lognorm_sigma");
	bm->SP_prms[FPL_id][log_mult_id] = readValue(bm->ecotest, 1, infile, no_checking, "FPL_log_mult");
	bm->SP_prms[FPO_id][log_mult_id] = readValue(bm->ecotest, 1, infile, no_checking, "FPO_log_mult");
	bm->SP_prms[FPS_id][log_mult_id] = readValue(bm->ecotest, 1, infile, no_checking, "FPS_log_mult");
	bm->SP_prms[FVD_id][log_mult_id] = readValue(bm->ecotest, 1, infile, no_checking, "FVD_log_mult");
	bm->SP_prms[FVV_id][log_mult_id] = readValue(bm->ecotest, 1, infile, no_checking, "FVV_log_mult");
	bm->SP_prms[FVS_id][log_mult_id] = readValue(bm->ecotest, 1, infile, no_checking, "FVS_log_mult");
	bm->SP_prms[FVT_id][log_mult_id] = readValue(bm->ecotest, 1, infile, no_checking, "FVT_log_mult");
	bm->SP_prms[FVO_id][log_mult_id] = readValue(bm->ecotest, 1, infile, no_checking, "FVO_log_mult");
	bm->SP_prms[FVB_id][log_mult_id] = readValue(bm->ecotest, 1, infile, no_checking, "FVB_log_mult");
	bm->SP_prms[FMM_id][log_mult_id] = readValue(bm->ecotest, 1, infile, no_checking, "FMM_log_mult");
	bm->SP_prms[FMN_id][log_mult_id] = readValue(bm->ecotest, 1, infile, no_checking, "FMN_log_mult");
	bm->SP_prms[FBP_id][log_mult_id] = readValue(bm->ecotest, 1, infile, no_checking, "FBP_log_mult");
	bm->SP_prms[FDD_id][log_mult_id] = readValue(bm->ecotest, 1, infile, no_checking, "FDD_log_mult");
	bm->SP_prms[FDS_id][log_mult_id] = readValue(bm->ecotest, 1, infile, no_checking, "FDS_log_mult");
	bm->SP_prms[FDB_id][log_mult_id] = readValue(bm->ecotest, 1, infile, no_checking, "FDB_log_mult");
	bm->SP_prms[FDC_id][log_mult_id] = readValue(bm->ecotest, 1, infile, no_checking, "FDC_log_mult");
	bm->SP_prms[FDO_id][log_mult_id] = readValue(bm->ecotest, 1, infile, no_checking, "FDO_log_mult");
	bm->SP_prms[FDE_id][log_mult_id] = readValue(bm->ecotest, 1, infile, no_checking, "FDE_log_mult");
	bm->SP_prms[FDF_id][log_mult_id] = readValue(bm->ecotest, 1, infile, no_checking, "FDF_log_mult");
	bm->SP_prms[FDP_id][log_mult_id] = readValue(bm->ecotest, 1, infile, no_checking, "FDP_log_mult");
	bm->SP_prms[FDM_id][log_mult_id] = readValue(bm->ecotest, 1, infile, no_checking, "FDM_log_mult");
	bm->SP_prms[SHD_id][log_mult_id] = readValue(bm->ecotest, 1, infile, no_checking, "SHD_log_mult");
	bm->SP_prms[SHC_id][log_mult_id] = readValue(bm->ecotest, 1, infile, no_checking, "SHC_log_mult");
	bm->SP_prms[SHP_id][log_mult_id] = readValue(bm->ecotest, 1, infile, no_checking, "SHP_log_mult");
	bm->SP_prms[SHB_id][log_mult_id] = readValue(bm->ecotest, 1, infile, no_checking, "SHB_log_mult");
	bm->SP_prms[SHR_id][log_mult_id] = readValue(bm->ecotest, 1, infile, no_checking, "SHR_log_mult");
	bm->SP_prms[SSK_id][log_mult_id] = readValue(bm->ecotest, 1, infile, no_checking, "SSK_log_mult");
	bm->SP_prms[SB_id][log_mult_id] = readValue(bm->ecotest, 1, infile, no_checking, "SB_log_mult");
	bm->SP_prms[SP_id][log_mult_id] = readValue(bm->ecotest, 1, infile, no_checking, "SP_log_mult");
	bm->SP_prms[REP_id][log_mult_id] = readValue(bm->ecotest, 1, infile, no_checking, "REP_log_mult");
	bm->SP_prms[PIN_id][log_mult_id] = readValue(bm->ecotest, 1, infile, no_checking, "PIN_log_mult");
	bm->SP_prms[WDG_id][log_mult_id] = readValue(bm->ecotest, 1, infile, no_checking, "WDG_log_mult");
	bm->SP_prms[WHB_id][log_mult_id] = readValue(bm->ecotest, 1, infile, no_checking, "WHB_log_mult");
	bm->SP_prms[WHT_id][log_mult_id] = readValue(bm->ecotest, 1, infile, no_checking, "WHT_log_mult");
	bm->SP_prms[WHS_id][log_mult_id] = readValue(bm->ecotest, 1, infile, no_checking, "WHS_log_mult");

	bm->SP_prms[CEPguild_id][log_mult_id] = readValue(bm->ecotest, 1, infile, no_checking, "CEP_log_mult");
	bm->SP_prms[PWNguild_id][log_mult_id] = readValue(bm->ecotest, 1, infile, no_checking, "PWN_log_mult");
	
/* Size of recruits */
	bm->SP_prms[FPS_id][KWSR_id] = readValue(bm->ecotest, 1, infile, no_checking, "KWSR_FPS");  
	bm->SP_prms[FPL_id][KWSR_id] = readValue(bm->ecotest, 1, infile, no_checking, "KWSR_FPL");  
	bm->SP_prms[FPO_id][KWSR_id] = readValue(bm->ecotest, 1, infile, no_checking, "KWSR_FPO");  
	bm->SP_prms[FVS_id][KWSR_id] = readValue(bm->ecotest, 1, infile, no_checking, "KWSR_FVS");
	bm->SP_prms[FVD_id][KWSR_id] = readValue(bm->ecotest, 1, infile, no_checking, "KWSR_FVD");
	bm->SP_prms[FVV_id][KWSR_id] = readValue(bm->ecotest, 1, infile, no_checking, "KWSR_FVV");
	bm->SP_prms[FVT_id][KWSR_id] = readValue(bm->ecotest, 1, infile, no_checking, "KWSR_FVT");
	bm->SP_prms[FVO_id][KWSR_id] = readValue(bm->ecotest, 1, infile, no_checking, "KWSR_FVO");
	bm->SP_prms[FVB_id][KWSR_id] = readValue(bm->ecotest, 1, infile, no_checking, "KWSR_FVB");
	bm->SP_prms[FMM_id][KWSR_id] = readValue(bm->ecotest, 1, infile, no_checking, "KWSR_FMM");
	bm->SP_prms[FMN_id][KWSR_id] = readValue(bm->ecotest, 1, infile, no_checking, "KWSR_FMN");
	bm->SP_prms[FBP_id][KWSR_id] = readValue(bm->ecotest, 1, infile, no_checking, "KWSR_FBP");
	bm->SP_prms[FDS_id][KWSR_id] = readValue(bm->ecotest, 1, infile, no_checking, "KWSR_FDS");
	bm->SP_prms[FDD_id][KWSR_id] = readValue(bm->ecotest, 1, infile, no_checking, "KWSR_FDD");
	bm->SP_prms[FDB_id][KWSR_id] = readValue(bm->ecotest, 1, infile, no_checking, "KWSR_FDB");
	bm->SP_prms[FDC_id][KWSR_id] = readValue(bm->ecotest, 1, infile, no_checking, "KWSR_FDC");
	bm->SP_prms[FDO_id][KWSR_id] = readValue(bm->ecotest, 1, infile, no_checking, "KWSR_FDO");
	bm->SP_prms[FDE_id][KWSR_id] = readValue(bm->ecotest, 1, infile, no_checking, "KWSR_FDE");
	bm->SP_prms[FDF_id][KWSR_id] = readValue(bm->ecotest, 1, infile, no_checking, "KWSR_FDF");
	bm->SP_prms[FDP_id][KWSR_id] = readValue(bm->ecotest, 1, infile, no_checking, "KWSR_FDP");
	bm->SP_prms[FDM_id][KWSR_id] = readValue(bm->ecotest, 1, infile, no_checking, "KWSR_FDM");
	bm->SP_prms[SHD_id][KWSR_id] = readValue(bm->ecotest, 1, infile, no_checking, "KWSR_SHD");
	bm->SP_prms[SHC_id][KWSR_id] = readValue(bm->ecotest, 1, infile, no_checking, "KWSR_SHC");
	bm->SP_prms[SHP_id][KWSR_id] = readValue(bm->ecotest, 1, infile, no_checking, "KWSR_SHP");
	bm->SP_prms[SHB_id][KWSR_id] = readValue(bm->ecotest, 1, infile, no_checking, "KWSR_SHB");
	bm->SP_prms[SHR_id][KWSR_id] = readValue(bm->ecotest, 1, infile, no_checking, "KWSR_SHR");
	bm->SP_prms[SSK_id][KWSR_id] = readValue(bm->ecotest, 1, infile, no_checking, "KWSR_SSK");
	bm->SP_prms[SB_id][KWSR_id] = readValue(bm->ecotest, 1, infile, no_checking, "KWSR_SB");  
	bm->SP_prms[SP_id][KWSR_id] = readValue(bm->ecotest, 1, infile, no_checking, "KWSR_SP");  
	bm->SP_prms[REP_id][KWSR_id] = readValue(bm->ecotest, 1, infile, no_checking, "KWSR_REP"); 
	bm->SP_prms[PIN_id][KWSR_id] = readValue(bm->ecotest, 1, infile, no_checking, "KWSR_PIN"); 
	bm->SP_prms[WDG_id][KWSR_id] = readValue(bm->ecotest, 1, infile, no_checking, "KWSR_WDG");
	bm->SP_prms[WHB_id][KWSR_id] = readValue(bm->ecotest, 1, infile, no_checking, "KWSR_WHB");
	bm->SP_prms[WHT_id][KWSR_id] = readValue(bm->ecotest, 1, infile, no_checking, "KWSR_WHT");
	bm->SP_prms[WHS_id][KWSR_id] = readValue(bm->ecotest, 1, infile, no_checking, "KWSR_WHS");
	
	bm->SP_prms[FPS_id][KWRR_id] = readValue(bm->ecotest, 1, infile, no_checking, "KWRR_FPS");  
	bm->SP_prms[FPL_id][KWRR_id] = readValue(bm->ecotest, 1, infile, no_checking, "KWRR_FPL");  
	bm->SP_prms[FPO_id][KWRR_id] = readValue(bm->ecotest, 1, infile, no_checking, "KWRR_FPO");  
	bm->SP_prms[FVS_id][KWRR_id] = readValue(bm->ecotest, 1, infile, no_checking, "KWRR_FVS");
	bm->SP_prms[FVD_id][KWRR_id] = readValue(bm->ecotest, 1, infile, no_checking, "KWRR_FVD");
	bm->SP_prms[FVV_id][KWRR_id] = readValue(bm->ecotest, 1, infile, no_checking, "KWRR_FVV");
	bm->SP_prms[FVT_id][KWRR_id] = readValue(bm->ecotest, 1, infile, no_checking, "KWRR_FVT");
	bm->SP_prms[FVO_id][KWRR_id] = readValue(bm->ecotest, 1, infile, no_checking, "KWRR_FVO");
	bm->SP_prms[FVB_id][KWRR_id] = readValue(bm->ecotest, 1, infile, no_checking, "KWRR_FVB");
	bm->SP_prms[FMM_id][KWRR_id] = readValue(bm->ecotest, 1, infile, no_checking, "KWRR_FMM");
	bm->SP_prms[FMN_id][KWRR_id] = readValue(bm->ecotest, 1, infile, no_checking, "KWRR_FMN");
	bm->SP_prms[FBP_id][KWRR_id] = readValue(bm->ecotest, 1, infile, no_checking, "KWRR_FBP");
	bm->SP_prms[FDS_id][KWRR_id] = readValue(bm->ecotest, 1, infile, no_checking, "KWRR_FDS");
	bm->SP_prms[FDD_id][KWRR_id] = readValue(bm->ecotest, 1, infile, no_checking, "KWRR_FDD");
	bm->SP_prms[FDB_id][KWRR_id] = readValue(bm->ecotest, 1, infile, no_checking, "KWRR_FDB");
	bm->SP_prms[FDC_id][KWRR_id] = readValue(bm->ecotest, 1, infile, no_checking, "KWRR_FDC");
	bm->SP_prms[FDO_id][KWRR_id] = readValue(bm->ecotest, 1, infile, no_checking, "KWRR_FDO");
	bm->SP_prms[FDE_id][KWRR_id] = readValue(bm->ecotest, 1, infile, no_checking, "KWRR_FDE");
	bm->SP_prms[FDF_id][KWRR_id] = readValue(bm->ecotest, 1, infile, no_checking, "KWRR_FDF");
	bm->SP_prms[FDP_id][KWRR_id] = readValue(bm->ecotest, 1, infile, no_checking, "KWRR_FDP");
	bm->SP_prms[FDM_id][KWRR_id] = readValue(bm->ecotest, 1, infile, no_checking, "KWRR_FDM");
	bm->SP_prms[SHD_id][KWRR_id] = readValue(bm->ecotest, 1, infile, no_checking, "KWRR_SHD");
	bm->SP_prms[SHC_id][KWRR_id] = readValue(bm->ecotest, 1, infile, no_checking, "KWRR_SHC");
	bm->SP_prms[SHP_id][KWRR_id] = readValue(bm->ecotest, 1, infile, no_checking, "KWRR_SHP");
	bm->SP_prms[SHB_id][KWRR_id] = readValue(bm->ecotest, 1, infile, no_checking, "KWRR_SHB");
	bm->SP_prms[SHR_id][KWRR_id] = readValue(bm->ecotest, 1, infile, no_checking, "KWRR_SHR");
	bm->SP_prms[SSK_id][KWRR_id] = readValue(bm->ecotest, 1, infile, no_checking, "KWRR_SSK");
	bm->SP_prms[SB_id][KWRR_id] = readValue(bm->ecotest, 1, infile, no_checking, "KWRR_SB");
	bm->SP_prms[SP_id][KWRR_id] = readValue(bm->ecotest, 1, infile, no_checking, "KWRR_SP");
	bm->SP_prms[REP_id][KWRR_id] = readValue(bm->ecotest, 1, infile, no_checking, "KWRR_REP");
	bm->SP_prms[PIN_id][KWRR_id] = readValue(bm->ecotest, 1, infile, no_checking, "KWRR_PIN");
	bm->SP_prms[WDG_id][KWRR_id] = readValue(bm->ecotest, 1, infile, no_checking, "KWRR_WDG");
	bm->SP_prms[WHB_id][KWRR_id] = readValue(bm->ecotest, 1, infile, no_checking, "KWRR_WHB");
	bm->SP_prms[WHT_id][KWRR_id] = readValue(bm->ecotest, 1, infile, no_checking, "KWRR_WHT");
	bm->SP_prms[WHS_id][KWRR_id] = readValue(bm->ecotest, 1, infile, no_checking, "KWRR_WHS");

/* Spawning temperature dependence */
	bm->SP_prms[FPS_id][min_spawn_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FPS_min_spawn_temp");
	bm->SP_prms[FPL_id][min_spawn_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FPL_min_spawn_temp");
	bm->SP_prms[FPO_id][min_spawn_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FPO_min_spawn_temp");
	bm->SP_prms[FVS_id][min_spawn_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FVS_min_spawn_temp");
	bm->SP_prms[FVD_id][min_spawn_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FVD_min_spawn_temp");
	bm->SP_prms[FVV_id][min_spawn_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FVV_min_spawn_temp");
	bm->SP_prms[FVT_id][min_spawn_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FVT_min_spawn_temp");
	bm->SP_prms[FVO_id][min_spawn_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FVO_min_spawn_temp");
	bm->SP_prms[FVB_id][min_spawn_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FVB_min_spawn_temp");
	bm->SP_prms[FMM_id][min_spawn_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FMM_min_spawn_temp");
	bm->SP_prms[FMN_id][min_spawn_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FMN_min_spawn_temp");
	bm->SP_prms[FBP_id][min_spawn_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FBP_min_spawn_temp");
	bm->SP_prms[FDS_id][min_spawn_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FDS_min_spawn_temp");
	bm->SP_prms[FDD_id][min_spawn_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FDD_min_spawn_temp");
	bm->SP_prms[FDB_id][min_spawn_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FDB_min_spawn_temp");
	bm->SP_prms[FDC_id][min_spawn_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FDC_min_spawn_temp");
	bm->SP_prms[FDO_id][min_spawn_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FDO_min_spawn_temp");
	bm->SP_prms[FDE_id][min_spawn_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FDE_min_spawn_temp");
	bm->SP_prms[FDF_id][min_spawn_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FDF_min_spawn_temp");
	bm->SP_prms[FDP_id][min_spawn_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FDP_min_spawn_temp");
	bm->SP_prms[FDM_id][min_spawn_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FDM_min_spawn_temp");
	bm->SP_prms[SHD_id][min_spawn_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "SHD_min_spawn_temp");
	bm->SP_prms[SHC_id][min_spawn_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "SHC_min_spawn_temp");
	bm->SP_prms[SHP_id][min_spawn_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "SHP_min_spawn_temp");
	bm->SP_prms[SHB_id][min_spawn_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "SHB_min_spawn_temp");
	bm->SP_prms[SHR_id][min_spawn_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "SHR_min_spawn_temp");
	bm->SP_prms[SSK_id][min_spawn_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "SSK_min_spawn_temp");
	bm->SP_prms[SB_id][min_spawn_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "SB_min_spawn_temp");
	bm->SP_prms[SP_id][min_spawn_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "SP_min_spawn_temp");
	bm->SP_prms[REP_id][min_spawn_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "REP_min_spawn_temp");
	bm->SP_prms[PIN_id][min_spawn_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "PIN_min_spawn_temp");
	bm->SP_prms[WDG_id][min_spawn_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "WDG_min_spawn_temp");
	bm->SP_prms[WHB_id][min_spawn_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "WHB_min_spawn_temp");
	bm->SP_prms[WHT_id][min_spawn_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "WHT_min_spawn_temp");
	bm->SP_prms[WHS_id][min_spawn_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "WHS_min_spawn_temp");
	
	bm->SP_prms[FPS_id][max_spawn_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FPS_max_spawn_temp");
	bm->SP_prms[FPL_id][max_spawn_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FPL_max_spawn_temp");
	bm->SP_prms[FPO_id][max_spawn_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FPO_max_spawn_temp");
	bm->SP_prms[FVS_id][max_spawn_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FVS_max_spawn_temp");
	bm->SP_prms[FVD_id][max_spawn_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FVD_max_spawn_temp");
	bm->SP_prms[FVV_id][max_spawn_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FVV_max_spawn_temp");
	bm->SP_prms[FVT_id][max_spawn_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FVT_max_spawn_temp");
	bm->SP_prms[FVO_id][max_spawn_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FVO_max_spawn_temp");
	bm->SP_prms[FVB_id][max_spawn_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FVB_max_spawn_temp");
	bm->SP_prms[FMM_id][max_spawn_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FMM_max_spawn_temp");
	bm->SP_prms[FMN_id][max_spawn_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FMN_max_spawn_temp");
	bm->SP_prms[FBP_id][max_spawn_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FBP_max_spawn_temp");
	bm->SP_prms[FDS_id][max_spawn_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FDS_max_spawn_temp");
	bm->SP_prms[FDD_id][max_spawn_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FDD_max_spawn_temp");
	bm->SP_prms[FDB_id][max_spawn_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FDB_max_spawn_temp");
	bm->SP_prms[FDC_id][max_spawn_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FDC_max_spawn_temp");
	bm->SP_prms[FDO_id][max_spawn_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FDO_max_spawn_temp");
	bm->SP_prms[FDE_id][max_spawn_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FDE_max_spawn_temp");
	bm->SP_prms[FDF_id][max_spawn_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FDF_max_spawn_temp");
	bm->SP_prms[FDP_id][max_spawn_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FDP_max_spawn_temp");
	bm->SP_prms[FDM_id][max_spawn_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "FDM_max_spawn_temp");
	bm->SP_prms[SHD_id][max_spawn_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "SHD_max_spawn_temp");
	bm->SP_prms[SHC_id][max_spawn_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "SHC_max_spawn_temp");
	bm->SP_prms[SHP_id][max_spawn_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "SHP_max_spawn_temp");
	bm->SP_prms[SHB_id][max_spawn_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "SHB_max_spawn_temp");
	bm->SP_prms[SHR_id][max_spawn_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "SHR_max_spawn_temp");
	bm->SP_prms[SSK_id][max_spawn_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "SSK_max_spawn_temp");
	bm->SP_prms[SB_id][max_spawn_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "SB_max_spawn_temp");
	bm->SP_prms[SP_id][max_spawn_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "SP_max_spawn_temp");
	bm->SP_prms[REP_id][max_spawn_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "REP_max_spawn_temp");
	bm->SP_prms[PIN_id][max_spawn_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "PIN_max_spawn_temp");
	bm->SP_prms[WDG_id][max_spawn_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "WDG_max_spawn_temp");
	bm->SP_prms[WHB_id][max_spawn_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "WHB_max_spawn_temp");
	bm->SP_prms[WHT_id][max_spawn_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "WHT_max_spawn_temp");
	bm->SP_prms[WHS_id][max_spawn_temp_id] = readValue(bm->ecotest, 1, infile, no_checking, "WHS_max_spawn_temp");

	printf("* done \n");

	fclose(infile);
	return TRUE;
}

/***********************************************************************************************************
 Checking for cryptic biomass hiding in the boundary boxes 
 */
void boundary_check(MSEBoxModel *bm, FILE *llogfp)
{
	int b, k, n;
	char numstr[] = "Nums";

	printf("Checking for cryptic vertebrate biomass\n");

	/* Loop over boxes looking for boundary boxes */
	for(b=0; b<bm->nbox; b++){
		if( bm->boxes[b].type == BOUNDARY ) {
			for(k=0; k<bm->boxes[b].nz; k++){
				for(n=0; n<bm->ntracer; n++){
					if(bm->boxes[b].tr[k][n] > 0){
						if(strstr(bm->tinfo[n].name, numstr) != NULL){
							warn("%s has non zero members in box-%d layer-%d %e\n",
								bm->tinfo[n].name, b, k, bm->boxes[b].tr[k][n]);
							fprintf(llogfp,"%s has non zero members in box-%d layer-%d %e\n",
								bm->tinfo[n].name, b, k, bm->boxes[b].tr[k][n]);
						}
					}
				}
			}
		}
	}

	return;
}

/************************************************************************************************************
Freeing ecological arrays
*/
void freeEcology(MSEBoxModel *bm)
{
	printf("Freeing biology specific arrays\n");

	i_free1d(Fluxflag);
	i_free1d(Tolflag);
	i_free1d(Bioflag);
	i_free1d(Activeflag);
	i_free1d(DiagFluxflag);
	i_free1d(DiagTolflag);
	i_free1d(DiagBioflag);
	i_free1d(DiagActiveflag);
	d_free1d(Ylocal);
	d_free1d(DYlocal);
	d_free1d(local_Pool);
	d_free1d(Netflux);
	d_free2d(VERTabund_check);
	d_free2d(VERTdead);
	d_free2d(VERTembryo);
	d_free2d(VERTembryoOld);
	d_free2d(VERTfoodAnim);
	d_free2d(VERTfoodPlant);
	d_free2d(VERTfoodDead);
	d_free2d(VERTgrazeLive);
	d_free3d(VERTgrow);
	i_free3d(VERTind);
	d_free3d(VERTinfo);
	d_free1d(adults_spawning);
	i_free1d(Age_Now);
	d_free4d(AGEnewden);
	d_free3d(AGE_stock_struct_prop);
	d_free3d(BEDchange);
	d_free1d(BED_scale);
	d_free2d(boxden);
	d_free5d(boxVERTpopratio);
	i_free1d(COVERid);
	d_free4d(currentden);
	i_free2d(DIET_check);
	d_free4d(distribVERT);
	d_free4d(distribVERT_VERTICAL);
	d_free3d(distribINVERT);
	d_free3d(distribINVERT_VERTICAL);
	i_free1d(EndDay);
	i_free1d(EndDayOld);
	d_free1d(EATINGinfo);
	i_free1d(epiPREYid);
	i_free1d(epiSPnid2guild);
	d_free1d(FEEDinfo);
	d_free1d(GRAZEinfo);
	d_free1d(IndSpawn);
	d_free3d(init_stock_struct_prop);
	i_free2d(initDATES);
	d_free3d(initVERTinfo);
	d_free3d(INVpopratio);
	i_free2d(Inv_Spawn_Now);
	i_free2d(Inv_Age_Now);
	d_free2d(KDENR);
	d_free3d(KMIGa_i);
	d_free2d(leftden);
	d_free4d(MigIOBox);
	d_free4d(MigrateIO);
	i_free3d(MigrateAway);
	i_free3d(MigrateBack);
	i_free1d(MOVEid);
	i_free1d(MIGRATEid);
	d_free4d(Migration);
	d_free2d(MIGrecruit);
	d_free4d(newden);
	i_free2d(nSTOCK);
	d_free3d(num_recruits);
	d_free3d(num_recruits_old);
	d_free2d(preyamt);
	i_free1d(PREYid);
	d_free1d(PREYinfo);
	d_free3d(prop_mig);
	d_free3d(pSTOCK);
	d_free1d(ratioA);
	i_free1d(readytospawn);
	i_free2d(recover_help);
	d_free1d(recover_help_set);
	d_free2d(recruit_vdistrib);
	i_free1d(RecruitPeriod);
	i_free1d(RecruitPeriodOld);
	d_free3d(recVERTpopratio);
	d_free2d(roc);	
	d_free2d(Schange);
	d_free3d(shiftVERT);
	i_free1d(shiftVERTON);
	d_free2d(sizeMinMax);
	d_free1d(sp_amt);
	i_free1d(Spawn_Now);
	i_free2d(spMinMax);
	i_free1d(spAGE_PREYid);
	i_free1d(spPREYid);
	d_free2d(spSTOCKprop);
	i_free1d(StartDay);
	i_free1d(StartDayOld);
	i_free2d(starve_vert);
	d_free3d(stock_struct_prop);
	d_free2d(stock_prop);
	d_free2d(sumSTOCK);
	d_free2d(Tchange);
	d_free2d(tempdistrib);
	d_free3d(tempINVpopratio);
	d_free4d(tempVERTpopratio);
	d_free1d(totboxden);
	d_free2d(totden);
	d_free1d(tot_new_mat);
	d_free2d(totprop_mig);
	d_free2d(totrecruit);
	d_free1d(totroc);
	d_free1d(TotVERT);
	d_free3d(Vchange);
	i_free1d(Wrap);
	i_free1d(WrapOld);

	return;
}