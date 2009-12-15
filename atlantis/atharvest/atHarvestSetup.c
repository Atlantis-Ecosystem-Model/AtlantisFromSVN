/**
 *	\file The C file containing the harvest setup code.
 *
 *
 *
 *	@author Bec Gorton 28/Nov/2008
 *
 *	Revisions:
 *
 *
 *	28-10-2009 Bec Gorton
 *	Finished rewriting the code to read in the input parameters from the XML file.
 *
 *	02-11-2009 Bec Gorton
 *	Added some function comments, changed where the allocateHarvestStruct function is called to ensure
 *	things are not allocated if the fisheries module is not 'on'.
 *
 */


/*  Open library routines */
/*  Open library routines */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <assert.h>
#include <math.h>
#include <sjwlib.h>
#include <attime.h>
#include <atlog.h>
#include <atHarvest.h>
#include <convertXML.h>
#include "atHarvestParamIO.h"


void setupFisheryPrmStrings(MSEBoxModel *bm);

/**
 * \brief Initialise the harvest module.
 */
void initHarvest(MSEBoxModel *bm, FILE *llogfp){
	int i,b, nf, sp;
	char convertedXMLFileName[50];

	setupFisheryPrmStrings(bm);


	if ( !bm->flag_fisheries_on ){
		return;
	}

	allocateHarvestStruct(bm);
	/* Build the converted filename */
	sprintf(convertedXMLFileName, "%s",bm->fishprmIfname);
	*(strstr(convertedXMLFileName, ".prm")) = '\0';
	strcat(convertedXMLFileName, ".xml");

	/* Convert the input file to XML */
	convertHarvestToXML(bm, bm->fishprmIfname, convertedXMLFileName);

	/* Do the first pass of the input file */
	readModelHarvestParameters(bm, convertedXMLFileName);

	/* Constant selectivity parameters */
	for ( i=0; i<bm->K_num_fisheries; i++ )
	{
		for ( b=0; b<2; b++ )
		{
			for(sp = 0; sp < bm->K_num_tot_sp; sp++){
				if(FunctGroupArray[sp].groupType == BIOMASS && FunctGroupArray[sp].isImpacted == TRUE){
					bm->atHarvestModule->selectivity[sp][i][b] = bm->SP_FISHERYprms[sp][i][sel_id];//sel_BCi[i];
				}
			}
//			bm->atHarvestModule->selectivity[BCguild_id][i][b] = bm->SP_FISHERYprms[BCguild_id][i][sel_id];//sel_BCi[i];
//			bm->atHarvestModule->selectivity[BDguild_id][i][b] = bm->SP_FISHERYprms[BDguild_id][i][sel_id];//sel_BDi[i];
//			bm->atHarvestModule->selectivity[BFSguild_id][i][b] = bm->SP_FISHERYprms[BFSguild_id][i][sel_id];//sel_BFSi[i];
//			bm->atHarvestModule->selectivity[BFFguild_id][i][b] = bm->SP_FISHERYprms[BFFguild_id][i][sel_id];//sel_BFFi[i];
//			bm->atHarvestModule->selectivity[BFDguild_id][i][b] = bm->SP_FISHERYprms[BFDguild_id][i][sel_id];//sel_BFDi[i];
//			bm->atHarvestModule->selectivity[BGguild_id][i][b] = bm->SP_FISHERYprms[BGguild_id][i][sel_id];//sel_BGi[i];
//			bm->atHarvestModule->selectivity[BMSguild_id][i][b] = bm->SP_FISHERYprms[BMSguild_id][i][sel_id];//sel_BMSi[i];
//			bm->atHarvestModule->selectivity[BMLguild_id][i][b] = bm->SP_FISHERYprms[BMLguild_id][i][sel_id];//sel_BMLi[i];
//			bm->atHarvestModule->selectivity[BMDguild_id][i][b] = bm->SP_FISHERYprms[BMDguild_id][i][sel_id];//sel_BMDi[i];
//			bm->atHarvestModule->selectivity[MAguild_id][i][b] = bm->SP_FISHERYprms[MAguild_id][i][sel_id];//sel_MAi[i];
//			bm->atHarvestModule->selectivity[SGguild_id][i][b] = bm->SP_FISHERYprms[SGguild_id][i][sel_id];//sel_SGi[i];
//			bm->atHarvestModule->selectivity[ZGguild_id][i][b] = bm->SP_FISHERYprms[ZGguild_id][i][sel_id];//sel_ZGi[i];
//			bm->atHarvestModule->selectivity[ZLguild_id][i][b] = bm->SP_FISHERYprms[ZLguild_id][i][sel_id];//sel_ZLi[i];
//			bm->atHarvestModule->selectivity[MBguild_id][i][b] = bm->SP_FISHERYprms[MBguild_id][i][sel_id];//sel_MBi[i];
		}

		/* Reset checks */
		bm->FISHERYprms[i][reset_id] = 1;
	}


	for ( nf=0; nf<bm->K_num_fisheries; nf++ ){
		if (bm->FISHERYprms[nf][flagchangeSEL_id] && !bm->flagchangesel) {
			warn("As flagchangeSEL > 0 for a fishery then setting general flagchangesel = 1\n");
			bm->flagchangesel = 1;
		}

		if (bm->FISHERYprms[nf][flagchangeP_id] && !bm->flagchangep) {
			warn("As flagchangeP > 0 for a fishery then setting general flagchangep = 1\n");
			bm->flagchangep = 1;
		}

		if (bm->FISHERYprms[nf][flagchangeSWEPT_id] && !bm->flagchangeswept) {
			warn("As flagchangeSWEPT > 0 for a fishery then setting general flagchangeswept = 1\n");
			bm->flagchangeswept = 1;
		}

		if (bm->FISHERYprms[nf][flagchangeEFF_id] && !bm->flagchangeeffort) {
			warn("As flagchangeEFF > 0 for a fishery then setting general flagchangeeffort = 1\n");
			bm->flagchangeeffort = 1;
		}
	}


}
/**
 * \brief Free the harvest library.
 *
 *
 */
