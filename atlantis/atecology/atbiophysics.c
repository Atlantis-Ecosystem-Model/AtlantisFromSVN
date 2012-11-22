/**************************************************************************//**
\file
\brief C file for running the environmental conditions (light, temperature etc)
\ingroup atecology

	File:		atbiophysics.c
	Created:	5/10/2005
	Author:		Beth Fulton,   CSIRO Marine Laboratories,  2005
				Based on work by Ouyang and Fulton for Port Phillip Bay
	Purpose:	C file for running the environmental conditions (light,
				temperature etc) for use in the ecological models in south east.
    Note:
    Revisions: 	5/10/2005 Created from atbiology.c (moved biophysical routines
					to this file)


				02-02-2009 Beth Fulton
				Changed the variable called small to small_num.

				06-04-2009 Bec Gorton
				Changed the Kd calculation in LightProcess to add the biomass of the
				phytoplankton in the same order as the 'new' code so that floating point adding
				issues are not obvious.

				20-07-2009 Bec Gorton
				Fixed a bug in the LightProcess code. This was missing the line:
					Y1 = (double*) pBox->sm.tr[pBox->sm.topk];
				to set the Y1 value to point to teh top of the sediment layer.
				Thus the light value at the last water column (0) was being over written.

				22-07-2009 Bec Gorton
				Added a commented out version of the new sediment code - this will change the
				light process code by including a sediment coefficient.

				23-07-2009 Bec Gorton
				Uncommented out the new light attenuation due to sediment in the water column coefficient in
				the light process function.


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
#include <assert.h>
#include <math.h>
#include <sjwlib.h>
#include "attime.h"
#include "atbiology.h"

/**************************************************************************//**
 *
 *	\brief This subroutine calculates light intensity on surfaces of all
 *  cells and on the bottom of the bottom cell in water column
 *
 *	Light falls off exponentially with depth.
 *	The light attenuation coefficient Kd is given by:
 *
 *	Kd = k_w + k_P * (PL + PS) + k_DON * DON + k_DL * (DL + DR) + k_IS + SED * k_sed
 *
 *	In any given cell, with an upper light intensity Itop, and thickness dz,
 *	the bottom light intensity is:
 *
 *	Ibot = Itop * exp(-Kd * dz)
 *
 *	The average light intensity is:
 *
 *	Iav = (Itop - Ibot) / (Kd * dz)
 *
 *	NB. The light intensity for sediment layers below the top sediment layer
 *	should be zero.
 *****************************************************************************/
