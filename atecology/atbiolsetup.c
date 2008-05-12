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
				29/01/2008 Bec Gorton
				 Changed the file input code to match regular expressions. The file is opened
				 once, the first token on each line is tested against a set of regular expressions.
				 If there is a match the associated function is called. Much of the original
				 code has been removed and moved into these functions that are called.

				16/04/2008 Bec Gorton
				Changing the biology code to use a newly 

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
#include "hash.h"
#include "attime.h"
#include "atbiology.h"
#include "atbiolsetup.h"
#include "atnamelist.h"

#include "regex.h"
#include "regExUtil.h"
#include "atlantisutil.h"
#include "atbiolParamIO.h"
#include "atFileConvert.h"



char **paramStrings;
void AllocateArrays(MSEBoxModel *bm);
void setupParamStrings();
void readSpeciesParams(MSEBoxModel *bm, FILE *fp, int paramID);
void readStockAvaliability(MSEBoxModel *bm, FILE *infile, int species);
void preLoadArrayAllocation(MSEBoxModel *bm);
void postLoadArrayAllocation(MSEBoxModel *bm);
void allocatePoprations(MSEBoxModel *bm);
void checkInputData(MSEBoxModel *bm, hash *arrayHashTablePtr);

/**********************************************************************
Global data
*/

double  *local_Pool, *Netflux;

/********************************************************************//**
Initialisation.

\brief This routine is to initialise biological global data, and is called by main() in transport module.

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
{
	char   biologyfile[120];
	//int nlayer = bm->wcnz;
	//int ncells = bm->nbox;
	//int ntotsp = bm->K_num_tot_sp;
	int nvertsp = bm->K_num_vert_sp;
	int ncohorts = bm->K_num_cohorts;
	int nstock = bm->K_num_stocks_per_sp;
	int ninvcohort = bm->K_num_invcohorts;
	int fgIndex, cohort;
	int sp = 0, b = 0, sp_active = 0, i = 0, spage = 0, k = 0,
		pid = 0, pred = 0, prey = 0, chrtstage = 0, preyage = 0,
		spmig = 0, spmigrate = 0, age_mat = 0,
		check_for_ts = 0,
		checkspot = 0, done_it = 0, done_itA;
	double sum = 0;


	//hash *stockHash_pt;
	FILE *infile;
	char convertedFileName[50];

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

	//totalNumberVars = 2*numwcvar+numepivar+numdiagvar+numfstatvar;
	//totalNumberDynVars = 2*numwcvar+numepivar;
	//totalNumberDiagVars = numdiagvar+numfstatvar;

	printf("Initialise biology\n");

	/** Allocate the preload arrays */
	preLoadArrayAllocation(bm);

	/* Read biological parameters ***************************************************/
	strcpy(biologyfile, bm->bioprmIfname);

	// Build the converted filename
	sprintf(convertedFileName, "con_%s", biologyfile);
	// Convert the file.

	// 0 is return is the file is already converted, else 1 is returned.
	if(convertEcologyFile(biologyfile, convertedFileName) == 1)
	{
		strcpy(biologyfile, convertedFileName);
	}
	printf("Start reading biological parameters from %s.\n", biologyfile);

	if (readModelBioParameter(bm, biologyfile) == FALSE){
		fprintf(llogfp, "Error in biological parameter file !! \n");
		quit("Error in biological parameter file !! \n");
	}

