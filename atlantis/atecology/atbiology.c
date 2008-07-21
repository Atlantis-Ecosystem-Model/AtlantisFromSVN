/**************************************************************************//**
\file
\brief The main routine calls a subroutine biology(...) with a pointer pBox
 to a C structure Box, which is defined in boxm.h.
 All tracer data are saved in the structure Box.

    File:		atbiology.c
	Created:	21/9/2004
	Author:		Beth Fulton,   CSIRO Marine Laboratories,  2004
				Based on work by Ouyang and Fulton for Port Phillip Bay
	Purpose:	C file for running the ecological models in south east.

				The main routine calls a subroutine biology(...)
				with a pointer pBox to a C structure Box, which is
				defined in boxm.h. All tracer data are saved in
				the structure Box.

    Note:
 	1. Some names of variables or subroutines are self-explaining.
 	2. In the names or comments, WC means Water Column, Sm Sediment.

    Revisions: 	8/8/2004 Created msebiol.c file from sebiol.c

				14/8/2004 Moved annual events from biology() to Annual_biology()

				15/8/2004 Moved time check routines from biology() to Time_Check(),
				   which is called from the main loop in msebm.c

				21/9/2004 Created atbiology.c from msebiol.c. And renamed
 				   FSL, FSO, FSF, FST and FSG to generic names so apply to
 				   other models/generic case.
 				   FSL -> FDC  (Ling -> Demersal_DC_Fish)
 				   FSO -> FDO  (Orange_Roughy -> Demersal_O_Fish)
 				   FSF -> FDB  (Flathead -> Demersal_B_Fish)
 				   FST -> FVO  (Bluefin_Tuna -> Pisciv_O_Fish)
 				   FSG -> SHB  (Gummy_Shark -> Shark_B)

				22/9/2004 Replaced numbers in switch statements with id
					guild numbers.

				15/10/2004 Added BML and BFF.

			    19/10/2004 Added Prawns

			    24/10/2004 Added soft sediments

			    26/10/2004 Added FBP, FVB, SP, FDE, FDF, SHR, SSK, REP, WDG

				5/12/2004 Added hemisphere check to TemperatureAtDepth() and option to
					use actual rather than crudely represented temperatures

				7/12/2004 Added Check_Gape()

				19/1/2005 Added Microphytobenthos (MB)

				28/3/2005 Added checks using bm->do_availflag (global flag indicating
				   whether this option is on at all) Bioflag[ij] (indicating whether
				   the variable is one that may be switched off and so should be set
				   to 0.0 non min_pool) and Activeflag[ij] (flag indicating
				   whether the variable is active or not) so that can better handle
				   groups that aen't active, so that avoid rounding errors in
				   backwaters where the 1e-8 min_pools can accumulate through
				   advection to be a problem.

				30/3/2005 Added baseline temperature for cases where not using the
				   regression and not feeding in temperature time series

				31/3/2005 Redid TemperatureAtDepth() so better use of temperature
				   in Q10 calculations rather than just assuming baseline of 15degC
				   always

				16/8/2005 Put in default case for all switch statements

				1/9/2005 Added multiple stock structure (horizontal and vertical)

				5/10/2005 Moved Annual_biology() to atannualbiology.c and
				   	LightProcess(), O2DepthProcess() and TemperatureAtDepth()
					to atbiophysics.c

                14/06/2008 Bec Gorton

                Fixed a bug in AdapDiffMethod. The third loop that transfers values to
                the local pool was overwriting some of the diagnostic values.

				15/6/2008 Bec Gorton
					Caught the goof in the counter for the loop dealing with the
					initialisaiton of the fisheries statistics in AdapDiffMethod()
                    
                16/7/2008 Bec Gorton
                Changed the BioProcess code to store the resulting tracer values straight into
                newwctr and newsedtr instead of Yp. This means Yp is no longer needed.
                This also means that the values of Yp do not need to be copied back to newwctr and 
                newsedtr in the main loop.
                
                18/07/2008 Bec Gorton
                Changing the code within and called by BioProcess to use the temporary data
                stores in the EcologyModule instead of Pool and NetFLUX.

**************************************************************************

  Table 1. Summary of Model State Variables.

Description	Symbol					Units
------------------              ------------
Large phytoplankton				PL	mg N m-3
Small phytoplankton (pico)		PS	mg N m-3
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
Macrozoobenthos shallow			BMS	mg N m-2
Macrozoobenthos deep			BMD	mg N m-2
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


/**********************************************************************
Global data
*/

extern double  *local_Pool, *Netflux;

/**************************************************************************//**
 *
 *	\brief This routine is the main procedure in the ecological module.
 *
 *	It is called by main() in the transport module.
 *
 *	@input	Box	*pBox :  pointer to a Box structure
 *	@input	double	t     :  current time  (seconds)
 *	@input	double  dt    :  time range
 *	@input	double	**Yp  :  vector of pointers to tracers at time t+dt
 *
 *****************************************************************************/
void  biology(MSEBoxModel *bm, Box *pBox, double t, double dt, FILE *llogfp)
{
	double  midpoint = pBox->inside.y;

	if(verbose > 0)
		printf("processing box %d\n", pBox->n);

/* Set current box */
	bm->current_box = pBox->n;

/* Calculate temperature sensitive parameters of models */
	ParameterQ10(bm,pBox,bm->dayt,1,0,pBox->nz-1,midpoint,wc_id,llogfp);

/* Calculate  light intensity on surfaces or bottoms of water column cells */
	LightProcess(bm, pBox, llogfp);

/* Calculate oxygen depth */
	O2DepthProcess(bm, pBox);

/* Update overlap between group and fisheries distributions */
	if(bm->flag_fisheries_on){
		Update_Habitat_Overlap(bm, pBox->n);
	}    

    /* Run biological process */
	BioProcess(bm, pBox, dt, llogfp);

	return;
}

/**************************************************************************//**
 *
 *	\brief This subroutine determines which consumer groups and fisheries
 *	are active, light limitation prevents the primary producers from being
 *	active at night. A 2 indicates no preference, 1 = day and 0 = night.
 *
 ****************************************************************************/
void BioActive(MSEBoxModel *bm, FILE *llogfp)

{
	int nsp = 0, flag_sp_day = 0, do_anyway = 0;

	if(verbose > 1)
		printf("Activity patterns determined\n");

	if( bm->dt == 86400.0)
		do_anyway = 1;

	for(nsp=0; nsp<bm->K_num_tot_sp; nsp++){
		flag_sp_day = (int)(bm->SP_prms[nsp][flagactive_id]);
		if((flag_sp_day == 2) || (bm->flagday == flag_sp_day) || do_anyway)
			bm->SP_prms[nsp][active_id] = 1;
		else
			bm->SP_prms[nsp][active_id] = 0;
	}

	return;

}


/**************************************************************************//**
 *	\brief BioProcess
 *
 *****************************************************************************/