void LightProcess(MSEBoxModel *bm, Box *pBox, FILE *llogfp)
{
	double  DepthBotm = 0;  /* Depth from water surface to the current cell bottom */
	int     ij = 0;
	double	*Y1 = 0;		/*Pointer to initial variables of a WC cell */
	double	Kd = 0;		/* Light Attenuation */
	double  Io = 0;		/* Defult light depth - not used yet so set to zero */
	double  dz = 0;			/* depth of a cell */
	double  lighttop = 0, lightbot = 0, lightsurf = 0, midwater_dz = 0;
	double  MB = 0, PL = 0, PS = 0, DON = 0, DL = 0, DR = 0, DF = 0;
	double totdepth = pBox->botz;
	int	numwclayer = pBox->nz;		/* Number of cells in WC */
	int	numsmlayer = pBox->sm.nz;	/* Number of cells in Sm */
	double layerSEDValue = 0.0;

	double addepth = 0, adfactor = 0, derivative = 0, KI_PL_aint = 0, KI_PS_aint = 0, KI_MB_aint = 0,
		KI_DF_aint = 0, ddepth = 0;

	if(verbose > 1)
	{
		printf("Light levels are assessed\n");
		fprintf(llogfp, "Light levels are assessed\n");
	}

/* 	Io and flagseason are global data */

/*	Get light intensity on the surface of a box from transport module,
	or from a constant data Io.
 */
	if (bm->flagseason == 1)
	   lighttop = pBox->swr;
	else {
		/* Default light level - FIX put this in if required by some one */
		quit("No non-seasonal light options available as yet. Eitehr make the model seasonal (flagseason = 1 in biol.prm) or code in Io\n");
		lighttop = Io;
	}

	/* If just using blanket night-day settings then set night time irradiance to low value */
	if((!bm->flagday) && (!bm->lim_sun_hours)){
		lighttop = 0.00000001;
	} else {
		/* Do nothing here and calculate light as if daytime
		   as prop_light_time will handle truncation of light
		   hours for purposes of primary production */
	}

	lightsurf = lighttop;

	/* Calculate thickness and light intensity on surfaces of water column cells */
	/* Loop for all water column cells */
	for (ij=numwclayer-1; ij>-1; ij--)  	{
	    Y1 = (double*) pBox->tr[ij];

	    MB = Y1[FunctGroupArray[MBguild_id].totNTracers[0]];
	    PL = Y1[FunctGroupArray[PLguild_id].totNTracers[0]];
	    PS = Y1[FunctGroupArray[PSguild_id].totNTracers[0]];
	    DF = Y1[FunctGroupArray[DFguild_id].totNTracers[0]];
	    DON = Y1[DON_i];
	    DL  = Y1[FunctGroupArray[DLguild_id].totNTracers[0]];
	    DR  = Y1[FunctGroupArray[DRguild_id].totNTracers[0]];

	    /* Calculate the light attenuation due to sediments in the water column
	     * If flagIsEstuary is false this value will just be 0.0
	     * */
	    if(bm->flagIsEstuary){
	    	layerSEDValue = Y1[SED_i] * k_SED;

			if(verbose > 1){
				fprintf(llogfp, "Calculating light coefficient due to sediment box %d:%d - k_SED = %e, Sed Tracer = %e, sediment light coefficient = %e\n", pBox->n, ij, k_SED, Y1[SED_i], layerSEDValue);
			}
	    }
/* Depth related water absorption of light to reflect difference between
coastal k_w and open ocean k_w */
		if(totdepth < k_w_depth)
		    Kd = k_w_deep + k_PN*(MB + PL + DF + PS)+ k_DON*DON + k_DL*(DL+DR) + k_IS + layerSEDValue;
		else
			Kd = k_w_shallow + k_PN*(MB + PL + DF + PS)+ k_DON*DON + k_DL*(DL+DR) + k_IS + layerSEDValue;

		if( bm->debug == debug_prey_biology_process && bm->dayt >= bm->checkstart && bm->dayt < bm->checkstop) {
			//fprintf(llogfp, "phytoBiomass = %.20e, Kd = %.20e\n", (MB + PL + DF + PS), Kd);
			fprintf(llogfp, "phytoBiomass = %.20e, Kd = %.20e, k_PN = %.20e, k_DON = %.20e, DON = %.20e, k_DL = %.20e\n", (MB + PL + DF + PS), Kd, k_PN, k_DON, DON, k_DL);
			fprintf(bm->logFile, "DL = %.20e, DR = %.20e, k_IS = %.20e, layerSEDValue = %.20e\n", DL, DR, k_IS, layerSEDValue);
		}
/* Water-column overloading of unused diagnostic  */
	    Y1[PercentDenitri_i] = Kd;

		DepthBotm = - pBox->gridz[ij];
	    dz = pBox->dz[ij];

		if(ij == numwclayer-1)
			midwater_dz = DepthBotm / 2.0;

		if(bm->flaglight){
/**
Optional - Light adaptation so that production is not so tightly bound
irradiance and does capture algae's ability to adapt to a wide range of light
conditions - adaptation calculated here.
**/
			ddepth = DepthBotm - dz/2.0;
			addepth = min(ddepth,K_addepth);
			adfactor = exp(-Kd * addepth);
			derivative = max(pBox->swr * KI_avail * adfactor,KIOP_min);

			KI_MB_aint = derivative - Y1[Light_Adaptn_MB_i];
			KI_PL_aint = derivative - Y1[Light_Adaptn_PL_i];
			KI_PS_aint = derivative - Y1[Light_Adaptn_PS_i];
			KI_DF_aint = derivative - Y1[Light_Adaptn_DF_i];
			Y1[Light_Adaptn_MB_i] += KIOP_shift * KI_MB_aint;
			Y1[Light_Adaptn_PL_i] += KIOP_shift * KI_PL_aint;
			Y1[Light_Adaptn_PS_i] += KIOP_shift * KI_PS_aint;
			Y1[Light_Adaptn_DF_i] += KIOP_shift * KI_DF_aint;
		}

	    lightbot = lighttop*exp(-Kd*dz);

		/* The neglible value is used at night and in very deep water */

		switch(bm->flaglightopt){
		case light_orig:
		case light_mid:
			if (dz != 0){
			   Y1[Light_i] = max(small_num,(lighttop-lightbot)/(Kd*dz));
			}
			else
			   Y1[Light_i] = max(small_num,lighttop);

			break;
		case light_bott:
			Y1[Light_i] = max(small_num,lightbot);
			break;
		case light_top:
			Y1[Light_i] = max(small_num,lighttop);
			break;
		default:
			quit("No such flaglightopt setting\n");
			break;
		}

		lighttop = lightbot;
	}

	/* Save light intensity on surface of the first sediment cell. */
	Y1 = (double*) pBox->sm.tr[pBox->sm.topk];
  	switch(bm->flaglightopt){
		case light_orig:
			lightbot = lightsurf*exp(-Kd*midwater_dz);

			/* For estuarine and deep water use the surface light levels,
			for the coastal water use the midwater light levels to reflect
			fact some coastal reefs are in shallow enough water to recieve
			some light. This is only really appropriate for use where
			the shelf boxes are set quite deep with minimal layering */

			if(totdepth < k_w_cdepth)
				Y1[Light_i] = max(small_num,lighttop);
			else {
				if(totdepth > k_w_depth)
					Y1[Light_i] = max(small_num,lighttop);
				else
					Y1[Light_i] = max(small_num,lightbot);
			}
			break;
		case light_bott: /* Light from bottom of water column */
			Y1[Light_i] = max(small_num,lightbot);
			break;
		case light_top:
		case light_mid:
						/* Light at top of sediment (same as lightbot as
						lighttop set = lightbot at end of watercolumn
						layer calcs */
			Y1[Light_i] = max(small_num,lighttop);
			break;
		default:
			quit("No such flaglightopt setting\n");
			break;
	}
	//assert((_finite(Y1[Light_i])));

	/* from the second sediment cell, LightIntensity is 0. */
	for(ij=pBox->sm.topk+1; ij<numsmlayer; ij++)
	{
	   Y1 = (double*) pBox->sm.tr[ij];
	   Y1[Light_i] = 0.0;
	}

	return;
}

