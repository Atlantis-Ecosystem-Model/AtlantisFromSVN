/**
 *	\brief The process functions for land related processes
 *	\ingroup atecology
 *
 *
 *	At present the only land functionality is movement into/out of land boxes of vertebrates.
 *	Only prescribed movement is supported for groups that are active in land boxes.
 *
 *	Vertebrates in land boxes will reproduce and age as per normal.
 *
 *
 *
 *
 *	15-11-2014 Bec Gorton
 *	Created the file
 */

/*  Open library routines */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <sjwlib.h>
#include <atecology.h>

/**
 \file
 \brief The land related ecological processes.

 **/

/*
 * brief\ Day to day ice algal production
 *
 */
void Land_PrimaryProduction(MSEBoxModel *bm) {

	// Nothing to do here yet as not doing explicit vegetation as yet
	return;
}

/*
 * brief\ Ice related habitat state
 *
 */
void Land_HabitatState(MSEBoxModel *bm) {
	int b;

	/* Set habitat state - at present nothing to do here so long
	 * as land available in the cell then that is sufficient
	 * TODO: Actually flesh that out once have some idea of terrestrial features desired
	 */

	for (b = 0; b < bm->nbox; b++) {
		if (bm->boxes[b].has_land) {
			bm->boxes[b].land_habitat_qual = 1.0;
		}
	}

	return;
}

/**
 * Land process function.
 *
 *
 */