void  BioProcess(MSEBoxModel *bm, Box *pBox, double dt,  FILE *llogfp)
{
	int     ij = 0, FlagModel = 0, k = 0, oceanic_only = 0, totnumvar = 0, diagstatvar = 0, stopij = 0;
	double	*Y1 = 0,	 /*Pointer to initial variables of a WC cell */
			*Y2 = 0,	 /*Pointer to initial variables of a Sm cell */
			*Y3 = 0,	 /*Pointer to initial variables of epibenthos */
			*Y4 = 0,	 /*Pointer to initial variables of diagnostics */
			*Y5 = 0;	 /*Pointer to initial variables of fisheries statistics */
	double midpoint = pBox->inside.y;
	double sedC = 0, ratioC = 0, next_cell_depth = 0;
	int maxdeep = bm->wcnz;
	int totaldeep = pBox->nz;
	int  numwclayer = pBox->nz;	/* Number of cells in WC */
	int  numsmlayer = pBox->sm.nz; 	/* Number of cells in Sm */
	double  dzz = 0, numsec = 86400.0;
  //  int i;

//	int den, cohort;
	bm->max_depth = bm->maxwcbotz;

/** Identify the current box */
	bm->current_box = pBox->n;

/** Identify current bottom depth */
	current_depth = pBox->botz;

/** Set extra bioirrigation enhancement to one */
	BioirrigEnh = 1.0;

/** Set extra bioturbation enhancement to one */
	BioturbEnh = 1.0;

/** Set maximum depth of detritus */
	DRdepth = bm->boxes[bm->current_box].sm.detdepth;

/** Reset waterboundary **/
	waterboundary = 0;

/** Determine local substrate type */
	area_reef = bm->boxes[bm->current_box].reef;
	area_flat = bm->boxes[bm->current_box].flat;
	area_soft = bm->boxes[bm->current_box].soft;
	area_box = bm->boxes[bm->current_box].area;

	eddy_strength = bm->boxes[bm->current_box].eddy;


/** Initialise catch, discard and bycatch arrays for the box **/
	Init_Fisheries_Arrays(bm, bm->current_box);

/** Check for spawning groups **/
	if(bm->current_box == bm->first_box)
		Check_For_Spawning(bm, llogfp);

/** If in open ocean pelagic only*/
	if ( current_depth < bm->max_depth){
		oceanic_only = 1;
		stopij = -1;
	} else {
		oceanic_only = 0;
		stopij = 0;
	}


/** Process layers **/
	Susp_Sed = 1.0;
	cell_depth = 0.0;
	next_cell_depth = cell_depth - pBox->dz[numwclayer-1];

/** First, process water column layers not in contact with sediment: **/
	/* From top cell to the second last cell in WC */

	FlagModel = 1;

	for (ij=numwclayer-1; ij>stopij; ij--)
	{
		if(verbose > 1)
			printf("processing water column layer %d\n", ij);

		/* Get layer's physical characteristics */
		bm->current_layer = ij;
		cell_depth = cell_depth - pBox->dz[ij];
		wcLayerThick = pBox->dz[ij];
		//bm->cell_vol = pBox->volume[ij];
		bm->cell_vol = pBox->area * pBox->dz[ij];

		if(!wcLayerThick){
			fprintf(llogfp,"WARNING box %d layer %d has water depth of %e\n",
				bm->current_box, bm->current_layer, wcLayerThick);
			wcLayerThick += small;
		}

		/* If need be determine depth specific biological parameters */
		if(numwclayer > 1){
			ParameterQ10(bm,pBox,bm->dayt,numwclayer,current_depth,bm->current_layer,midpoint,wc_id,llogfp);
		}

		Init_Fisheries_Layer_Arrays(bm, bm->current_box, bm->current_layer, llogfp);

		/* Get sediment depth in case need it for fisheries statistics calculations */
		smLayerThick = - pBox->sm.dz[0];

		/* Give index of amount of suspended sediment in the water column */
		if(oceanic_only || !bm->resuspension || bm->cell_vol/pBox->area > 25)
			Susp_Sed = 1.0;
		else
			Susp_Sed = pBox->stress * pBox->area / bm->cell_vol;

		/* Run Adaptive Difference Method */
	  //  AdapDiffMethod(bm, FlagModel, totnumvar, diagstatvar, dt, Ylocal, DYlocal, maxdeep, totaldeep,
	//	   numwclayer, llogfp);
         
        WaterAdapDiffMethod(bm, dt, maxdeep, totaldeep, numwclayer, llogfp);
        

	    /* Spawning */
        NewVertebrate_Reproduction(bm, em, ij, maxdeep, totaldeep, numwclayer, llogfp);
        
	   // Vertebrate_Reproduction(bm, DYlocal, ij, maxdeep, totaldeep, numwclayer, llogfp);

		//Invertebrate_Reproduction(bm, DYlocal, ij, maxdeep, totaldeep, numwclayer, llogfp);
        
        Invertebrate_ReproductionNew(bm, ij, maxdeep, totaldeep, numwclayer, llogfp);

        /* Transfer all the temporary values back to their final locations */      
        for (k=0; k<numwcvar; k++)
            newwctr[bm->current_box][ij][k] = em->localTracer[k];          /* To WC */
        for (k=0; k<numdiagvar; k++)
            pBox->diagnost[k] = em->localDiag[k]; /* To diagnostics */
        for (k=0; k<numfstatvar; k++)
            pBox->fishstat[k] = em->localFish[k]; /* To fisheries statistics */
            
	}

	/** Now process sediment layers not in contact with water. **/
	if(!oceanic_only){
		FlagModel=2;

		/* Get depth of sediment surface and then
		if need be determine depth specific biological parameters */
		cell_depth = cell_depth - pBox->dz[0];
		if(numwclayer > 1){
			ParameterQ10(bm,pBox,bm->dayt,numwclayer,current_depth,bm->current_layer,midpoint,sed_id,llogfp);
		}

		/* From the second top cell to the last cell */
		for(ij=pBox->sm.topk+1; ij<numsmlayer; ij++)
		{
		   if(verbose > 1)
			printf("processing sediment layer Yp[%d]\n", ij);
           

		   /* Get initial values of a sediment cell  */
		    Y2 = (double*) pBox->sm.tr[ij];
			Y4 = (double*) pBox->diagnost;
			Y5 = (double*) pBox->fishstat;           
            
            
			for (k=0; k<numwcvar; k++) 
				Ylocal[k] = Y2[k];			 /* sediment variables */
			for (k=0; k<numdiagvar; k++)
				Ylocal[numwcvar+k] = Y4[k];	 /* diagnostic variables */
			for (k=0; k<numfstatvar; k++)    /* fisheries variables */
				Ylocal[numwcvar+numdiagvar+k] = Y5[k];

			totnumvar = numwcvar+numdiagvar+numfstatvar;
            
            
			diagstatvar = numwcvar;

			sporosity = (double) pBox->sm.porosity[ij];

			/** Set benthos stimulation of bacteria - compound of current
			 bioturbation levels and sediment porosity effect, the
			 porosity effect is from Fig 7 (bottom plot) in
			 Blackburn, 1987. Microbial food webs in sediments. In:
			 Sleigh (ed), Microbes in the sea. Ellis Horwood:New York. pp 39
			**/
			sedC = (sporosity - 0.225) / 0.004;
			ratioC = sedC / 193.75;
			if(flagbactstim)
				Bact_stim = bm->boxes[bm->current_box].sm.turbenh * ratioC;
			else
				Bact_stim = 1.0;   	   // Originally introduced while model being balanced

			current_layer_sed = ij;

			/* Run Adaptive Difference Method */
            //void  SedimentAdapDiffMethod(MSEBoxModel *bm, double tsz, int maxdeep, int totaldeep, int nz, FILE *llogfp)
            SedimentAdapDiffMethod(bm, dt, maxdeep, totaldeep, numwclayer, llogfp);
			//AdapDiffMethod(bm, FlagModel, numwcvar, diagstatvar, dt, Ylocal, DYlocal, maxdeep,
				//totaldeep, numwclayer, llogfp);

			/* Transfer all values in DYlocal to the appropriate variables and
			reset pointers Y2 to newsedtr pointing to returned value space (rest straight update
			stored values) */
            Y2 = (double *)newsedtr[bm->current_box][ij - numwclayer];
            
            for (k=0; k<numwcvar; k++)
                newsedtr[bm->current_box][ij - numwclayer][k] = em->localTracer[k];          /* To WC */
            for (k=0; k<numdiagvar; k++)
                pBox->diagnost[k] = em->localDiag[k]; /* To diagnostics */
            for (k=0; k<numfstatvar; k++)
                pBox->fishstat[k] = em->localFish[k]; /* To fisheries statistics */
            

//	   		for (k=0; k<numwcvar; k++)
//				Y2[k] = DYlocal[k];	         /* To sediment */
//			for (k=0; k<numdiagvar; k++)
//				Y4[k] = DYlocal[numwcvar+k]; /* To diagnostics */
//			for (k=0; k<numfstatvar; k++)
//				Y5[k] = DYlocal[numwcvar+numdiagvar+k]; /* To fisheries statistics */

		}


	/** Now process epibenthic layer and adjacent water and sediment layers. **/
		FlagModel=3;

		/** Get data at the bottom cell in water column **/
		ij = 0;
		bm->current_layer = ij;
		//bm->cell_vol = pBox->volume[ij];    
		bm->cell_vol = pBox->area * pBox->dz[ij];

		if(verbose > 1)
			printf("processing epibenthic layer %d\n", ij);

		/* Get depth of sediment surface and then
		if need be determine depth specific biological parameters */
		cell_depth = cell_depth - pBox->dz[ij];
		if(numwclayer > 1){
			ParameterQ10(bm,pBox,bm->dayt,numwclayer,current_depth,bm->current_layer,midpoint,wc_id,llogfp);
		}

		Init_Fisheries_Layer_Arrays(bm, bm->current_box, bm->current_layer, llogfp);

		/* Get tracer values */
		Y1 = (double*) pBox->tr[ij];

		/** Get data at the top cell in sediment **/
		ij = pBox->sm.topk;
		current_layer_sed = ij;
		sporosity = (double) pBox->sm.porosity[ij];
		if(!bm->supplied_stress)
			surf_stress = (double) pBox->stress / 1000.0;
		else
			surf_stress = (double) pBox->stress;

		/* Note pBox->stress are the surface stresses from the hydrodunamic model
		   and the division by 1000 just gets them into the correct
		   units (i.e. its a unit conversion constant) - based on the
		   same conversion made in the transport model. */
		/*   surf_stress = pBox->stress * pBox->sm.er[ij]; */

		/*  Use this if want to use erosion rate as a measure
		   of stress on the sediment and want absolute consistency
		   with the transport library. If want to use actual
		   hydrodynamic stresses (from hydrodynamic model) then use
		   line above instead. (i.e. surf_stress = (double) pBox->stress / 1000) */

		/* Give index of amount of suspended sediment in the water column */
		/* If no resuspension inmodel then this means no nitrifcation potential
		   in the watercolumn sogive a default valueof 1.0 inthat case */
		if(!bm->resuspension)
			Susp_Sed = 1.0;
		else
			Susp_Sed = pBox->stress * pBox->area / bm->cell_vol;

		/** Set benthos stimulation of bacteria - compound of current
		bioturbation levels and sediment porosity effect, the
		porosity effect is from Fig 7 (bottom plot) in
		Blackburn, 1987. Microbial food webs in sediments. In:
		Sleigh (ed), Microbes in the sea. Ellis Horwood:New York. pp 39*/
		sedC = (sporosity - 0.225) / 0.004;
		ratioC = sedC / 193.75;
		if(flagbactstim)
			Bact_stim = bm->boxes[bm->current_box].sm.turbenh * ratioC;
		else
			Bact_stim = 1.0;  	// Originally introduced while model being balanced

		/* Get tracer sediment values */
		Y2 = (double*) pBox->sm.tr[ij];

		/** Get data of epibenthos variables in the current box **/
		Y3 = (double*) pBox->epi;

		/** Get diagnostic and fisheries values **/
		Y4 = (double*) pBox->diagnost;
		Y5 = (double*) pBox->fishstat;

		/* Transfer all variable values to a vector Ylocal */
		for (ij=0; ij<numwcvar; ij++) {
			Ylocal[ij] = Y1[ij];			/* From bottom cell in WC */
			Ylocal[numwcvar+ij] = Y2[ij];   /* From top cell in sediment */
		}
		for (ij=0; ij<numepivar; ij++)		/* From epibenthic variables */
			Ylocal[2*numwcvar+ij] = Y3[ij];
		for (k=0; k<numdiagvar; k++)
			Ylocal[2*numwcvar+numepivar+k] = Y4[k];		/* diagnostic variables */
		for (k=0; k<numfstatvar; k++)					/* fisheries variables */
			Ylocal[2*numwcvar+numepivar+numdiagvar+k] = Y5[k];

		totnumvar = 2*numwcvar+numepivar+numdiagvar+numfstatvar;
		diagstatvar = 2*numwcvar+numepivar;

		/** Get NO3 & NH3 values from atmosphare on the surface cell **/
		dzz = pBox->dz[0];
		if (dzz != 0.0) {
			Ylocal[NO3_i] = Ylocal[NO3_i]+0.685/dzz*dt/numsec;
			Ylocal[NH3_i] = Ylocal[NH3_i]+0.685/dzz*dt/numsec;
		}

		/* Get layer thicknesses */
		ij = 0;
		smLayerThick = - pBox->sm.gridz[ij+1];
		wcLayerThick = -pBox->gridz[ij] - (-pBox->gridz[ij+1]);
		/* Use this if get model anomalies with nutrients in water <1m due to epibenthos */
		if(bm->constrain_wc)
			wcLayerThick = max(wcLayerThick, 1.0);

		if(!wcLayerThick){
			fprintf(llogfp,"WARNING box %d layer %d has water depth of %e\n",
				bm->current_box, bm->current_layer, wcLayerThick);
			wcLayerThick += small;
		}

		if(!smLayerThick){
			fprintf(llogfp,"WARNING box %d layer %d has sediment depth of %e\n",
				bm->current_box, bm->current_layer, smLayerThick);
			smLayerThick += small;
		}

		/* Run Adaptive Difference Method */
		AdapDiffMethod(bm, FlagModel, totnumvar, diagstatvar, dt, Ylocal, DYlocal, maxdeep,
			totaldeep, numwclayer, llogfp);

		/* Spawning */
		Vertebrate_Reproduction(bm, DYlocal, 0, maxdeep, totaldeep, numwclayer, llogfp);
        
		Invertebrate_Reproduction(bm, DYlocal, 0, maxdeep, totaldeep, numwclayer, llogfp);

		/* Transfer all values in DYlocal to the appropriate variables and
		reset pointers Y1 and Y2 to newwctr and newsed tr pointing to returned value space
		(rest straight update stored values) */
        
        Y1 = (double *)newwctr[bm->current_box][0];
        Y2 = (double *)newsedtr[bm->current_box][0];  

		for (ij=0; ij<numwcvar; ij++) {
			Y1[ij] = DYlocal[ij];	       /* To bottom cell in WC */
			Y2[ij] = DYlocal[numwcvar+ij]; /* To top cell in sediment*/
		}
		for (ij=0; ij<numepivar; ij++)	   /* To epibenthic variables*/
			Y3[ij] = DYlocal[2*numwcvar+ij];
		for (k=0; k<numdiagvar; k++)
			Y4[k] = DYlocal[2*numwcvar+numepivar+k];   /* To diagnostics */
		for (k=0; k<numfstatvar; k++)
			Y5[k] = DYlocal[2*numwcvar+numepivar+numdiagvar+k]; /* To fisheries statistics */
	}

	/* Calculate bioirrigation and bioturbation enhancements */
	Irrig_and_Turb(&BioirrigEnh, &BioturbEnh);

	/* Update bioirrigation and bioturbation enhancement */
	bm->boxes[bm->current_box].sm.irrigenh = BioirrigEnh;
	bm->boxes[bm->current_box].sm.turbenh = BioturbEnh;

	/* Calculate new detrital depth */
	bm->boxes[bm->current_box].sm.detdepth = bm->boxes[bm->current_box].sm.detdepth +
		Enviro_turb*BioturbEnh/DRdepth*( 1.0 - exp(-K_TUR_DEP/(DRdepth + small)) );

	return;
}