/**************************************************************************//**
 *	\\brief Calculate O2depth
 *
 *	using
 *
 *	O2depth = 2 * [O2]sed * sediment_layer_thickness / [O2]bottom_H20
 *
 *	Based on formulation used by John Parlsow for Moreton Bay work.
 *
 *****************************************************************************/
void  O2DepthProcess( MSEBoxModel *bm, Box *pBox )
{
	int     ij = 0;
	double  smLayerThick;	/* Thickness of sediment layer */
	double	*Y1,			/* Pointer to initial variables of a water column cell */
			*Y2;			/* Pointer to initial variables of a sediment cell */
	double  O2_bottomH2O = 0, O2_sed = 0, O2activity = 0, irrigenh = 0, turbenh = 0, newO2 = 0;

	if(verbose > 1)
		printf("Oxygen levels are assessed\n");

	/* Identify the current box */
	bm->current_box = pBox->n;

	/* Get value of oxygen in the bottom water */
	ij = 0;
	Y1 = (double*) pBox->tr[ij];

	O2_bottomH2O = Y1[Oxygen_i];

	/* Get value of oxygen in the sediment */
	ij = pBox->sm.topk;
	Y2 = (double*) pBox->sm.tr[ij];
	smLayerThick = - pBox->sm.gridz[ij+1];

	O2_sed = Y2[Oxygen_i];

	/* Update the sediment oxygen levels */
	irrigenh = pBox->sm.irrigenh;
	turbenh = pBox->sm.turbenh;
	O2activity = min(1.0,max(irrigenh,turbenh));
	newO2 = (O2_sed * O2activity + O2_bottomH2O) / 2.0;
	O2_sed = newO2;

	O2depth = 2.0 * O2_sed * smLayerThick / (O2_bottomH2O + small_num);

	if( O2depth < 0.0 )
		O2depth = 0.0;

	if( O2depth > 10.0 )
		O2depth = 10.0;

	/* Update new oxygen concentration and horizon */
	bm->boxes[bm->current_box].sm.oxdepth = O2depth;
	Y2[Oxygen_i] = O2_sed;

	return;

}

/**************************************************************************//**
 *
 *	\brief Calculate current temperature at current depth at current time
 *
 *****************************************************************************/
