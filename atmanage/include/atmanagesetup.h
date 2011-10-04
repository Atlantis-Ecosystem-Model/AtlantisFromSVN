/*
 *   atmanagesetup.h is a header file for parameter array read in information
 *   for the  ecological module in south east study
 *
 *   Author: Beth Fulton
 *   CSIRO Marine Laboratories
 *   2004
 *
 *   Revisions: 8/8/2004 Created from the sebiolsetup.h file
 *
 *				16/8/2004 Cut back to include only those integers and doubles actually
 *                 used in msemanagesetup.c
 *
 *              21/9/2004 Renamed FSL, FSO, FSF, FST and FSG to generic names so apply to
 *				   other models/generic case.
 *				   FSL -> FDC  (Ling -> Demersal_DC_Fish)
 *				   FSO -> FDO  (Orange_Roughy -> Demersal_O_Fish)
 *				   FSF -> FDB  (Flathead -> Demersal_B_Fish)
 *				   FST -> FVO  (Bluefin_Tuna -> Pisciv_O_Fish)
 *				   FSG -> SHB  (Gummy_Shark -> Shark_B)
 *
 *              6/10/2004 Added parameter initalisation for new fisheries (ptrawlPWN,
 *				   dtrawlFBP, midwcZL, trapFDE, dlineFDE, netFDE) and biological
 *				   groups (BML, BFF, ZL, PWN, FBP, FDE, FDF, FVB, SSK, SHR, SP, REP, WDG)
 *
 *				23/10/2004 Added midwcPWN and additional fisheries links
 *
 *				18/1/2005 Modfified age specific selectivity names so now just one
 *					addults and one juvenile entry for each group (rather than a fishery
 *					entry for each group)
 *
 *				8/6/2005 Added mowMA and the 3 groups FDM, FDP, WHS.
 *
 *				18/03/2008 Bec Gorton
 *				Removed all the now un-used variables.
 */

#ifndef _WIN32
	#define	UINT		unsigned int
	#define BOOL  UINT
#endif

/******************************************************************
Modelling variables for control of processes within the model
*/
int knife_curve;

int **catchind = 0, *flagdropeffort = 0, **BoxKeyMap = 0, *MPAKeyMap = 0, *checkedbox = 0, need_discard;

double ***p_fishi = 0, **k_cover = 0, ***Effort_vdistrib = 0, ****TACchange = 0,
	****Qchange = 0, ****DISCRDchange = 0, ****p_fish_origi = 0, ****mFCchange = 0, ***SELchange = 0,
	***EFFORTchange = 0, ***Pchange = 0, ***SWEPTchange = 0, ***selectivity = 0, ***Effort_hdistrib = 0,
	**mEff = 0, **FC_hdistrib = 0, **MPAendangered = 0, **SEASONAL = 0, **effort_scale = 0, ***CAPchange = 0,
	**CatchSum = 0, **OldCatchSum = 0, **gear_conflict = 0, *oldFishEndDay = 0, *scale_effort = 0, *prev_mult = 0,
	**origEffort_vdistrib = 0, **FC_case, *DistPeak = 0, *FrefAi = 0, *LeverUsei = 0;

/*******************************************************************
Defining keys to arrays for preference and fish distribution parameters.
These are exactly the same as the names used in the parameter file.
*/

char
	*ports_popchange = "ports_popchange",
	*ports_popnumchange = "ports_popnumchange",
	*ports_markets = "ports_markets",
	*SP_Concern = "SP_Concern",
	*estVirginBiom = "estBo",
	*refF_level = "Fref",
	*lever_to_use = "UseLever",
	*RegSeason = "RegSeason",
	*whichref = "whichref";

/* Initialisation arrays - for paramater readins then they are freed */

double
		*flagpulseRECi = 0,
		//*ports_popnumchangei = 0,
		*SP_of_Concernini = 0,
		//*ports_popchangei = 0,
		*whichrefi = 0, *RegSeasoni = 0;