void getTimeStepSize(MSEBoxModel *bm,  FILE *llogfp, int numdynvar, double *dtsz, int FlagModel)
{
   
    double del;
    int ij;
    double max_del;
    int ind_unstable_var;
   
    /* Check integration results */
    del = RelTol/(*dtsz);
    max_del = del;

    for (ij = 0; ij<numdynvar; ij++) {

        /* List fluxs and pools of every variable */
        if( bm->ecotest == 5 )
            printf("ij: %d, Netflux for %s is %e and local pool is %e\n", ij, Varname[ij].name, Netflux[ij],
                local_Pool[ij]);
  
        /* Find the most unstable variable and its maximum change rate */

        if ( ( Tolflag[ij] == 1 ) && (local_Pool[ij] > 0.01) )
            del= fabs(Netflux[ij]/local_Pool[ij]);

        if (del > max_del) {
            max_del=del;
            ind_unstable_var = ij;
       }

        /**
        if ( ( Tolflag[ij] == 2 ) && (local_Pool[ij] > 0.01) ){
            del= fabs(Netflux[ij]/local_Pool[ij]);
            if( del > RelTol )
                warn("The UNstable vari. %d is %s, its LocalPool=%g, Netflux =%g on day: %e in box: %d\n",
                        ij, Varname[ij].name, local_Pool[ij], Netflux[ij], bm->dayt, bm->current_box);
        }
        **/

    } /* End of for (ij...) */

    /* Set a new time step size */
    *dtsz = RelTol/max_del;


    /* Check if the new step size (unit: second) is too small, or not. */
      /* minimum time step reduced */
    if (*dtsz< 0.1) {
       fprintf(llogfp,"Time step size %e (seconds) is too small.\n", *dtsz);
       fprintf(llogfp,"The UNstable vari. %d is %s, its LocalPool=%g, Netflux =%g on day: %e in box: %d layer %d\n",
         ind_unstable_var, Varname[ind_unstable_var].name,
         local_Pool[ind_unstable_var], Netflux[ind_unstable_var], bm->dayt, bm->current_box, bm->current_layer);
       Textfile_Dump(bm, llogfp);
       quit("Time step size %e (seconds) is too small due to UNstable vari. %s in box %d-%d\n",
           dtsz, Varname[ind_unstable_var].name, bm->current_box, bm->current_layer);
    }
    
}