void  TemperatureAtDepth(MSEBoxModel *bm, Box *pBox, double dayt, int numwclayer, double cdepth,
						   int clayer, double midpoint, int flagmodel, double *ansH2Otemp, FILE *llogfp)
{
	int i = 0, now_change = 0, past_change = 0, checked_already = 0;
	int depth_class = -1;
    double  surfH2Otemp = 0, deepH2Otemp = 0, basetemp = 0, end_date = 0, TmultA = 0, TmultB = 0,
		Tstart = 0, Tperiod = 0, T_scale = 0, base_salt = 0, SmultA = 0, SmultB = 0, Sstart = 0, Speriod = 0,
		S_scale = 0, ansSalt = 0, Vmult = 0, pH_scale = 0, ans_pH = 0, base_pH = 0, step1 = 0, pCO2 = 0,
		pHmultA = 0, pHmultB = 0, pHstart = 0, pHperiod = 0, current_O2 = 0, alk = 0, read_pCO2 = 0,
		coefft_T = 0, coefft_S = 0, coefft_O = 0, const_coefft, abs_temp = 0, K0 = 0, K1 = 0, K2 = 0,
		step2 = 0;
	double	*Y1;		/* Pointer to initial variables of a WC cell */

	Y1 = (double*) pBox->tr[clayer];

	checked_already = bm->checkedalready[pBox->n][clayer+flagmodel*bm->wcnz];
	*ansH2Otemp = 15.0;

	//fprintf(llogfp,"Time: %e, box: %d, basetemp: %e\n", bm->dayt, pBox->n, basetemp);

	/* Regression and southern hemisphere */
	if((bm->flagmodeltemp == 1) && (!bm->flaghemisphere)){
		/* Determine sea surface temperature using linear regression
		equations determined from CARS data. Assumes midpoint is
		the value in metres of the latitude (-ve metres as -ve latitude) */
		if(cdepth < -250.0){
			basetemp = 0.000005 * midpoint + 38.158;
		} else {
			basetemp = 0.000006 * midpoint + 38.365;
		}

		printf("in here, midpoint= %e\n", midpoint);
	} else if(bm->flagmodeltemp == 2){
		basetemp = bm->baseline_temp;
	} else {
		basetemp = Y1[Temp_i];
	}

//	fprintf(llogfp,"Time: %e, box: %d, basetemp: %e, flagmodeltemp: %d, flaghemisphere: %d (Y1: %e)\n",
//		bm->dayt, pBox->n, basetemp, bm->flagmodeltemp, bm->flaghemisphere, Y1[Temp_i]);

	if(!checked_already){		/* Only do calculations if haven't already */
		/* If general change in average base temperature through time (gradual change) calculate
		new levels here. Note don't need to correct end_date to seconds here as bm->dayt
		is in days too */
		if(bm->flagtempchange && (bm->dayt >= Tchange[0][start_id]) && (Tchange[0][start_id] != 0) ){
			for(i=0; i<Tchange_max_num; i++){
				if( bm->dayt >= Tchange[i][start_id])
					now_change = i;
			}
			end_date = (Tchange[now_change][start_id] + Tchange[now_change][period_id]);
			past_change = now_change - 1;
			TmultA = Tchange[now_change][mult_id];
			Vmult = Vchange[now_change][clayer][tempscale_id];
			if(now_change > 0)
				TmultB = Tchange[past_change][mult_id];
			else
				TmultB = 1;
			Tstart = Tchange[now_change][start_id];
			Tperiod = Tchange[now_change][period_id] + small_num;

			if( end_date < bm->dayt ){
				/* Change over */
				T_scale = TmultA;
			} else {
				/* Change still underway - calculate scaling based on time elapsed
				since change started */
				if( TmultA >= TmultB ){
					T_scale = TmultB + (TmultA - TmultB) * (bm->dayt - Tstart) / Tperiod;
				} else {
					T_scale = TmultB - (TmultB - TmultA) * (bm->dayt - Tstart) / Tperiod;
				}
			}

			/* Correct for differential effects with depth */
			T_scale *= Vmult;
		} else {
			T_scale = 1.0;
		}

		/* If appropriate use a regression to define the seasonal signal
		   Note that would normally convert degrees to radians as 2pi/360, but as got 365 days
		   in a revolution (one turn through the calendar) then divide by 365 instead. Also offset
		   the peak value by 31 days as don't peak summer heat in the water column until after mid summer
		   (so in February not January).
		*/
		if (bm->flagseason && bm->flagmodeltemp > 0){
			if(!bm->flaghemisphere) // Southern hemisphere
				surfH2Otemp = (bm->temp_amplitude*cos(2.0*3.1415926*(dayt-31.0)/365.0) + basetemp) * T_scale;
			else					// Northern hemisphere - allow for variation in season.
				surfH2Otemp = (bm->temp_amplitude*sin(2.0*3.1415926*(dayt-124.0)/365.0) + basetemp) * T_scale;
		} else{ // From data
			surfH2Otemp = basetemp * T_scale;
		}

//		fprintf(llogfp,"Time: %e, box: %d, basetemp: %e, flagmodeltemp: %d, bm->flagseason: %d, surfH2Otemp: %e, T_scale: %e\n",
//			bm->dayt, pBox->n, basetemp, bm->flagmodeltemp, bm->flagseason, surfH2Otemp, T_scale);

		H2Otemp = surfH2Otemp;

		/* If need be determine correction for depth */
		if(numwclayer > 1){
			/* Shape of this depth temperature relationship is due to fitting trendline
			to data from Bax and Williams 2000 SE ecosystem report and Parlsow et al 1996
			Tasmanian slope trophodynamics temperature-at-depth data (r-squared = 0.98) */
			deepH2Otemp = surfH2Otemp*exp(0.0011*cell_depth);

			H2Otemp = deepH2Otemp;
		}

		/* Save water temperature */
		Y1[Temp_i] = H2Otemp;

		if(Y1[Temp_i] > 40){
			fprintf(stderr,"Time: %e, box: %d, basetemp: %e, flagmodeltemp: %d, bm->flagseason: %d, surfH2Otemp: %e, T_scale: %e\n",
			bm->dayt, pBox->n, basetemp, bm->flagmodeltemp, bm->flagseason, surfH2Otemp, T_scale);

			warn("Your ocean is a bit warm. Time %e, box %d, Temperature is %e\n", bm->dayt, pBox->n, H2Otemp);
		}

		/* Scale salinity to represent environmental change through time (gradual change).
		Note don't need to correct end_date to seconds here as bm->dayt
		is in days too */

		base_salt = Y1[Salinity_i];

		if(bm->flagsaltchange && (bm->dayt >= Schange[0][start_id]) && (Schange[0][start_id] != 0) ){
			for(i=0; i<Schange_max_num; i++){
				if( bm->dayt >= Schange[i][start_id])
					now_change = i;
			}
			end_date = (Schange[now_change][start_id] + Schange[now_change][period_id]);
			past_change = now_change - 1;
			SmultA = Schange[now_change][mult_id];
			Vmult = Vchange[now_change][clayer][saltscale_id];
			if(now_change > 0)
				SmultB = Schange[past_change][mult_id];
			else
				SmultB = 1;
			Sstart = Schange[now_change][start_id];
			Speriod = Schange[now_change][period_id] + small_num;

			if( end_date < bm->dayt ){
				/* Change over */
				S_scale = SmultA;
			} else {
				/* Change still underway - calculate scaling based on time elapsed
				since change started */
				if( SmultA >= SmultB ){
					S_scale = SmultB + (SmultA - SmultB) * (bm->dayt - Sstart) / Speriod;
				} else {
					S_scale = SmultB - (SmultB - SmultA) * (bm->dayt - Sstart) / Speriod;
				}
			}

			/* Correct for differential effects with depth */
			S_scale *= Vmult;
		} else {
			S_scale = 1.0;
		}

		ansSalt = base_salt * S_scale;
		Y1[Salinity_i] = ansSalt;
		current_SALT = ansSalt;

		/* Scale pH to represent environmental change through time (gradual change).
		 Note don't need to correct end_date to seconds here as bm->dayt
		 is in days too */

		if(bm->flagmodelpH && (bm->flagmodelpH != disable_pH)){

			if(bm->tspCO2 == NULL) {
				quit("You can not use the setting flagmodelpH = 1 and fail to supply the pCO2 time series\n");
			}

			/* Get depth */
			if (cell_depth < bm->pH_surface_depth){
				depth_class = pH_surface_water;
			} else if (cell_depth < bm->pH_mid_depth){
				depth_class = pH_mid_water;
			} else {
				depth_class = pH_deep_water;
			}

			/* Calculate alkalinity using an empirical relationship
			 * First get the coefficients - from Bostock et al 2012 poster
			 */
			switch (depth_class) {
			case pH_surface_water:
				coefft_T = bm->pH_surface_coefft_T;
				coefft_S = bm->pH_surface_coefft_S;
				coefft_O = bm->pH_surface_coefft_O;
				const_coefft = bm->pH_surface_const;
				break;
			case pH_mid_water:
				coefft_T = bm->pH_mid_coefft_T;
				coefft_S = bm->pH_mid_coefft_S;
				coefft_O = bm->pH_mid_coefft_O;
				const_coefft = bm->pH_mid_const;
				break;
			case pH_deep_water:
				coefft_T = bm->pH_deep_coefft_T;
				coefft_S = bm->pH_deep_coefft_S;
				coefft_O = bm->pH_deep_coefft_O;
				const_coefft = bm->pH_deep_const;
				break;
			default:
				quit("No such depth option (%d) available for the calculated pH level\n", depth_class);
				break;
			}

			/* Second get the actual alkalinity result */
			current_O2 = Y1[Oxygen_i];
			current_O2 /= 31.988; // Converting from mg/m3 to umol/L 
			alk = coefft_T * H2Otemp + coefft_S * current_SALT + coefft_O * current_O2 + const_coefft;
			alk /= (1000.0 * 1000.0);  // Converting umol/kg -> meq/L -> M/kg

			/* Convert alkalinity to pH - equations taken from
			 * Chapter 9 "Chemistry of Carbonic Acid in Water"
			 * IAEA Volume on "Environmental Isotopes in the Hydrological Cycle : Principles and Applications" */
			abs_temp = H2Otemp + 273.15;  // Temperature in Kelvin
			step1 = -60.2409 + (9345.17 / abs_temp) + 23.3585 * log(0.01 * abs_temp)
		     + current_SALT * (0.023517 - 0.023656 * 0.01 * abs_temp + 0.0047036 * (0.01 * abs_temp) * (0.01 * abs_temp));
			K0 = exp(step1);
			step1 = -1.0 * ((3670.7 / abs_temp) - 62.008 + 9.7944 * log(abs_temp) - 0.0118 * current_SALT + 0.000116 * current_SALT * current_SALT);
			K1 = pow(10.0,step1);
			step1 = -1.0 * ((1394.7 / abs_temp) + 4.777 - 0.0184 * current_SALT + 0.000118 * current_SALT * current_SALT);
			K2 = pow(10.0,step1);
			read_pCO2 = tsEval(bm->tspCO2, bm->pCO2_id, bm->t); // Assume pCO2 is in ppm CO2 equivalence concentrations (as for RCP files in 2012)
			pCO2 = read_pCO2 / 1000000.0;   // convert from ppm to correct units
			step1 = K1 * K0 * pCO2;
			step2 = K1 * K2 * K0 * pCO2;
			base_pH = -log10((step1 + sqrt(step1 * step1 + 8.0 * alk * step2)) / (2 * alk));
		} else {
			/* Read from file with salinity and temperature */
			base_pH = Y1[pH_i];
		}

		/* This is how to get in atmospheric ppm change as only calculate alkalinity here, so need acidity effect too */
		if(bm->flagpHchange && (bm->dayt >= pHchange[0][start_id]) && (pHchange[0][start_id] != 0) ){
			for(i=0; i<pHchange_max_num; i++){
				if( bm->dayt >= pHchange[i][start_id])
					now_change = i;
			}
			end_date = (pHchange[now_change][start_id] + pHchange[now_change][period_id]);
			past_change = now_change - 1;
			pHmultA = pHchange[now_change][mult_id];
			Vmult = Vchange[now_change][clayer][pHscale_id];
			if(now_change > 0)
				pHmultB = pHchange[past_change][mult_id];
			else
				pHmultB = 1;
			pHstart = pHchange[now_change][start_id];
			pHperiod = pHchange[now_change][period_id] + small_num;

			if( end_date < bm->dayt ){
				/* Change over */
				pH_scale = pHmultA;
			} else {
				/* Change still underway - calculate scaling based on time elapsed
				since change started */
				if( pHmultA >= pHmultB ){
					pH_scale = pHmultB + (pHmultA - pHmultB) * (bm->dayt - pHstart) / pHperiod;
				} else {
					pH_scale = pHmultB - (pHmultB - pHmultA) * (bm->dayt - pHstart) / pHperiod;
				}
			}

			/* Correct for differential effects with depth */
			pH_scale *= Vmult;
		} else {
			pH_scale = 1.0;
		}

		ans_pH = base_pH * pH_scale;
		Y1[pH_i] = ans_pH;
		current_PH = ans_pH;

		if(bm->dayt < 1.0){  // So its initialised
			pBox->last_pH[bm->current_layer] = current_PH;
		}

		pBox->pH_change[bm->current_layer] = pBox->last_pH[bm->current_layer] - current_PH;
		pBox->last_pH[bm->current_layer] = current_PH;

		/* Update checked counter */
		bm->checkedalready[pBox->n][clayer+flagmodel*bm->wcnz]++;
	}

	*ansH2Otemp = H2Otemp;
	return;
}