/*
	for(i = 0; i < tot_prms; i++)
	{
		for(sp = 0; sp < bm->K_num_tot_sp; sp++)
		{
			fprintf(llogfp, "bm->sp_prms[%d][%d] = %e\n", sp, i, bm->SP_prms[sp][i]);
		}
		
	}
	*/

	if( verbose > 1)
		printf("Determine maximum biological settings\n");

	/* set the population tracking flag*/
	bm->need_pops = 0;
	if(bm->flagtrackpops)	// Set in readParams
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
	//TODO: change to use math.max
	BEDchange_max_num = 0;
	if(REEFchange_max_num > BEDchange_max_num)
		BEDchange_max_num = REEFchange_max_num;
	if(FLATchange_max_num > BEDchange_max_num)
		BEDchange_max_num = FLATchange_max_num;
	if(SOFTchange_max_num > BEDchange_max_num)
		BEDchange_max_num = SOFTchange_max_num;

	printf("BEDchange_max_num = %d\n", BEDchange_max_num);

	/* Find number of biomass reporting regions */
	// K_num_reg = Number of biomass reporting regions
	// K_num_stocks_per_sp = Maximum number of stocks per vertebrate group in the model
	// manage_reg = Whether using management region or stocks as defining regional TACs
	if(
			(bm->K_num_reg <= 1) &&
			((bm->K_num_stocks_per_sp > 1) || bm->manage_reg)
		){
		if(bm->manage_reg){
			for(b=0; b<bm->nbox; b++){
				if(regIDi[b] >= bm->K_num_reg){
					bm->K_num_reg = (int)(regIDi[b]) + 1;
				}
			}
		} else
			bm->K_num_reg = bm->K_num_stocks_per_sp;
	}

	/* Setup memory for arrays ***********************************************************/
	printf("Create biological arrays\n");

	ninvcohort = bm->K_num_invcohorts;

	postLoadArrayAllocation(bm);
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

	/* Now assign the tracer values */
	assignTracerArrays(bm);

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

	/* Set biomass reporting region IDs */
	if(bm->K_num_stocks_per_sp > 1){
		for(b=0; b<bm->nbox; b++){
			bm->regID[b] = (int)(regIDi[b]);
		}
	}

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

	//TODO: Change code so the values are dealt with in function call.
	for(prey=0; prey<bm->K_num_tot_sp; prey++){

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

	printf("1st bm->SP_prms: %e\n", bm->SP_prms[0][hstockstruct_id]);

	for(b=0; b<bm->nbox; b++) {

		if(bm->debug && ((bm->debug == debug_age) || (bm->debug == debug_migrate))){
			for(sp=0; sp<bm->K_num_vert_sp; sp++){
				for(k=0; k<3; k++){
					for(i=0; i<2; i++){
						fprintf(llogfp, "MigIO%s-%d-%d-%d %e\n", bm->spNAME[sp], k, i, b, MigIOBox[b][k][i][sp]);
					}
				}
			}
		}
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
		bm->SP_prms[sp][numstock_id] =	bm->SP_prms[sp][hstockstruct_id] *
										bm->SP_prms[sp][vstockstruct_id];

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

	/* Initialise recruitment tracking flag used in Vertebrate_Reproduction () */
	for(b=0; b<bm->K_num_vert_sp; b++){
		bm->SP_prms[b][firstrecday_id] = 1.0;
	}

	/* Rest of migration parameters */

	// Leave in - loggin data.
	sp = FVB_id;
	b = (int)(bm->SP_prms[sp][num_migrate_id]);
	for(i=0; i<b; i++){

		if(bm->debug && ((bm->debug == debug_migrate) && (sp ==bm->which_check))){
				fprintf(llogfp, "%s-juv T%d, %s-ad T: %d\n",
					bm->spNAME[sp], (int)(MigrateIO[sp][juv_id][i][Time_id]), bm->spNAME[sp], (int)(MigrateIO[sp][adult_id][i][Time_id]));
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

			if(bm->debug && (bm->which_check == sp)){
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
				if(bm->debug && (bm->which_check == sp)){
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

					if(bm->debug && (bm->which_check == sp)){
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

	spmig = -1;
	for(fgIndex = 0; fgIndex < bm->K_num_tot_sp; fgIndex++)
	{	
		if(FunctGroupArray[fgIndex].isVertebrate == FALSE && FunctGroupArray[fgIndex].isVerticalMigrator == TRUE)
		{
			for(cohort = 0; cohort < FunctGroupArray[fgIndex].numCohorts; cohort++)
			{
				if(FunctGroupArray[fgIndex].sp_geo_move == FALSE)
					continue;

				for(i=0; i<3; i++){
					spmigrate = (int)(bm->SP_prms[fgIndex][num_migrate_id]);

					if(spmigrate && (MigrateIO[fgIndex][pid][i][Time_id] > MigrateIO[fgIndex][pid][i][Return_id])){
						Migration[fgIndex][i][cohort][DEN_id] = KMIGa_INVERTi[b];
					}
				}
			}
		}
	}

	//for(b=0; b<bm->K_num_invmig; b++){
	//	/* Include any invertebrate migration into the model after the model starts */
	//	k = 0;
	//	sp = bm->SPmove2guild[b];
	//	switch(b){
	//	case ZGmove_id: /* Getlatinous zooplankton */
	//	case ZMmove_id: /* Mesozooplankton */
	//	case ZSmove_id: /* Microzooplankton */
	//		continue;
	//		break;
	//	case ZLmove_id: /* Large zooplankton (e.g. krill) */
	//		//spmig = ZLmigrate_id;
	//		spmig = ZLguild_id;
	//		break;
	//	case jCEPmove_id: /* Cephalopods (e.g. squid) */
	//		//spmig = CEPmigrate_id;
	//		spmig = CEPguild_id;
	//		break;
	//	case aCEPmove_id:
	//		//spmig = CEPmigrate_id;
	//		spmig = CEPguild_id;
	//		k = 1;
	//		break;
	//	case jPWNmove_id: /* Prawns */
	//		//spmig = PWNmigrate_id;
	//		spmig = PWNguild_id;
	//		break;
	//	case aPWNmove_id:
	//		//spmig = PWNmigrate_id;
	//		spmig = PWNguild_id;
	//		k = 1;
	//		break;
	//	case BMLmove_id: /* Megazoobenthos */
	//		//spmig = BMLmigrate_id;
	//		spmig = BMLguild_id;
	//		break;
	//	default:
	//		quit("No such migratory invertebrate defined - how did it get here in the in initialisation?\n");
	//		break;
	//	}

	//	for(i=0; i<3; i++){
	//		spmigrate = (int)(bm->SP_prms[sp][num_migrate_id]);

	//		if(spmigrate && (MigrateIO[sp][pid][i][Time_id] > MigrateIO[sp][pid][i][Return_id])){
	//			Migration[spmig][i][k][DEN_id] = KMIGa_INVERTi[b];
	//		}
	//	}
	//}

	/** Allocate initial distribution of relative cohort strengths for each vertebrate groups **/
	/* First allocate any pre-existing distributions that have been read-in */
	if(readin_popratio){


		//stockHash_pt = initBiolStockArrayHashTable(bm);
		// Allocate and init array.
		readinpopratio = AllocInit4DArrayDouble(maxspage,ncohorts,nvertsp,nstock, NAN);

		if(nstock > 4){
			quit("Can not load age distributions if have > 4 stocks (nstocks = %d here). Reset or recode Load_PopRatio\n", nstock);
		}
	}

	/*	Read in the data from the input file
		The ratios will only be read if readin_popratio is true.
	*/
	if ((infile = fopen(biologyfile, "rt")) == NULL){
	  quit("Cannot open biological input file %s \n", biologyfile);
	}

	// Read in the stock parameters.
	at_readParams
		(
			bm,
			infile,
			numEcologyParams - numEcologyStockParams,
			numEcologyParams,
			EcologyParamStructArray,
			&ecolArrayStrings,
			&ecolArrayHashSize,
			"atEcolsetup"
			);

	/* Do the actual initial allocations. If no popratios readin then simply assign numbers
	uniformly, otherwise assign	pre-loaded distributions readin above */

	allocatePoprations(bm);

	//if(!readin_popratio){
	//	/* Case where no pre-existing distributions are loaded then uniform distibution assumed*/
	//	for(sp=0; sp<bm->K_num_vert_sp; sp++){
	//		for(b=0; b<bm->K_num_cohorts; b++){
	//			for(i=0; i<bm->SP_prms[sp][AgeClassSize_id]; i++){
	//				/* Population age distributions */
	//				for(ij=0; ij<bm->nbox; ij++){
	//					for(k=0; k<bm->wcnz; k++){
	//						boxVERTpopratio[ij][k][sp][b][i] = min(1.0, 1.0 / bm->SP_prms[sp][AgeClassSize_id]);
	//					}
	//				}

	//				/* Initialise stock summaries of age distributions */
	//				for(ij=0; ij<bm->SP_prms[sp][numstock_id]; ij++){
	//					bm->tempVERTpopratio[ij][sp][b][i] = min(1.0, 1.0 / bm->SP_prms[sp][AgeClassSize_id]);
	//				}
	//			}
	//
	//			/* Make sure the props sum to one */
	//			update_popratio = 0;
	//			totsum = 0;
	//			for(ij=0; ij<bm->SP_prms[sp][numstock_id]; ij++){
	//				totsum = 0;
	//				for(i=0; i<bm->SP_prms[sp][AgeClassSize_id]; i++){
	//					totsum += bm->tempVERTpopratio[ij][sp][b][i];
	//				}
	//				if(totsum != 1.0){
	//					for(i=0; i<bm->SP_prms[sp][AgeClassSize_id]; i++){
	//						bm->tempVERTpopratio[ij][sp][b][i] /= totsum;
	//					}
	//					update_popratio++;
	//				}
	//			}

	//			if(update_popratio){
	//				for(ij=0; ij<bm->nbox; ij++){
	//					for(k=0; k<bm->wcnz; k++){
	//						for(i=0; i<bm->SP_prms[sp][AgeClassSize_id]; i++){
	//							boxVERTpopratio[ij][k][sp][b][i] = bm->tempVERTpopratio[0][sp][b][i];
	//						}
	//					}
	//				}
	//			}
	//		}
	//	}
	//} else {
	//	/* Loading pre-existing distributions */
	//	stock_id = -1;
	//	for(sp=0; sp<bm->K_num_vert_sp; sp++){
	//		for(ij=0; ij<bm->nbox; ij++){
	//			for(k=0; k<bm->boxes[ij].nz; k++){
	//				sp_stock_type = (int)(bm->SP_prms[sp][stockstruct_type_id]);
	//				diff = bm->wcnz - bm->boxes[ij].nz;
	//				relk = k + diff;
	//				switch(sp_stock_type){
	//				case horiz_only:
	//					stock_id = bm->stock_struct[ij][sp] - 1;
	//					break;
	//				case vert_only:
	//					stock_id = bm->v_stock_struct[relk][sp] - 1;
	//					break;
	//				case mixed_stock:
	//					stock_id = (bm->stock_struct[ij][sp] - 1) +
	//						(bm->v_stock_struct[relk][sp] - 1) * ((int)(bm->SP_prms[sp][hstockstruct_id]));
	//					break;
	//				default:
	//					quit("No such stock structure case (%d) defined. Recode\n");
	//					break;
	//				}
	//				/* Local population age distributions */
	//				for(b=0; b<bm->K_num_cohorts; b++){
	//					for(i=0; i<bm->SP_prms[sp][AgeClassSize_id]; i++){
	//						boxVERTpopratio[ij][k][sp][b][i] = readinpopratio[stock_id][sp][b][i];
	//					}
	//				}
	//			}
	//		}
	//
	//		/* Initialise stock summaries of age distributions */
	//		for(stock_id=0; stock_id<bm->SP_prms[sp][numstock_id]; stock_id++){
	//			for(b=0; b<bm->K_num_cohorts; b++){
	//				for(i=0; i<bm->SP_prms[sp][AgeClassSize_id]; i++){
	//					bm->tempVERTpopratio[stock_id][sp][b][i] = readinpopratio[stock_id][sp][b][i];
	//				}
	//			}
	//		}
	//	}

	//	/* Free readinpopratio as no longer needed */
	//	d_free4d(readinpopratio);
	//}


	/* Initialise invertebrate cohort sizes */
	Init3DArrayDouble(INVpopratio, K_num_inv_aging, ninvcohort, 2, 1.0 / (ninvcohort + small));

	/* Allocate values from general vertical distributions to the recruit distibutions
	for the vertebrates and initiate the number of larvae in the water for those groups
	who spawn in one calendar year and settle in the next */
	for(i=0; i<bm->K_num_vert_sp; i++){
		
		// Check that this is an invertebrate.
		if(FunctGroupArray[i].isVertebrate == TRUE)
		{
			sp = FunctGroupArray[i].index;
			sp_active = (int)(bm->SP_prms[sp][flagactive_id]);
			if(sp_active == 2)
				sp_active = 1;

			for(b=0; b<bm->wcnz; b++){
				recruit_vdistrib[b][sp] = distrib_VERTICAL[sp_active][b][0][sp];
			}
			
			/*
			for(b=0; b<bm->wcnz; b++){
				recruit_vdistrib[b][sp] = distribVERT_VERTICAL[sp_active][b][0][sp];
			}
			*/

			/* Handling of number of initial recruits in water column done
			 in AnnualBiology() */
			readytospawn[sp] = 1;
		}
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
					bm->SP_prms[sp][envforce_id] = b;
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
					bm->SP_prms[sp][tsrecruit_id] = b;
			}
		}
	}

	predayt = -2.0;
	bm->DofW = 6;		/* So that newweek flag tripped for first step of run */

	// Free up the tag structure array.
	free(EcologyParamStructArray);

	return;
}

/* This populates the name array */
void setspNameID(MSEBoxModel *bm)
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
/* This sets up names of ecological performance indices */
void setEcolIndxNameID(MSEBoxModel *bm)
{
	sprintf(bm->ecolindxNAME[PDratio_id], "%s", "PelDemRatio");
	sprintf(bm->ecolindxNAME[FPFVratio_id], "%s", "PiscivPlankRatio");
	sprintf(bm->ecolindxNAME[InfEpi_id], "%s", "InfEpiRatio");
	sprintf(bm->ecolindxNAME[DivCount_id], "%s", "DivCount");
	sprintf(bm->ecolindxNAME[BSSslope_id], "%s", "BSSslope");
	sprintf(bm->ecolindxNAME[coverindx_id], "%s", "HabitCover");

	return;
}
/* This populates some of the parameter and index identification arrays */
void setBiologyIDMatches(MSEBoxModel *bm)
{
/* This sets the flag for each group and fishery to show whether it is benthic or pelagic.
	0 = pelagic
	1 = demersal
 */
	int counter = 0;

	/* Set up conversion of COVER_id to guild ids */
	cover2guild[BFScover_id] = BFSguild_id;
	cover2guild[BFFcover_id] = BFFguild_id;
	cover2guild[BFDcover_id] = BFDguild_id;
	cover2guild[MAcover_id] = MAguild_id;
	cover2guild[SGcover_id] = SGguild_id;
	cover2guild[MBcover_id] = MBguild_id;

	/* Set up conversion of invertebrate migration ids to guild ids for movement code */
	/*bm->SPmove2guild[ZGmove_id] = ZGguild_id;
	bm->SPmove2guild[ZLmove_id] = ZLguild_id;
	bm->SPmove2guild[ZMmove_id] = ZMguild_id;
	bm->SPmove2guild[ZSmove_id] = ZSguild_id;
	bm->SPmove2guild[jCEPmove_id] = CEPguild_id;
	bm->SPmove2guild[aCEPmove_id] = CEPguild_id;
	bm->SPmove2guild[jPWNmove_id] = PWNguild_id;
	bm->SPmove2guild[aPWNmove_id] = PWNguild_id;
	bm->SPmove2guild[BMLmove_id] = BMLguild_id;*/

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
	//MIGRATEid[FPL_id] = FPL_id;
	//MIGRATEid[FPS_id] = FPS_id;
	//MIGRATEid[FPO_id] = FPO_id;
	//MIGRATEid[FVD_id] = FVD_id;
	//MIGRATEid[FVV_id] = FVV_id;
	//MIGRATEid[FVS_id] = FVS_id;
	//MIGRATEid[FVT_id] = FVT_id;
	//MIGRATEid[FVO_id] = FVO_id;
	//MIGRATEid[FVB_id] = FVB_id;
	//MIGRATEid[FMM_id] = FMM_id;
	//MIGRATEid[FMN_id] = FMN_id;
	//MIGRATEid[FBP_id] = FBP_id;
	//MIGRATEid[FDD_id] = FDD_id;
	//MIGRATEid[FDS_id] = FDS_id;
	//MIGRATEid[FDB_id] = FDB_id;
	//MIGRATEid[FDC_id] = FDC_id;
	//MIGRATEid[FDO_id] = FDO_id;
	//MIGRATEid[FDE_id] = FDE_id;
	//MIGRATEid[FDF_id] = FDF_id;
	//MIGRATEid[FDP_id] = FDP_id;
	//MIGRATEid[FDM_id] = FDM_id;
	//MIGRATEid[SHD_id] = SHD_id;
	//MIGRATEid[SHC_id] = SHC_id;
	//MIGRATEid[SHB_id] = SHB_id;
	//MIGRATEid[SHP_id] = SHP_id;
	//MIGRATEid[SHR_id] = SHR_id;
	//MIGRATEid[SSK_id] = SSK_id;
	//MIGRATEid[SB_id] = SB_id;
	//MIGRATEid[SP_id] = SP_id;
	//MIGRATEid[REP_id] = REP_id;
	//MIGRATEid[PIN_id] = PIN_id;
	//MIGRATEid[WDG_id] = WDG_id;
	//MIGRATEid[WHB_id] = WHB_id;
	//MIGRATEid[WHT_id] = WHT_id;
	//MIGRATEid[WHS_id] = WHS_id;
	//MIGRATEid[ZLmigrate_id] = ZLguild_id;
	//MIGRATEid[BMLmigrate_id] = BMLguild_id;
	//MIGRATEid[CEPmigrate_id] = CEPguild_id;
	//MIGRATEid[PWNmigrate_id] = PWNguild_id;

	return;

}

/**
 *	Index determination routines
 * The routine setTracerIndex(MSEBoxModel *bm) is called by initBiology.
 *
 * It searches through a namelist of biological tracers, and finds their index
 * in the MSEBoxModel tracer array.
 *
 * This routine set indices of cell tracers/variables
 * according to the order of their names in input
 * file inmodextra.nc. The structure trnamelist is defined
 * in biology.h
 */
void setTracerIndex(MSEBoxModel* bm, FILE *llogfp)
{
    int ij = 0, id = 0;
	int numLayers = 2*numwcvar+numepivar;

	if( verbose > 0 )
		printf("Set tracer ids\n");

	
	printf("totalNumberDynVars= %d\n", numLayers);

    for (id=0; id < numLayers; id++) {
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

/** This routine set indices of epibenthic variables
 * according to the order of their names in input
 * file in.nc. The structure epinamelist is defined in biology.h
 */
void setEpibenIndex(MSEBoxModel* bm, FILE *llogfp)
{
    int ij = 0, id = 0;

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

/**
 *	This routine set indices of diagnostic variables
 *	according to the order of their names in file needout.nc.
 *  The structure diagnamelist is defined in biology.h
 */
void setDiagnosticIndex(MSEBoxModel* bm, FILE *llogfp)
{
    int ij = 0, id = 0;

	if( verbose > 0 )
		printf("Set diagnostic ids\n");

    for (id=0; id<numdiagvar+numfstatvar; id++) {
		DiagFluxflag[id] = 0;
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
/**
 * This routine set indices of cell tracers/variables
 * according to the order of their names in input
 * file neededout.nc. The structure fstatnamelist is defined
 * in biology.h
 */
void setFisheriesStatIndex(MSEBoxModel* bm, FILE *llogfp)
{
    int ij = 0, id = 0, minid = MAXINT, maxid = 0;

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
/** This sets up arrays of fish info to speed up fish movement and averaging process
 */
//TODO: Fix - move vertebrate characteristics into arrays for allow this all to be looped.
void getVertIndex(MSEBoxModel *bm)
{
	int sp = 0, nage = 0, nmat = 0;
	int ncohorts = bm->K_num_cohorts;

	if( verbose > 0 )
		printf("Get vert ids\n");

	bm->conflict_id = Gear_Conflict_i;

	/* Get tracer indices for vertebrate characteristics  */
	bm->VERTind[FPL_id][0][SN_id] = Planktiv_L_Fish1_StructN_i;
	bm->VERTind[FPL_id][1][SN_id] = Planktiv_L_Fish2_StructN_i;
	bm->VERTind[FPL_id][2][SN_id] = Planktiv_L_Fish3_StructN_i;
	bm->VERTind[FPL_id][3][SN_id] = Planktiv_L_Fish4_StructN_i;
	bm->VERTind[FPL_id][4][SN_id] = Planktiv_L_Fish5_StructN_i;
	bm->VERTind[FPL_id][5][SN_id] = Planktiv_L_Fish6_StructN_i;
	bm->VERTind[FPL_id][6][SN_id] = Planktiv_L_Fish7_StructN_i;
	bm->VERTind[FPL_id][7][SN_id] = Planktiv_L_Fish8_StructN_i;
	bm->VERTind[FPL_id][8][SN_id] = Planktiv_L_Fish9_StructN_i;
	bm->VERTind[FPL_id][9][SN_id] = Planktiv_L_Fish10_StructN_i;
	bm->VERTind[FPL_id][0][RN_id] = Planktiv_L_Fish1_ResN_i;
	bm->VERTind[FPL_id][1][RN_id] = Planktiv_L_Fish2_ResN_i;
	bm->VERTind[FPL_id][2][RN_id] = Planktiv_L_Fish3_ResN_i;
	bm->VERTind[FPL_id][3][RN_id] = Planktiv_L_Fish4_ResN_i;
	bm->VERTind[FPL_id][4][RN_id] = Planktiv_L_Fish5_ResN_i;
	bm->VERTind[FPL_id][5][RN_id] = Planktiv_L_Fish6_ResN_i;
	bm->VERTind[FPL_id][6][RN_id] = Planktiv_L_Fish7_ResN_i;
	bm->VERTind[FPL_id][7][RN_id] = Planktiv_L_Fish8_ResN_i;
	bm->VERTind[FPL_id][8][RN_id] = Planktiv_L_Fish9_ResN_i;
	bm->VERTind[FPL_id][9][RN_id] = Planktiv_L_Fish10_ResN_i;
	bm->VERTind[FPL_id][0][DEN_id] = Planktiv_L_Fish1_Nums_i;
	bm->VERTind[FPL_id][1][DEN_id] = Planktiv_L_Fish2_Nums_i;
	bm->VERTind[FPL_id][2][DEN_id] = Planktiv_L_Fish3_Nums_i;
	bm->VERTind[FPL_id][3][DEN_id] = Planktiv_L_Fish4_Nums_i;
	bm->VERTind[FPL_id][4][DEN_id] = Planktiv_L_Fish5_Nums_i;
	bm->VERTind[FPL_id][5][DEN_id] = Planktiv_L_Fish6_Nums_i;
	bm->VERTind[FPL_id][6][DEN_id] = Planktiv_L_Fish7_Nums_i;
	bm->VERTind[FPL_id][7][DEN_id] = Planktiv_L_Fish8_Nums_i;
	bm->VERTind[FPL_id][8][DEN_id] = Planktiv_L_Fish9_Nums_i;
	bm->VERTind[FPL_id][9][DEN_id] = Planktiv_L_Fish10_Nums_i;

	bm->VERTind[FPS_id][0][SN_id] = Planktiv_S_Fish1_StructN_i;
	bm->VERTind[FPS_id][1][SN_id] = Planktiv_S_Fish2_StructN_i;
	bm->VERTind[FPS_id][2][SN_id] = Planktiv_S_Fish3_StructN_i;
	bm->VERTind[FPS_id][3][SN_id] = Planktiv_S_Fish4_StructN_i;
	bm->VERTind[FPS_id][4][SN_id] = Planktiv_S_Fish5_StructN_i;
	bm->VERTind[FPS_id][5][SN_id] = Planktiv_S_Fish6_StructN_i;
	bm->VERTind[FPS_id][6][SN_id] = Planktiv_S_Fish7_StructN_i;
	bm->VERTind[FPS_id][7][SN_id] = Planktiv_S_Fish8_StructN_i;
	bm->VERTind[FPS_id][8][SN_id] = Planktiv_S_Fish9_StructN_i;
	bm->VERTind[FPS_id][9][SN_id] = Planktiv_S_Fish10_StructN_i;
	bm->VERTind[FPS_id][0][RN_id] = Planktiv_S_Fish1_ResN_i;
	bm->VERTind[FPS_id][1][RN_id] = Planktiv_S_Fish2_ResN_i;
	bm->VERTind[FPS_id][2][RN_id] = Planktiv_S_Fish3_ResN_i;
	bm->VERTind[FPS_id][3][RN_id] = Planktiv_S_Fish4_ResN_i;
	bm->VERTind[FPS_id][4][RN_id] = Planktiv_S_Fish5_ResN_i;
	bm->VERTind[FPS_id][5][RN_id] = Planktiv_S_Fish6_ResN_i;
	bm->VERTind[FPS_id][6][RN_id] = Planktiv_S_Fish7_ResN_i;
	bm->VERTind[FPS_id][7][RN_id] = Planktiv_S_Fish8_ResN_i;
	bm->VERTind[FPS_id][8][RN_id] = Planktiv_S_Fish9_ResN_i;
	bm->VERTind[FPS_id][9][RN_id] = Planktiv_S_Fish10_ResN_i;
	bm->VERTind[FPS_id][0][DEN_id] = Planktiv_S_Fish1_Nums_i;
	bm->VERTind[FPS_id][1][DEN_id] = Planktiv_S_Fish2_Nums_i;
	bm->VERTind[FPS_id][2][DEN_id] = Planktiv_S_Fish3_Nums_i;
	bm->VERTind[FPS_id][3][DEN_id] = Planktiv_S_Fish4_Nums_i;
	bm->VERTind[FPS_id][4][DEN_id] = Planktiv_S_Fish5_Nums_i;
	bm->VERTind[FPS_id][5][DEN_id] = Planktiv_S_Fish6_Nums_i;
	bm->VERTind[FPS_id][6][DEN_id] = Planktiv_S_Fish7_Nums_i;
	bm->VERTind[FPS_id][7][DEN_id] = Planktiv_S_Fish8_Nums_i;
	bm->VERTind[FPS_id][8][DEN_id] = Planktiv_S_Fish9_Nums_i;
	bm->VERTind[FPS_id][9][DEN_id] = Planktiv_S_Fish10_Nums_i;

	bm->VERTind[FPO_id][0][SN_id] = Planktiv_O_Fish1_StructN_i;
	bm->VERTind[FPO_id][1][SN_id] = Planktiv_O_Fish2_StructN_i;
	bm->VERTind[FPO_id][2][SN_id] = Planktiv_O_Fish3_StructN_i;
	bm->VERTind[FPO_id][3][SN_id] = Planktiv_O_Fish4_StructN_i;
	bm->VERTind[FPO_id][4][SN_id] = Planktiv_O_Fish5_StructN_i;
	bm->VERTind[FPO_id][5][SN_id] = Planktiv_O_Fish6_StructN_i;
	bm->VERTind[FPO_id][6][SN_id] = Planktiv_O_Fish7_StructN_i;
	bm->VERTind[FPO_id][7][SN_id] = Planktiv_O_Fish8_StructN_i;
	bm->VERTind[FPO_id][8][SN_id] = Planktiv_O_Fish9_StructN_i;
	bm->VERTind[FPO_id][9][SN_id] = Planktiv_O_Fish10_StructN_i;
	bm->VERTind[FPO_id][0][RN_id] = Planktiv_O_Fish1_ResN_i;
	bm->VERTind[FPO_id][1][RN_id] = Planktiv_O_Fish2_ResN_i;
	bm->VERTind[FPO_id][2][RN_id] = Planktiv_O_Fish3_ResN_i;
	bm->VERTind[FPO_id][3][RN_id] = Planktiv_O_Fish4_ResN_i;
	bm->VERTind[FPO_id][4][RN_id] = Planktiv_O_Fish5_ResN_i;
	bm->VERTind[FPO_id][5][RN_id] = Planktiv_O_Fish6_ResN_i;
	bm->VERTind[FPO_id][6][RN_id] = Planktiv_O_Fish7_ResN_i;
	bm->VERTind[FPO_id][7][RN_id] = Planktiv_O_Fish8_ResN_i;
	bm->VERTind[FPO_id][8][RN_id] = Planktiv_O_Fish9_ResN_i;
	bm->VERTind[FPO_id][9][RN_id] = Planktiv_O_Fish10_ResN_i;
	bm->VERTind[FPO_id][0][DEN_id] = Planktiv_O_Fish1_Nums_i;
	bm->VERTind[FPO_id][1][DEN_id] = Planktiv_O_Fish2_Nums_i;
	bm->VERTind[FPO_id][2][DEN_id] = Planktiv_O_Fish3_Nums_i;
	bm->VERTind[FPO_id][3][DEN_id] = Planktiv_O_Fish4_Nums_i;
	bm->VERTind[FPO_id][4][DEN_id] = Planktiv_O_Fish5_Nums_i;
	bm->VERTind[FPO_id][5][DEN_id] = Planktiv_O_Fish6_Nums_i;
	bm->VERTind[FPO_id][6][DEN_id] = Planktiv_O_Fish7_Nums_i;
	bm->VERTind[FPO_id][7][DEN_id] = Planktiv_O_Fish8_Nums_i;
	bm->VERTind[FPO_id][8][DEN_id] = Planktiv_O_Fish9_Nums_i;
	bm->VERTind[FPO_id][9][DEN_id] = Planktiv_O_Fish10_Nums_i;

	bm->VERTind[FVD_id][0][SN_id] = Pisciv_D_Fish1_StructN_i;
	bm->VERTind[FVD_id][1][SN_id] = Pisciv_D_Fish2_StructN_i;
	bm->VERTind[FVD_id][2][SN_id] = Pisciv_D_Fish3_StructN_i;
	bm->VERTind[FVD_id][3][SN_id] = Pisciv_D_Fish4_StructN_i;
	bm->VERTind[FVD_id][4][SN_id] = Pisciv_D_Fish5_StructN_i;
	bm->VERTind[FVD_id][5][SN_id] = Pisciv_D_Fish6_StructN_i;
	bm->VERTind[FVD_id][6][SN_id] = Pisciv_D_Fish7_StructN_i;
	bm->VERTind[FVD_id][7][SN_id] = Pisciv_D_Fish8_StructN_i;
	bm->VERTind[FVD_id][8][SN_id] = Pisciv_D_Fish9_StructN_i;
	bm->VERTind[FVD_id][9][SN_id] = Pisciv_D_Fish10_StructN_i;
	bm->VERTind[FVD_id][0][RN_id] = Pisciv_D_Fish1_ResN_i;
	bm->VERTind[FVD_id][1][RN_id] = Pisciv_D_Fish2_ResN_i;
	bm->VERTind[FVD_id][2][RN_id] = Pisciv_D_Fish3_ResN_i;
	bm->VERTind[FVD_id][3][RN_id] = Pisciv_D_Fish4_ResN_i;
	bm->VERTind[FVD_id][4][RN_id] = Pisciv_D_Fish5_ResN_i;
	bm->VERTind[FVD_id][5][RN_id] = Pisciv_D_Fish6_ResN_i;
	bm->VERTind[FVD_id][6][RN_id] = Pisciv_D_Fish7_ResN_i;
	bm->VERTind[FVD_id][7][RN_id] = Pisciv_D_Fish8_ResN_i;
	bm->VERTind[FVD_id][8][RN_id] = Pisciv_D_Fish9_ResN_i;
	bm->VERTind[FVD_id][9][RN_id] = Pisciv_D_Fish10_ResN_i;
	bm->VERTind[FVD_id][0][DEN_id] = Pisciv_D_Fish1_Nums_i;
	bm->VERTind[FVD_id][1][DEN_id] = Pisciv_D_Fish2_Nums_i;
	bm->VERTind[FVD_id][2][DEN_id] = Pisciv_D_Fish3_Nums_i;
	bm->VERTind[FVD_id][3][DEN_id] = Pisciv_D_Fish4_Nums_i;
	bm->VERTind[FVD_id][4][DEN_id] = Pisciv_D_Fish5_Nums_i;
	bm->VERTind[FVD_id][5][DEN_id] = Pisciv_D_Fish6_Nums_i;
	bm->VERTind[FVD_id][6][DEN_id] = Pisciv_D_Fish7_Nums_i;
	bm->VERTind[FVD_id][7][DEN_id] = Pisciv_D_Fish8_Nums_i;
	bm->VERTind[FVD_id][8][DEN_id] = Pisciv_D_Fish9_Nums_i;
	bm->VERTind[FVD_id][9][DEN_id] = Pisciv_D_Fish10_Nums_i;

	bm->VERTind[FVV_id][0][SN_id] = Pisciv_V_Fish1_StructN_i;
	bm->VERTind[FVV_id][1][SN_id] = Pisciv_V_Fish2_StructN_i;
	bm->VERTind[FVV_id][2][SN_id] = Pisciv_V_Fish3_StructN_i;
	bm->VERTind[FVV_id][3][SN_id] = Pisciv_V_Fish4_StructN_i;
	bm->VERTind[FVV_id][4][SN_id] = Pisciv_V_Fish5_StructN_i;
	bm->VERTind[FVV_id][5][SN_id] = Pisciv_V_Fish6_StructN_i;
	bm->VERTind[FVV_id][6][SN_id] = Pisciv_V_Fish7_StructN_i;
	bm->VERTind[FVV_id][7][SN_id] = Pisciv_V_Fish8_StructN_i;
	bm->VERTind[FVV_id][8][SN_id] = Pisciv_V_Fish9_StructN_i;
	bm->VERTind[FVV_id][9][SN_id] = Pisciv_V_Fish10_StructN_i;
	bm->VERTind[FVV_id][0][RN_id] = Pisciv_V_Fish1_ResN_i;
	bm->VERTind[FVV_id][1][RN_id] = Pisciv_V_Fish2_ResN_i;
	bm->VERTind[FVV_id][2][RN_id] = Pisciv_V_Fish3_ResN_i;
	bm->VERTind[FVV_id][3][RN_id] = Pisciv_V_Fish4_ResN_i;
	bm->VERTind[FVV_id][4][RN_id] = Pisciv_V_Fish5_ResN_i;
	bm->VERTind[FVV_id][5][RN_id] = Pisciv_V_Fish6_ResN_i;
	bm->VERTind[FVV_id][6][RN_id] = Pisciv_V_Fish7_ResN_i;
	bm->VERTind[FVV_id][7][RN_id] = Pisciv_V_Fish8_ResN_i;
	bm->VERTind[FVV_id][8][RN_id] = Pisciv_V_Fish9_ResN_i;
	bm->VERTind[FVV_id][9][RN_id] = Pisciv_V_Fish10_ResN_i;
	bm->VERTind[FVV_id][0][DEN_id] = Pisciv_V_Fish1_Nums_i;
	bm->VERTind[FVV_id][1][DEN_id] = Pisciv_V_Fish2_Nums_i;
	bm->VERTind[FVV_id][2][DEN_id] = Pisciv_V_Fish3_Nums_i;
	bm->VERTind[FVV_id][3][DEN_id] = Pisciv_V_Fish4_Nums_i;
	bm->VERTind[FVV_id][4][DEN_id] = Pisciv_V_Fish5_Nums_i;
	bm->VERTind[FVV_id][5][DEN_id] = Pisciv_V_Fish6_Nums_i;
	bm->VERTind[FVV_id][6][DEN_id] = Pisciv_V_Fish7_Nums_i;
	bm->VERTind[FVV_id][7][DEN_id] = Pisciv_V_Fish8_Nums_i;
	bm->VERTind[FVV_id][8][DEN_id] = Pisciv_V_Fish9_Nums_i;
	bm->VERTind[FVV_id][9][DEN_id] = Pisciv_V_Fish10_Nums_i;

	bm->VERTind[FVS_id][0][SN_id] = Pisciv_S_Fish1_StructN_i;
	bm->VERTind[FVS_id][1][SN_id] = Pisciv_S_Fish2_StructN_i;
	bm->VERTind[FVS_id][2][SN_id] = Pisciv_S_Fish3_StructN_i;
	bm->VERTind[FVS_id][3][SN_id] = Pisciv_S_Fish4_StructN_i;
	bm->VERTind[FVS_id][4][SN_id] = Pisciv_S_Fish5_StructN_i;
	bm->VERTind[FVS_id][5][SN_id] = Pisciv_S_Fish6_StructN_i;
	bm->VERTind[FVS_id][6][SN_id] = Pisciv_S_Fish7_StructN_i;
	bm->VERTind[FVS_id][7][SN_id] = Pisciv_S_Fish8_StructN_i;
	bm->VERTind[FVS_id][8][SN_id] = Pisciv_S_Fish9_StructN_i;
	bm->VERTind[FVS_id][9][SN_id] = Pisciv_S_Fish10_StructN_i;
	bm->VERTind[FVS_id][0][RN_id] = Pisciv_S_Fish1_ResN_i;
	bm->VERTind[FVS_id][1][RN_id] = Pisciv_S_Fish2_ResN_i;
	bm->VERTind[FVS_id][2][RN_id] = Pisciv_S_Fish3_ResN_i;
	bm->VERTind[FVS_id][3][RN_id] = Pisciv_S_Fish4_ResN_i;
	bm->VERTind[FVS_id][4][RN_id] = Pisciv_S_Fish5_ResN_i;
	bm->VERTind[FVS_id][5][RN_id] = Pisciv_S_Fish6_ResN_i;
	bm->VERTind[FVS_id][6][RN_id] = Pisciv_S_Fish7_ResN_i;
	bm->VERTind[FVS_id][7][RN_id] = Pisciv_S_Fish8_ResN_i;
	bm->VERTind[FVS_id][8][RN_id] = Pisciv_S_Fish9_ResN_i;
	bm->VERTind[FVS_id][9][RN_id] = Pisciv_S_Fish10_ResN_i;
	bm->VERTind[FVS_id][0][DEN_id] = Pisciv_S_Fish1_Nums_i;
	bm->VERTind[FVS_id][1][DEN_id] = Pisciv_S_Fish2_Nums_i;
	bm->VERTind[FVS_id][2][DEN_id] = Pisciv_S_Fish3_Nums_i;
	bm->VERTind[FVS_id][3][DEN_id] = Pisciv_S_Fish4_Nums_i;
	bm->VERTind[FVS_id][4][DEN_id] = Pisciv_S_Fish5_Nums_i;
	bm->VERTind[FVS_id][5][DEN_id] = Pisciv_S_Fish6_Nums_i;
	bm->VERTind[FVS_id][6][DEN_id] = Pisciv_S_Fish7_Nums_i;
	bm->VERTind[FVS_id][7][DEN_id] = Pisciv_S_Fish8_Nums_i;
	bm->VERTind[FVS_id][8][DEN_id] = Pisciv_S_Fish9_Nums_i;
	bm->VERTind[FVS_id][9][DEN_id] = Pisciv_S_Fish10_Nums_i;

	bm->VERTind[FVT_id][0][SN_id] = Pisciv_T_Fish1_StructN_i;
	bm->VERTind[FVT_id][1][SN_id] = Pisciv_T_Fish2_StructN_i;
	bm->VERTind[FVT_id][2][SN_id] = Pisciv_T_Fish3_StructN_i;
	bm->VERTind[FVT_id][3][SN_id] = Pisciv_T_Fish4_StructN_i;
	bm->VERTind[FVT_id][4][SN_id] = Pisciv_T_Fish5_StructN_i;
	bm->VERTind[FVT_id][5][SN_id] = Pisciv_T_Fish6_StructN_i;
	bm->VERTind[FVT_id][6][SN_id] = Pisciv_T_Fish7_StructN_i;
	bm->VERTind[FVT_id][7][SN_id] = Pisciv_T_Fish8_StructN_i;
	bm->VERTind[FVT_id][8][SN_id] = Pisciv_T_Fish9_StructN_i;
	bm->VERTind[FVT_id][9][SN_id] = Pisciv_T_Fish10_StructN_i;
	bm->VERTind[FVT_id][0][RN_id] = Pisciv_T_Fish1_ResN_i;
	bm->VERTind[FVT_id][1][RN_id] = Pisciv_T_Fish2_ResN_i;
	bm->VERTind[FVT_id][2][RN_id] = Pisciv_T_Fish3_ResN_i;
	bm->VERTind[FVT_id][3][RN_id] = Pisciv_T_Fish4_ResN_i;
	bm->VERTind[FVT_id][4][RN_id] = Pisciv_T_Fish5_ResN_i;
	bm->VERTind[FVT_id][5][RN_id] = Pisciv_T_Fish6_ResN_i;
	bm->VERTind[FVT_id][6][RN_id] = Pisciv_T_Fish7_ResN_i;
	bm->VERTind[FVT_id][7][RN_id] = Pisciv_T_Fish8_ResN_i;
	bm->VERTind[FVT_id][8][RN_id] = Pisciv_T_Fish9_ResN_i;
	bm->VERTind[FVT_id][9][RN_id] = Pisciv_T_Fish10_ResN_i;
	bm->VERTind[FVT_id][0][DEN_id] = Pisciv_T_Fish1_Nums_i;
	bm->VERTind[FVT_id][1][DEN_id] = Pisciv_T_Fish2_Nums_i;
	bm->VERTind[FVT_id][2][DEN_id] = Pisciv_T_Fish3_Nums_i;
	bm->VERTind[FVT_id][3][DEN_id] = Pisciv_T_Fish4_Nums_i;
	bm->VERTind[FVT_id][4][DEN_id] = Pisciv_T_Fish5_Nums_i;
	bm->VERTind[FVT_id][5][DEN_id] = Pisciv_T_Fish6_Nums_i;
	bm->VERTind[FVT_id][6][DEN_id] = Pisciv_T_Fish7_Nums_i;
	bm->VERTind[FVT_id][7][DEN_id] = Pisciv_T_Fish8_Nums_i;
	bm->VERTind[FVT_id][8][DEN_id] = Pisciv_T_Fish9_Nums_i;
	bm->VERTind[FVT_id][9][DEN_id] = Pisciv_T_Fish10_Nums_i;

	bm->VERTind[FVO_id][0][SN_id] = Pisciv_O_Fish1_StructN_i;
	bm->VERTind[FVO_id][1][SN_id] = Pisciv_O_Fish2_StructN_i;
	bm->VERTind[FVO_id][2][SN_id] = Pisciv_O_Fish3_StructN_i;
	bm->VERTind[FVO_id][3][SN_id] = Pisciv_O_Fish4_StructN_i;
	bm->VERTind[FVO_id][4][SN_id] = Pisciv_O_Fish5_StructN_i;
	bm->VERTind[FVO_id][5][SN_id] = Pisciv_O_Fish6_StructN_i;
	bm->VERTind[FVO_id][6][SN_id] = Pisciv_O_Fish7_StructN_i;
	bm->VERTind[FVO_id][7][SN_id] = Pisciv_O_Fish8_StructN_i;
	bm->VERTind[FVO_id][8][SN_id] = Pisciv_O_Fish9_StructN_i;
	bm->VERTind[FVO_id][9][SN_id] = Pisciv_O_Fish10_StructN_i;
	bm->VERTind[FVO_id][0][RN_id] = Pisciv_O_Fish1_ResN_i;
	bm->VERTind[FVO_id][1][RN_id] = Pisciv_O_Fish2_ResN_i;
	bm->VERTind[FVO_id][2][RN_id] = Pisciv_O_Fish3_ResN_i;
	bm->VERTind[FVO_id][3][RN_id] = Pisciv_O_Fish4_ResN_i;
	bm->VERTind[FVO_id][4][RN_id] = Pisciv_O_Fish5_ResN_i;
	bm->VERTind[FVO_id][5][RN_id] = Pisciv_O_Fish6_ResN_i;
	bm->VERTind[FVO_id][6][RN_id] = Pisciv_O_Fish7_ResN_i;
	bm->VERTind[FVO_id][7][RN_id] = Pisciv_O_Fish8_ResN_i;
	bm->VERTind[FVO_id][8][RN_id] = Pisciv_O_Fish9_ResN_i;
	bm->VERTind[FVO_id][9][RN_id] = Pisciv_O_Fish10_ResN_i;
	bm->VERTind[FVO_id][0][DEN_id] = Pisciv_O_Fish1_Nums_i;
	bm->VERTind[FVO_id][1][DEN_id] = Pisciv_O_Fish2_Nums_i;
	bm->VERTind[FVO_id][2][DEN_id] = Pisciv_O_Fish3_Nums_i;
	bm->VERTind[FVO_id][3][DEN_id] = Pisciv_O_Fish4_Nums_i;
	bm->VERTind[FVO_id][4][DEN_id] = Pisciv_O_Fish5_Nums_i;
	bm->VERTind[FVO_id][5][DEN_id] = Pisciv_O_Fish6_Nums_i;
	bm->VERTind[FVO_id][6][DEN_id] = Pisciv_O_Fish7_Nums_i;
	bm->VERTind[FVO_id][7][DEN_id] = Pisciv_O_Fish8_Nums_i;
	bm->VERTind[FVO_id][8][DEN_id] = Pisciv_O_Fish9_Nums_i;
	bm->VERTind[FVO_id][9][DEN_id] = Pisciv_O_Fish10_Nums_i;

	bm->VERTind[FVB_id][0][SN_id] = Pisciv_B_Fish1_StructN_i;
	bm->VERTind[FVB_id][1][SN_id] = Pisciv_B_Fish2_StructN_i;
	bm->VERTind[FVB_id][2][SN_id] = Pisciv_B_Fish3_StructN_i;
	bm->VERTind[FVB_id][3][SN_id] = Pisciv_B_Fish4_StructN_i;
	bm->VERTind[FVB_id][4][SN_id] = Pisciv_B_Fish5_StructN_i;
	bm->VERTind[FVB_id][5][SN_id] = Pisciv_B_Fish6_StructN_i;
	bm->VERTind[FVB_id][6][SN_id] = Pisciv_B_Fish7_StructN_i;
	bm->VERTind[FVB_id][7][SN_id] = Pisciv_B_Fish8_StructN_i;
	bm->VERTind[FVB_id][8][SN_id] = Pisciv_B_Fish9_StructN_i;
	bm->VERTind[FVB_id][9][SN_id] = Pisciv_B_Fish10_StructN_i;
	bm->VERTind[FVB_id][0][RN_id] = Pisciv_B_Fish1_ResN_i;
	bm->VERTind[FVB_id][1][RN_id] = Pisciv_B_Fish2_ResN_i;
	bm->VERTind[FVB_id][2][RN_id] = Pisciv_B_Fish3_ResN_i;
	bm->VERTind[FVB_id][3][RN_id] = Pisciv_B_Fish4_ResN_i;
	bm->VERTind[FVB_id][4][RN_id] = Pisciv_B_Fish5_ResN_i;
	bm->VERTind[FVB_id][5][RN_id] = Pisciv_B_Fish6_ResN_i;
	bm->VERTind[FVB_id][6][RN_id] = Pisciv_B_Fish7_ResN_i;
	bm->VERTind[FVB_id][7][RN_id] = Pisciv_B_Fish8_ResN_i;
	bm->VERTind[FVB_id][8][RN_id] = Pisciv_B_Fish9_ResN_i;
	bm->VERTind[FVB_id][9][RN_id] = Pisciv_B_Fish10_ResN_i;
	bm->VERTind[FVB_id][0][DEN_id] = Pisciv_B_Fish1_Nums_i;
	bm->VERTind[FVB_id][1][DEN_id] = Pisciv_B_Fish2_Nums_i;
	bm->VERTind[FVB_id][2][DEN_id] = Pisciv_B_Fish3_Nums_i;
	bm->VERTind[FVB_id][3][DEN_id] = Pisciv_B_Fish4_Nums_i;
	bm->VERTind[FVB_id][4][DEN_id] = Pisciv_B_Fish5_Nums_i;
	bm->VERTind[FVB_id][5][DEN_id] = Pisciv_B_Fish6_Nums_i;
	bm->VERTind[FVB_id][6][DEN_id] = Pisciv_B_Fish7_Nums_i;
	bm->VERTind[FVB_id][7][DEN_id] = Pisciv_B_Fish8_Nums_i;
	bm->VERTind[FVB_id][8][DEN_id] = Pisciv_B_Fish9_Nums_i;
	bm->VERTind[FVB_id][9][DEN_id] = Pisciv_B_Fish10_Nums_i;

	bm->VERTind[FMM_id][0][SN_id] = Mesopel_M_Fish1_StructN_i;
	bm->VERTind[FMM_id][1][SN_id] = Mesopel_M_Fish2_StructN_i;
	bm->VERTind[FMM_id][2][SN_id] = Mesopel_M_Fish3_StructN_i;
	bm->VERTind[FMM_id][3][SN_id] = Mesopel_M_Fish4_StructN_i;
	bm->VERTind[FMM_id][4][SN_id] = Mesopel_M_Fish5_StructN_i;
	bm->VERTind[FMM_id][5][SN_id] = Mesopel_M_Fish6_StructN_i;
	bm->VERTind[FMM_id][6][SN_id] = Mesopel_M_Fish7_StructN_i;
	bm->VERTind[FMM_id][7][SN_id] = Mesopel_M_Fish8_StructN_i;
	bm->VERTind[FMM_id][8][SN_id] = Mesopel_M_Fish9_StructN_i;
	bm->VERTind[FMM_id][9][SN_id] = Mesopel_M_Fish10_StructN_i;
	bm->VERTind[FMM_id][0][RN_id] = Mesopel_M_Fish1_ResN_i;
	bm->VERTind[FMM_id][1][RN_id] = Mesopel_M_Fish2_ResN_i;
	bm->VERTind[FMM_id][2][RN_id] = Mesopel_M_Fish3_ResN_i;
	bm->VERTind[FMM_id][3][RN_id] = Mesopel_M_Fish4_ResN_i;
	bm->VERTind[FMM_id][4][RN_id] = Mesopel_M_Fish5_ResN_i;
	bm->VERTind[FMM_id][5][RN_id] = Mesopel_M_Fish6_ResN_i;
	bm->VERTind[FMM_id][6][RN_id] = Mesopel_M_Fish7_ResN_i;
	bm->VERTind[FMM_id][7][RN_id] = Mesopel_M_Fish8_ResN_i;
	bm->VERTind[FMM_id][8][RN_id] = Mesopel_M_Fish9_ResN_i;
	bm->VERTind[FMM_id][9][RN_id] = Mesopel_M_Fish10_ResN_i;
	bm->VERTind[FMM_id][0][DEN_id] = Mesopel_M_Fish1_Nums_i;
	bm->VERTind[FMM_id][1][DEN_id] = Mesopel_M_Fish2_Nums_i;
	bm->VERTind[FMM_id][2][DEN_id] = Mesopel_M_Fish3_Nums_i;
	bm->VERTind[FMM_id][3][DEN_id] = Mesopel_M_Fish4_Nums_i;
	bm->VERTind[FMM_id][4][DEN_id] = Mesopel_M_Fish5_Nums_i;
	bm->VERTind[FMM_id][5][DEN_id] = Mesopel_M_Fish6_Nums_i;
	bm->VERTind[FMM_id][6][DEN_id] = Mesopel_M_Fish7_Nums_i;
	bm->VERTind[FMM_id][7][DEN_id] = Mesopel_M_Fish8_Nums_i;
	bm->VERTind[FMM_id][8][DEN_id] = Mesopel_M_Fish9_Nums_i;
	bm->VERTind[FMM_id][9][DEN_id] = Mesopel_M_Fish10_Nums_i;

	bm->VERTind[FMN_id][0][SN_id] = Mesopel_N_Fish1_StructN_i;
	bm->VERTind[FMN_id][1][SN_id] = Mesopel_N_Fish2_StructN_i;
	bm->VERTind[FMN_id][2][SN_id] = Mesopel_N_Fish3_StructN_i;
	bm->VERTind[FMN_id][3][SN_id] = Mesopel_N_Fish4_StructN_i;
	bm->VERTind[FMN_id][4][SN_id] = Mesopel_N_Fish5_StructN_i;
	bm->VERTind[FMN_id][5][SN_id] = Mesopel_N_Fish6_StructN_i;
	bm->VERTind[FMN_id][6][SN_id] = Mesopel_N_Fish7_StructN_i;
	bm->VERTind[FMN_id][7][SN_id] = Mesopel_N_Fish8_StructN_i;
	bm->VERTind[FMN_id][8][SN_id] = Mesopel_N_Fish9_StructN_i;
	bm->VERTind[FMN_id][9][SN_id] = Mesopel_N_Fish10_StructN_i;
	bm->VERTind[FMN_id][0][RN_id] = Mesopel_N_Fish1_ResN_i;
	bm->VERTind[FMN_id][1][RN_id] = Mesopel_N_Fish2_ResN_i;
	bm->VERTind[FMN_id][2][RN_id] = Mesopel_N_Fish3_ResN_i;
	bm->VERTind[FMN_id][3][RN_id] = Mesopel_N_Fish4_ResN_i;
	bm->VERTind[FMN_id][4][RN_id] = Mesopel_N_Fish5_ResN_i;
	bm->VERTind[FMN_id][5][RN_id] = Mesopel_N_Fish6_ResN_i;
	bm->VERTind[FMN_id][6][RN_id] = Mesopel_N_Fish7_ResN_i;
	bm->VERTind[FMN_id][7][RN_id] = Mesopel_N_Fish8_ResN_i;
	bm->VERTind[FMN_id][8][RN_id] = Mesopel_N_Fish9_ResN_i;
	bm->VERTind[FMN_id][9][RN_id] = Mesopel_N_Fish10_ResN_i;
	bm->VERTind[FMN_id][0][DEN_id] = Mesopel_N_Fish1_Nums_i;
	bm->VERTind[FMN_id][1][DEN_id] = Mesopel_N_Fish2_Nums_i;
	bm->VERTind[FMN_id][2][DEN_id] = Mesopel_N_Fish3_Nums_i;
	bm->VERTind[FMN_id][3][DEN_id] = Mesopel_N_Fish4_Nums_i;
	bm->VERTind[FMN_id][4][DEN_id] = Mesopel_N_Fish5_Nums_i;
	bm->VERTind[FMN_id][5][DEN_id] = Mesopel_N_Fish6_Nums_i;
	bm->VERTind[FMN_id][6][DEN_id] = Mesopel_N_Fish7_Nums_i;
	bm->VERTind[FMN_id][7][DEN_id] = Mesopel_N_Fish8_Nums_i;
	bm->VERTind[FMN_id][8][DEN_id] = Mesopel_N_Fish9_Nums_i;
	bm->VERTind[FMN_id][9][DEN_id] = Mesopel_N_Fish10_Nums_i;

	bm->VERTind[FBP_id][0][SN_id] = Benthopel_Fish1_StructN_i;
	bm->VERTind[FBP_id][1][SN_id] = Benthopel_Fish2_StructN_i;
	bm->VERTind[FBP_id][2][SN_id] = Benthopel_Fish3_StructN_i;
	bm->VERTind[FBP_id][3][SN_id] = Benthopel_Fish4_StructN_i;
	bm->VERTind[FBP_id][4][SN_id] = Benthopel_Fish5_StructN_i;
	bm->VERTind[FBP_id][5][SN_id] = Benthopel_Fish6_StructN_i;
	bm->VERTind[FBP_id][6][SN_id] = Benthopel_Fish7_StructN_i;
	bm->VERTind[FBP_id][7][SN_id] = Benthopel_Fish8_StructN_i;
	bm->VERTind[FBP_id][8][SN_id] = Benthopel_Fish9_StructN_i;
	bm->VERTind[FBP_id][9][SN_id] = Benthopel_Fish10_StructN_i;
	bm->VERTind[FBP_id][0][RN_id] = Benthopel_Fish1_ResN_i;
	bm->VERTind[FBP_id][1][RN_id] = Benthopel_Fish2_ResN_i;
	bm->VERTind[FBP_id][2][RN_id] = Benthopel_Fish3_ResN_i;
	bm->VERTind[FBP_id][3][RN_id] = Benthopel_Fish4_ResN_i;
	bm->VERTind[FBP_id][4][RN_id] = Benthopel_Fish5_ResN_i;
	bm->VERTind[FBP_id][5][RN_id] = Benthopel_Fish6_ResN_i;
	bm->VERTind[FBP_id][6][RN_id] = Benthopel_Fish7_ResN_i;
	bm->VERTind[FBP_id][7][RN_id] = Benthopel_Fish8_ResN_i;
	bm->VERTind[FBP_id][8][RN_id] = Benthopel_Fish9_ResN_i;
	bm->VERTind[FBP_id][9][RN_id] = Benthopel_Fish10_ResN_i;
	bm->VERTind[FBP_id][0][DEN_id] = Benthopel_Fish1_Nums_i;
	bm->VERTind[FBP_id][1][DEN_id] = Benthopel_Fish2_Nums_i;
	bm->VERTind[FBP_id][2][DEN_id] = Benthopel_Fish3_Nums_i;
	bm->VERTind[FBP_id][3][DEN_id] = Benthopel_Fish4_Nums_i;
	bm->VERTind[FBP_id][4][DEN_id] = Benthopel_Fish5_Nums_i;
	bm->VERTind[FBP_id][5][DEN_id] = Benthopel_Fish6_Nums_i;
	bm->VERTind[FBP_id][6][DEN_id] = Benthopel_Fish7_Nums_i;
	bm->VERTind[FBP_id][7][DEN_id] = Benthopel_Fish8_Nums_i;
	bm->VERTind[FBP_id][8][DEN_id] = Benthopel_Fish9_Nums_i;
	bm->VERTind[FBP_id][9][DEN_id] = Benthopel_Fish10_Nums_i;

	bm->VERTind[FDD_id][0][SN_id] = Demersal_D_Fish1_StructN_i;
	bm->VERTind[FDD_id][1][SN_id] = Demersal_D_Fish2_StructN_i;
	bm->VERTind[FDD_id][2][SN_id] = Demersal_D_Fish3_StructN_i;
	bm->VERTind[FDD_id][3][SN_id] = Demersal_D_Fish4_StructN_i;
	bm->VERTind[FDD_id][4][SN_id] = Demersal_D_Fish5_StructN_i;
	bm->VERTind[FDD_id][5][SN_id] = Demersal_D_Fish6_StructN_i;
	bm->VERTind[FDD_id][6][SN_id] = Demersal_D_Fish7_StructN_i;
	bm->VERTind[FDD_id][7][SN_id] = Demersal_D_Fish8_StructN_i;
	bm->VERTind[FDD_id][8][SN_id] = Demersal_D_Fish9_StructN_i;
	bm->VERTind[FDD_id][9][SN_id] = Demersal_D_Fish10_StructN_i;
	bm->VERTind[FDD_id][0][RN_id] = Demersal_D_Fish1_ResN_i;
	bm->VERTind[FDD_id][1][RN_id] = Demersal_D_Fish2_ResN_i;
	bm->VERTind[FDD_id][2][RN_id] = Demersal_D_Fish3_ResN_i;
	bm->VERTind[FDD_id][3][RN_id] = Demersal_D_Fish4_ResN_i;
	bm->VERTind[FDD_id][4][RN_id] = Demersal_D_Fish5_ResN_i;
	bm->VERTind[FDD_id][5][RN_id] = Demersal_D_Fish6_ResN_i;
	bm->VERTind[FDD_id][6][RN_id] = Demersal_D_Fish7_ResN_i;
	bm->VERTind[FDD_id][7][RN_id] = Demersal_D_Fish8_ResN_i;
	bm->VERTind[FDD_id][8][RN_id] = Demersal_D_Fish9_ResN_i;
	bm->VERTind[FDD_id][9][RN_id] = Demersal_D_Fish10_ResN_i;
	bm->VERTind[FDD_id][0][DEN_id] = Demersal_D_Fish1_Nums_i;
	bm->VERTind[FDD_id][1][DEN_id] = Demersal_D_Fish2_Nums_i;
	bm->VERTind[FDD_id][2][DEN_id] = Demersal_D_Fish3_Nums_i;
	bm->VERTind[FDD_id][3][DEN_id] = Demersal_D_Fish4_Nums_i;
	bm->VERTind[FDD_id][4][DEN_id] = Demersal_D_Fish5_Nums_i;
	bm->VERTind[FDD_id][5][DEN_id] = Demersal_D_Fish6_Nums_i;
	bm->VERTind[FDD_id][6][DEN_id] = Demersal_D_Fish7_Nums_i;
	bm->VERTind[FDD_id][7][DEN_id] = Demersal_D_Fish8_Nums_i;
	bm->VERTind[FDD_id][8][DEN_id] = Demersal_D_Fish9_Nums_i;
	bm->VERTind[FDD_id][9][DEN_id] = Demersal_D_Fish10_Nums_i;

	bm->VERTind[FDS_id][0][SN_id] = Demersal_S_Fish1_StructN_i;
	bm->VERTind[FDS_id][1][SN_id] = Demersal_S_Fish2_StructN_i;
	bm->VERTind[FDS_id][2][SN_id] = Demersal_S_Fish3_StructN_i;
	bm->VERTind[FDS_id][3][SN_id] = Demersal_S_Fish4_StructN_i;
	bm->VERTind[FDS_id][4][SN_id] = Demersal_S_Fish5_StructN_i;
	bm->VERTind[FDS_id][5][SN_id] = Demersal_S_Fish6_StructN_i;
	bm->VERTind[FDS_id][6][SN_id] = Demersal_S_Fish7_StructN_i;
	bm->VERTind[FDS_id][7][SN_id] = Demersal_S_Fish8_StructN_i;
	bm->VERTind[FDS_id][8][SN_id] = Demersal_S_Fish9_StructN_i;
	bm->VERTind[FDS_id][9][SN_id] = Demersal_S_Fish10_StructN_i;
	bm->VERTind[FDS_id][0][RN_id] = Demersal_S_Fish1_ResN_i;
	bm->VERTind[FDS_id][1][RN_id] = Demersal_S_Fish2_ResN_i;
	bm->VERTind[FDS_id][2][RN_id] = Demersal_S_Fish3_ResN_i;
	bm->VERTind[FDS_id][3][RN_id] = Demersal_S_Fish4_ResN_i;
	bm->VERTind[FDS_id][4][RN_id] = Demersal_S_Fish5_ResN_i;
	bm->VERTind[FDS_id][5][RN_id] = Demersal_S_Fish6_ResN_i;
	bm->VERTind[FDS_id][6][RN_id] = Demersal_S_Fish7_ResN_i;
	bm->VERTind[FDS_id][7][RN_id] = Demersal_S_Fish8_ResN_i;
	bm->VERTind[FDS_id][8][RN_id] = Demersal_S_Fish9_ResN_i;
	bm->VERTind[FDS_id][9][RN_id] = Demersal_S_Fish10_ResN_i;
	bm->VERTind[FDS_id][0][DEN_id] = Demersal_S_Fish1_Nums_i;
	bm->VERTind[FDS_id][1][DEN_id] = Demersal_S_Fish2_Nums_i;
	bm->VERTind[FDS_id][2][DEN_id] = Demersal_S_Fish3_Nums_i;
	bm->VERTind[FDS_id][3][DEN_id] = Demersal_S_Fish4_Nums_i;
	bm->VERTind[FDS_id][4][DEN_id] = Demersal_S_Fish5_Nums_i;
	bm->VERTind[FDS_id][5][DEN_id] = Demersal_S_Fish6_Nums_i;
	bm->VERTind[FDS_id][6][DEN_id] = Demersal_S_Fish7_Nums_i;
	bm->VERTind[FDS_id][7][DEN_id] = Demersal_S_Fish8_Nums_i;
	bm->VERTind[FDS_id][8][DEN_id] = Demersal_S_Fish9_Nums_i;
	bm->VERTind[FDS_id][9][DEN_id] = Demersal_S_Fish10_Nums_i;

	bm->VERTind[FDB_id][0][SN_id] = Demersal_B_Fish1_StructN_i;
	bm->VERTind[FDB_id][1][SN_id] = Demersal_B_Fish2_StructN_i;
	bm->VERTind[FDB_id][2][SN_id] = Demersal_B_Fish3_StructN_i;
	bm->VERTind[FDB_id][3][SN_id] = Demersal_B_Fish4_StructN_i;
	bm->VERTind[FDB_id][4][SN_id] = Demersal_B_Fish5_StructN_i;
	bm->VERTind[FDB_id][5][SN_id] = Demersal_B_Fish6_StructN_i;
	bm->VERTind[FDB_id][6][SN_id] = Demersal_B_Fish7_StructN_i;
	bm->VERTind[FDB_id][7][SN_id] = Demersal_B_Fish8_StructN_i;
	bm->VERTind[FDB_id][8][SN_id] = Demersal_B_Fish9_StructN_i;
	bm->VERTind[FDB_id][9][SN_id] = Demersal_B_Fish10_StructN_i;
	bm->VERTind[FDB_id][0][RN_id] = Demersal_B_Fish1_ResN_i;
	bm->VERTind[FDB_id][1][RN_id] = Demersal_B_Fish2_ResN_i;
	bm->VERTind[FDB_id][2][RN_id] = Demersal_B_Fish3_ResN_i;
	bm->VERTind[FDB_id][3][RN_id] = Demersal_B_Fish4_ResN_i;
	bm->VERTind[FDB_id][4][RN_id] = Demersal_B_Fish5_ResN_i;
	bm->VERTind[FDB_id][5][RN_id] = Demersal_B_Fish6_ResN_i;
	bm->VERTind[FDB_id][6][RN_id] = Demersal_B_Fish7_ResN_i;
	bm->VERTind[FDB_id][7][RN_id] = Demersal_B_Fish8_ResN_i;
	bm->VERTind[FDB_id][8][RN_id] = Demersal_B_Fish9_ResN_i;
	bm->VERTind[FDB_id][9][RN_id] = Demersal_B_Fish10_ResN_i;
	bm->VERTind[FDB_id][0][DEN_id] = Demersal_B_Fish1_Nums_i;
	bm->VERTind[FDB_id][1][DEN_id] = Demersal_B_Fish2_Nums_i;
	bm->VERTind[FDB_id][2][DEN_id] = Demersal_B_Fish3_Nums_i;
	bm->VERTind[FDB_id][3][DEN_id] = Demersal_B_Fish4_Nums_i;
	bm->VERTind[FDB_id][4][DEN_id] = Demersal_B_Fish5_Nums_i;
	bm->VERTind[FDB_id][5][DEN_id] = Demersal_B_Fish6_Nums_i;
	bm->VERTind[FDB_id][6][DEN_id] = Demersal_B_Fish7_Nums_i;
	bm->VERTind[FDB_id][7][DEN_id] = Demersal_B_Fish8_Nums_i;
	bm->VERTind[FDB_id][8][DEN_id] = Demersal_B_Fish9_Nums_i;
	bm->VERTind[FDB_id][9][DEN_id] = Demersal_B_Fish10_Nums_i;

	bm->VERTind[FDC_id][0][SN_id] = Demersal_DC_Fish1_StructN_i;
	bm->VERTind[FDC_id][1][SN_id] = Demersal_DC_Fish2_StructN_i;
	bm->VERTind[FDC_id][2][SN_id] = Demersal_DC_Fish3_StructN_i;
	bm->VERTind[FDC_id][3][SN_id] = Demersal_DC_Fish4_StructN_i;
	bm->VERTind[FDC_id][4][SN_id] = Demersal_DC_Fish5_StructN_i;
	bm->VERTind[FDC_id][5][SN_id] = Demersal_DC_Fish6_StructN_i;
	bm->VERTind[FDC_id][6][SN_id] = Demersal_DC_Fish7_StructN_i;
	bm->VERTind[FDC_id][7][SN_id] = Demersal_DC_Fish8_StructN_i;
	bm->VERTind[FDC_id][8][SN_id] = Demersal_DC_Fish9_StructN_i;
	bm->VERTind[FDC_id][9][SN_id] = Demersal_DC_Fish10_StructN_i;
	bm->VERTind[FDC_id][0][RN_id] = Demersal_DC_Fish1_ResN_i;
	bm->VERTind[FDC_id][1][RN_id] = Demersal_DC_Fish2_ResN_i;
	bm->VERTind[FDC_id][2][RN_id] = Demersal_DC_Fish3_ResN_i;
	bm->VERTind[FDC_id][3][RN_id] = Demersal_DC_Fish4_ResN_i;
	bm->VERTind[FDC_id][4][RN_id] = Demersal_DC_Fish5_ResN_i;
	bm->VERTind[FDC_id][5][RN_id] = Demersal_DC_Fish6_ResN_i;
	bm->VERTind[FDC_id][6][RN_id] = Demersal_DC_Fish7_ResN_i;
	bm->VERTind[FDC_id][7][RN_id] = Demersal_DC_Fish8_ResN_i;
	bm->VERTind[FDC_id][8][RN_id] = Demersal_DC_Fish9_ResN_i;
	bm->VERTind[FDC_id][9][RN_id] = Demersal_DC_Fish10_ResN_i;
	bm->VERTind[FDC_id][0][DEN_id] = Demersal_DC_Fish1_Nums_i;
	bm->VERTind[FDC_id][1][DEN_id] = Demersal_DC_Fish2_Nums_i;
	bm->VERTind[FDC_id][2][DEN_id] = Demersal_DC_Fish3_Nums_i;
	bm->VERTind[FDC_id][3][DEN_id] = Demersal_DC_Fish4_Nums_i;
	bm->VERTind[FDC_id][4][DEN_id] = Demersal_DC_Fish5_Nums_i;
	bm->VERTind[FDC_id][5][DEN_id] = Demersal_DC_Fish6_Nums_i;
	bm->VERTind[FDC_id][6][DEN_id] = Demersal_DC_Fish7_Nums_i;
	bm->VERTind[FDC_id][7][DEN_id] = Demersal_DC_Fish8_Nums_i;
	bm->VERTind[FDC_id][8][DEN_id] = Demersal_DC_Fish9_Nums_i;
	bm->VERTind[FDC_id][9][DEN_id] = Demersal_DC_Fish10_Nums_i;

	bm->VERTind[FDO_id][0][SN_id] = Demersal_O_Fish1_StructN_i;
	bm->VERTind[FDO_id][1][SN_id] = Demersal_O_Fish2_StructN_i;
	bm->VERTind[FDO_id][2][SN_id] = Demersal_O_Fish3_StructN_i;
	bm->VERTind[FDO_id][3][SN_id] = Demersal_O_Fish4_StructN_i;
	bm->VERTind[FDO_id][4][SN_id] = Demersal_O_Fish5_StructN_i;
	bm->VERTind[FDO_id][5][SN_id] = Demersal_O_Fish6_StructN_i;
	bm->VERTind[FDO_id][6][SN_id] = Demersal_O_Fish7_StructN_i;
	bm->VERTind[FDO_id][7][SN_id] = Demersal_O_Fish8_StructN_i;
	bm->VERTind[FDO_id][8][SN_id] = Demersal_O_Fish9_StructN_i;
	bm->VERTind[FDO_id][9][SN_id] = Demersal_O_Fish10_StructN_i;
	bm->VERTind[FDO_id][0][RN_id] = Demersal_O_Fish1_ResN_i;
	bm->VERTind[FDO_id][1][RN_id] = Demersal_O_Fish2_ResN_i;
	bm->VERTind[FDO_id][2][RN_id] = Demersal_O_Fish3_ResN_i;
	bm->VERTind[FDO_id][3][RN_id] = Demersal_O_Fish4_ResN_i;
	bm->VERTind[FDO_id][4][RN_id] = Demersal_O_Fish5_ResN_i;
	bm->VERTind[FDO_id][5][RN_id] = Demersal_O_Fish6_ResN_i;
	bm->VERTind[FDO_id][6][RN_id] = Demersal_O_Fish7_ResN_i;
	bm->VERTind[FDO_id][7][RN_id] = Demersal_O_Fish8_ResN_i;
	bm->VERTind[FDO_id][8][RN_id] = Demersal_O_Fish9_ResN_i;
	bm->VERTind[FDO_id][9][RN_id] = Demersal_O_Fish10_ResN_i;
	bm->VERTind[FDO_id][0][DEN_id] = Demersal_O_Fish1_Nums_i;
	bm->VERTind[FDO_id][1][DEN_id] = Demersal_O_Fish2_Nums_i;
	bm->VERTind[FDO_id][2][DEN_id] = Demersal_O_Fish3_Nums_i;
	bm->VERTind[FDO_id][3][DEN_id] = Demersal_O_Fish4_Nums_i;
	bm->VERTind[FDO_id][4][DEN_id] = Demersal_O_Fish5_Nums_i;
	bm->VERTind[FDO_id][5][DEN_id] = Demersal_O_Fish6_Nums_i;
	bm->VERTind[FDO_id][6][DEN_id] = Demersal_O_Fish7_Nums_i;
	bm->VERTind[FDO_id][7][DEN_id] = Demersal_O_Fish8_Nums_i;
	bm->VERTind[FDO_id][8][DEN_id] = Demersal_O_Fish9_Nums_i;
	bm->VERTind[FDO_id][9][DEN_id] = Demersal_O_Fish10_Nums_i;

	bm->VERTind[FDE_id][0][SN_id] = Demersal_E_Fish1_StructN_i;
	bm->VERTind[FDE_id][1][SN_id] = Demersal_E_Fish2_StructN_i;
	bm->VERTind[FDE_id][2][SN_id] = Demersal_E_Fish3_StructN_i;
	bm->VERTind[FDE_id][3][SN_id] = Demersal_E_Fish4_StructN_i;
	bm->VERTind[FDE_id][4][SN_id] = Demersal_E_Fish5_StructN_i;
	bm->VERTind[FDE_id][5][SN_id] = Demersal_E_Fish6_StructN_i;
	bm->VERTind[FDE_id][6][SN_id] = Demersal_E_Fish7_StructN_i;
	bm->VERTind[FDE_id][7][SN_id] = Demersal_E_Fish8_StructN_i;
	bm->VERTind[FDE_id][8][SN_id] = Demersal_E_Fish9_StructN_i;
	bm->VERTind[FDE_id][9][SN_id] = Demersal_E_Fish10_StructN_i;
	bm->VERTind[FDE_id][0][RN_id] = Demersal_E_Fish1_ResN_i;
	bm->VERTind[FDE_id][1][RN_id] = Demersal_E_Fish2_ResN_i;
	bm->VERTind[FDE_id][2][RN_id] = Demersal_E_Fish3_ResN_i;
	bm->VERTind[FDE_id][3][RN_id] = Demersal_E_Fish4_ResN_i;
	bm->VERTind[FDE_id][4][RN_id] = Demersal_E_Fish5_ResN_i;
	bm->VERTind[FDE_id][5][RN_id] = Demersal_E_Fish6_ResN_i;
	bm->VERTind[FDE_id][6][RN_id] = Demersal_E_Fish7_ResN_i;
	bm->VERTind[FDE_id][7][RN_id] = Demersal_E_Fish8_ResN_i;
	bm->VERTind[FDE_id][8][RN_id] = Demersal_E_Fish9_ResN_i;
	bm->VERTind[FDE_id][9][RN_id] = Demersal_E_Fish10_ResN_i;
	bm->VERTind[FDE_id][0][DEN_id] = Demersal_E_Fish1_Nums_i;
	bm->VERTind[FDE_id][1][DEN_id] = Demersal_E_Fish2_Nums_i;
	bm->VERTind[FDE_id][2][DEN_id] = Demersal_E_Fish3_Nums_i;
	bm->VERTind[FDE_id][3][DEN_id] = Demersal_E_Fish4_Nums_i;
	bm->VERTind[FDE_id][4][DEN_id] = Demersal_E_Fish5_Nums_i;
	bm->VERTind[FDE_id][5][DEN_id] = Demersal_E_Fish6_Nums_i;
	bm->VERTind[FDE_id][6][DEN_id] = Demersal_E_Fish7_Nums_i;
	bm->VERTind[FDE_id][7][DEN_id] = Demersal_E_Fish8_Nums_i;
	bm->VERTind[FDE_id][8][DEN_id] = Demersal_E_Fish9_Nums_i;
	bm->VERTind[FDE_id][9][DEN_id] = Demersal_E_Fish10_Nums_i;

	bm->VERTind[FDF_id][0][SN_id] = Demersal_F_Fish1_StructN_i;
	bm->VERTind[FDF_id][1][SN_id] = Demersal_F_Fish2_StructN_i;
	bm->VERTind[FDF_id][2][SN_id] = Demersal_F_Fish3_StructN_i;
	bm->VERTind[FDF_id][3][SN_id] = Demersal_F_Fish4_StructN_i;
	bm->VERTind[FDF_id][4][SN_id] = Demersal_F_Fish5_StructN_i;
	bm->VERTind[FDF_id][5][SN_id] = Demersal_F_Fish6_StructN_i;
	bm->VERTind[FDF_id][6][SN_id] = Demersal_F_Fish7_StructN_i;
	bm->VERTind[FDF_id][7][SN_id] = Demersal_F_Fish8_StructN_i;
	bm->VERTind[FDF_id][8][SN_id] = Demersal_F_Fish9_StructN_i;
	bm->VERTind[FDF_id][9][SN_id] = Demersal_F_Fish10_StructN_i;
	bm->VERTind[FDF_id][0][RN_id] = Demersal_F_Fish1_ResN_i;
	bm->VERTind[FDF_id][1][RN_id] = Demersal_F_Fish2_ResN_i;
	bm->VERTind[FDF_id][2][RN_id] = Demersal_F_Fish3_ResN_i;
	bm->VERTind[FDF_id][3][RN_id] = Demersal_F_Fish4_ResN_i;
	bm->VERTind[FDF_id][4][RN_id] = Demersal_F_Fish5_ResN_i;
	bm->VERTind[FDF_id][5][RN_id] = Demersal_F_Fish6_ResN_i;
	bm->VERTind[FDF_id][6][RN_id] = Demersal_F_Fish7_ResN_i;
	bm->VERTind[FDF_id][7][RN_id] = Demersal_F_Fish8_ResN_i;
	bm->VERTind[FDF_id][8][RN_id] = Demersal_F_Fish9_ResN_i;
	bm->VERTind[FDF_id][9][RN_id] = Demersal_F_Fish10_ResN_i;
	bm->VERTind[FDF_id][0][DEN_id] = Demersal_F_Fish1_Nums_i;
	bm->VERTind[FDF_id][1][DEN_id] = Demersal_F_Fish2_Nums_i;
	bm->VERTind[FDF_id][2][DEN_id] = Demersal_F_Fish3_Nums_i;
	bm->VERTind[FDF_id][3][DEN_id] = Demersal_F_Fish4_Nums_i;
	bm->VERTind[FDF_id][4][DEN_id] = Demersal_F_Fish5_Nums_i;
	bm->VERTind[FDF_id][5][DEN_id] = Demersal_F_Fish6_Nums_i;
	bm->VERTind[FDF_id][6][DEN_id] = Demersal_F_Fish7_Nums_i;
	bm->VERTind[FDF_id][7][DEN_id] = Demersal_F_Fish8_Nums_i;
	bm->VERTind[FDF_id][8][DEN_id] = Demersal_F_Fish9_Nums_i;
	bm->VERTind[FDF_id][9][DEN_id] = Demersal_F_Fish10_Nums_i;

	bm->VERTind[FDM_id][0][SN_id] = Demersal_M_Fish1_StructN_i;
	bm->VERTind[FDM_id][1][SN_id] = Demersal_M_Fish2_StructN_i;
	bm->VERTind[FDM_id][2][SN_id] = Demersal_M_Fish3_StructN_i;
	bm->VERTind[FDM_id][3][SN_id] = Demersal_M_Fish4_StructN_i;
	bm->VERTind[FDM_id][4][SN_id] = Demersal_M_Fish5_StructN_i;
	bm->VERTind[FDM_id][5][SN_id] = Demersal_M_Fish6_StructN_i;
	bm->VERTind[FDM_id][6][SN_id] = Demersal_M_Fish7_StructN_i;
	bm->VERTind[FDM_id][7][SN_id] = Demersal_M_Fish8_StructN_i;
	bm->VERTind[FDM_id][8][SN_id] = Demersal_M_Fish9_StructN_i;
	bm->VERTind[FDM_id][9][SN_id] = Demersal_M_Fish10_StructN_i;
	bm->VERTind[FDM_id][0][RN_id] = Demersal_M_Fish1_ResN_i;
	bm->VERTind[FDM_id][1][RN_id] = Demersal_M_Fish2_ResN_i;
	bm->VERTind[FDM_id][2][RN_id] = Demersal_M_Fish3_ResN_i;
	bm->VERTind[FDM_id][3][RN_id] = Demersal_M_Fish4_ResN_i;
	bm->VERTind[FDM_id][4][RN_id] = Demersal_M_Fish5_ResN_i;
	bm->VERTind[FDM_id][5][RN_id] = Demersal_M_Fish6_ResN_i;
	bm->VERTind[FDM_id][6][RN_id] = Demersal_M_Fish7_ResN_i;
	bm->VERTind[FDM_id][7][RN_id] = Demersal_M_Fish8_ResN_i;
	bm->VERTind[FDM_id][8][RN_id] = Demersal_M_Fish9_ResN_i;
	bm->VERTind[FDM_id][9][RN_id] = Demersal_M_Fish10_ResN_i;
	bm->VERTind[FDM_id][0][DEN_id] = Demersal_M_Fish1_Nums_i;
	bm->VERTind[FDM_id][1][DEN_id] = Demersal_M_Fish2_Nums_i;
	bm->VERTind[FDM_id][2][DEN_id] = Demersal_M_Fish3_Nums_i;
	bm->VERTind[FDM_id][3][DEN_id] = Demersal_M_Fish4_Nums_i;
	bm->VERTind[FDM_id][4][DEN_id] = Demersal_M_Fish5_Nums_i;
	bm->VERTind[FDM_id][5][DEN_id] = Demersal_M_Fish6_Nums_i;
	bm->VERTind[FDM_id][6][DEN_id] = Demersal_M_Fish7_Nums_i;
	bm->VERTind[FDM_id][7][DEN_id] = Demersal_M_Fish8_Nums_i;
	bm->VERTind[FDM_id][8][DEN_id] = Demersal_M_Fish9_Nums_i;
	bm->VERTind[FDM_id][9][DEN_id] = Demersal_M_Fish10_Nums_i;

	bm->VERTind[FDP_id][0][SN_id] = Demersal_P_Fish1_StructN_i;
	bm->VERTind[FDP_id][1][SN_id] = Demersal_P_Fish2_StructN_i;
	bm->VERTind[FDP_id][2][SN_id] = Demersal_P_Fish3_StructN_i;
	bm->VERTind[FDP_id][3][SN_id] = Demersal_P_Fish4_StructN_i;
	bm->VERTind[FDP_id][4][SN_id] = Demersal_P_Fish5_StructN_i;
	bm->VERTind[FDP_id][5][SN_id] = Demersal_P_Fish6_StructN_i;
	bm->VERTind[FDP_id][6][SN_id] = Demersal_P_Fish7_StructN_i;
	bm->VERTind[FDP_id][7][SN_id] = Demersal_P_Fish8_StructN_i;
	bm->VERTind[FDP_id][8][SN_id] = Demersal_P_Fish9_StructN_i;
	bm->VERTind[FDP_id][9][SN_id] = Demersal_P_Fish10_StructN_i;
	bm->VERTind[FDP_id][0][RN_id] = Demersal_P_Fish1_ResN_i;
	bm->VERTind[FDP_id][1][RN_id] = Demersal_P_Fish2_ResN_i;
	bm->VERTind[FDP_id][2][RN_id] = Demersal_P_Fish3_ResN_i;
	bm->VERTind[FDP_id][3][RN_id] = Demersal_P_Fish4_ResN_i;
	bm->VERTind[FDP_id][4][RN_id] = Demersal_P_Fish5_ResN_i;
	bm->VERTind[FDP_id][5][RN_id] = Demersal_P_Fish6_ResN_i;
	bm->VERTind[FDP_id][6][RN_id] = Demersal_P_Fish7_ResN_i;
	bm->VERTind[FDP_id][7][RN_id] = Demersal_P_Fish8_ResN_i;
	bm->VERTind[FDP_id][8][RN_id] = Demersal_P_Fish9_ResN_i;
	bm->VERTind[FDP_id][9][RN_id] = Demersal_P_Fish10_ResN_i;
	bm->VERTind[FDP_id][0][DEN_id] = Demersal_P_Fish1_Nums_i;
	bm->VERTind[FDP_id][1][DEN_id] = Demersal_P_Fish2_Nums_i;
	bm->VERTind[FDP_id][2][DEN_id] = Demersal_P_Fish3_Nums_i;
	bm->VERTind[FDP_id][3][DEN_id] = Demersal_P_Fish4_Nums_i;
	bm->VERTind[FDP_id][4][DEN_id] = Demersal_P_Fish5_Nums_i;
	bm->VERTind[FDP_id][5][DEN_id] = Demersal_P_Fish6_Nums_i;
	bm->VERTind[FDP_id][6][DEN_id] = Demersal_P_Fish7_Nums_i;
	bm->VERTind[FDP_id][7][DEN_id] = Demersal_P_Fish8_Nums_i;
	bm->VERTind[FDP_id][8][DEN_id] = Demersal_P_Fish9_Nums_i;
	bm->VERTind[FDP_id][9][DEN_id] = Demersal_P_Fish10_Nums_i;

	bm->VERTind[SHD_id][0][SN_id] = Shark_D1_StructN_i;
	bm->VERTind[SHD_id][1][SN_id] = Shark_D2_StructN_i;
	bm->VERTind[SHD_id][2][SN_id] = Shark_D3_StructN_i;
	bm->VERTind[SHD_id][3][SN_id] = Shark_D4_StructN_i;
	bm->VERTind[SHD_id][4][SN_id] = Shark_D5_StructN_i;
	bm->VERTind[SHD_id][5][SN_id] = Shark_D6_StructN_i;
	bm->VERTind[SHD_id][6][SN_id] = Shark_D7_StructN_i;
	bm->VERTind[SHD_id][7][SN_id] = Shark_D8_StructN_i;
	bm->VERTind[SHD_id][8][SN_id] = Shark_D9_StructN_i;
	bm->VERTind[SHD_id][9][SN_id] = Shark_D10_StructN_i;
	bm->VERTind[SHD_id][0][RN_id] = Shark_D1_ResN_i;
	bm->VERTind[SHD_id][1][RN_id] = Shark_D2_ResN_i;
	bm->VERTind[SHD_id][2][RN_id] = Shark_D3_ResN_i;
	bm->VERTind[SHD_id][3][RN_id] = Shark_D4_ResN_i;
	bm->VERTind[SHD_id][4][RN_id] = Shark_D5_ResN_i;
	bm->VERTind[SHD_id][5][RN_id] = Shark_D6_ResN_i;
	bm->VERTind[SHD_id][6][RN_id] = Shark_D7_ResN_i;
	bm->VERTind[SHD_id][7][RN_id] = Shark_D8_ResN_i;
	bm->VERTind[SHD_id][8][RN_id] = Shark_D9_ResN_i;
	bm->VERTind[SHD_id][9][RN_id] = Shark_D10_ResN_i;
	bm->VERTind[SHD_id][0][DEN_id] = Shark_D1_Nums_i;
	bm->VERTind[SHD_id][1][DEN_id] = Shark_D2_Nums_i;
	bm->VERTind[SHD_id][2][DEN_id] = Shark_D3_Nums_i;
	bm->VERTind[SHD_id][3][DEN_id] = Shark_D4_Nums_i;
	bm->VERTind[SHD_id][4][DEN_id] = Shark_D5_Nums_i;
	bm->VERTind[SHD_id][5][DEN_id] = Shark_D6_Nums_i;
	bm->VERTind[SHD_id][6][DEN_id] = Shark_D7_Nums_i;
	bm->VERTind[SHD_id][7][DEN_id] = Shark_D8_Nums_i;
	bm->VERTind[SHD_id][8][DEN_id] = Shark_D9_Nums_i;
	bm->VERTind[SHD_id][9][DEN_id] = Shark_D10_Nums_i;

	bm->VERTind[SHC_id][0][SN_id] = Shark_C1_StructN_i;
	bm->VERTind[SHC_id][1][SN_id] = Shark_C2_StructN_i;
	bm->VERTind[SHC_id][2][SN_id] = Shark_C3_StructN_i;
	bm->VERTind[SHC_id][3][SN_id] = Shark_C4_StructN_i;
	bm->VERTind[SHC_id][4][SN_id] = Shark_C5_StructN_i;
	bm->VERTind[SHC_id][5][SN_id] = Shark_C6_StructN_i;
	bm->VERTind[SHC_id][6][SN_id] = Shark_C7_StructN_i;
	bm->VERTind[SHC_id][7][SN_id] = Shark_C8_StructN_i;
	bm->VERTind[SHC_id][8][SN_id] = Shark_C9_StructN_i;
	bm->VERTind[SHC_id][9][SN_id] = Shark_C10_StructN_i;
	bm->VERTind[SHC_id][0][RN_id] = Shark_C1_ResN_i;
	bm->VERTind[SHC_id][1][RN_id] = Shark_C2_ResN_i;
	bm->VERTind[SHC_id][2][RN_id] = Shark_C3_ResN_i;
	bm->VERTind[SHC_id][3][RN_id] = Shark_C4_ResN_i;
	bm->VERTind[SHC_id][4][RN_id] = Shark_C5_ResN_i;
	bm->VERTind[SHC_id][5][RN_id] = Shark_C6_ResN_i;
	bm->VERTind[SHC_id][6][RN_id] = Shark_C7_ResN_i;
	bm->VERTind[SHC_id][7][RN_id] = Shark_C8_ResN_i;
	bm->VERTind[SHC_id][8][RN_id] = Shark_C9_ResN_i;
	bm->VERTind[SHC_id][9][RN_id] = Shark_C10_ResN_i;
	bm->VERTind[SHC_id][0][DEN_id] = Shark_C1_Nums_i;
	bm->VERTind[SHC_id][1][DEN_id] = Shark_C2_Nums_i;
	bm->VERTind[SHC_id][2][DEN_id] = Shark_C3_Nums_i;
	bm->VERTind[SHC_id][3][DEN_id] = Shark_C4_Nums_i;
	bm->VERTind[SHC_id][4][DEN_id] = Shark_C5_Nums_i;
	bm->VERTind[SHC_id][5][DEN_id] = Shark_C6_Nums_i;
	bm->VERTind[SHC_id][6][DEN_id] = Shark_C7_Nums_i;
	bm->VERTind[SHC_id][7][DEN_id] = Shark_C8_Nums_i;
	bm->VERTind[SHC_id][8][DEN_id] = Shark_C9_Nums_i;
	bm->VERTind[SHC_id][9][DEN_id] = Shark_C10_Nums_i;

	bm->VERTind[SHB_id][0][SN_id] = Shark_B1_StructN_i;
	bm->VERTind[SHB_id][1][SN_id] = Shark_B2_StructN_i;
	bm->VERTind[SHB_id][2][SN_id] = Shark_B3_StructN_i;
	bm->VERTind[SHB_id][3][SN_id] = Shark_B4_StructN_i;
	bm->VERTind[SHB_id][4][SN_id] = Shark_B5_StructN_i;
	bm->VERTind[SHB_id][5][SN_id] = Shark_B6_StructN_i;
	bm->VERTind[SHB_id][6][SN_id] = Shark_B7_StructN_i;
	bm->VERTind[SHB_id][7][SN_id] = Shark_B8_StructN_i;
	bm->VERTind[SHB_id][8][SN_id] = Shark_B9_StructN_i;
	bm->VERTind[SHB_id][9][SN_id] = Shark_B10_StructN_i;
	bm->VERTind[SHB_id][0][RN_id] = Shark_B1_ResN_i;
	bm->VERTind[SHB_id][1][RN_id] = Shark_B2_ResN_i;
	bm->VERTind[SHB_id][2][RN_id] = Shark_B3_ResN_i;
	bm->VERTind[SHB_id][3][RN_id] = Shark_B4_ResN_i;
	bm->VERTind[SHB_id][4][RN_id] = Shark_B5_ResN_i;
	bm->VERTind[SHB_id][5][RN_id] = Shark_B6_ResN_i;
	bm->VERTind[SHB_id][6][RN_id] = Shark_B7_ResN_i;
	bm->VERTind[SHB_id][7][RN_id] = Shark_B8_ResN_i;
	bm->VERTind[SHB_id][8][RN_id] = Shark_B9_ResN_i;
	bm->VERTind[SHB_id][9][RN_id] = Shark_B10_ResN_i;
	bm->VERTind[SHB_id][0][DEN_id] = Shark_B1_Nums_i;
	bm->VERTind[SHB_id][1][DEN_id] = Shark_B2_Nums_i;
	bm->VERTind[SHB_id][2][DEN_id] = Shark_B3_Nums_i;
	bm->VERTind[SHB_id][3][DEN_id] = Shark_B4_Nums_i;
	bm->VERTind[SHB_id][4][DEN_id] = Shark_B5_Nums_i;
	bm->VERTind[SHB_id][5][DEN_id] = Shark_B6_Nums_i;
	bm->VERTind[SHB_id][6][DEN_id] = Shark_B7_Nums_i;
	bm->VERTind[SHB_id][7][DEN_id] = Shark_B8_Nums_i;
	bm->VERTind[SHB_id][8][DEN_id] = Shark_B9_Nums_i;
	bm->VERTind[SHB_id][9][DEN_id] = Shark_B10_Nums_i;

	bm->VERTind[SHP_id][0][SN_id] = Shark_P1_StructN_i;
	bm->VERTind[SHP_id][1][SN_id] = Shark_P2_StructN_i;
	bm->VERTind[SHP_id][2][SN_id] = Shark_P3_StructN_i;
	bm->VERTind[SHP_id][3][SN_id] = Shark_P4_StructN_i;
	bm->VERTind[SHP_id][4][SN_id] = Shark_P5_StructN_i;
	bm->VERTind[SHP_id][5][SN_id] = Shark_P6_StructN_i;
	bm->VERTind[SHP_id][6][SN_id] = Shark_P7_StructN_i;
	bm->VERTind[SHP_id][7][SN_id] = Shark_P8_StructN_i;
	bm->VERTind[SHP_id][8][SN_id] = Shark_P9_StructN_i;
	bm->VERTind[SHP_id][9][SN_id] = Shark_P10_StructN_i;
	bm->VERTind[SHP_id][0][RN_id] = Shark_P1_ResN_i;
	bm->VERTind[SHP_id][1][RN_id] = Shark_P2_ResN_i;
	bm->VERTind[SHP_id][2][RN_id] = Shark_P3_ResN_i;
	bm->VERTind[SHP_id][3][RN_id] = Shark_P4_ResN_i;
	bm->VERTind[SHP_id][4][RN_id] = Shark_P5_ResN_i;
	bm->VERTind[SHP_id][5][RN_id] = Shark_P6_ResN_i;
	bm->VERTind[SHP_id][6][RN_id] = Shark_P7_ResN_i;
	bm->VERTind[SHP_id][7][RN_id] = Shark_P8_ResN_i;
	bm->VERTind[SHP_id][8][RN_id] = Shark_P9_ResN_i;
	bm->VERTind[SHP_id][9][RN_id] = Shark_P10_ResN_i;
	bm->VERTind[SHP_id][0][DEN_id] = Shark_P1_Nums_i;
	bm->VERTind[SHP_id][1][DEN_id] = Shark_P2_Nums_i;
	bm->VERTind[SHP_id][2][DEN_id] = Shark_P3_Nums_i;
	bm->VERTind[SHP_id][3][DEN_id] = Shark_P4_Nums_i;
	bm->VERTind[SHP_id][4][DEN_id] = Shark_P5_Nums_i;
	bm->VERTind[SHP_id][5][DEN_id] = Shark_P6_Nums_i;
	bm->VERTind[SHP_id][6][DEN_id] = Shark_P7_Nums_i;
	bm->VERTind[SHP_id][7][DEN_id] = Shark_P8_Nums_i;
	bm->VERTind[SHP_id][8][DEN_id] = Shark_P9_Nums_i;
	bm->VERTind[SHP_id][9][DEN_id] = Shark_P10_Nums_i;

	bm->VERTind[SHR_id][0][SN_id] = Shark_R1_StructN_i;
	bm->VERTind[SHR_id][1][SN_id] = Shark_R2_StructN_i;
	bm->VERTind[SHR_id][2][SN_id] = Shark_R3_StructN_i;
	bm->VERTind[SHR_id][3][SN_id] = Shark_R4_StructN_i;
	bm->VERTind[SHR_id][4][SN_id] = Shark_R5_StructN_i;
	bm->VERTind[SHR_id][5][SN_id] = Shark_R6_StructN_i;
	bm->VERTind[SHR_id][6][SN_id] = Shark_R7_StructN_i;
	bm->VERTind[SHR_id][7][SN_id] = Shark_R8_StructN_i;
	bm->VERTind[SHR_id][8][SN_id] = Shark_R9_StructN_i;
	bm->VERTind[SHR_id][9][SN_id] = Shark_R10_StructN_i;
	bm->VERTind[SHR_id][0][RN_id] = Shark_R1_ResN_i;
	bm->VERTind[SHR_id][1][RN_id] = Shark_R2_ResN_i;
	bm->VERTind[SHR_id][2][RN_id] = Shark_R3_ResN_i;
	bm->VERTind[SHR_id][3][RN_id] = Shark_R4_ResN_i;
	bm->VERTind[SHR_id][4][RN_id] = Shark_R5_ResN_i;
	bm->VERTind[SHR_id][5][RN_id] = Shark_R6_ResN_i;
	bm->VERTind[SHR_id][6][RN_id] = Shark_R7_ResN_i;
	bm->VERTind[SHR_id][7][RN_id] = Shark_R8_ResN_i;
	bm->VERTind[SHR_id][8][RN_id] = Shark_R9_ResN_i;
	bm->VERTind[SHR_id][9][RN_id] = Shark_R10_ResN_i;
	bm->VERTind[SHR_id][0][DEN_id] = Shark_R1_Nums_i;
	bm->VERTind[SHR_id][1][DEN_id] = Shark_R2_Nums_i;
	bm->VERTind[SHR_id][2][DEN_id] = Shark_R3_Nums_i;
	bm->VERTind[SHR_id][3][DEN_id] = Shark_R4_Nums_i;
	bm->VERTind[SHR_id][4][DEN_id] = Shark_R5_Nums_i;
	bm->VERTind[SHR_id][5][DEN_id] = Shark_R6_Nums_i;
	bm->VERTind[SHR_id][6][DEN_id] = Shark_R7_Nums_i;
	bm->VERTind[SHR_id][7][DEN_id] = Shark_R8_Nums_i;
	bm->VERTind[SHR_id][8][DEN_id] = Shark_R9_Nums_i;
	bm->VERTind[SHR_id][9][DEN_id] = Shark_R10_Nums_i;

	bm->VERTind[SSK_id][0][SN_id] = SkateRay1_StructN_i;
	bm->VERTind[SSK_id][1][SN_id] = SkateRay2_StructN_i;
	bm->VERTind[SSK_id][2][SN_id] = SkateRay3_StructN_i;
	bm->VERTind[SSK_id][3][SN_id] = SkateRay4_StructN_i;
	bm->VERTind[SSK_id][4][SN_id] = SkateRay5_StructN_i;
	bm->VERTind[SSK_id][5][SN_id] = SkateRay6_StructN_i;
	bm->VERTind[SSK_id][6][SN_id] = SkateRay7_StructN_i;
	bm->VERTind[SSK_id][7][SN_id] = SkateRay8_StructN_i;
	bm->VERTind[SSK_id][8][SN_id] = SkateRay9_StructN_i;
	bm->VERTind[SSK_id][9][SN_id] = SkateRay10_StructN_i;
	bm->VERTind[SSK_id][0][RN_id] = SkateRay1_ResN_i;
	bm->VERTind[SSK_id][1][RN_id] = SkateRay2_ResN_i;
	bm->VERTind[SSK_id][2][RN_id] = SkateRay3_ResN_i;
	bm->VERTind[SSK_id][3][RN_id] = SkateRay4_ResN_i;
	bm->VERTind[SSK_id][4][RN_id] = SkateRay5_ResN_i;
	bm->VERTind[SSK_id][5][RN_id] = SkateRay6_ResN_i;
	bm->VERTind[SSK_id][6][RN_id] = SkateRay7_ResN_i;
	bm->VERTind[SSK_id][7][RN_id] = SkateRay8_ResN_i;
	bm->VERTind[SSK_id][8][RN_id] = SkateRay9_ResN_i;
	bm->VERTind[SSK_id][9][RN_id] = SkateRay10_ResN_i;
	bm->VERTind[SSK_id][0][DEN_id] = SkateRay1_Nums_i;
	bm->VERTind[SSK_id][1][DEN_id] = SkateRay2_Nums_i;
	bm->VERTind[SSK_id][2][DEN_id] = SkateRay3_Nums_i;
	bm->VERTind[SSK_id][3][DEN_id] = SkateRay4_Nums_i;
	bm->VERTind[SSK_id][4][DEN_id] = SkateRay5_Nums_i;
	bm->VERTind[SSK_id][5][DEN_id] = SkateRay6_Nums_i;
	bm->VERTind[SSK_id][6][DEN_id] = SkateRay7_Nums_i;
	bm->VERTind[SSK_id][7][DEN_id] = SkateRay8_Nums_i;
	bm->VERTind[SSK_id][8][DEN_id] = SkateRay9_Nums_i;
	bm->VERTind[SSK_id][9][DEN_id] = SkateRay10_Nums_i;

	bm->VERTind[SB_id][0][SN_id] = Seabird1_StructN_i;
	bm->VERTind[SB_id][1][SN_id] = Seabird2_StructN_i;
	bm->VERTind[SB_id][2][SN_id] = Seabird3_StructN_i;
	bm->VERTind[SB_id][3][SN_id] = Seabird4_StructN_i;
	bm->VERTind[SB_id][4][SN_id] = Seabird5_StructN_i;
	bm->VERTind[SB_id][5][SN_id] = Seabird6_StructN_i;
	bm->VERTind[SB_id][6][SN_id] = Seabird7_StructN_i;
	bm->VERTind[SB_id][7][SN_id] = Seabird8_StructN_i;
	bm->VERTind[SB_id][8][SN_id] = Seabird9_StructN_i;
	bm->VERTind[SB_id][9][SN_id] = Seabird10_StructN_i;
	bm->VERTind[SB_id][0][RN_id] = Seabird1_ResN_i;
	bm->VERTind[SB_id][1][RN_id] = Seabird2_ResN_i;
	bm->VERTind[SB_id][2][RN_id] = Seabird3_ResN_i;
	bm->VERTind[SB_id][3][RN_id] = Seabird4_ResN_i;
	bm->VERTind[SB_id][4][RN_id] = Seabird5_ResN_i;
	bm->VERTind[SB_id][5][RN_id] = Seabird6_ResN_i;
	bm->VERTind[SB_id][6][RN_id] = Seabird7_ResN_i;
	bm->VERTind[SB_id][7][RN_id] = Seabird8_ResN_i;
	bm->VERTind[SB_id][8][RN_id] = Seabird9_ResN_i;
	bm->VERTind[SB_id][9][RN_id] = Seabird10_ResN_i;
	bm->VERTind[SB_id][0][DEN_id] = Seabird1_Nums_i;
	bm->VERTind[SB_id][1][DEN_id] = Seabird2_Nums_i;
	bm->VERTind[SB_id][2][DEN_id] = Seabird3_Nums_i;
	bm->VERTind[SB_id][3][DEN_id] = Seabird4_Nums_i;
	bm->VERTind[SB_id][4][DEN_id] = Seabird5_Nums_i;
	bm->VERTind[SB_id][5][DEN_id] = Seabird6_Nums_i;
	bm->VERTind[SB_id][6][DEN_id] = Seabird7_Nums_i;
	bm->VERTind[SB_id][7][DEN_id] = Seabird8_Nums_i;
	bm->VERTind[SB_id][8][DEN_id] = Seabird9_Nums_i;
	bm->VERTind[SB_id][9][DEN_id] = Seabird10_Nums_i;

	bm->VERTind[SP_id][0][SN_id] = Penguin1_StructN_i;
	bm->VERTind[SP_id][1][SN_id] = Penguin2_StructN_i;
	bm->VERTind[SP_id][2][SN_id] = Penguin3_StructN_i;
	bm->VERTind[SP_id][3][SN_id] = Penguin4_StructN_i;
	bm->VERTind[SP_id][4][SN_id] = Penguin5_StructN_i;
	bm->VERTind[SP_id][5][SN_id] = Penguin6_StructN_i;
	bm->VERTind[SP_id][6][SN_id] = Penguin7_StructN_i;
	bm->VERTind[SP_id][7][SN_id] = Penguin8_StructN_i;
	bm->VERTind[SP_id][8][SN_id] = Penguin9_StructN_i;
	bm->VERTind[SP_id][9][SN_id] = Penguin10_StructN_i;
	bm->VERTind[SP_id][0][RN_id] = Penguin1_ResN_i;
	bm->VERTind[SP_id][1][RN_id] = Penguin2_ResN_i;
	bm->VERTind[SP_id][2][RN_id] = Penguin3_ResN_i;
	bm->VERTind[SP_id][3][RN_id] = Penguin4_ResN_i;
	bm->VERTind[SP_id][4][RN_id] = Penguin5_ResN_i;
	bm->VERTind[SP_id][5][RN_id] = Penguin6_ResN_i;
	bm->VERTind[SP_id][6][RN_id] = Penguin7_ResN_i;
	bm->VERTind[SP_id][7][RN_id] = Penguin8_ResN_i;
	bm->VERTind[SP_id][8][RN_id] = Penguin9_ResN_i;
	bm->VERTind[SP_id][9][RN_id] = Penguin10_ResN_i;
	bm->VERTind[SP_id][0][DEN_id] = Penguin1_Nums_i;
	bm->VERTind[SP_id][1][DEN_id] = Penguin2_Nums_i;
	bm->VERTind[SP_id][2][DEN_id] = Penguin3_Nums_i;
	bm->VERTind[SP_id][3][DEN_id] = Penguin4_Nums_i;
	bm->VERTind[SP_id][4][DEN_id] = Penguin5_Nums_i;
	bm->VERTind[SP_id][5][DEN_id] = Penguin6_Nums_i;
	bm->VERTind[SP_id][6][DEN_id] = Penguin7_Nums_i;
	bm->VERTind[SP_id][7][DEN_id] = Penguin8_Nums_i;
	bm->VERTind[SP_id][8][DEN_id] = Penguin9_Nums_i;
	bm->VERTind[SP_id][9][DEN_id] = Penguin10_Nums_i;

	bm->VERTind[PIN_id][0][SN_id] = Pinniped1_StructN_i;
	bm->VERTind[PIN_id][1][SN_id] = Pinniped2_StructN_i;
	bm->VERTind[PIN_id][2][SN_id] = Pinniped3_StructN_i;
	bm->VERTind[PIN_id][3][SN_id] = Pinniped4_StructN_i;
	bm->VERTind[PIN_id][4][SN_id] = Pinniped5_StructN_i;
	bm->VERTind[PIN_id][5][SN_id] = Pinniped6_StructN_i;
	bm->VERTind[PIN_id][6][SN_id] = Pinniped7_StructN_i;
	bm->VERTind[PIN_id][7][SN_id] = Pinniped8_StructN_i;
	bm->VERTind[PIN_id][8][SN_id] = Pinniped9_StructN_i;
	bm->VERTind[PIN_id][9][SN_id] = Pinniped10_StructN_i;
	bm->VERTind[PIN_id][0][RN_id] = Pinniped1_ResN_i;
	bm->VERTind[PIN_id][1][RN_id] = Pinniped2_ResN_i;
	bm->VERTind[PIN_id][2][RN_id] = Pinniped3_ResN_i;
	bm->VERTind[PIN_id][3][RN_id] = Pinniped4_ResN_i;
	bm->VERTind[PIN_id][4][RN_id] = Pinniped5_ResN_i;
	bm->VERTind[PIN_id][5][RN_id] = Pinniped6_ResN_i;
	bm->VERTind[PIN_id][6][RN_id] = Pinniped7_ResN_i;
	bm->VERTind[PIN_id][7][RN_id] = Pinniped8_ResN_i;
	bm->VERTind[PIN_id][8][RN_id] = Pinniped9_ResN_i;
	bm->VERTind[PIN_id][9][RN_id] = Pinniped10_ResN_i;
	bm->VERTind[PIN_id][0][DEN_id] = Pinniped1_Nums_i;
	bm->VERTind[PIN_id][1][DEN_id] = Pinniped2_Nums_i;
	bm->VERTind[PIN_id][2][DEN_id] = Pinniped3_Nums_i;
	bm->VERTind[PIN_id][3][DEN_id] = Pinniped4_Nums_i;
	bm->VERTind[PIN_id][4][DEN_id] = Pinniped5_Nums_i;
	bm->VERTind[PIN_id][5][DEN_id] = Pinniped6_Nums_i;
	bm->VERTind[PIN_id][6][DEN_id] = Pinniped7_Nums_i;
	bm->VERTind[PIN_id][7][DEN_id] = Pinniped8_Nums_i;
	bm->VERTind[PIN_id][8][DEN_id] = Pinniped9_Nums_i;
	bm->VERTind[PIN_id][9][DEN_id] = Pinniped10_Nums_i;

	bm->VERTind[REP_id][0][SN_id] = Reptile1_StructN_i;
	bm->VERTind[REP_id][1][SN_id] = Reptile2_StructN_i;
	bm->VERTind[REP_id][2][SN_id] = Reptile3_StructN_i;
	bm->VERTind[REP_id][3][SN_id] = Reptile4_StructN_i;
	bm->VERTind[REP_id][4][SN_id] = Reptile5_StructN_i;
	bm->VERTind[REP_id][5][SN_id] = Reptile6_StructN_i;
	bm->VERTind[REP_id][6][SN_id] = Reptile7_StructN_i;
	bm->VERTind[REP_id][7][SN_id] = Reptile8_StructN_i;
	bm->VERTind[REP_id][8][SN_id] = Reptile9_StructN_i;
	bm->VERTind[REP_id][9][SN_id] = Reptile10_StructN_i;
	bm->VERTind[REP_id][0][RN_id] = Reptile1_ResN_i;
	bm->VERTind[REP_id][1][RN_id] = Reptile2_ResN_i;
	bm->VERTind[REP_id][2][RN_id] = Reptile3_ResN_i;
	bm->VERTind[REP_id][3][RN_id] = Reptile4_ResN_i;
	bm->VERTind[REP_id][4][RN_id] = Reptile5_ResN_i;
	bm->VERTind[REP_id][5][RN_id] = Reptile6_ResN_i;
	bm->VERTind[REP_id][6][RN_id] = Reptile7_ResN_i;
	bm->VERTind[REP_id][7][RN_id] = Reptile8_ResN_i;
	bm->VERTind[REP_id][8][RN_id] = Reptile9_ResN_i;
	bm->VERTind[REP_id][9][RN_id] = Reptile10_ResN_i;
	bm->VERTind[REP_id][0][DEN_id] = Reptile1_Nums_i;
	bm->VERTind[REP_id][1][DEN_id] = Reptile2_Nums_i;
	bm->VERTind[REP_id][2][DEN_id] = Reptile3_Nums_i;
	bm->VERTind[REP_id][3][DEN_id] = Reptile4_Nums_i;
	bm->VERTind[REP_id][4][DEN_id] = Reptile5_Nums_i;
	bm->VERTind[REP_id][5][DEN_id] = Reptile6_Nums_i;
	bm->VERTind[REP_id][6][DEN_id] = Reptile7_Nums_i;
	bm->VERTind[REP_id][7][DEN_id] = Reptile8_Nums_i;
	bm->VERTind[REP_id][8][DEN_id] = Reptile9_Nums_i;
	bm->VERTind[REP_id][9][DEN_id] = Reptile10_Nums_i;

	bm->VERTind[WDG_id][0][SN_id] = Dugong1_StructN_i;
	bm->VERTind[WDG_id][1][SN_id] = Dugong2_StructN_i;
	bm->VERTind[WDG_id][2][SN_id] = Dugong3_StructN_i;
	bm->VERTind[WDG_id][3][SN_id] = Dugong4_StructN_i;
	bm->VERTind[WDG_id][4][SN_id] = Dugong5_StructN_i;
	bm->VERTind[WDG_id][5][SN_id] = Dugong6_StructN_i;
	bm->VERTind[WDG_id][6][SN_id] = Dugong7_StructN_i;
	bm->VERTind[WDG_id][7][SN_id] = Dugong8_StructN_i;
	bm->VERTind[WDG_id][8][SN_id] = Dugong9_StructN_i;
	bm->VERTind[WDG_id][9][SN_id] = Dugong10_StructN_i;
	bm->VERTind[WDG_id][0][RN_id] = Dugong1_ResN_i;
	bm->VERTind[WDG_id][1][RN_id] = Dugong2_ResN_i;
	bm->VERTind[WDG_id][2][RN_id] = Dugong3_ResN_i;
	bm->VERTind[WDG_id][3][RN_id] = Dugong4_ResN_i;
	bm->VERTind[WDG_id][4][RN_id] = Dugong5_ResN_i;
	bm->VERTind[WDG_id][5][RN_id] = Dugong6_ResN_i;
	bm->VERTind[WDG_id][6][RN_id] = Dugong7_ResN_i;
	bm->VERTind[WDG_id][7][RN_id] = Dugong8_ResN_i;
	bm->VERTind[WDG_id][8][RN_id] = Dugong9_ResN_i;
	bm->VERTind[WDG_id][9][RN_id] = Dugong10_ResN_i;
	bm->VERTind[WDG_id][0][DEN_id] = Dugong1_Nums_i;
	bm->VERTind[WDG_id][1][DEN_id] = Dugong2_Nums_i;
	bm->VERTind[WDG_id][2][DEN_id] = Dugong3_Nums_i;
	bm->VERTind[WDG_id][3][DEN_id] = Dugong4_Nums_i;
	bm->VERTind[WDG_id][4][DEN_id] = Dugong5_Nums_i;
	bm->VERTind[WDG_id][5][DEN_id] = Dugong6_Nums_i;
	bm->VERTind[WDG_id][6][DEN_id] = Dugong7_Nums_i;
	bm->VERTind[WDG_id][7][DEN_id] = Dugong8_Nums_i;
	bm->VERTind[WDG_id][8][DEN_id] = Dugong9_Nums_i;
	bm->VERTind[WDG_id][9][DEN_id] = Dugong10_Nums_i;

	bm->VERTind[WHB_id][0][SN_id] = Whale_Baleen1_StructN_i;
	bm->VERTind[WHB_id][1][SN_id] = Whale_Baleen2_StructN_i;
	bm->VERTind[WHB_id][2][SN_id] = Whale_Baleen3_StructN_i;
	bm->VERTind[WHB_id][3][SN_id] = Whale_Baleen4_StructN_i;
	bm->VERTind[WHB_id][4][SN_id] = Whale_Baleen5_StructN_i;
	bm->VERTind[WHB_id][5][SN_id] = Whale_Baleen6_StructN_i;
	bm->VERTind[WHB_id][6][SN_id] = Whale_Baleen7_StructN_i;
	bm->VERTind[WHB_id][7][SN_id] = Whale_Baleen8_StructN_i;
	bm->VERTind[WHB_id][8][SN_id] = Whale_Baleen9_StructN_i;
	bm->VERTind[WHB_id][9][SN_id] = Whale_Baleen10_StructN_i;
	bm->VERTind[WHB_id][0][RN_id] = Whale_Baleen1_ResN_i;
	bm->VERTind[WHB_id][1][RN_id] = Whale_Baleen2_ResN_i;
	bm->VERTind[WHB_id][2][RN_id] = Whale_Baleen3_ResN_i;
	bm->VERTind[WHB_id][3][RN_id] = Whale_Baleen4_ResN_i;
	bm->VERTind[WHB_id][4][RN_id] = Whale_Baleen5_ResN_i;
	bm->VERTind[WHB_id][5][RN_id] = Whale_Baleen6_ResN_i;
	bm->VERTind[WHB_id][6][RN_id] = Whale_Baleen7_ResN_i;
	bm->VERTind[WHB_id][7][RN_id] = Whale_Baleen8_ResN_i;
	bm->VERTind[WHB_id][8][RN_id] = Whale_Baleen9_ResN_i;
	bm->VERTind[WHB_id][9][RN_id] = Whale_Baleen10_ResN_i;
	bm->VERTind[WHB_id][0][DEN_id] = Whale_Baleen1_Nums_i;
	bm->VERTind[WHB_id][1][DEN_id] = Whale_Baleen2_Nums_i;
	bm->VERTind[WHB_id][2][DEN_id] = Whale_Baleen3_Nums_i;
	bm->VERTind[WHB_id][3][DEN_id] = Whale_Baleen4_Nums_i;
	bm->VERTind[WHB_id][4][DEN_id] = Whale_Baleen5_Nums_i;
	bm->VERTind[WHB_id][5][DEN_id] = Whale_Baleen6_Nums_i;
	bm->VERTind[WHB_id][6][DEN_id] = Whale_Baleen7_Nums_i;
	bm->VERTind[WHB_id][7][DEN_id] = Whale_Baleen8_Nums_i;
	bm->VERTind[WHB_id][8][DEN_id] = Whale_Baleen9_Nums_i;
	bm->VERTind[WHB_id][9][DEN_id] = Whale_Baleen10_Nums_i;

	bm->VERTind[WHT_id][0][SN_id] = Whale_Tooth1_StructN_i;
	bm->VERTind[WHT_id][1][SN_id] = Whale_Tooth2_StructN_i;
	bm->VERTind[WHT_id][2][SN_id] = Whale_Tooth3_StructN_i;
	bm->VERTind[WHT_id][3][SN_id] = Whale_Tooth4_StructN_i;
	bm->VERTind[WHT_id][4][SN_id] = Whale_Tooth5_StructN_i;
	bm->VERTind[WHT_id][5][SN_id] = Whale_Tooth6_StructN_i;
	bm->VERTind[WHT_id][6][SN_id] = Whale_Tooth7_StructN_i;
	bm->VERTind[WHT_id][7][SN_id] = Whale_Tooth8_StructN_i;
	bm->VERTind[WHT_id][8][SN_id] = Whale_Tooth9_StructN_i;
	bm->VERTind[WHT_id][9][SN_id] = Whale_Tooth10_StructN_i;
	bm->VERTind[WHT_id][0][RN_id] = Whale_Tooth1_ResN_i;
	bm->VERTind[WHT_id][1][RN_id] = Whale_Tooth2_ResN_i;
	bm->VERTind[WHT_id][2][RN_id] = Whale_Tooth3_ResN_i;
	bm->VERTind[WHT_id][3][RN_id] = Whale_Tooth4_ResN_i;
	bm->VERTind[WHT_id][4][RN_id] = Whale_Tooth5_ResN_i;
	bm->VERTind[WHT_id][5][RN_id] = Whale_Tooth6_ResN_i;
	bm->VERTind[WHT_id][6][RN_id] = Whale_Tooth7_ResN_i;
	bm->VERTind[WHT_id][7][RN_id] = Whale_Tooth8_ResN_i;
	bm->VERTind[WHT_id][8][RN_id] = Whale_Tooth9_ResN_i;
	bm->VERTind[WHT_id][9][RN_id] = Whale_Tooth10_ResN_i;
	bm->VERTind[WHT_id][0][DEN_id] = Whale_Tooth1_Nums_i;
	bm->VERTind[WHT_id][1][DEN_id] = Whale_Tooth2_Nums_i;
	bm->VERTind[WHT_id][2][DEN_id] = Whale_Tooth3_Nums_i;
	bm->VERTind[WHT_id][3][DEN_id] = Whale_Tooth4_Nums_i;
	bm->VERTind[WHT_id][4][DEN_id] = Whale_Tooth5_Nums_i;
	bm->VERTind[WHT_id][5][DEN_id] = Whale_Tooth6_Nums_i;
	bm->VERTind[WHT_id][6][DEN_id] = Whale_Tooth7_Nums_i;
	bm->VERTind[WHT_id][7][DEN_id] = Whale_Tooth8_Nums_i;
	bm->VERTind[WHT_id][8][DEN_id] = Whale_Tooth9_Nums_i;
	bm->VERTind[WHT_id][9][DEN_id] = Whale_Tooth10_Nums_i;

	bm->VERTind[WHS_id][0][SN_id] = Whale_Small1_StructN_i;
	bm->VERTind[WHS_id][1][SN_id] = Whale_Small2_StructN_i;
	bm->VERTind[WHS_id][2][SN_id] = Whale_Small3_StructN_i;
	bm->VERTind[WHS_id][3][SN_id] = Whale_Small4_StructN_i;
	bm->VERTind[WHS_id][4][SN_id] = Whale_Small5_StructN_i;
	bm->VERTind[WHS_id][5][SN_id] = Whale_Small6_StructN_i;
	bm->VERTind[WHS_id][6][SN_id] = Whale_Small7_StructN_i;
	bm->VERTind[WHS_id][7][SN_id] = Whale_Small8_StructN_i;
	bm->VERTind[WHS_id][8][SN_id] = Whale_Small9_StructN_i;
	bm->VERTind[WHS_id][9][SN_id] = Whale_Small10_StructN_i;
	bm->VERTind[WHS_id][0][RN_id] = Whale_Small1_ResN_i;
	bm->VERTind[WHS_id][1][RN_id] = Whale_Small2_ResN_i;
	bm->VERTind[WHS_id][2][RN_id] = Whale_Small3_ResN_i;
	bm->VERTind[WHS_id][3][RN_id] = Whale_Small4_ResN_i;
	bm->VERTind[WHS_id][4][RN_id] = Whale_Small5_ResN_i;
	bm->VERTind[WHS_id][5][RN_id] = Whale_Small6_ResN_i;
	bm->VERTind[WHS_id][6][RN_id] = Whale_Small7_ResN_i;
	bm->VERTind[WHS_id][7][RN_id] = Whale_Small8_ResN_i;
	bm->VERTind[WHS_id][8][RN_id] = Whale_Small9_ResN_i;
	bm->VERTind[WHS_id][9][RN_id] = Whale_Small10_ResN_i;
	bm->VERTind[WHS_id][0][DEN_id] = Whale_Small1_Nums_i;
	bm->VERTind[WHS_id][1][DEN_id] = Whale_Small2_Nums_i;
	bm->VERTind[WHS_id][2][DEN_id] = Whale_Small3_Nums_i;
	bm->VERTind[WHS_id][3][DEN_id] = Whale_Small4_Nums_i;
	bm->VERTind[WHS_id][4][DEN_id] = Whale_Small5_Nums_i;
	bm->VERTind[WHS_id][5][DEN_id] = Whale_Small6_Nums_i;
	bm->VERTind[WHS_id][6][DEN_id] = Whale_Small7_Nums_i;
	bm->VERTind[WHS_id][7][DEN_id] = Whale_Small8_Nums_i;
	bm->VERTind[WHS_id][8][DEN_id] = Whale_Small9_Nums_i;
	bm->VERTind[WHS_id][9][DEN_id] = Whale_Small10_Nums_i;

	/* Get indices to use in movement allocation routines */
	for(sp=0; sp<bm->K_num_vert_sp; sp++){
		/* Remember the indices for smallest and largest sizes of the current fish eaters */

		nage = (int)(bm->SP_prms[sp][age_mat_id] - 1);
		nmat = (int)(bm->SP_prms[sp][age_mat_id]);
		/* For the vertebrate eaters, set bounds on juvenile and adult size (upper and lower
		bounds on structural weight) so can determine which grey groups can fit through
		their gapes. */
		spMinMax[sp][0] = bm->VERTind[sp][0][SN_id];
		spMinMax[sp][1] = bm->VERTind[sp][nage][SN_id];
		spMinMax[sp][2] = bm->VERTind[sp][nmat][SN_id];
		spMinMax[sp][3] = bm->VERTind[sp][ncohorts-1][SN_id];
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
	bm->PREYid[PL_id] = Diatom_N_i;
	bm->PREYid[PS_id] = PicoPhytopl_N_i;
	bm->PREYid[DF_id] = DinoFlag_N_i;

	bm->PREYid[ZG_id] = Gelat_Zoo_N_i;
	//MOVEid[ZGmove_id] = Gelat_Zoo_N_i;

	InvertMOVEID[ZGguild_id][juv_id] = Gelat_Zoo_N_i;

	bm->PREYid[ZL_id] = Carniv_Zoo_N_i;
//	MOVEid[ZLmove_id] = Carniv_Zoo_N_i;

	InvertMOVEID[ZLguild_id][juv_id] = Carniv_Zoo_N_i;

	bm->PREYid[ZM_id] = Zoo_N_i;
//	MOVEid[ZMmove_id] = Zoo_N_i;
	InvertMOVEID[ZMguild_id][juv_id] = Zoo_N_i;

	bm->PREYid[ZS_id] = MicroZoo_N_i;
//	MOVEid[ZSmove_id] = MicroZoo_N_i;
	InvertMOVEID[ZSguild_id][juv_id] = MicroZoo_N_i;

	bm->PREYid[jCEP_id] = Cephalopod_N1_i;
//	MOVEid[jCEPmove_id] = Cephalopod_N1_i;
	InvertMOVEID[CEPguild_id][juv_id] = Cephalopod_N1_i;

	bm->PREYid[aCEP_id] = Cephalopod_N2_i;
//	MOVEid[aCEPmove_id] = Cephalopod_N2_i;
	InvertMOVEID[CEPguild_id][adult_id] = Cephalopod_N2_i;

	bm->PREYid[jPWN_id] = Prawn_N1_i;
//	MOVEid[jPWNmove_id] = Prawn_N1_i;
	InvertMOVEID[PWNguild_id][juv_id] = Prawn_N1_i;

	bm->PREYid[aPWN_id] = Prawn_N2_i;
//	MOVEid[aPWNmove_id] = Prawn_N2_i;
	InvertMOVEID[PWNguild_id][adult_id] = Prawn_N2_i;

	bm->PREYid[PB_id] = Pelag_Bact_N_i;
	bm->PREYid[BB_id] = Sed_Bact_N_i;

	bm->PREYid[BO_id] = Meiobenth_N_i;
	bm->PREYid[BD_id] = Deposit_Feeder_N_i;
	bm->PREYid[BC_id] = Benthic_Carniv_N_i;
	bm->PREYid[MB_id] = MicroPB_N_i;
	bm->PREYid[DL_id] = Lab_Det_N_i;
	bm->PREYid[DR_id] = Ref_Det_N_i;
	bm->PREYid[DC_id] = Carrion_N_i;

	epiPREYid[epiBFS_id] = bm->PREYid[BFS_id] = Filter_Shallow_N_i;
	epiPREYid[epiBFD_id] = bm->PREYid[BFD_id] = Filter_Deep_N_i;
	epiPREYid[epiBFF_id] = bm->PREYid[BFF_id] = Filter_Other_N_i;

	epiPREYid[epiBML_id] = bm->PREYid[BML_id] = Megazoobenthos_N_i;
//	MOVEid[BMLmove_id] = Megazoobenthos_N_i;
	InvertMOVEID[BMLguild_id][juv_id] = Megazoobenthos_N_i;

	epiPREYid[epiBMS_id] = bm->PREYid[BMS_id] = Macrobenth_Shallow_N_i;
	epiPREYid[epiBMD_id] = bm->PREYid[BMD_id] = Macrobenth_Deep_N_i;

	epiPREYid[epiSG_id] = bm->PREYid[SG_id] = Seagrass_N_i;
	epiPREYid[epiMA_id] = bm->PREYid[MA_id] = Macroalgae_N_i;
	epiPREYid[epiBG_id] = bm->PREYid[BG_id] = Benthic_grazer_N_i;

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
void setActiveFlag(MSEBoxModel *bm, FILE *llogfp)
{
	int ij = 0, checkdone = 0, sp = 0, chrt = 0, pij = 0, guild = 0, id = 0;
	int nvertsp = bm->K_num_vert_sp;

	/* First water column and sediment variables */
	for(ij=0; trnamelist[ij].name != NULL; ij++) {
        id = trIndex(bm->tinfo,bm->ntracer,trnamelist[ij].name);

		guild = -1;

		if(Bioflag[id]){
			/* Find out which groupis being checked */
			checkdone = 0;
			for(sp=0; sp<bm->K_num_vert_sp; sp++){
				if(!checkdone){
					for(chrt=0; chrt<bm->K_num_cohorts; chrt++){
						if(!checkdone){
							for(pij=SN_id; pij<DEN_id+1; pij++){
								if(id == bm->VERTind[sp][chrt][pij]){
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
					if(id == bm->PREYid[sp]){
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
			guild = -1;
			for(sp=0; sp<K_num_epi_prey; sp++){
				if(id == epiPREYid[sp]){
					guild = epiSPnid2guild[sp];
					break;
				}
			}

			if(guild == -1)
			{
				quit("biolsetup guild not found \n");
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
	int ij = 0, k = 0, n = 0, sp = 0, age_mat = 0, spmig = 0, flag_sp = 0, sp_stock_type = 0, 
		stock_id = 0, diff = 0, nreg = 0, ns = 0, sn = 0, rn = 0, den = 0, pid = 0, nid = 0, 
		mid = 0, sid = 0, relk = 0, maxij = 0, give_warn = 0, alert_msg = 0, fished_chrt = 0,
		cid = 0, spt = 0;
	int ncells = bm->nbox;
	//int totnum = bm->K_num_vert_sp + K_num_prey;	// Before added in NH3
	int totnum = bm->K_num_tot_sp + 1;	// The +1 is for DIN
	int nvertsp = bm->K_num_vert_sp;
	int ncohorts = bm->K_num_cohorts;
	int nstock = bm->K_num_stocks_per_sp;
	double sp_abund = 0, diffs = 0, sumstock = 0, regtot = 0;
	int fgIndex, cohort;

	/* Initialise size spectra parameters */
	bm->smallID = -1;
	bm->largeID = -1;
	bm->smallsize = MAXDOUBLE;
	bm->largesize = 0;

	/* Initialise local arrays */
	for(sp=0; sp<totnum; sp++){
		bm->totbiom[sp] = 0.0; //total biomass for each group.
		tot_SSB[sp] = 0.0;
		bm->totinitpop[sp] = 0.0;	//Array of overall (per species) virgin biomasses.


		for(nreg=0; nreg<bm->K_num_reg; nreg++){
			bm->initreg_prop[sp][nreg] = 0.0;	//Inital split of biomasses between reporting regions for biomass output.
			bm->lastreg_prop[sp][nreg] = 0.0;	//Inital split of biomasses between reporting regions for biomass output.
		}

		if(sp<bm->K_num_vert_sp){
			for(stock_id=0; stock_id<nstock; stock_id++)
				tot_yoy[sp][stock_id] = 0.0;
		}
	}

	/* Initialise VERTinfo array */
	for(sp=0; sp<nvertsp; sp++){
		for(ij=0; ij<2; ij++){
			bm->calcNstart[sp][ij] = 0;			//Array for storing pseudo recruit estimates
		}

		totden[sp][0] = 0;

		/* Initialise stock sums */
		for(n=0; n<ncohorts; n++){
			for(ij=0; ij<bm->K_num_stocks_per_sp; ij++){
				bm->stock_struct_prop[sp][n][ij] = 0.0; //Array of proportional stock structure (here so fisheries code can access for use in setting regional TACs.
			}
		}
	}

	/* Determine total biomass for each group */
	for(ij=0; ij<ncells; ij++){
		nreg = bm->regID[ij]; //ID for each box indicating which biomass reporting region it is in.

		if(bm->boxes[ij].type != BOUNDARY){
			diff = bm->wcnz - bm->boxes[ij].nz;
			for(k=0; k<bm->boxes[ij].nz; k++){	// loop through each layer in this box.
				relk = k + diff;
				for(n=0; n<ncohorts; n++){		// loop though each cohort (age class)
					for(sp=0; sp<bm->K_num_vert_sp; sp++){  /* Vertebrates */

						fished_chrt = (int)(bm->SP_prms[sp][Age95pcntV_id]);
						if(fished_chrt < (bm->K_num_cohorts/2))
							fished_chrt = (bm->K_num_cohorts/2);

						flag_sp = (int)(bm->SP_prms[sp][flag_id]);

						sn = bm->VERTind[sp][n][SN_id];
						rn = bm->VERTind[sp][n][RN_id];
						den = bm->VERTind[sp][n][DEN_id];
						bm->totbiom[sp] += (bm->boxes[ij].tr[k][sn]+bm->boxes[ij].tr[k][rn]) * bm->boxes[ij].tr[k][den];
						tot_SSB[sp] += (bm->FSPB[sp][n]*(bm->boxes[ij].tr[k][sn]+bm->boxes[ij].tr[k][rn]) * bm->boxes[ij].tr[k][den]);
						bm->initreg_prop[sp][nreg] += (bm->boxes[ij].tr[k][sn]+bm->boxes[ij].tr[k][rn]) * bm->boxes[ij].tr[k][den];

						/* Need to store target species biomass here so can be used in calculations for Dan Holland's
						   economically based effort model (movement code not executed before Economics done, so need
						   to do the first round of values here first, so don't just end up with zero values everywhere
						   and no valid effort allocation).
					     */
						spt = bm->SPtoCATid[sp];
						bm->targetspbiom[spt][ij] += (bm->boxes[ij].tr[k][sn]+bm->boxes[ij].tr[k][rn]) * bm->boxes[ij].tr[k][den];

						totden[sp][n] += bm->boxes[ij].tr[k][den];
						if(n == fished_chrt){
							bm->calcNstart[sp][hist_id] += bm->boxes[ij].tr[k][den];
						}

						/**/
						if(bm->debug && ((bm->debug > debug_stock) && (sp == bm->which_check))){
							fprintf(llogfp,"%s in %d-%d contribs %.16f to totden %e\n",
								bm->spNAME[sp], ij, k, bm->boxes[ij].tr[k][den], totden[sp][n]);
						}
						/**/

						/* Get initial young-of-the-year stock sizes - so can check
						for artifical reseeding */
						stock_id = -1;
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

						bm->stock_struct_prop[sp][n][stock_id] += bm->boxes[ij].tr[k][den];

						if	(
								bm->debug &&
								(
									(bm->debug == debug_stock) &&
									((sp == bm->which_check) || (sp == bm->move_check))
								)
							){
							fprintf
								(
									llogfp,
									"sp: %s, adding: %e, stock-%d: %e, totden: %e\n",
									bm->spNAME[sp],
									bm->boxes[ij].tr[k][den],
									stock_id,
									bm->stock_struct_prop[sp][n][stock_id],
									totden[sp][n]
								);
						}

						/* Starting YOY */
						if(!n)
							tot_yoy[sp][stock_id] +=
								(
									boxVERTpopratio[ij][k][sp][0][0] *
									(bm->boxes[ij].tr[k][sn]+bm->boxes[ij].tr[k][rn]) *
									bm->boxes[ij].tr[k][den]
								);
					}
				} // cohort loop


				for(n=0; n<aCEP_id; n++){			   /* Pelagic Invertebrates */
					pid = bm->PREYid[n];
					sid = 2*nvertsp + n;
					nid = bm->SPnid2guild[sid];
					bm->totbiom[nid] += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
					bm->initreg_prop[nid][nreg] += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
				}

				/* Target species biomasses for pelagic invertebrates - so can be used in Dan Holland code */
				pid = bm->PREYid[ZL_id];
				bm->targetspbiom[ZLcat_id][ij] += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
				pid = bm->PREYid[ZG_id];
				bm->targetspbiom[ZGcat_id][ij] += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;

				pid = bm->PREYid[PS_id];
				bm->totbiom[PSguild_id] += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
				bm->initreg_prop[PSguild_id][nreg] += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;

				pid = bm->PREYid[DF_id];
				bm->totbiom[DFguild_id] += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
				bm->initreg_prop[DFguild_id][nreg] += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;

				pid = bm->PREYid[PB_id];
				bm->totbiom[PBguild_id] += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
				bm->initreg_prop[PBguild_id][nreg] += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;

				/* Store cephalopod from each age groups of cephalopods as a single entry */
				flag_sp = (int)(bm->SP_prms[jCEPguild_id][flag_id]);
				if(flag_sp){
					pid = bm->PREYid[jCEP_id];
					bm->totbiom[CEPguild_id] += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
					bm->initreg_prop[CEPguild_id][nreg] += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
					bm->targetspbiom[CEPcat_id][ij] += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
				}

				flag_sp = (int)(bm->SP_prms[CEPguild_id][flag_id]);
				if(flag_sp){
					pid = bm->PREYid[aCEP_id];
					bm->totbiom[CEPguild_id] += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
					bm->initreg_prop[CEPguild_id][nreg] += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
					bm->targetspbiom[CEPcat_id][ij] += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
				}

				/* Store prawn from each age groups of cephalopods as a single entry */
				flag_sp = (int)(bm->SP_prms[jPWNguild_id][flag_id]);
				if(flag_sp){
					pid = bm->PREYid[jPWN_id];
					bm->totbiom[PWNguild_id] += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
					bm->initreg_prop[PWNguild_id][nreg] += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
					bm->targetspbiom[PWNcat_id][ij] += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
				}

				flag_sp = (int)(bm->SP_prms[PWNguild_id][flag_id]);
				if(flag_sp){
					pid = bm->PREYid[aPWN_id];
					bm->totbiom[PWNguild_id] += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
					bm->initreg_prop[PWNguild_id][nreg] += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
					bm->targetspbiom[PWNcat_id][ij] += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
				}

				pid = bm->PREYid[DC_id];			/* Discards from fisheries */
				bm->totbiom[DCguild_id] += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
				bm->initreg_prop[DCguild_id][nreg] += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;

				pid = NH3_i;			/* Water column DIN - use hardwired references as above and
									beyond dynamic numbers used for prey elsewhere in the code */
				nid = bm->DIN_id;
				bm->totbiom[nid] += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
				bm->initreg_prop[nid][nreg] += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;

				pid = NO3_i;
				nid = bm->DIN_id;
				bm->totbiom[nid] += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
				bm->initreg_prop[nid][nreg] += bm->boxes[ij].tr[k][pid] * bm->boxes[ij].dz[k] * bm->boxes[ij].area;
			} // layer loop

			for(k=0; k<bm->boxes[ij].sm.nz; k++){ // Loop through each sediment layer
				for(n=BO_id; n<BG_id; n++){			/* Benthic Invertebrates */
					pid = bm->PREYid[n];
					sid = 2*nvertsp + n;
					nid = bm->SPnid2guild[sid];
					cid = bm->SPtoCATid[nid];
					
					bm->totbiom[nid] += bm->boxes[ij].sm.tr[k][pid] * bm->boxes[ij].sm.dz[k] * bm->boxes[ij].area;
					bm->initreg_prop[nid][nreg] += bm->boxes[ij].sm.tr[k][pid] * bm->boxes[ij].sm.dz[k] * bm->boxes[ij].area;
					if( cid != Not_fished_id)
						bm->targetspbiom[cid][ij] += bm->boxes[ij].sm.tr[k][pid] * bm->boxes[ij].sm.dz[k] * bm->boxes[ij].area;
				}
				pid = bm->PREYid[BB_id];
				bm->totbiom[BBguild_id] += bm->boxes[ij].sm.tr[k][pid] * bm->boxes[ij].sm.dz[k] * bm->boxes[ij].area;
				bm->initreg_prop[BBguild_id][nreg] += bm->boxes[ij].sm.tr[k][pid] * bm->boxes[ij].sm.dz[k] * bm->boxes[ij].area;

				pid = bm->PREYid[DL_id];			/* Sediment labile detritus */
				bm->totbiom[DLguild_id] += bm->boxes[ij].sm.tr[k][pid] * bm->boxes[ij].sm.dz[k] * bm->boxes[ij].area;
				bm->initreg_prop[DLguild_id][nreg] += bm->boxes[ij].sm.tr[k][pid] * bm->boxes[ij].sm.dz[k] * bm->boxes[ij].area;

				pid = bm->PREYid[DR_id];			/* Sediment refractory detritus */
				bm->totbiom[DRguild_id] += bm->boxes[ij].sm.tr[k][pid] * bm->boxes[ij].sm.dz[k] * bm->boxes[ij].area;
				bm->initreg_prop[DRguild_id][nreg] += bm->boxes[ij].sm.tr[k][pid] * bm->boxes[ij].sm.dz[k] * bm->boxes[ij].area;

				pid = bm->PREYid[DC_id];			/* Sediment carrion */
				bm->totbiom[DCguild_id] += bm->boxes[ij].sm.tr[k][pid] * bm->boxes[ij].sm.dz[k] * bm->boxes[ij].area;
				bm->initreg_prop[DCguild_id][nreg] += bm->boxes[ij].sm.tr[k][pid] * bm->boxes[ij].sm.dz[k] * bm->boxes[ij].area;
			} // Sediment layers
			for(n=BG_id; n<DL_id; n++){				/* Epibenthos */
				pid = bm->PREYid[n];
				sid = 2*nvertsp + n;
				nid = bm->SPnid2guild[sid];
				cid = bm->SPtoCATid[nid];

				bm->totbiom[nid] += bm->boxes[ij].epi[pid] * bm->boxes[ij].area;
				bm->initreg_prop[nid][nreg] += bm->boxes[ij].epi[pid] * bm->boxes[ij].area;
				if( cid != Not_fished_id)
					bm->targetspbiom[cid][ij] += bm->boxes[ij].epi[pid] * bm->boxes[ij].area;
			} //Epibenthos layers
		}
	}

	/* Determine average initial conditions for fish size */
	for(sp=0; sp<nvertsp; sp++){
		flag_sp = (int)(bm->SP_prms[sp][flag_id]);
		fished_chrt = (int)(bm->SP_prms[sp][Age95pcntV_id]);
		if(fished_chrt < (bm->K_num_cohorts/2))
			fished_chrt = (bm->K_num_cohorts/2);

		/* For those that haven't migrated in yet */
		/* Include any migration into the model after the model starts */
		age_mat = (int)(bm->SP_prms[sp][age_mat_id]);

		if( n < age_mat )
			mid = 0;
		else
			mid = 1;

		if(flag_sp){
			for(n=0; n<ncohorts; n++){
				sn = bm->VERTind[sp][n][SN_id];
				rn = bm->VERTind[sp][n][RN_id];
				den = bm->VERTind[sp][n][DEN_id];

				//fprintf(llogfp, "Doing %s-%d \n", bm->spNAME[sp], n);

				/* Initialise min and max */
				sizeMinMax[min_SN_id] = MAXDOUBLE; // Minimum SN
				sizeMinMax[max_SN_id] = 0;		 // Maximum SN
				sizeMinMax[min_RN_id] = MAXDOUBLE; // Minimum RN
				sizeMinMax[max_RN_id] = 0;		 // Maximum RN

				/* Initialise abundance */
				sp_abund = 0;

				for(ij=0; ij<ncells; ij++){
					if(bm->boxes[ij].type != BOUNDARY){
						for(k=0; k<bm->boxes[ij].nz; k++){
							sp_abund += bm->boxes[ij].tr[k][den];

							if(bm->boxes[ij].tr[k][den] > bm->min_dens){
								/* Check minimum SN */
								if(bm->boxes[ij].tr[k][sn] < sizeMinMax[min_SN_id])
									sizeMinMax[min_SN_id] = bm->boxes[ij].tr[k][sn];
								/* Check maximum SN */
								if(bm->boxes[ij].tr[k][sn] > sizeMinMax[max_SN_id])
									sizeMinMax[max_SN_id] = bm->boxes[ij].tr[k][sn];
								/* Check minimum RN */
								if(bm->boxes[ij].tr[k][rn] < sizeMinMax[min_RN_id])
									sizeMinMax[min_RN_id] = bm->boxes[ij].tr[k][rn];
								/* Check maximum RN */
								if(bm->boxes[ij].tr[k][rn] > sizeMinMax[max_RN_id])
									sizeMinMax[max_RN_id] = bm->boxes[ij].tr[k][rn];
							}
							/**
							if(bm->debug && ((bm->debug > debug_stock) && (sp == bm->which_check))){
								fprintf(llogfp,"SN-%d: %e RN-%d %e DEN-%d %e\n",
									n, bm->boxes[ij].tr[k][sn], n, bm->boxes[ij].tr[k][rn], n, bm->boxes[ij].tr[k][den]);
							}
							**/
						}
					}
				}

				spmig = sp;
				for(k=0; k<3; k++){
					bm->totbiom[sp] += MigrateIO[sp][mid][k][FSM_id] * (Migration[sp][k][n][DEN_id] * (Migration[sp][k][n][SN_id] + Migration[sp][k][n][RN_id]));
					sp_abund += Migration[sp][k][n][DEN_id];

					if(n == fished_chrt){
						bm->calcNstart[sp][hist_id] += MigrateIO[sp][mid][k][FSM_id] * (Migration[sp][k][n][DEN_id] * (Migration[sp][k][n][SN_id] + Migration[sp][k][n][RN_id]));
					}

					if(Migration[spmig][k][n][DEN_id] > bm->min_dens){

						if(bm->debug && ((bm->debug > debug_stock) && (sp == bm->which_check))){
							fprintf(llogfp,"mig %d, MigSN-%d: %e (min: %e, max: %e) MigRN-%d %e MigDEN-%d %e\n",
								k, n, Migration[spmig][k][n][SN_id], sizeMinMax[min_SN_id], sizeMinMax[max_SN_id], n, Migration[spmig][k][n][RN_id], n, Migration[spmig][k][n][DEN_id]);
						}

						/* Check minimum SN */
						if(Migration[spmig][k][n][SN_id]  < sizeMinMax[min_SN_id])
							sizeMinMax[min_SN_id] = Migration[spmig][k][n][SN_id];
						/* Check maximum SN */
						if(Migration[spmig][k][n][SN_id] > sizeMinMax[max_SN_id])
							sizeMinMax[max_SN_id] = Migration[spmig][k][n][SN_id];
						/* Check minimum RN */
						if(Migration[spmig][k][n][RN_id] < sizeMinMax[min_RN_id])
							sizeMinMax[min_RN_id] = Migration[spmig][k][n][RN_id];
						/* Check maximum RN */
						if(Migration[spmig][k][n][RN_id] > sizeMinMax[max_RN_id])
							sizeMinMax[max_RN_id] = Migration[spmig][k][n][RN_id];
					}

					/**
					if(bm->debug && ((bm->debug > debug_stock) && (sp == bm->which_check))){
						fprintf(llogfp,"mig %d, MigSN-%d: %e MigRN-%d %e MigDEN-%d %e\n",
							k, n, Migration[spmig][k][n][SN_id], n, Migration[spmig][k][n][RN_id], n, Migration[spmig][k][n][DEN_id]);
					}
					**/

				}

				/* Check here to see if numbers are very small */
				if(flag_sp && sizeMinMax[min_SN_id] < buffer_rounding){
					warn("inital size of %s-SN is VERY small: %e;\n", bm->spNAME[sp], sizeMinMax[min_SN_id], n);
					fprintf(llogfp,"inital size of %s-SN is VERY small: %e (cohort (%d)\n", bm->spNAME[sp], sizeMinMax[min_SN_id], n);
				}
				if(flag_sp && sizeMinMax[min_RN_id] < buffer_rounding ){
					warn("inital size of %s-RN is VERY small: %e;\n", bm->spNAME[sp], sizeMinMax[min_RN_id], n);
					fprintf(llogfp,"inital size of %s-RN is VERY small: %e (cohort (%d)\n", bm->spNAME[sp], sizeMinMax[min_RN_id], n);
				}

				/* Use 10000 to arbitrate the check here as numbers involved
				   are huge when dealing with MAXDOUBLE */
				if(flag_sp && sizeMinMax[min_SN_id] > MAXDOUBLE / 3.0){
					warn("inital size of %s-SN is VERY large: %e (cohort %d)\n", bm->spNAME[sp], sizeMinMax[min_SN_id], n);
					fprintf(llogfp,"inital size of %s-SN is VERY large: %e (cohort (%d)\n", bm->spNAME[sp], sizeMinMax[min_SN_id], n);
				}
				if(flag_sp && sizeMinMax[min_RN_id] > MAXDOUBLE / 3.0 ){
					warn("inital size of %s-RN is VERY large: %e (cohort (%d)\n", bm->spNAME[sp], sizeMinMax[min_RN_id], n);
					fprintf(llogfp,"inital size of %s-RN is VERY large: %e (cohort (%d)\n", bm->spNAME[sp], sizeMinMax[min_RN_id], n);
				}

				/* Store final results - including average size for each cohort of species */
				initVERTinfo[sp][n][DEN_id] = sp_abund;
				initVERTinfo[sp][n][SN_id] = (sizeMinMax[min_SN_id] + sizeMinMax[max_SN_id]) / 2.0;
				initVERTinfo[sp][n][RN_id] = (sizeMinMax[min_RN_id] + sizeMinMax[max_RN_id]) / 2.0;

				/* Store population sizes */
				if(fishtest){
					VERTabund_check[sp][n] = totden[sp][n];
				}

				/* Get size spectra info - in kg */
				if(flag_sp && (n == (ncohorts - 1))){
					if((initVERTinfo[sp][n][SN_id]+initVERTinfo[sp][n][RN_id]) < bm->smallsize){
						bm->smallID = sp;
						bm->smallsize = (initVERTinfo[sp][n][SN_id]+initVERTinfo[sp][n][RN_id]);
					}
					if((initVERTinfo[sp][n][SN_id]+initVERTinfo[sp][n][RN_id]) > bm->largesize){
						bm->largeID = sp;
						bm->largesize = initVERTinfo[sp][n][SN_id]+initVERTinfo[sp][n][RN_id];
					}
				}

				/* Also normalise stock structure for recruitment reseeding check below */
				maxij = (int)(bm->SP_prms[sp][numstock_id]);
				for(ij=0; ij<maxij; ij++){
					bm->stock_struct_prop[sp][n][ij] = bm->stock_struct_prop[sp][n][ij] / (totden[sp][n] + small);
				}
			}
		}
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

	for(sp=0; sp<nvertsp; sp++){
		bm->calcNstart[sp][expect_id] = bm->calcNstart[sp][hist_id];

		if(verbose)
			fprintf(llogfp,"%s has startN = %e\n", bm->spNAME[sp], bm->calcNstart[sp][hist_id]);

		/* If going to skip biology while debugging fisheries */
		if(bm->flag_skip_biol){
			bm->SP_prms[sp][calcupdate_date_id] = 0;
			bm->calcFnum[sp][hist_id] = 0.2 * bm->calcNstart[sp][hist_id];
			bm->calcFnum[sp][expect_id] = bm->calcFnum[sp][hist_id];

			bm->calcMnum[sp][hist_id] = 0.2 * bm->calcNstart[sp][hist_id];
			bm->calcMnum[sp][expect_id] = bm->calcMnum[sp][hist_id];
		}
	}

	/* Output name of smallest and largest vertebrates */
	fprintf(llogfp,"%s is smallest vertebrate (at %e kg) - SN: %e, RN: %e\n",
		bm->spNAME[bm->smallID], bm->smallsize * bm->X_CN * mg_2_kg, initVERTinfo[bm->smallID][bm->K_num_cohorts-1][SN_id], initVERTinfo[bm->smallID][bm->K_num_cohorts-1][RN_id]);
	printf("%s is smallest vertebrate (at %e kg)\n", bm->spNAME[bm->smallID], bm->smallsize * bm->X_CN * mg_2_kg);
	fprintf(llogfp,"%s is largest vertebrate (at %e kg) - SN: %e, RN: %e\n",
		bm->spNAME[bm->largeID], bm->largesize * bm->X_CN * mg_2_kg, initVERTinfo[bm->largeID][bm->K_num_cohorts-1][SN_id], initVERTinfo[bm->largeID][bm->K_num_cohorts-1][RN_id]);
	printf("%s is largest vertebrate (at %e kg)\n", bm->spNAME[bm->largeID], bm->largesize * bm->X_CN * mg_2_kg);

	spmig = -1;
	for(fgIndex = 0; fgIndex < bm->K_num_tot_sp; fgIndex++)
	{	
		if(FunctGroupArray[fgIndex].isVertebrate == FALSE && FunctGroupArray[fgIndex].isVerticalMigrator == TRUE)
		{
			for(cohort = 0; cohort < FunctGroupArray[fgIndex].numCohorts; cohort++)
			{
				if(FunctGroupArray[fgIndex].sp_geo_move == FALSE)
					continue;

				for(k=0; k<3; k++){
					bm->totbiom[fgIndex] += MigrateIO[fgIndex][cohort][k][FSM_id] * Migration[fgIndex][k][cohort][DEN_id];
				}
			}
		}
	}

	//for(mid=0; mid<bm->K_num_invmig; mid++){
	//	/* Include any invertebrate migration into the model after the model starts */
	//	n = 0;
	//	sp = bm->SPmove2guild[mid];
	//	switch(mid){
	//	case ZGmove_id: /* Getlatinous zooplankton */
	//	case ZMmove_id: /* Mesozooplankton */
	//	case ZSmove_id: /* Microzooplankton */
	//		continue;
	//		break;
	//	case ZLmove_id: /* Large zooplankton (e.g. krill) */
	//		//spmig = ZLmigrate_id;
	//		spmig = ZLguild_id;
	//		break;
	//	case jCEPmove_id: /* Cephalopods (e.g. squid) */
	//		//spmig = CEPmigrate_id;
	//		spmig = CEPguild_id;
	//		break;
	//	case aCEPmove_id:
	//		//spmig = CEPmigrate_id;
	//		spmig = CEPguild_id;
	//		n = 1;
	//		break;
	//	case jPWNmove_id: /* Prawns */
	//		//spmig = PWNmigrate_id;
	//		spmig = PWNguild_id;
	//		break;
	//	case aPWNmove_id:
	//		//spmig = PWNmigrate_id;
	//		spmig = PWNguild_id;
	//		n = 1;
	//		break;
	//	case BMLmove_id: /* Megazoobenthos */
	//		//spmig = BMLmigrate_id;
	//		spmig = BMLguild_id;
	//		break;
	//	default:
	//		quit("No such migratory invertebrate defined - how did it get here in the virgin biomass calculation?\n");
	//		break;
	//	}

	//	for(k=0; k<3; k++){
	//		bm->totbiom[sp] += MigrateIO[spmig][n][k][FSM_id] * Migration[spmig][k][n][DEN_id];
	//	}
	//}

	/* Initial total population size */
	tot_model_area = 0.0;
	for(ij=0; ij<ncells; ij++)
		tot_model_area += bm->boxes[ij].area;

	for(sp=0; sp<totnum; sp++){
		bm->totinitpop[sp] = bm->totbiom[sp];
		if(sp < bm->K_num_tot_sp)
			bm->estinitpop[sp] = bm->totbiom[sp];
		if(sp<DLguild_id)
			flag_sp = (int)(bm->SP_prms[sp][flag_id]);
		else
			flag_sp = 1;
		if((sp < DLsedguild_id|| sp > jPWNguild_id) && flag_sp){
			fprintf(llogfp, "Time: %e, species %s virgin biomass is %f t\n",
				bm->dayt, bm->spNAME[sp], bm->totinitpop[sp] * bm->X_CN * mg_2_tonne);
		}

		/** Regional contributions **/
		/* As no migrators considered for the regional proportions - as yet - then
		   sum here as regtot may not equal totbiom (which includes migrators)
		*/
		regtot = 0;
		for(nreg=0; nreg<bm->K_num_reg; nreg++){
			regtot += bm->initreg_prop[sp][nreg];
		}
		/* Make reg_prop trully proportions */
		for(nreg=0; nreg<bm->K_num_reg; nreg++){
			bm->initreg_prop[sp][nreg] = bm->initreg_prop[sp][nreg] / (regtot + small);
		}
		if(bm->manage_reg){
			if(bm->lastreg_prop[sp][nreg] < 1000000000000.0){		// So can have regions where no TAC used
				for(nreg=0; nreg<bm->K_num_reg; nreg++){
					bm->initreg_prop[sp][nreg] = bm->initreg_prop[sp][nreg] / (regtot + small);
				}
			}
		}
	}

	/* Check for artifical stock reseeding in horizontal recruitment distributions */
	for(sp=0; sp<bm->K_num_vert_sp; sp++){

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
				diffs = fabs(init_stock_struct_prop[sp][0][ij] - bm->stock_struct_prop[sp][0][ij]);
				if(diffs > buffer_rounding){
					give_warn = 1;
					warn("initBiology: %s stock %d (of %d) would have recruit contrib %.12f, but stock prop is %.12f\n",
						bm->spNAME[sp], ij, maxij, init_stock_struct_prop[sp][0][ij], bm->stock_struct_prop[sp][0][ij]);
				}
				sumstock += bm->stock_struct_prop[sp][0][ij];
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
				warn("initBiology: Renormalising %s recruit_hdistrib as entered values would cause artifical reseeding of stocks\n", bm->spNAME[sp]);
				for(ij=0; ij<bm->nbox; ij++){
					if(bm->boxes[ij].type != BOUNDARY){
						stock_id = bm->stock_struct[ij][sp] - 1;
						bm->recruit_hdistrib[ij][sp] = bm->recruit_hdistrib[ij][sp] * bm->stock_struct_prop[sp][0][stock_id] / (init_stock_struct_prop[sp][0][stock_id] + small);
					}
				}
			}

			if(alert_msg){
				warn("initBiology: %s has migrants outside model domain at model start so can't perform artifical reseeding preventative check.\n", bm->spNAME[sp]);
				warn("initBiology: This is probably not an issue, but if you are having troubles with %s check recruit_hdistrib.\n", bm->spNAME[sp]);
			}

			/** Recaste recruit_hdistrib so that can assume that internal sum of proportions for boxes
			   covered by the stock sums to 1
			**/
			maxij = (int)(bm->SP_prms[sp][numstock_id]);
			for(ns=0; ns<maxij; ns++){
				sumstock = 0;
				/* Get current total across internal boxes */
				for(ij=0; ij<bm->nbox; ij++){
					if(bm->boxes[ij].type != BOUNDARY){
						stock_id = bm->stock_struct[ij][sp] - 1;
						if(stock_id == ns){
							sumstock += bm->recruit_hdistrib[ij][sp];
						}
					}
				}

				/* Rescale if necessary - only deal with < 1 case as can't
				   sum > 1 as overall sum = 1 checked on read-in
				*/
				diffs = fabs(sumstock - 1);
				if(diffs > buffer_rounding){
					for(ij=0; ij<bm->nbox; ij++){
						if(bm->boxes[ij].type != BOUNDARY){
							stock_id = bm->stock_struct[ij][sp] - 1;
							if(stock_id == ns){
								bm->recruit_hdistrib[ij][sp] = (1.0 / (sumstock + small)) * bm->recruit_hdistrib[ij][sp];
							}
						}
					}
				}
			}
		}
	}

	return;
}

/* Array initialisation ******************************************************************//**
 *
 *	Initialise parameter arrays
 */
void InitialiseArrays(MSEBoxModel *bm)
{
	int sp, i, b, nummigsp;

	if( verbose > 0)
		printf("Initialise biological arrays\n");

	nummigsp = bm->K_num_vert_sp + K_num_migrating_inverts;

	for(sp=0; sp<bm->K_num_tot_sp; sp++){
		for(b=0; b<bm->K_num_reg; b++){
			bm->reg_prop[sp][b] = 1.0 / bm->K_num_reg;
			bm->initreg_prop[sp][b] = 1.0 / bm->K_num_reg;
		}
		if(((sp < BFSguild_id) || (sp > BMSguild_id)) && (sp != MAguild_id) && (sp != SGguild_id))
			bm->SP_prms[sp][isepiben_id] = 0;
		else
			bm->SP_prms[sp][isepiben_id] = 1;

	}

	for(sp=0; sp<K_num_sed_type; sp++){
		for(i=0; i<BEDchange_max_num; i++){
			BEDchange[sp][i][0] = 0;
			BEDchange[sp][i][1] = 1.0;
			BEDchange[sp][i][2] = 1.0;
		}
	}

	return;
}

/* Memory rationalisation ************************************************************/
void FreeBiolParamArrays(MSEBoxModel *bm)
/* Free memory for those parameter arrays no longer needed (as allocated
to species/time/cohort specific entries of larger arrays in the main setup code) */
{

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
		printf("Freeing habitat for inverts\n");

	/*d_free1d(habitat_BFSi);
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
	*/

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

	if(bm->K_num_stocks_per_sp > 1)
		d_free1d(regIDi);

	return;
}

/* Parameter reading **********************************************************************/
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
double  readValue(int localecotest, int non_reg, FILE *infile, int entry_type, char *valueName)
{
	double	value = 0, base = 0, diff = 0;
    char	ch,  buf[200], seps[] = " ,\t\n";
    char	*varstr, *valuestr;
    int		buflen = 200;

   /* Loop for all lines */
    fseek(infile, 0L, 0);
    while (fgets(buf, buflen, infile) != NULL) {
		ch = buf[0];
		if ( (
				ch != '#') && (ch != ' ') &&
				(ch != '\n')&& (ch != '\t')
			)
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

/**  This routine reads all parameters of the ecological models
 *
 *  Input:  char *filename: pointer to constant filename
 *
 */
int readModelBioParameter(MSEBoxModel *bm, char *filename)
{
	FILE	*infile;
	double  numsec = 86400.0;		/* number of seconds in a day */
	int  counter = 0;					/* spare counter for use when reading in arrays */
	int  numbox = bm->nbox;
	int  numlayer = bm->wcnz;
	int  invcohort = bm->K_num_invcohorts;
	int  sp = 0 , verifcounter = 0, i = 0;
	double nset = 0, base = 0, diff = 0;

	// Allocate the arrays.
	AllocateArrays(bm);

	// Set up the parameter string array.
	// This is used to find parameters in the input file.

	setupParamStrings();

	ecol_setUpTagStruct();

	// Open the file.
	if ((infile = fopen(filename, "rt")) == NULL)
	{
	  fprintf(stderr, "Cannot open biological input file. \n");
	  return FALSE;
	}
	/** Flags and switches **********************************************************************************************/

	/* Flags and switches determining set-up and recording */
	printf("Biological parameter file loading\n");
	printf("0                                 100\n");
	printf("**");
	fflush(stdout);

	bm->ecotest = (int) readValue(bm->ecotest, 1, infile, no_checking, "ecotest");
	bm->do_availflag = (int) readValue(bm->ecotest, 1, infile, binary_check, "availflag");
	bm->flagrandom	=(int) readValue(bm->ecotest, 1, infile, binary_check, "flagrandom");

	readin_popratio = (int) readValue(bm->ecotest, 1, infile, no_checking, "readin_popratio");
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
	bm->flaglightopt = (int) readValue(bm->ecotest, 1, infile, integer_check, "flaglightopt");
	bm->flagmodeltemp = (int) readValue(bm->ecotest, 1, infile, integer_check, "flagmodeltemp");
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

	/*
		Read in the speciesParamters
	*/
	checkFlags = AllocInit1DArrayInt(bm->K_num_tot_sp, 0);
	printf("Reading the species parameters data\n");

	for(i = 0; i < numSpeciesParams; i++)
	{
		ecol_readSpeciesParam(bm, infile, speciesParamStructArray[i].paramID, speciesParamStructArray[i].tag);
	}
	
	

	// Calculate the number of active functional groups.
	bm->num_active_funcGroups = 0;
	for(i = 0; i < bm->K_num_vert_sp; i++)
		if(bm->SP_prms[i][flag_id] == TRUE)
			bm->num_active_funcGroups++;

	free(checkFlags);

	printf("**");
	at_readParams
		(
			bm,
			infile,
			0,
			numEcologyParams - numEcologyStockParams,
			EcologyParamStructArray,
			&ecolArrayStrings,
			&ecolArrayHashSize,
			"atEcolsetup"
			);

	gen_nut_case = bm->flagnut;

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
	bm->flaghabdepend = (int) readValue(bm->ecotest, 1, infile, binary_check, "flaghabdepend");
	bm->flagtempdepend = (int) readValue(bm->ecotest, 1, infile, integer_check, "flagtempdepend");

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
		quit("Code assumes maximum number of migrations is 3 per age group - as all thats read in from biol.prm file\n");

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


	printf("**");
	fflush(stdout);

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
	bm->X_CN = readValue(bm->ecotest, 1, infile, no_checking, "X_CN");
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
	/*Vchange_max_num = Schange_max_num;
	if(Tchange_max_num > Vchange_max_num)
		Vchange_max_num = Tchange_max_num;
		*/

	Vchange_max_num = max(Schange_max_num, Tchange_max_num);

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
	fflush(stdout);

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


	printf("**");
	fflush(stdout);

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


	k_migslow = readValue(bm->ecotest, 1, infile, no_checking, "k_migslow");

	printf("**");
	fflush(stdout);



	/* Numbers of migrating groups beginning outside model domain */
	counter = K_num_inv_move;
	readkeyprm_darray_checked(infile, no_checking, KMIGa_INVERT, &KMIGa_INVERTi, &counter, K_num_inv_move);

	/** Feeding and growth **********************************************************************************************/

	/* Fish body form and aging details */
	X_RS = readValue(bm->ecotest, 1, infile, no_checking, "X_RS");
	Kthresh1 = readValue(bm->ecotest, 1, infile, no_checking, "Kthresh1");
	Kthresh2 = readValue(bm->ecotest, 1, infile, no_checking, "Kthresh1");
	KHTD = readValue(bm->ecotest, 1, infile, no_checking, "KHTD");
	KHTI = readValue(bm->ecotest, 1, infile, no_checking, "KHTI");

/* Food preferences and availabilty */
	counter = bm->K_num_tot_sp;


	printf("**");
	fflush(stdout);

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

	bm->p_BFDsplit = (int) readValue(bm->ecotest, 1, infile, no_checking, "p_BFDsplit");
	bm->p_BMDsplit = (int) readValue(bm->ecotest, 1, infile, no_checking, "p_BMDsplit");


	printf("**");
	fflush(stdout);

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
	fflush(stdout);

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
	bm->SP_prms[PWNguild_id][KLP_id] = KLP_BMS;
	bm->SP_prms[BMDguild_id][KLP_id] = KLP_BMS;
	bm->SP_prms[BMLguild_id][KLP_id] = KLP_BMS;
	bm->SP_prms[BMSguild_id][KLP_id] = KLP_BMS;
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
	bm->SP_prms[PWNguild_id][KUP_id] = KUP_BMS;
	bm->SP_prms[BMDguild_id][KUP_id] = KUP_BMS;
	bm->SP_prms[BMLguild_id][KUP_id] = KUP_BMS;
	bm->SP_prms[BMSguild_id][KUP_id] = KUP_BMS;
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
	bm->PWN_sn = readValue(bm->ecotest, 1, infile, no_checking, "PWN_sn");
	bm->jPWN_sn = readValue(bm->ecotest, 1, infile, no_checking, "jPWN_sn");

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

	printf("**");
	fflush(stdout);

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



	printf("**");
	fflush(stdout);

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



	/* In case need temperature dependent efficiencies store original values */
	for(sp=0; sp<bm->K_num_vert_sp; sp++){
		bm->SP_prms[sp][E1orig_id] = bm->SP_prms[sp][E1_id];
		bm->SP_prms[sp][E2orig_id] = bm->SP_prms[sp][E2_id];
		bm->SP_prms[sp][E3orig_id] = bm->SP_prms[sp][E3_id];
		bm->SP_prms[sp][E4orig_id] = bm->SP_prms[sp][E4_id];
	}


	printf("**");
	fflush(stdout);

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

	bm->SP_prms[jCEPguild_id][jmL_T15_id] = bm->SP_prms[jCEPguild_id][mL_T15_id];
	bm->SP_prms[jPWNguild_id][jmL_T15_id] = bm->SP_prms[jPWNguild_id][mL_T15_id];


/* Quadratic mortality */
	bm->SP_prms[jCEPguild_id][jmQ_T15_id] = bm->SP_prms[jCEPguild_id][mQ_T15_id];
	bm->SP_prms[jPWNguild_id][jmQ_T15_id] = bm->SP_prms[jPWNguild_id][mQ_T15_id];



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
	fflush(stdout);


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

	printf("**");
	fflush(stdout);

/* Age class of maturity */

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
	bm->SP_prms[MBguild_id][age_mat_id]  = 1;
	bm->SP_prms[ZLguild_id][age_mat_id]  = 1;

	readkeyprm_darray_checked(infile, no_checking, Time_Age_CEP, &Time_Age_CEPi, &invcohort, bm->K_num_invcohorts);
	readkeyprm_darray_checked(infile, no_checking, Time_Age_PWN, &Time_Age_PWNi, &invcohort, bm->K_num_invcohorts);

/* Spawning season */

	readkeyprm_darray_checked(infile, integer_check, Time_Spawn_CEP, &Time_Spawn_CEPi, &invcohort, bm->K_num_invcohorts);
	readkeyprm_darray_checked(infile, integer_check, Time_Spawn_PWN, &Time_Spawn_PWNi, &invcohort, bm->K_num_invcohorts);

/* Distribution of recruits within recruitment period */
	rec_m = readValue(bm->ecotest, 1, infile, no_checking, "rec_m");
	rec_sigma = readValue(bm->ecotest, 1, infile, no_checking, "rec_sigma");

	bm->recruitRange = readValue(bm->ecotest, 1, infile, no_checking, "recruitRange");
	bm->recruitRangeFlat = readValue(bm->ecotest, 1, infile, no_checking, "recruitRangeFlat");

	//TODO: Check if these can be loaded using readDietAval

	bm->SP_prms[CEPguild_id][KDENR_id] = readValue(bm->ecotest, 1, infile, no_checking, "KDENR_CEP");
	bm->SP_prms[PWNguild_id][KDENR_id] = readValue(bm->ecotest, 1, infile, no_checking, "KDENR_PWN");

	printf("**");
	fflush(stdout);

/* Primary production dependent recruitment */
	bm->SP_prms[CEPguild_id][PP_id] = readValue(bm->ecotest, 1, infile, no_checking, "PP_CEP");
	bm->SP_prms[PWNguild_id][PP_id] = readValue(bm->ecotest, 1, infile, no_checking, "PP_PWN");

	ref_chl = readValue(bm->ecotest, 1, infile, no_checking, "ref_chl");

/* Ricker recruitment */

	bm->SP_prms[CEPguild_id][Ralpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "Ralpha_CEP");
	bm->SP_prms[PWNguild_id][Ralpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "Ralpha_PWN");

	bm->SP_prms[CEPguild_id][Rbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "Rbeta_CEP");
	bm->SP_prms[PWNguild_id][Rbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "Rbeta_PWN");

/* Beverton-Holt recruitment */
	bm->SP_prms[CEPguild_id][BHalpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHalpha_CEP");
	bm->SP_prms[PWNguild_id][BHalpha_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHalpha_PWN");


	bm->SP_prms[CEPguild_id][BHbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHbeta_CEP");
	bm->SP_prms[PWNguild_id][BHbeta_id] = readValue(bm->ecotest, 1, infile, no_checking, "BHbeta_PWN");


	/* Pulse dynamics for recruitment - e.g. recovery pulses */

	recover_trigger = readValue(bm->ecotest, 1, infile, no_checking, "recover_trigger");
	recover_span = readValue(bm->ecotest, 1, infile, no_checking, "recover_span");
	recover_subseq = readValue(bm->ecotest, 1, infile, no_checking, "recover_subseq");

	printf("**");
	fflush(stdout);

/* Prescribed recovery start time */


/* Log-normal random recruitment */
	lognorm_mu = readValue(bm->ecotest, 1, infile, no_checking, "lognorm_mu");
	lognorm_sigma = readValue(bm->ecotest, 1, infile, no_checking, "lognorm_sigma");

	bm->SP_prms[CEPguild_id][log_mult_id] = readValue(bm->ecotest, 1, infile, no_checking, "CEP_log_mult");
	bm->SP_prms[PWNguild_id][log_mult_id] = readValue(bm->ecotest, 1, infile, no_checking, "PWN_log_mult");


	if(bm->K_num_stocks_per_sp > 1){
		readkeyprm_darray_checked(infile, integer_check, regids, &regIDi, &numbox, bm->nbox);
	}

	printf("* done \n");

	printf("Checking the loaded biology data\n");


	fclose(infile);
	return TRUE;
}

/*********************************************************************************************************//**
 Checking for cryptic biomass hiding in the boundary boxes
 */
void boundary_check(MSEBoxModel *bm, FILE *llogfp)
{
	int b = 0, k = 0, n = 0;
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
	i_free1d(cover2guild);
	d_free4d(currentden);
	i_free2d(DIET_check);
	d_free4d(distribVERT_VERTICAL);
	d_free3d(distribINVERT_VERTICAL);
	d_free4d(distrib_VERTICAL);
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
	//i_free1d(MIGRATEid);
	d_free4d(Migration);
	d_free2d(MIGrecruit);
	d_free4d(newden);
	i_free2d(nSTOCK);
	d_free3d(num_recruits);
	d_free3d(num_recruits_old);
	d_free2d(preyamt);
	d_free1d(PREYinfo);
	d_free3d(prop_mig);
	d_free3d(pSTOCK);
	d_free2d(recSTOCK);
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
	d_free1d(sizeMinMax);
	d_free1d(sp_amt);
	i_free1d(Spawn_Now);
	i_free2d(spMinMax);
	i_free1d(spAGE_PREYid);
	i_free1d(spPREYid);
	d_free2d(spSTOCKprop);
	i_free1d(StartDay);
	i_free1d(StartDayOld);
	i_free2d(starve_vert);
	d_free2d(stock_prop);
	d_free2d(sumSTOCK);
	d_free2d(Tchange);
	d_free2d(tempdistrib);
	d_free3d(tempINVpopratio);
	d_free1d(totboxden);
	d_free2d(totden);
	d_free1d(tot_new_mat);
	d_free2d(totprop_mig);
	d_free2d(totrecruit);
	d_free1d(totroc);
	d_free1d(tot_SSB);
	d_free2d(tot_yoy);
	d_free1d(TotVERT);
	d_free3d(Vchange);
	i_free1d(Wrap);
	i_free1d(WrapOld);

	return;
}


/******************************************************************************
Routines to free pre-existing age distribution arrays
*/

void setupParamStrings()
{

	// Need to move this into a seperate function.
	paramStrings = (char **)c_alloc2d(25, tot_prms);

	sprintf(paramStrings[flag_id], "%s", "flag");
	sprintf(paramStrings[flagdem_id], "%s", "flagdem");
	sprintf(paramStrings[flagplankfish_id], "%s", "flagplankfish");
	sprintf(paramStrings[isbird_id], "%s", "isbird");
	sprintf(paramStrings[isshark_id], "%s", "isshark");
	sprintf(paramStrings[ismammal_id], "%s", "ismammal");
	sprintf(paramStrings[flagrecruit_id], "%s", "flagrecruit");
	sprintf(paramStrings[flagrecpeak_id], "%s", "flagrecpeak");
	sprintf(paramStrings[flaglocalrecruit_id], "%s", "flaglocalrecruit");
	sprintf(paramStrings[flagbearlive_id], "%s", "flagbearlive");
	sprintf(paramStrings[flagmother_id], "%s", "flagmother");
	sprintf(paramStrings[feed_while_spawn_id], "%s", "feed_while_spawn");
	sprintf(paramStrings[flagq10eff_id], "%s", "flagq10eff");
	sprintf(paramStrings[flagtempsensitive_id], "%s", "flagtempsensitive");
	sprintf(paramStrings[flagseperate_id], "%s", "flagseperate");

	sprintf(paramStrings[catcheater_id], "%s", "catcheater");

	sprintf(paramStrings[Kcov_juv_id], "%s", "Kcov_juv_");
	sprintf(paramStrings[Bcov_juv_id], "%s", "Bcov_juv_");
	sprintf(paramStrings[Kcov_ad_id], "%s", "Kcov_ad_");
	sprintf(paramStrings[Bcov_ad_id], "%s", "Bcov_ad_");
	sprintf(paramStrings[KL_id], "%s", "KL_");
	sprintf(paramStrings[KU_id], "%s", "KU_");
	sprintf(paramStrings[KWSR_id], "%s", "KWSR_");
	sprintf(paramStrings[KWRR_id], "%s", "KWRR_");
	sprintf(paramStrings[recover_start_id], "%s", "recover_start_");
	sprintf(paramStrings[recover_mult_id], "%s", "recover_mult_");
	sprintf(paramStrings[BHbeta_id], "%s", "BHbeta_");
	sprintf(paramStrings[BHalpha_id], "%s", "BHalpha_");
	sprintf(paramStrings[Rbeta_id], "%s", "Rbeta_");
	sprintf(paramStrings[Ralpha_id], "%s", "Ralpha_");
	sprintf(paramStrings[PP_id], "%s", "PP_");
	sprintf(paramStrings[hta_id], "%s", "hta_");
	sprintf(paramStrings[htb_id], "%s", "htb_");
	sprintf(paramStrings[pR_id], "%s", "pR_");

	sprintf(paramStrings[li_a_id], "%s", "li_a_");
	sprintf(paramStrings[li_b_id], "%s", "li_b_");
	sprintf(paramStrings[KA_id], "%s", "KA_");
	sprintf(paramStrings[KB_id], "%s", "KB_");

	sprintf(paramStrings[E1_id], "%s", "E_");
	sprintf(paramStrings[E2_id], "%s", "EPlant_");
	sprintf(paramStrings[E3_id], "%s", "EDL_");
	sprintf(paramStrings[E4_id], "%s", "EDR_");

	sprintf(paramStrings[KSPA_id], "%s", "KSPA_");
	sprintf(paramStrings[FSP_id], "%s", "FSP_");
	sprintf(paramStrings[AgeClassSize_id], "%s", "_AgeClassSize");
	sprintf(paramStrings[Recruit_Time_id], "%s", "_Recruit_Time");

	sprintf(paramStrings[Recruit_Period_id], "%s", "Recruit_Period_");
	sprintf(paramStrings[Time_Spawn_id], "%s", "_Time_Spawn");
	sprintf(paramStrings[spawn_period_id], "%s", "_spawn_period");
	sprintf(paramStrings[age_mat_id], "%s", "_age_mat");
	sprintf(paramStrings[FDMort_id], "%s", "FDM_");
	sprintf(paramStrings[FDG_id], "%s", "FDG_");

	sprintf(paramStrings[log_mult_id], "%s", "_log_mult");
	sprintf(paramStrings[min_spawn_temp_id], "%s", "_min_spawn_temp");
	sprintf(paramStrings[max_spawn_temp_id], "%s", "_max_spawn_temp");
	sprintf(paramStrings[min_move_temp_id], "%s", "_min_move_temp");
	sprintf(paramStrings[max_move_temp_id], "%s", "_max_move_temp");
	sprintf(paramStrings[predcase_id], "%s", "predcase_");

	sprintf(paramStrings[habitat_dependent_id], "%s", "_habdepend");
	sprintf(paramStrings[ddepend_move_id], "%s", "_ddepend_move");

	sprintf(paramStrings[mL_T15_id], "%s", "mL_");
	sprintf(paramStrings[jmL_T15_id], "%s", "jmL_");
	sprintf(paramStrings[mQ_T15_id], "%s", "mQ_");
	sprintf(paramStrings[jmQ_T15_id], "%s", "jmQ_");

	sprintf(paramStrings[vlb_id], "%s", "vlb_");
}
void AllocateArrays(MSEBoxModel *bm)
{
	int nvertsp = bm->K_num_vert_sp;
	//int nummigsp;
	int ncells = bm->nbox;
	int ninvmig = bm->K_num_invmig;
	//nummigsp = bm->K_num_vert_sp + K_num_migrating_inverts;

	//MigIOBox = AllocInit4DArrayDouble(nummigsp, 2, 3, ncells, 0.0);
	MigIOBox = AllocInit4DArrayDouble(bm->K_num_tot_sp, 2, 3, ncells, 0.0);
	//MigrateIO = AllocInit4DArrayDouble(num_mig_param, 3, 2, nummigsp, 0.0);

	MigrateIO = AllocInit4DArrayDouble(num_mig_param, 3, 2, bm->K_num_tot_sp, 0.0);

	/* Set vertebrate array values (i.e. populate the array with values, which are
	actual parameter values read in previously or defaults to be used if no
	parameters exist) */
	Init4DArrayDouble(bm->pSPVERTeat, bm->K_num_vert_sp, bm->K_num_vert_sp, 2, 2, 0.0);

	distribVERT_VERTICAL = AllocInit4DArrayDouble(nvertsp, 2, bm->wcnz, 2, 0.0);
	distrib_VERTICAL = AllocInit4DArrayDouble(bm->K_num_tot_sp, 2, bm->wcnz, 2, 0.0);

	recruit_vdistrib = AllocInit2DArrayDouble(nvertsp, bm->wcnz, 0.0);

	distribINVERT_VERTICAL = AllocInit3DArrayDouble(ninvmig, bm->wcnz, 2, 0.0);

	Init3DArrayDouble(bm->pSPageeat, bm->K_num_vert_sp, bm->K_num_cohorts, Not_age_specific_id, 0.0);

	KMIGa_i = AllocInit3DArrayDouble(3,bm->K_num_cohorts,bm->K_num_vert_sp, 0.0);

	pSTOCK = AllocInit3DArrayDouble(2, bm->K_num_stocks_per_sp, nvertsp, 1.0);
	KDENR = AllocInit2DArrayDouble(bm->K_num_stocks_per_sp, nvertsp, 0.0);
	recSTOCK  = AllocInit2DArrayDouble(bm->K_num_stocks_per_sp, nvertsp, 1.0);
}


void checkMigraionData(MSEBoxModel *bm, int speciesIndex, int param, int adultIndex)
{
	int sp;
	int counter;
	char str[200];

	counter = (int)(bm->SP_prms[speciesIndex][num_migrate_id]);

	// Check thge migration information.
	for(sp=0; sp<counter; sp++){
		if(MigrateIO[speciesIndex][adultIndex][sp][param] > MigrateIO[speciesIndex][adultIndex][sp][param])
		{
			sprintf(str,  "atBiology checkMigraionData(): you have %s eaving one year and returning the next. Note those beginning outside model domain not accounted for yet - need to add code for this.\n", bm->spNAME[speciesIndex]);
			warn(str);
		}
	}
}
/**
 *
 *	Check that all the input data was loaded correctly.
 *
 *
 */
void checkInputData(MSEBoxModel *bm, hash *arrayHashTablePtr)
{
	checkMigraionData(bm, ZLguild_id, Time_id, adult_id);
	checkMigraionData(bm, BMLguild_id, Time_id, adult_id);

	checkMigraionData(bm, CEPguild_id, Time_id, adult_id);
	checkMigraionData(bm, CEPguild_id, Time_id, juv_id);

	checkMigraionData(bm, PWNguild_id, Time_id, adult_id);
	checkMigraionData(bm, PWNguild_id, Time_id, juv_id);

	//checkHashTableData(bm);

	// Check that all the necessary keys were found in the file.
	//checkBiolArrayData(bm, arrayHashTablePtr);
}

/**
 *	This function is called to allocate arrays before the input file is read.
 *
 *
 *
 */
void preLoadArrayAllocation(MSEBoxModel *bm)
{
	size_t sizevar;  /* size of space needed for variables in a cell */
	int totalNumberVars,  totalNumberDiagVars,  totalNumberDynVars;

	totalNumberVars = 2*numwcvar+numepivar+numdiagvar+numfstatvar;
	totalNumberDynVars = 2*numwcvar+numepivar;
	totalNumberDiagVars = numdiagvar+numfstatvar;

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

}

/**
 *	This function is called to allocate arrays after the input file is read.
 *
 *
 *
 */
void postLoadArrayAllocation(MSEBoxModel *bm)
{
	int nlayer = bm->wcnz;
	int ncells = bm->nbox;
	int ntotsp = bm->K_num_tot_sp;
	int nvertsp = bm->K_num_vert_sp;
	int ncohorts = bm->K_num_cohorts;
	int nstock = bm->K_num_stocks_per_sp;
	int i, ninvmig, ninvcohort, nummigsp, nprey;

	/* Indices needed to define array size */
	i = 2*bm->K_num_vert_sp + K_num_prey;
	ninvmig = bm->K_num_invmig;
	ninvcohort = bm->K_num_invcohorts;
	nummigsp = bm->K_num_vert_sp + K_num_migrating_inverts;
	nprey = nprey_id;   // Number of Invertebrate prey + detritus and availfish

	/* Allocate memory for vertebrate parameter arrays */
	/* Setup all arrays for vertebrate processes */
	VERTabund_check = AllocInit2DArrayDouble(ncohorts, nvertsp, 0.0);
	VERTdead = AllocInit2DArrayDouble(ncohorts, nvertsp, 0.0);

	VERTembryo = AllocInit2DArrayDouble(nstock,nvertsp, 0.0);
	VERTembryoOld = AllocInit2DArrayDouble(nstock,nvertsp, 0.0);
	VERTfoodAnim = AllocInit2DArrayDouble(ncohorts, ncells, 0.0);
	VERTfoodPlant = AllocInit2DArrayDouble(ncohorts, ncells, 0.0);
	VERTfoodDead = AllocInit2DArrayDouble(ncohorts, ncells, 0.0);
	VERTgrazeLive = AllocInit2DArrayDouble(ncohorts, nvertsp, 0.0);
	VERTgrow = AllocInit3DArrayDouble(2, ncohorts, nvertsp, 0.0);
	bm->VERTind = AllocInit3DArrayInt(3, ncohorts, nvertsp, 0);
	VERTinfo = AllocInit3DArrayDouble(3, ncohorts, nvertsp, 0.0);

	/* Set up arrays for migration out of model domain; total system state;
	other vertebrate state info, processes, and reproduction parameters.
	*/

	/* Arrays - listed in alphabetical order for ease of access */
	adults_spawning = (double *)d_alloc1d(nstock);

	Age_Now = AllocInit1DArrayInt(nvertsp, 0);
	AGEnewden = AllocInit4DArrayDouble(ncells, nlayer, ncohorts, nvertsp, 0.0);
	AGE_stock_struct_prop = (double ***)d_alloc3d(nstock, ncohorts, nvertsp);

	bm->agingVERT = AllocInit4DArrayDouble(3, nstock, ncohorts, nvertsp, 0.0);
	bm->agingMIG = AllocInit2DArrayDouble(ncohorts, nvertsp, 0.0);

	// No initial values are set. These are set in InitiliseArrays.
	BEDchange = (double ***)d_alloc3d(3, BEDchange_max_num, K_num_sed_type);


	BED_scale = AllocInit1DArrayDouble(K_num_sed_type, 1.0);

	boxden = AllocInit2DArrayDouble(ncohorts, ncells, 0.0);
	boxVERTpopratio = AllocInit5DArrayDouble(maxspage,ncohorts,nvertsp, nlayer, ncells, 0.0);

	COVERid = (int *)i_alloc1d(K_num_cover_sp);

	cover2guild = (int *)i_alloc1d(K_num_cover_sp);

	currentden = AllocInit4DArrayDouble(ncells, nlayer, ncohorts, nvertsp, 0.0);
	DIET_check = AllocInit2DArrayInt(ntotsp, ntotsp, 0);


	EndDay = AllocInit1DArrayInt(nvertsp, 0);
	EndDayOld = AllocInit1DArrayInt(nvertsp, 0);
	EATINGinfo = (double *)d_alloc1d(nprey);
	epiPREYid = AllocInit1DArrayInt(K_num_epi_prey, 0);
	epiSPnid2guild = (int *)i_alloc1d(K_num_epi_prey);

	FEEDinfo = (double *)d_alloc1d(nprey);

	GRAZEinfo = (double *)d_alloc1d(nprey);

	IndSpawn = AllocInit1DArrayDouble(ncohorts, 0.0);


	init_stock_struct_prop = AllocInit3DArrayDouble(nstock, ncohorts, nvertsp, 0.0);

	initDATES = (int **)i_alloc2d(K_num_agecheck_id, bm->K_num_vert_sp);

	bm->initreg_prop = AllocInit2DArrayDouble(bm->K_num_reg, ntotsp+1, 0.0);
	initVERTinfo = AllocInit3DArrayDouble(3, ncohorts, nvertsp, 0.0);
	INVpopratio = (double ***)d_alloc3d(2,ninvcohort,K_num_inv_aging);
	Inv_Spawn_Now = AllocInit2DArrayInt(bm->K_num_invcohorts,K_num_inv_aging, 0);
	Inv_Age_Now = AllocInit2DArrayInt(bm->K_num_invcohorts,K_num_inv_aging, 0);


	bm->lastreg_prop = AllocInit2DArrayDouble(bm->K_num_reg, ntotsp+1, 0.0);
	leftden = AllocInit2DArrayDouble(ncohorts,nvertsp, 0.0);


	//MigrateAway = AllocInit3DArrayInt(nummigsp, 2, 3, 0.0);
	//MigrateBack = AllocInit3DArrayInt(nummigsp, 2, 3, 0.0);

	MigrateAway = AllocInit3DArrayInt(bm->K_num_tot_sp, 2, 3, 0);
	MigrateBack = AllocInit3DArrayInt(bm->K_num_tot_sp, 2, 3, 0);

	MOVEid = AllocInit1DArrayInt(K_num_inv_move, 0);
	InvertMOVEID = AllocInit2DArrayInt(2, bm->K_num_tot_sp,  0);
	//MIGRATEid = AllocInit1DArrayInt(nummigsp, 0.0);

	//Migration = AllocInit4DArrayDouble(3, ncohorts, 3, nummigsp, 0.0);
	Migration = AllocInit4DArrayDouble(3, ncohorts, 3, bm->K_num_tot_sp, 0.0);
	MIGrecruit = AllocInit2DArrayDouble(3, nvertsp, 0.0);

	newden = AllocInit4DArrayDouble(ncells, nlayer, ncohorts, bm->K_num_tot_sp, 0.0);
	nSTOCK = (int **)i_alloc2d(maxspage, nstock);
	num_recruits = AllocInit3DArrayDouble(nvertsp, bm->wcnz, bm->nbox, 0.0);
	num_recruits_old = AllocInit3DArrayDouble(nvertsp, bm->wcnz, bm->nbox, 0.0);

	preyamt = AllocInit2DArrayDouble(ncells, i, 0.0);
	PREYinfo = (double *)d_alloc1d(nprey);
	prop_mig = AllocInit3DArrayDouble(3,ncohorts,nvertsp, 0.0);

	ratioA = (double *)d_alloc1d(bm->K_num_fisheries);
	readytospawn = AllocInit1DArrayInt(nvertsp, 0);
	recover_help = AllocInit2DArrayInt(2,nvertsp, 0);
	recover_help_set = AllocInit1DArrayDouble(nvertsp, 0.0);

	RecruitPeriod = AllocInit1DArrayInt(nvertsp, 0);
	RecruitPeriodOld = AllocInit1DArrayInt(nvertsp, 0);

	recVERTpopratio = (double ***)d_alloc3d(maxspage,nvertsp,nstock);
	bm->regID = AllocInit1DArrayInt(bm->nbox, 0);
	bm->reg_prop = AllocInit2DArrayDouble(bm->K_num_reg, ntotsp+1, 0.0);
	roc = AllocInit2DArrayDouble(ncohorts, ncells, 0.0);

	Schange = (double **)d_alloc2d(3, Schange_max_num);
	shiftVERT = AllocInit3DArrayDouble(3, ncohorts, nvertsp, 0.0);
	shiftVERTON = AllocInit1DArrayInt(nvertsp, 0);
	sizeMinMax = AllocInit1DArrayDouble(4, 0.0);
	sp_amt = AllocInit1DArrayDouble(nvertsp, 0.0);
	Spawn_Now = AllocInit1DArrayInt(nvertsp, 0);
	spMinMax = AllocInit2DArrayInt(4, nvertsp, 0);
	spAGE_PREYid = (int *)i_alloc1d(nprey);
	spPREYid = (int *)i_alloc1d(nprey);
	spSTOCKprop = (double **)d_alloc2d(ncohorts, nstock);
	StartDay = AllocInit1DArrayInt(nvertsp, 0);
	StartDayOld = AllocInit1DArrayInt(nvertsp, 0);
	starve_vert = AllocInit2DArrayInt(ncells, nvertsp, 0);
	bm->stock_struct_prop = (double ***)d_alloc3d(nstock, ncohorts, nvertsp);
	stock_prop = (double **)d_alloc2d(nstock, nvertsp);
	sumSTOCK = (double **)d_alloc2d(maxspage, nstock);

	Tchange = (double **)d_alloc2d(3, Tchange_max_num);
	tempdistrib = (double **)d_alloc2d(2, bm->wcnz);
	tempINVpopratio = AllocInit3DArrayDouble(invert_reprod_prm,ninvcohort,K_num_inv_aging, 0.0);
	bm->tempVERTpopratio = (double ****)d_alloc4d(maxspage,ncohorts,nvertsp,nstock);
	bm->totbiom = AllocInit1DArrayDouble(ntotsp+1, 0.0);
	//bm->totbiom = (double *)d_alloc1d(ntotsp+1);	// The +1 is for DIN
	tot_SSB = (double *)d_alloc1d(ntotsp+1);	// Use same size as totbiom as can initialise it quickly
	totboxden = AllocInit1DArrayDouble(ncohorts, 0.0);
	totden = AllocInit2DArrayDouble(ncohorts, nvertsp, 0.0);
	tot_new_mat = (double *)d_alloc1d(ncohorts);
	totprop_mig = AllocInit2DArrayDouble(ncohorts,nvertsp, 0.0);
	totrecruit = AllocInit2DArrayDouble(nstock,nvertsp, 0.0);
	tot_yoy = (double **)d_alloc2d(nstock, nvertsp);
	totroc = AllocInit1DArrayDouble(ncohorts, 0.0);
	TotVERT = AllocInit1DArrayDouble(nvertsp, 0.0);

	Vchange = (double ***)d_alloc3d(2, bm->wcnz, Vchange_max_num);

	Wrap = AllocInit1DArrayInt(nvertsp, 0);
	WrapOld = AllocInit1DArrayInt(nvertsp, 0);

}


void allocatePoprations(MSEBoxModel *bm)
{
	int i, k, ij, b;
	int sp, update_popratio;
	double totsum;
	int sp_stock_type, stock_id, diff, relk;

/* Do the actual initial allocations. If no popratios readin then simply assign numbers
	uniformly, otherwise assign	pre-loaded distributions readin above */
	if(!readin_popratio){
		/* Case where no pre-existing distributions are loaded then uniform distibution assumed*/
		for(sp=0; sp<bm->K_num_vert_sp; sp++){
			for(b=0; b<bm->K_num_cohorts; b++){
				for(i=0; i<bm->SP_prms[sp][AgeClassSize_id]; i++){
					/* Population age distributions */
					for(ij=0; ij<bm->nbox; ij++){
						for(k=0; k<bm->wcnz; k++){
							boxVERTpopratio[ij][k][sp][b][i] = min(1.0, 1.0 / bm->SP_prms[sp][AgeClassSize_id]);
						}
					}

					/* Initialise stock summaries of age distributions */
					for(ij=0; ij<bm->SP_prms[sp][numstock_id]; ij++){
						bm->tempVERTpopratio[ij][sp][b][i] = min(1.0, 1.0 / bm->SP_prms[sp][AgeClassSize_id]);
					}
				}

				/* Make sure the props sum to one */
				update_popratio = 0;
				totsum = 0;
				for(ij=0; ij<bm->SP_prms[sp][numstock_id]; ij++){
					totsum = 0;
					for(i=0; i<bm->SP_prms[sp][AgeClassSize_id]; i++){
						totsum += bm->tempVERTpopratio[ij][sp][b][i];
					}
					if(totsum != 1.0){
						for(i=0; i<bm->SP_prms[sp][AgeClassSize_id]; i++){
							bm->tempVERTpopratio[ij][sp][b][i] /= totsum;
						}
						update_popratio++;
					}
				}

				if(update_popratio){
					for(ij=0; ij<bm->nbox; ij++){
						for(k=0; k<bm->wcnz; k++){
							for(i=0; i<bm->SP_prms[sp][AgeClassSize_id]; i++){
								boxVERTpopratio[ij][k][sp][b][i] = bm->tempVERTpopratio[0][sp][b][i];
							}
						}
					}
				}
			}
		}
	} else {
		/* Loading pre-existing distributions */
		stock_id = -1;
		for(sp=0; sp<bm->K_num_vert_sp; sp++){
			for(ij=0; ij<bm->nbox; ij++){
				for(k=0; k<bm->boxes[ij].nz; k++){
					sp_stock_type = (int)(bm->SP_prms[sp][stockstruct_type_id]);
					diff = bm->wcnz - bm->boxes[ij].nz;
					relk = k + diff;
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
					/* Local population age distributions */
					for(b=0; b<bm->K_num_cohorts; b++){
						for(i=0; i<bm->SP_prms[sp][AgeClassSize_id]; i++){
							boxVERTpopratio[ij][k][sp][b][i] = readinpopratio[stock_id][sp][b][i];
						}
					}
				}
			}

			/* Initialise stock summaries of age distributions */
			for(stock_id=0; stock_id<bm->SP_prms[sp][numstock_id]; stock_id++){
				for(b=0; b<bm->K_num_cohorts; b++){
					for(i=0; i<bm->SP_prms[sp][AgeClassSize_id]; i++){
						bm->tempVERTpopratio[stock_id][sp][b][i] = readinpopratio[stock_id][sp][b][i];
					}
				}
			}
		}

		/* Free readinpopratio as no longer needed */
		d_free4d(readinpopratio);
	}
}


void checkVersion(char *fileName)
{


}