void checkWCTracers(MSEBoxModel *bm, FILE *llogfp, double *Pool, int numdynvar)
{
    int ij;
    
    for (ij=0; ij<numdynvar; ij++) {
        if(!(_finite(Pool[ij]))){
            fprintf(llogfp, "day %e, box %d-%d %s (%d) starts: %.16f (%.16f)\n",
                bm->dayt, bm->current_box, bm->current_layer, Varname[ij].name, ij, local_Pool[ij], Pool[ij]);
        }
    }
}

/**************************************************************************//**
 *
 *	\brief The time-step size controlling routine. This routine calls models of
 *	water-column, sediment or epibenthos and then determines a time step
 *	size to retain model stability.
 *
 *	This routine numerically integrates the dynamic model over 1 time step.
 *	An adaptive one-step difference method is used.
 *
 *	Inputs:
 *		FlagModel:	Flag of three ecological models,
 *		numvar:	Number of variables in a model,
 *		tsz:		Time step size,
 *		Pool:		Vector of entry variable values,
 *		maxdeep:   Maximum number of water column layers in the model
 *		totaldeep: Maximum number of water column layers in this box
 *
 *	Outputs:
 *		NewPool:	Vector of exit variable values,
 *		Yf:		Vector of biological "flux" data, not used now.
 *
 *
 *	Note that local_Pool and Netflux are global data vectors in this file.
 *****************************************************************************/
void  AdapDiffMethod(MSEBoxModel *bm, int FlagModel, int numvar, int diagstartvar, double tsz,
		 double *Pool, double *NewPool, int maxdeep, int totaldeep, int nz, FILE *llogfp)