void Ecology_Land_Biology_Process(MSEBoxModel *bm, Box *pBox) {

	int k, ij;
	int maxdeep = bm->wcnz;
	int totaldeep = pBox->nz;
	BoxLayerValues *boxLayerInfo = (BoxLayerValues *) malloc(sizeof(BoxLayerValues));
    int FlagModel = LAND_BASED;  // Land trigger - largely like being epibenthic
    double this_dz = pBox->dz[bm->current_layer];
    //double cell_depth;
    double midpoint = pBox->inside.y;
    double ratioC, sedC;
    int totfluxout = bm->K_num_tot_sp + bm->K_num_physiochem;
    int totout = bm->K_num_tot_sp + 2; // Extra entries for remineralisation and final flux
    
    /* Do property initialisation and setting */
    bm->current_box = pBox->n;
    bm->current_layer = 0;
    
    if (verbose && (bm->dayt >= bm->checkstart))
        fprintf(bm->logFile, "processing land layer %d in box %d\n", 0, bm->current_box);
    
    if(!this_dz)
        this_dz = bm->minseddz;
    bm->cell_vol = pBox->area * this_dz;
    //cell_depth = pBox->dz[bm->current_layer];

    boxLayerInfo->NutsProd = Util_Alloc_Init_2D_Long_Double(K_num_nutrients, bm->num_active_habitats, 0.0);
    boxLayerInfo->NutsProdGlobal = Util_Alloc_Init_3D_Long_Double(K_num_nutrients, bm->num_active_habitats, bm->num_active_habitats, 0.0);
    boxLayerInfo->NutsLost = Util_Alloc_Init_2D_Long_Double(K_num_nutrients, bm->num_active_habitats, 0.0);
    boxLayerInfo->NutsLostGlobal = Util_Alloc_Init_3D_Long_Double(K_num_nutrients, bm->num_active_habitats, bm->num_active_habitats, 0.0);
    boxLayerInfo->DetritusProd = Util_Alloc_Init_2D_Long_Double(K_num_nutrients, bm->num_active_habitats, 0.0);
    boxLayerInfo->DetritusProdGlobal = Util_Alloc_Init_3D_Long_Double(K_num_nutrients, bm->num_active_habitats, bm->num_active_habitats, 0.0);
    boxLayerInfo->DetritusLost = Util_Alloc_Init_2D_Long_Double(K_num_nutrients, bm->num_active_habitats, 0.0);
    boxLayerInfo->DetritusLostGlobal = Util_Alloc_Init_3D_Long_Double(K_num_nutrients, bm->num_active_habitats, bm->num_active_habitats, 0.0);
    
    /** Allocate storage for the local copies of the tracers and flux values */
    boxLayerInfo->localWCTracers = Util_Alloc_Init_1D_Double(2 * numwcvar + numepivar, 0.0);
    boxLayerInfo->localWCFlux = Util_Alloc_Init_1D_Double(2 * numwcvar + numepivar, 0.0);
    
    boxLayerInfo->localSEDTracers = Util_Alloc_Init_1D_Double(numwcvar, 0.0);
    boxLayerInfo->localSEDFlux = Util_Alloc_Init_1D_Double(numwcvar, 0.0);
    
    boxLayerInfo->localEPITracers = Util_Alloc_Init_1D_Double(numwcvar, 0.0);
    boxLayerInfo->localEPIFlux = Util_Alloc_Init_1D_Double(numwcvar, 0.0);
    
    /* Number of ice tracers is the same as the number of wc tracers as the tracers are added onto the end of tinfo.*/
    boxLayerInfo->localICETracers = Util_Alloc_Init_1D_Double(numwcvar, 0.0);
    boxLayerInfo->localICEFlux = Util_Alloc_Init_1D_Double(numwcvar, 0.0);
    
    boxLayerInfo->localDiagTracers = Util_Alloc_Init_1D_Double(numdiagvar, 0.0);
    boxLayerInfo->localDiagFlux = Util_Alloc_Init_1D_Double(numdiagvar, 0.0);
    
    boxLayerInfo->localFishTracers = Util_Alloc_Init_1D_Double(numfstatvar, 0.0);
    boxLayerInfo->localFishFlux = Util_Alloc_Init_1D_Double(numfstatvar, 0.0);
    
    boxLayerInfo->DebugInfo = Util_Alloc_Init_3D_Double(Diagnostnlevel_id, bm->num_active_habitats, totout, 0.0);
    boxLayerInfo->DebugFluxInfo = Util_Alloc_Init_3D_Double(2, bm->num_active_habitats, totfluxout, 0.0);
    
    boxLayerInfo->BB_DL = 0.0;
    boxLayerInfo->BB_DR = 0.0;
    boxLayerInfo->PB_DL = 0.0;
    boxLayerInfo->PB_DR = 0.0;
    
    boxLayerInfo->DIN = 0.0;

    /** Get porosoty and layer thickness data at the top cell in sediment - same as in Box_Bio_Process() **/
    ij = pBox->sm.topk;
    current_layer_sed = ij;
    sporosity = (double) pBox->sm.porosity[ij];
    
    if (!bm->supplied_stress)
        surf_stress = (double) pBox->stress / 1000.0;
    else  // Used if supplied as initial condition or using relationship from Mitchener and Torfs, 1996 */
        surf_stress = (double) pBox->stress;
    
    if (bm->flagIsEstuary){
        Susp_Sed = pBox->tr[bm->current_layer][SED_i];
    } else {
        if (!bm->resuspension)
            Susp_Sed = 1.0;
        else
            Susp_Sed = pBox->stress * pBox->area / bm->cell_vol;
    }
    
    /* Set benthos stimulation of bacteria */
    sedC = (sporosity - 0.225) / 0.004;
    ratioC = sedC / 193.75;
    if (flagbactstim)
        Bact_stim = bm->boxes[bm->current_box].sm.turbenh * ratioC;
    else
        Bact_stim = 1.0; // Originally introduced while model being balanced
    
    /* Get layer thicknesses */
    smLayerThick = -pBox->sm.gridz[1];
    wcLayerThick = -pBox->gridz[0] - (-pBox->gridz[1]);
    
    if (smLayerThick < 0.0)
        smLayerThick = small_num;
    
    /* Use this if get model anomalies with nutrients in water <1m due to epibenthos */
    if (bm->constrain_wc)
        wcLayerThick = max(wcLayerThick, 1.0);
    
    if (!wcLayerThick) {
        fprintf(bm->logFile, "WARNING box %d layer %d has water depth of %e\n", bm->current_box, bm->current_layer, wcLayerThick);
        wcLayerThick += small_num;
    }
    
    if (!smLayerThick) {
        fprintf(bm->logFile, "WARNING box %d layer %d has sediment depth of %e\n", bm->current_box, bm->current_layer, smLayerThick);
        smLayerThick += small_num;
    }
    
    // Initialise diet data content - if required
    if (bm->flagdietcheck) {
        ReInitDietData(bm, pBox->n);
    }

    /*** Actual biological calculations ***/
    Parameter_Q10(bm, pBox, bm->dayt, 1, current_depth, bm->current_layer, midpoint, WC, bm->logFile);
    
    /* Spawning */
    Vertebrate_Reproduction(bm, 0, maxdeep, totaldeep, 1, boxLayerInfo->localWCTracers, bm->logFile);
    Invertebrate_Reproduction(bm, 0, maxdeep, totaldeep, boxLayerInfo->localWCTracers, boxLayerInfo->localEPITracers, bm->logFile);
    
    /* Run Adaptive Difference Method */
    Adapt_Diff_Method(bm, FlagModel, bm->dt, boxLayerInfo, bm->logFile);
    
	/* Transfer all the temporary values back to their final locations */
    for (ij = 0; ij < numwcvar; ij++) {
        newwctr[bm->current_box][0][ij] = boxLayerInfo->localWCTracers[ij]; /* To bottom cell in WC */
        newsedtr[bm->current_box][0][ij] = boxLayerInfo->localSEDTracers[ij]; /* To top cell in sediment*/
    }
    
    for (ij = 0; ij < numepivar; ij++) /* To epibenthic variables*/
        pBox->epi[ij] = boxLayerInfo->localEPITracers[ij];
    for (k = 0; k < numdiagvar; k++)
        pBox->diagnost[k] = boxLayerInfo->localDiagTracers[k]; /* To diagnostics */
    for (k = 0; k < numfstatvar; k++)
        pBox->fishstat[k] = boxLayerInfo->localFishTracers[k]; /* To fisheries statistics */
    
    /* Free up the allocated memory */
    free1d(boxLayerInfo->localWCTracers);
    free1d(boxLayerInfo->localSEDTracers);
    free1d(boxLayerInfo->localEPITracers);
    free1d(boxLayerInfo->localICETracers);
    
    free1d(boxLayerInfo->localWCFlux);
    free1d(boxLayerInfo->localSEDFlux);
    free1d(boxLayerInfo->localEPIFlux);
    free1d(boxLayerInfo->localICEFlux);
    
    free1d(boxLayerInfo->localDiagFlux);
    free1d(boxLayerInfo->localDiagTracers);
    free1d(boxLayerInfo->localFishFlux);
    free1d(boxLayerInfo->localFishTracers);
    
    if (verbose && (bm->dayt >= bm->checkstart))
        printf("Free debug info\n");
    
    free3d(boxLayerInfo->DebugInfo);
    free3d(boxLayerInfo->DebugFluxInfo);
    
    d_free2longd(boxLayerInfo->NutsProd);
    d_free3longd(boxLayerInfo->NutsProdGlobal);
    d_free2longd(boxLayerInfo->NutsLost);
    d_free3longd(boxLayerInfo->NutsLostGlobal);
    d_free2longd(boxLayerInfo->DetritusProd);
    d_free3longd(boxLayerInfo->DetritusProdGlobal);
    d_free2longd(boxLayerInfo->DetritusLost);
    d_free3longd(boxLayerInfo->DetritusLostGlobal);
    
    free(boxLayerInfo);
}