void freeHarvest(MSEBoxModel *bm){

	if ( !bm->flag_fisheries_on ){
			return;
		}

	freeHarvestStruct(bm);
}

/*
 * \brief Setup the names of the fishery parameters.
 *
 *
 *
 */
void setupFisheryPrmStrings(MSEBoxModel *bm)
{
	int i;


	for(i = 0; i < tot_fisheries_prms; i++)
	{
		sprintf(bm->fisheryParamNAME[i], "%s", "");
	}

	sprintf(bm->fisheryParamNAME[flagdempelfishery_id], "%s", "_flagdempelfishery");
	sprintf(bm->fisheryParamNAME[tStart_id], "%s", "_tStart");
	sprintf(bm->fisheryParamNAME[tEnd_id], "%s", "_tEnd");
	sprintf(bm->fisheryParamNAME[start_manage_id], "%s", "_start_manage");
	sprintf(bm->fisheryParamNAME[end_manage_id], "%s", "_end_manage");
	sprintf(bm->fisheryParamNAME[flageffortmodel_id], "%s", "_effortmodel");
	sprintf(bm->fisheryParamNAME[flagexplore_id], "%s", "_explore");
	sprintf(bm->fisheryParamNAME[flagdropEFF_id], "%s", "_effortdrop");
	sprintf(bm->fisheryParamNAME[selcurve_id], "%s", "_selcurve");
	sprintf(bm->fisheryParamNAME[flagmanage_id], "%s", "_flagmanage");
	sprintf(bm->fisheryParamNAME[flagTACpartipcate_id], "%s", "flagTACparticipate_");

	sprintf(bm->fisheryParamNAME[flagcap_id], "%s", "_flagcap");
	sprintf(bm->fisheryParamNAME[flagcap_peak_id], "%s", "_flagcap_peak");
	sprintf(bm->fisheryParamNAME[flaguseall_id], "%s", "_flaguseall");

	sprintf(bm->fisheryParamNAME[flagseasonal_id], "%s", "_flagseasonal");
	sprintf(bm->fisheryParamNAME[flagmpa_id], "%s", "_flagmpa");
	sprintf(bm->fisheryParamNAME[flagchangeSEL_id], "%s", "_changeSEL");

	sprintf(bm->fisheryParamNAME[flagchangeP_id], "%s", "_changeP");
	sprintf(bm->fisheryParamNAME[flagchangeSWEPT_id], "%s", "_changeSWEPT");
	sprintf(bm->fisheryParamNAME[flagchangeEFF_id], "%s", "_changeEFF");
	sprintf(bm->fisheryParamNAME[flagchangeseason_id], "%s", "_changeseason");
	sprintf(bm->fisheryParamNAME[TACchange_id], "%s", "_TACchange");
	sprintf(bm->fisheryParamNAME[maxFCdepth_id], "%s", "_maxdepth");
	sprintf(bm->fisheryParamNAME[sel_b_id], "%s", "sel_b");

	sprintf(bm->fisheryParamNAME[sel_lsm_id], "%s", "sel_lsm");
	sprintf(bm->fisheryParamNAME[sel_normsigma_id], "%s", "sel_normsigma");
	sprintf(bm->fisheryParamNAME[sel_normlsm_id], "%s", "sel_normlsm");
	sprintf(bm->fisheryParamNAME[sel_lognormlsm_id], "%s", "sel_lognormlsm");
	sprintf(bm->fisheryParamNAME[sel_lognormsigma_id], "%s", "sel_lognormsigma");
	sprintf(bm->fisheryParamNAME[sel_gammasigma_id], "%s", "sel_gammasigma");
	sprintf(bm->fisheryParamNAME[sel_gammalsm_id], "%s", "sel_gammalsm");
	sprintf(bm->fisheryParamNAME[sel_bisigma_id], "%s", "sel_bisigma");

	sprintf(bm->fisheryParamNAME[sel_bilsm1_id], "%s", "sel_bilsm1");
	sprintf(bm->fisheryParamNAME[sel_bilsm2_id], "%s", "sel_bilsm2");
	sprintf(bm->fisheryParamNAME[swept_area_id], "%s", "_sweptarea");
	sprintf(bm->fisheryParamNAME[maxsaleprice_id], "%s", "_maxsaleprice");
	sprintf(bm->fisheryParamNAME[mEff_max_id], "%s", "_mEff_max");
	sprintf(bm->fisheryParamNAME[mEff_a_id], "%s", "_mEff_a");
	sprintf(bm->fisheryParamNAME[mEff_offset_id], "%s", "_mEff_offset");
	sprintf(bm->fisheryParamNAME[mEff_testfish_id], "%s", "_mEff_testfish");

	sprintf(bm->fisheryParamNAME[mEff_thresh_id], "%s", "_mEff_thresh");
	sprintf(bm->fisheryParamNAME[mEff_thresh_top_id], "%s", "_mEff_thresh_top");
	sprintf(bm->fisheryParamNAME[mEff_shift_id], "%s", "_mEff_shift");
	sprintf(bm->fisheryParamNAME[mFCscale_id], "%s", "_mFCscale");
	sprintf(bm->fisheryParamNAME[EffortLevel_id], "%s", "_Effort");
	sprintf(bm->fisheryParamNAME[CPUE_effort_thresh_id], "%s", "CPUEthresh");
	sprintf(bm->fisheryParamNAME[CPUE_effort_scale_id], "%s", "CPUEscale");
	sprintf(bm->fisheryParamNAME[cap_id], "%s", "_cap");
	sprintf(bm->fisheryParamNAME[seasonopen_id], "%s", "_seasonopen");
	sprintf(bm->fisheryParamNAME[seasonclose_id], "%s", "_seasonclose");
	sprintf(bm->fisheryParamNAME[mFCpeak_id], "%s", "_mFCpeak");

	sprintf(bm->fisheryParamNAME[use_min_lever_id], "%s", "_use_min_lever");
	sprintf(bm->fisheryParamNAME[landallTAC_sp_id], "%s", "_landallTAC_sp");
	sprintf(bm->fisheryParamNAME[max_num_sp_id], "%s", "_max_num_sp");
	sprintf(bm->fisheryParamNAME[infringe_id], "%s", "_infringe");
	sprintf(bm->fisheryParamNAME[FC_restrict_id], "%s", "_FC_restrict");
	sprintf(bm->fisheryParamNAME[FC_period_id], "%s", "_FC_period");
	sprintf(bm->fisheryParamNAME[FC_period2_id], "%s", "_FC_period2");

	sprintf(bm->fisheryParamNAME[FC_restrict_endangered_id], "%s", "_FC_restrict_endangered");
	sprintf(bm->fisheryParamNAME[FC_endanger_period_id], "%s", "_FC_endanger_period");
	sprintf(bm->fisheryParamNAME[EFF_num_changes_id], "%s", "_num_changes");
	sprintf(bm->fisheryParamNAME[CAP_num_changes_id], "%s", "_cap_changes");
	sprintf(bm->fisheryParamNAME[SEL_num_changes_id], "%s", "_sel_changes");
	sprintf(bm->fisheryParamNAME[SWEPT_num_changes_id], "%s", "_swept_changes");

	sprintf(bm->fisheryParamNAME[P_num_changes_id], "%s", "_p_changes");
	sprintf(bm->fisheryParamNAME[fisheriesflagactive_id], "%s", "flag");

}