{
	int     ij = 0, kij = 0;
	double  dtsz = 0, time_left = 0, old_time_left = 0, dtstep = 0, old_local_pool = 0;

	int numdynvar = diagstartvar;

	if(verbose > 1)
		printf("Doing adaptive timestep for box: %d, layer %d (flagmodel %d)\n", bm->current_box, bm->current_layer, FlagModel);

	/* Initialize adaptive time step dtsz, time_left:
	*/
	dtsz = tsz;
	time_left=dtsz;
	old_time_left = time_left;

	/* Assign initial values to local vectors local_Pool and Netflux
	*/
    
    // This can be moved out of here. 
	for (ij=0; ij<diagstartvar; ij++) {
		/* Set fluxes and flux pools to zero */
	    if ( Fluxflag[ij] == 1)
	        local_Pool[ij] = 0.0;
	    else
			local_Pool[ij] = Pool[ij];
	    Netflux[ij] = 0.0;
	}    
	for (ij=diagstartvar; ij<numvar-numfstatvar; ij++) {
		/* All diagnostic fluxes and flux pools are set to zero */
		if( (DiagFluxflag[ij-diagstartvar] == 1) || (bm->flagday && (!DiagFluxflag[ij-diagstartvar]) 
        && 
            (bm->current_layer > (bm->boxes[bm->current_box].nz - 2))))

			local_Pool[ij] = 0.0;
		else
			local_Pool[ij] = Pool[ij];
	    Netflux[ij] = 0.0;
	}


	for(ij=numvar-numfstatvar; ij<numvar; ij++){
		/* Set fisheries fluxes to zero - not pools as used as is
		(NOTE: fluxes not actually used at present, but best to be safe) */
		local_Pool[ij] = Pool[ij];
		Netflux[ij] = 0.0;
	}

	/**/
    /* Check that the Pool values are finite - if not this function will generate a message to the log file */
    checkWCTracers(bm, llogfp, Pool, numdynvar);
	/**/

	it_count = 0;

	
	/* Loop for testing model results */
	while (time_left > 0)
	{
		it_count = it_count + 1;

        checkWCTracers(bm, llogfp, local_Pool, numdynvar);
        
		for (ij=0; ij<numdynvar; ij++) {
			if(!(_finite(local_Pool[ij]))){
				fprintf(llogfp, "day %e, box %d-%d %s (%d) starts: %.16f\n",
					bm->dayt, bm->current_box, bm->current_layer, Varname[ij].name, ij, local_Pool[ij]);
			}
		}


		/* Run model here */
		switch(FlagModel){
		case wcModel:
			WaterColumnBox(bm, local_Pool, Netflux, maxdeep, totaldeep, nz, diagstartvar, dtsz, llogfp);
			break;
		case sedModel:
			SedimentBox(bm, local_Pool, Netflux, maxdeep, totaldeep, nz, diagstartvar, dtsz, llogfp);
			break;
		case epiModel:
			EpibenthicBox(bm, local_Pool, Netflux, maxdeep, totaldeep, nz, diagstartvar, dtsz, llogfp);
			break;
		default:
			quit("Invalid FlagModel case passed to AdapDiffMethod. Recode atbiology.c\n");
			break;
		}

        /* Get the next time step */
        getTimeStepSize(bm, llogfp, numdynvar, &dtsz, FlagModel);       

		/* deduct the time left (if <0.1 second remaining include it also) */
		old_time_left = time_left;
		time_left = time_left - dtsz;
		if( time_left < 0.1) {
			dtsz = old_time_left;
			time_left = 0.0;
		}

		if(verbose > 1)
			fprintf(llogfp, "dtsz: %e, time_left: %e\n", dtsz, time_left);

		/** Dynamic integration **/
		/* Use one-step method to integrate all dynamic variables */
		for (ij=0; ij<numdynvar; ij++) {

			/* Check for those groups notactive */
			if(bm->do_availflag && Bioflag[ij]){

				if(!Activeflag[ij]){
					/* Checkif non-zero flux */
					if(Netflux[ij]) {
						quit("Non-zero flux of %s in box %d layer %d on day %e\n",
							Varname[ij].name, bm->current_box, bm->current_layer, bm->dayt);
					}

					/* Reset pool */
					local_Pool[ij] = 0.0;

					/* Skip to next variable */
					continue;
				}
			}

			/* Do once per day first */
			old_local_pool = local_Pool[ij];
			if(it_count == 1){
				if( Tolflag[ij] >= 2 ){
					local_Pool[ij] = local_Pool[ij] + Netflux[ij]*tsz;
					dtstep = tsz;
				}
			}

            /* Do sensitive ones that are used to determine adaptive times step */
			if( Tolflag[ij] < 2 ){
				local_Pool[ij] = local_Pool[ij] + Netflux[ij]*dtsz;
				dtstep = dtsz;
			}


			if(!(_finite(local_Pool[ij]))){
				fprintf(llogfp, "day: %e, box: %d, layer: %d %s localpool set to: %e (old_pool: %e, flux: %e, dt: %e)\n",
					bm->dayt, bm->current_box, bm->current_layer, Varname[ij].name, local_Pool[ij], old_local_pool, Netflux[ij], dtstep);
			}

			/* If pool is less than minimum value then set it to the minimum value */
			if( local_Pool[ij] < bm->min_pool ){

				if(!bm->do_availflag || !Bioflag[ij] || (bm->do_availflag && Bioflag[ij] && Activeflag[ij])) {
					if(( Tolflag[ij] > 0 ) && ( Tolflag[ij] < 3 ))
						local_Pool[ij] = bm->min_pool;   // Most pools just bounded below by minpool
					else if( Tolflag[ij] == 3 )
						local_Pool[ij] = bm->min_pool / 100000000.0;
						/* Vertebrate densities and carrion (discards) should be able to reach zero, but due to divide by
						zero issues elsewhere in the code pull them up a wee bit short of zero */
				}
			}


			if( !Tolflag[ij] && !Fluxflag[ij] ){
				if(local_Pool[ij] < 0)
					local_Pool[ij] = bm->min_pool;
			}

			/**/
			if(!(_finite(Netflux[ij])) || !(_finite(local_Pool[ij]))){
				quit("day %e, box %d-%d %s: local_pool: %.16f, netflux: %.16f, (it_count %d, old_pool: %e, flux: %e, dt: %e)\n",
					bm->dayt, bm->current_box, bm->current_layer, Varname[ij].name, local_Pool[ij], Netflux[ij], it_count, old_local_pool, Netflux[ij], dtstep);
			}
			/**/
		}

		/** Diagnostic integration **/
		/* Use one-step method to integrate all diagnostic variables */
		for (kij=0; kij<numdiagvar+numfstatvar; kij++) {

			ij = kij + diagstartvar;

         	/* Check for those groups notactive */
			if(bm->do_availflag && DiagBioflag[kij]){
				if(!DiagActiveflag[kij]){
					/* Skip to next variable */
					continue;
				}
			}

			/* Do once per day first */
			if(it_count == 1){
				if( DiagTolflag[kij] >= 2 )
                {
					local_Pool[ij] = local_Pool[ij] + Netflux[ij]*tsz;
                }
			}

			/* Do finer scale ones */
			if( DiagTolflag[kij] < 2 )
				local_Pool[ij] = local_Pool[ij] + Netflux[ij]*dtsz;

		}

		/* setup dtsz for next iteration */
		if ( time_left > 100.0 ) dtsz = time_left;

		/* Degugging aids */
		if( bm->ecotest == 5 ){
			quit("One iteration done. Current time_left is %e\n", time_left);
		}

		/**
		if( (bm->dayt == 1) || (bm->dayt == 5) || (bm->dayt == 10) || (bm->dayt == 30) || (bm->dayt == 100) || (bm->dayt == 250)){
			fprintf(llogfp,"Var: %s, pool: %g, flux: %g, time_left: %e, max_del: %e, box: %d, day: %e\n",
				Varname[ind_unstable_var].name, local_Pool[ind_unstable_var], Netflux[ind_unstable_var], time_left, max_del, bm->current_box, bm->dayt);
		}
		**/

	} /* End of while loop */


	if(bm->debug_it)
		fprintf(llogfp,"Time: %e, box:%d-%d it_count: %d\n", bm->dayt, bm->current_box, bm->current_layer, it_count);

	/* Set exit values  */
	for (ij=0; ij<numvar; ij++)
		NewPool[ij] = local_Pool[ij];

    return;
}


