/*
 *   atTracer.h is a header file for the variable (tracer) ids/names
 *   for the ecological module in south east study
 *
 *   Author: Bec Gorton
 *   CSIRO Marine Laboratories
 *   2008
 *
 *   Revisions: 13/9/2004 Created to replace all of the other instances of these variables.
 *			A single header can now be included to reference the tracer index values.
 *
 *	29-01-2010 Bec Gorton
 *	Removed the old definitions of the harvest tracers. These are now stored in the FunctionalGroupStruct and FisheryStruct
 *	structures.
 *
 *	02-08-2012 Bec Gorton
 *	Added the P and C tracers.
*/

/*******************************************************************************
Tracer indices
*/
extern int
    Diatom_S_i,
    MicroPB_S_i,
    NO3_i,
    NH3_i,
    MicroNut_i,
    DON_i,
    Oxygen_i,
    Si_i,
    Det_Si_i,
    Light_i,
    DayLight_i,
    Temp_i,
    pH_i,
    Denitrification_i,
    Nitrification_i,
    PercentDenitri_i,
    Nitrif_eff_i,
    Denitrif_eff_i,
    Stress_i,
    Water_i,
    Salinity_i,
    SED_i,
    Chl_a_i,
    Recyc_N_i,
    Don_Prod_i,
    DiagNGain_i,
    DiagNLoss_i,
    DiagNFlux_i,
    PelDem_ratio_i,
    PiscPlank_ratio_i,
    InfEpi_ratio_i,
    DivCount_i,
    C_i,
    P_i,
    TOP_i,
    CO2_i,
    Rugosity_i,
	AragoniteSat_i,
    Soil_i,
    SoilP_i,
    tot_soilOM_i,
    tot_soilnut_i,
    dredgeAct_i,
    shipAct_i;