void  WaterAdapDiffMethod(MSEBoxModel *bm, double tsz, int maxdeep, int totaldeep, int nz, FILE *llogfp)

{
    int i;
    int numvar = numwcvar+numdiagvar+numfstatvar;
    int     ind_unstable_var = 0,  pre_index = 0, ij = 0, kij = 0;
    double  dtsz = 0, max_del = 0, del = 0, time_left = 0, old_time_left = 0, dtstep = 0, old_local_pool = 0;

   // int numdynvar = diagstartvar;

    if(verbose > 1)
        printf("Doing adaptive timestep for box: %d, layer %d (Water Column(\n", bm->current_box, bm->current_layer);

    /* Initialize adaptive time step dtsz, time_left:
    */
    dtsz = tsz;
    time_left=dtsz;
    old_time_left = time_left;
        
    /* Assign initial values to local vectors local_Pool and Netflux
    */
    for (i=0; i<bm->ntracer; i++) {
        /* Set fluxes and flux pools to zero */
        if ( Fluxflag[i] == 1)
            em->localTracer[i] = 0.0;
        else
            em->localTracer[i] = bm->boxes[bm->current_box].tr[bm->current_layer][i];
       
        em->TracerFlux[i] = 0;
    }    
    
    for(i = 0; i < bm->ndiag; i++) {
        if( (DiagFluxflag[i] == 1) || (bm->flagday && (!DiagFluxflag[i]) 
        && 
            (bm->current_layer > (bm->boxes[bm->current_box].nz - 2))))
            em->localDiag[i] = 0.0;
        else
            em->localDiag[i] = bm->boxes[bm->current_box].diagnost[i];
            
        em->DiagFlux[i] = 0;
    }
    
    for(i = 0; i < bm->nfstat; i++){
        em->localFish[i] = bm->boxes[bm->current_box].fishstat[i];
        em->FishFlux[i] = 0;        
    }
 
    /**/
    for (i=0; i<bm->ntracer; i++) {
        if(!(_finite(em->localTracer[i])) || !(_finite( bm->boxes[bm->current_box].tr[bm->current_layer][i]))){
            fprintf(llogfp, "day %e, box %d-%d %s (%d) starts: %.16f (%.16f)\n",
                bm->dayt, bm->current_box, bm->current_layer, Varname[i].name, i, em->localTracer[i],  bm->boxes[bm->current_box].tr[bm->current_layer][i]);
        }         
    }
    /**/

    it_count = 0;

    
    /* Loop for testing model results */
    while (time_left > 0)
    {
        it_count = it_count + 1;

        for (i=0; i<bm->ntracer; i++) {
            if(!(_finite(em->localTracer[i]))){
                fprintf(llogfp, "day %e, box %d-%d %s (%d) starts: %.16f\n",
                    bm->dayt, bm->current_box, bm->current_layer, Varname[i].name, i, em->localTracer[i]);
            }
        }
        
        NewWaterColumnBox
        (
            bm, 
            em,
            maxdeep,
            totaldeep,
            nz,
            dtsz, 
            llogfp);
             
           
        
        pre_index = ind_unstable_var;

        /* Check integration results */
        del = RelTol/dtsz;
        max_del = del;

        for (ij = 0; ij<bm->ntracer; ij++) {

            /* List fluxs and pools of every variable */
            if( bm->ecotest == 5 )
                printf("ij: %d, Netflux for %s is %e and local pool is %e\n", ij, Varname[ij].name, em->TracerFlux[ij],
                     em->localTracer[ij]);
                     
                     
     
            /* Find the most unstable variable and its maximum change rate */

            if ( ( Tolflag[ij] == 1 ) && ( em->localTracer[ij] > 0.01) )
                del= fabs(em->TracerFlux[ij]/ em->localTracer[ij]);

            if (del > max_del) {
                max_del=del;
                ind_unstable_var = ij;
            }
        } /* End of for (ij...) */

        /* Set a new time step size */
        dtsz = RelTol/max_del;


        /* Check if the new step size (unit: second) is too small, or not. */
          /* minimum time step reduced */
        if (dtsz< 0.1) {
           fprintf(llogfp,"Time step size %e (seconds) is too small.\n", dtsz);
           
           fprintf(llogfp,"The UNstable vari. %d is %s, its  em->localTracer=%g, Netflux =%g on day: %e in box: %d layer %d\n",
             ind_unstable_var, Varname[ind_unstable_var].name,
              em->localTracer[ind_unstable_var], em->TracerFlux[ind_unstable_var], bm->dayt, bm->current_box, bm->current_layer);
              
           Textfile_Dump(bm, llogfp);
           quit("Time step size %e (seconds) is too small due to UNstable vari. %s in box %d-%d\n",
               dtsz, Varname[ind_unstable_var].name, bm->current_box, bm->current_layer);
        }

        /* deduct the time left (if <0.1 second remaining include it also) */
        old_time_left = time_left;
        time_left = time_left - dtsz;
        if( time_left < 0.1) {
            dtsz = old_time_left;
            time_left = 0.0;
        }

        if(verbose > 1)
            fprintf(llogfp, "dtsz: %e, time_left: %e\n", dtsz, time_left);

        /** Dynamic integration **/
        /* Use one-step method to integrate all dynamic variables */
        for (ij=0; ij<bm->ntracer; ij++) {

            /* Check for those groups notactive */
            if(bm->do_availflag && Bioflag[ij]){

                if(!Activeflag[ij]){
                    /* Checkif non-zero flux */
                    if(em->TracerFlux[ij]) {
                        quit("Non-zero flux of %s in box %d layer %d on day %e\n",
                            Varname[ij].name, bm->current_box, bm->current_layer, bm->dayt);
                    }

                    /* Reset pool */
                    em->localTracer[ij] = 0.0;

                    /* Skip to next variable */
                    continue;
                }
            }

            /* Do once per day first */
            old_local_pool = em->localTracer[ij];
            if(it_count == 1){
                if( Tolflag[ij] >= 2 ){
                    em->localTracer[ij] = em->localTracer[ij] + em->TracerFlux[ij]*tsz;
                    dtstep = tsz;
                }
            }

            /* Do sensitive ones that are used to determine adaptive times step */
            if( Tolflag[ij] < 2 ){
                em->localTracer[ij] = em->localTracer[ij] + em->TracerFlux[ij]*dtsz;
                dtstep = dtsz;
            }


            if(!(_finite(em->localTracer[ij]))){
                fprintf(llogfp, "day: %e, box: %d, layer: %d %s localpool set to: %e (old_pool: %e, flux: %e, dt: %e)\n",
                    bm->dayt, bm->current_box, bm->current_layer, Varname[ij].name, em->localTracer[ij], old_local_pool, em->TracerFlux[ij], dtstep);
            }

            /* If pool is less than minimum value then set it to the minimum value */
            if( em->localTracer[ij] < bm->min_pool ){

                if(!bm->do_availflag || !Bioflag[ij] || (bm->do_availflag && Bioflag[ij] && Activeflag[ij])) {
                    if(( Tolflag[ij] > 0 ) && ( Tolflag[ij] < 3 ))
                        em->localTracer[ij] = bm->min_pool;   // Most pools just bounded below by minpool
                    else if( Tolflag[ij] == 3 )
                        em->localTracer[ij] = bm->min_pool / 100000000.0;
                        /* Vertebrate densities and carrion (discards) should be able to reach zero, but due to divide by
                        zero issues elsewhere in the code pull them up a wee bit short of zero */
                }
            }


            if( !Tolflag[ij] && !Fluxflag[ij] ){
                if(em->localTracer[ij] < 0)
                    em->localTracer[ij] = bm->min_pool;
            }

            /**/
            if(!(_finite(em->TracerFlux[ij])) || !(_finite(em->localTracer[ij]))){
                quit("day %e, box %d-%d %s: local_pool: %.16f, netflux: %.16f, (it_count %d, old_pool: %e, flux: %e, dt: %e)\n",
                    bm->dayt, bm->current_box, bm->current_layer, Varname[ij].name, em->localTracer[ij], em->TracerFlux[ij], it_count, old_local_pool, Netflux[ij], dtstep);
            }
            /**/
        }// for

        /** Diagnostic integration **/
        /* Use one-step method to integrate all diagnostic variables */
        /* Diagnostic variables */
        for(i = 0; i < numdiagvar; i++){
          
             /* Check for those groups notactive */
            if(bm->do_availflag && DiagBioflag[i])
                if(!DiagActiveflag[i])
                    /* Skip to next variable */
                    continue;
               
            /* Do once per day first */
            if(it_count == 1)
                if( DiagTolflag[i] >= 2 )
                    em->localDiag[i] = em->localDiag[i] + em->DiagFlux[i]*tsz;

            /* Do finer scale ones */
            if( DiagTolflag[i] < 2 )
                em->localDiag[i] = em->localDiag[i] + em->DiagFlux[i]*dtsz;
                
        }
        
           
        
        /* Fish variables */
        for (i=0; i<numfstatvar; i++) {

            ij = i + numdiagvar;
   
             /* Check for those groups notactive */
            if(bm->do_availflag && DiagBioflag[ij])
                if(!DiagActiveflag[ij])
                    /* Skip to next variable */
                    continue;
               
            /* Do once per day first */
            if(it_count == 1)
                if( DiagTolflag[ij] >= 2 )
                    em->localFish[i] = em->localFish[i] + em->FishFlux[i]*tsz;

            /* Do finer scale ones */
            if( DiagTolflag[ij] < 2 )
                em->localFish[i] = em->localFish[i] + em->FishFlux[i]*dtsz;
                
        }

        /* setup dtsz for next iteration */
        if ( time_left > 100.0 ) dtsz = time_left;

        /* Degugging aids */
        if( bm->ecotest == 5 ){
            quit("One iteration done. Current time_left is %e\n", time_left);
        }

        /**
        if( (bm->dayt == 1) || (bm->dayt == 5) || (bm->dayt == 10) || (bm->dayt == 30) || (bm->dayt == 100) || (bm->dayt == 250)){
            fprintf(llogfp,"Var: %s, pool: %g, flux: %g, time_left: %e, max_del: %e, box: %d, day: %e\n",
                Varname[ind_unstable_var].name, local_Pool[ind_unstable_var], Netflux[ind_unstable_var], time_left, max_del, bm->current_box, bm->dayt);
        }
        **/

    } /* End of while loop */


    if(bm->debug_it)
        fprintf(llogfp,"Time: %e, box:%d-%d it_count: %d\n", bm->dayt, bm->current_box, bm->current_layer, it_count);

    return;
}


void  SedimentAdapDiffMethod(MSEBoxModel *bm, double tsz, int maxdeep, int totaldeep, int nz, FILE *llogfp)

{
    int i;
    int numvar = numwcvar+numdiagvar+numfstatvar;
    int     ind_unstable_var = 0,  pre_index = 0, ij = 0, kij = 0;
    double  dtsz = 0, max_del = 0, del = 0, time_left = 0, old_time_left = 0, dtstep = 0, old_local_pool = 0;


    if(verbose > 1)
        printf("Doing adaptive timestep for box: %d, layer %d (Water Column(\n", bm->current_box, bm->current_layer);

    /* Initialize adaptive time step dtsz, time_left:
    */
    dtsz = tsz;
    time_left=dtsz;
    old_time_left = time_left;
        
    /* Assign initial values to local vectors local_Pool and Netflux
    */
    for (i=0; i<bm->ntracer; i++) {
        /* Set fluxes and flux pools to zero */
        if ( Fluxflag[i] == 1)
            em->localTracer[i] = 0.0;
        else
            em->localTracer[i] = bm->boxes[bm->current_box].sm.tr[bm->current_layer][i];
       
        em->TracerFlux[i] = 0;
    }    
    
    for(i = 0; i < bm->ndiag; i++) {
        if( (DiagFluxflag[i] == 1) || (bm->flagday && (!DiagFluxflag[i]) 
        && 
            (bm->current_layer > (bm->boxes[bm->current_box].nz - 2))))
            em->localDiag[i] = 0.0;
        else
            em->localDiag[i] = bm->boxes[bm->current_box].diagnost[i];
            
        em->DiagFlux[i] = 0;
    }
    
    for(i = 0; i < bm->nfstat; i++){
        em->localFish[i] = bm->boxes[bm->current_box].fishstat[i];
        em->FishFlux[i] = 0;        
    }
 
    /**/
    for (i=0; i<bm->ntracer; i++) {
        if(!(_finite(em->localTracer[i])) || !(_finite( bm->boxes[bm->current_box].tr[bm->current_layer][i]))){
            fprintf(llogfp, "day %e, box %d-%d %s (%d) starts: %.16f (%.16f)\n",
                bm->dayt, bm->current_box, bm->current_layer, Varname[i].name, i, em->localTracer[i],  bm->boxes[bm->current_box].tr[bm->current_layer][i]);
        }         
    }
    /**/

    it_count = 0;

    
    /* Loop for testing model results */
    while (time_left > 0)
    {
        it_count = it_count + 1;

        for (i=0; i<bm->ntracer; i++) {
            if(!(_finite(em->localTracer[i]))){
                fprintf(llogfp, "day %e, box %d-%d %s (%d) starts: %.16f\n",
                    bm->dayt, bm->current_box, bm->current_layer, Varname[i].name, i, em->localTracer[i]);
            }
        }
        
        NewSedimentBox
        (
            bm, 
            maxdeep,
            totaldeep,
            nz,
            dtsz, 
            llogfp);            
           
        
        pre_index = ind_unstable_var;

        /* Check integration results */
        del = RelTol/dtsz;
        max_del = del;

        for (ij = 0; ij<bm->ntracer; ij++) {

            /* List fluxs and pools of every variable */
            if( bm->ecotest == 5 )
                printf("ij: %d, Netflux for %s is %e and local pool is %e\n", ij, Varname[ij].name, em->TracerFlux[ij],
                     em->localTracer[ij]);
                     
                     
     
            /* Find the most unstable variable and its maximum change rate */

            if ( ( Tolflag[ij] == 1 ) && ( em->localTracer[ij] > 0.01) )
                del= fabs(em->TracerFlux[ij]/ em->localTracer[ij]);

            if (del > max_del) {
                max_del=del;
                ind_unstable_var = ij;
            }
        } /* End of for (ij...) */

        /* Set a new time step size */
        dtsz = RelTol/max_del;


        /* Check if the new step size (unit: second) is too small, or not. */
          /* minimum time step reduced */
        if (dtsz< 0.1) {
           fprintf(llogfp,"Time step size %e (seconds) is too small.\n", dtsz);
           
           fprintf(llogfp,"The UNstable vari. %d is %s, its  em->localTracer=%g, Netflux =%g on day: %e in box: %d layer %d\n",
             ind_unstable_var, Varname[ind_unstable_var].name,
              em->localTracer[ind_unstable_var], em->TracerFlux[ind_unstable_var], bm->dayt, bm->current_box, bm->current_layer);
              
           Textfile_Dump(bm, llogfp);
           quit("Time step size %e (seconds) is too small due to UNstable vari. %s in box %d-%d\n",
               dtsz, Varname[ind_unstable_var].name, bm->current_box, bm->current_layer);
        }

        /* deduct the time left (if <0.1 second remaining include it also) */
        old_time_left = time_left;
        time_left = time_left - dtsz;
        if( time_left < 0.1) {
            dtsz = old_time_left;
            time_left = 0.0;
        }

        if(verbose > 1)
            fprintf(llogfp, "dtsz: %e, time_left: %e\n", dtsz, time_left);

        /** Dynamic integration **/
        /* Use one-step method to integrate all dynamic variables */
        for (ij=0; ij<bm->ntracer; ij++) {

            /* Check for those groups notactive */
            if(bm->do_availflag && Bioflag[ij]){

                if(!Activeflag[ij]){
                    /* Checkif non-zero flux */
                    if(em->TracerFlux[ij]) {
                        quit("Non-zero flux of %s in box %d layer %d on day %e\n",
                            Varname[ij].name, bm->current_box, bm->current_layer, bm->dayt);
                    }

                    /* Reset pool */
                    em->localTracer[ij] = 0.0;

                    /* Skip to next variable */
                    continue;
                }
            }

            /* Do once per day first */
            old_local_pool = em->localTracer[ij];
            if(it_count == 1){
                if( Tolflag[ij] >= 2 ){
                    em->localTracer[ij] = em->localTracer[ij] + em->TracerFlux[ij]*tsz;
                    dtstep = tsz;
                }
            }

            /* Do sensitive ones that are used to determine adaptive times step */
            if( Tolflag[ij] < 2 ){
                em->localTracer[ij] = em->localTracer[ij] + em->TracerFlux[ij]*dtsz;
                dtstep = dtsz;
            }


            if(!(_finite(em->localTracer[ij]))){
                fprintf(llogfp, "day: %e, box: %d, layer: %d %s localpool set to: %e (old_pool: %e, flux: %e, dt: %e)\n",
                    bm->dayt, bm->current_box, bm->current_layer, Varname[ij].name, em->localTracer[ij], old_local_pool, em->TracerFlux[ij], dtstep);
            }

            /* If pool is less than minimum value then set it to the minimum value */
            if( em->localTracer[ij] < bm->min_pool ){

                if(!bm->do_availflag || !Bioflag[ij] || (bm->do_availflag && Bioflag[ij] && Activeflag[ij])) {
                    if(( Tolflag[ij] > 0 ) && ( Tolflag[ij] < 3 ))
                        em->localTracer[ij] = bm->min_pool;   // Most pools just bounded below by minpool
                    else if( Tolflag[ij] == 3 )
                        em->localTracer[ij] = bm->min_pool / 100000000.0;
                        /* Vertebrate densities and carrion (discards) should be able to reach zero, but due to divide by
                        zero issues elsewhere in the code pull them up a wee bit short of zero */
                }
            }


            if( !Tolflag[ij] && !Fluxflag[ij] ){
                if(em->localTracer[ij] < 0)
                    em->localTracer[ij] = bm->min_pool;
            }

            /**/
            if(!(_finite(em->TracerFlux[ij])) || !(_finite(em->localTracer[ij]))){
                quit("day %e, box %d-%d %s: local_pool: %.16f, netflux: %.16f, (it_count %d, old_pool: %e, flux: %e, dt: %e)\n",
                    bm->dayt, bm->current_box, bm->current_layer, Varname[ij].name, em->localTracer[ij], em->TracerFlux[ij], it_count, old_local_pool, Netflux[ij], dtstep);
            }
            /**/
        }// for

        /** Diagnostic integration **/
        /* Use one-step method to integrate all diagnostic variables */
        /* Diagnostic variables */
        for(i = 0; i < numdiagvar; i++){
          
             /* Check for those groups notactive */
            if(bm->do_availflag && DiagBioflag[i])
                if(!DiagActiveflag[i])
                    /* Skip to next variable */
                    continue;
               
            /* Do once per day first */
            if(it_count == 1)
                if( DiagTolflag[i] >= 2 )
                    em->localDiag[i] = em->localDiag[i] + em->DiagFlux[i]*tsz;

            /* Do finer scale ones */
            if( DiagTolflag[i] < 2 )
                em->localDiag[i] = em->localDiag[i] + em->DiagFlux[i]*dtsz;
                
        }
        
           
        
        /* Fish variables */
        for (i=0; i<numfstatvar; i++) {

            ij = i + numdiagvar;
   
             /* Check for those groups notactive */
            if(bm->do_availflag && DiagBioflag[ij])
                if(!DiagActiveflag[ij])
                    /* Skip to next variable */
                    continue;
               
            /* Do once per day first */
            if(it_count == 1)
                if( DiagTolflag[ij] >= 2 )
                    em->localFish[i] = em->localFish[i] + em->FishFlux[i]*tsz;

            /* Do finer scale ones */
            if( DiagTolflag[ij] < 2 )
                em->localFish[i] = em->localFish[i] + em->FishFlux[i]*dtsz;
                
        }

        /* setup dtsz for next iteration */
        if ( time_left > 100.0 ) dtsz = time_left;

        /* Degugging aids */
        if( bm->ecotest == 5 ){
            quit("One iteration done. Current time_left is %e\n", time_left);
        }

        /**
        if( (bm->dayt == 1) || (bm->dayt == 5) || (bm->dayt == 10) || (bm->dayt == 30) || (bm->dayt == 100) || (bm->dayt == 250)){
            fprintf(llogfp,"Var: %s, pool: %g, flux: %g, time_left: %e, max_del: %e, box: %d, day: %e\n",
                Varname[ind_unstable_var].name, local_Pool[ind_unstable_var], Netflux[ind_unstable_var], time_left, max_del, bm->current_box, bm->dayt);
        }
        **/

    } /* End of while loop */


    if(bm->debug_it)
        fprintf(llogfp,"Time: %e, box:%d-%d it_count: %d\n", bm->dayt, bm->current_box, bm->current_layer, it_count);

    return;
}

