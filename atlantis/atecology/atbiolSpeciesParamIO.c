/*******************************************************************//**
 \file
 \brief Functions to load the functional group parameters from the biology input file.
 \ingroup atecology

 File:			atbiolParamIO.c

 Purpose:        Functions to load parameters from the biology input file.


 Revisions:      20/05/2008 Bec Gorton

 Changed the buflen from 200 to 500 to allow for Issacs input file to be read.
 Also ignoring lines that start with a digit or ).

 20-01-2009 Bec Gorton
 Added the age_structured_prey flag to the species parameters.

 02-02-2009 Beth Fulton
 Added the home range species parameters. Also added a new value called
 must_have so that we can set check the species params that must be loaded.

 03-02-2009 Bec Gorton
 Simplified how the number of species parameters is set. This is all now set in the
 atlantisboxmodel.h header file.

 15-05-2009 Bec Gorton
 Changed the structure of the XML document to use a more generic Attribute structure.
 Also started changing the names of the species attributes to get rid of the
 constant use of the word flag - this will now only be used when
 the attribute is a boolean.

 *********************************************************************/

/*  Open library routines */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <ctype.h>
#include <malloc.h>
#include <sjwlib.h>
#include <netcdf.h>
#include <atecology.h>
//#include "atbiology.h"
#include "atbiolParamIO.h"

SpeciesParamStruct speciesParamStructArray[numSpeciesParams] = {

		/** Functional Group Flags */
		{ "Group_Functioning_Flag", flag_id, binary_check, 1 },
		{ "Preferred_Location_Trend_Flag", flagdem_id, binary_check, 1 },
		{ "IsPlanktivore_Flag", flagplankfish_id, binary_check, 1 },
		{ "IsBird_Flag", isbird_id, binary_check, 1 },
		{ "IsShark_Flag", isshark_id, binary_check, 1 },
		{ "IsMammal_Flag", ismammal_id, binary_check, 1 },
		{ "Flux_Threshhold", flux_thresh_id, no_checking, 1 },
		{ "Flux_Damp", flux_damp_id, no_checking, 1 },

		/** Reproduction parameters */
		{ "Bearlive_Flag", flagbearlive_id, binary_check, 1 },
		{ "Feed_While_Spawn_Flag", feed_while_spawn_id, binary_check, 1 },
		{ "Temp_Sensitive_Flag", flagtempsensitive_id, binary_check, 1 },
		{ "FLAG_MOTHER", flagmother_id, integer_check, 1 },
		{ "FLAG_RECRUIT", flagrecruit_id, integer_check, 1 },
		{ "FLAG_RECPEAK", flagrecpeak_id, integer_check, 1 },
		{ "FLAG_LOCALRECRUIT", flaglocalrecruit_id, integer_check, 1 },
		{ "FLAG_RECRUIT_PERIOD", Recruit_Period_id, integer_check, 1 },
		{ "FLAG_RECRUIT_TIME", Recruit_Time_id, integer_check, 1 },
		{ "FLAG_SPAWN_PERIOD", spawn_period_id, integer_check, 1 },
		{ "FLAG_KSPA", KSPA_id, no_checking, 1 },
		{ "FLAG_FSP", FSP_id, no_checking, 1 },

				/** Habitat parameters */
		{ "IsHabitat_Dependent_Flag", habitat_dependent_id, binary_check, 1 },
		{ "FLAG_KCOV_JUV", Kcov_juv_id, no_checking, 1 },
		{ "FLAG_BCOV_JUV", Bcov_juv_id, no_checking, 1 },
		{ "FLAG_KCOV_AD", Kcov_ad_id, no_checking, 1 },
		{ "FLAG_BCOV_AD", Bcov_ad_id, no_checking, 1 },

		/** Recruitment paramters */
		{ "FLAG_AGE_MAT", age_mat_id, integer_check, 1 },
		{ "FLAG_RECOVERSTART", recover_start_id, integer_check, 1 },
		{ "FLAG_KWSR", KWSR_id, no_checking, 1 },
		{ "FLAG_KWRR", KWRR_id, no_checking, 1 },
		{ "FLAG_RECOVER_MULT", recover_mult_id, no_checking, 1 },
		{ "FLAG_BHBETA", BHbeta_id, no_checking, 1 },
		{ "FLAG_BHALPHA", BHalpha_id, no_checking, 1 },
		{ "FLAG_RBETA", Rbeta_id, no_checking, 1 },
		{ "FLAG_RALPHA", Ralpha_id, no_checking, 1 },
		{ "FLAG_PP", PP_id, no_checking, 1 },
		{ "FLAG_LOG_MULT", log_mult_id, no_checking, 1 },
		{ "FLAG_MIN_SPAWN_TEMP", min_spawn_temp_id, no_checking, 1 },
		{ "FLAG_MAX_SPAWN_TEMP", max_spawn_temp_id, no_checking, 1 },
		{ "FLAG_AGECLASSSIZE", AgeClassSize_id, no_checking, 1 },

		{ "FLAG_KA", KA_id, no_checking, 1 },
		{ "FLAG_KB", KB_id, no_checking, 1 },

		/** Detritus_Conversion parameters */
		{ "FLAG_FDM", FDMort_id, no_checking, 1 },
		{ "FLAG_FDG", FDG_id, no_checking, 1 },
		{ "FLAG_FDGDL", FDGDL_id, no_checking, 1 },
		{ "FLAG_FDGDR", FDGDR_id, no_checking, 1 },

				/**Diet_Information parameters */
		{ "FLAG_CATCHEATE", catcheater_id, integer_check, 1 },
		{ "FLAG_ACTIVE", flagactive_id, integer_check, 1 },
		{ "FLAG_VLA_T15", vla_T15_id, no_checking, 1 },
		{ "FLAG_KL", KL_id, no_checking, 1 },
		{ "FLAG_KU", KU_id, no_checking, 1 },
		{ "FLAG_KUP", KUP_id, no_checking, 1 },
		{ "FLAG_KLP", KLP_id, no_checking, 1 },
		{ "FLAG_KDEP", KDEP_id, no_checking, 1 },
		{ "FLAG_VLB", vlb_id, no_checking, 1 },
		{ "FLAG_HTA", hta_id, no_checking, 1 },
		{ "FLAG_HTB", htb_id, no_checking, 1 },
		{ "FLAG_PR", pR_id, no_checking, 1 },
		{ "FLAG_LI_A", li_a_id, no_checking, 1 },
		{ "FLAG_LI_B", li_b_id, no_checking, 1 },
		{ "FLAG_PREDCASE", predcase_id, integer_check, 1 },
		{ "Cohort_Prey_Avail_Flag", age_structured_prey_id, binary_check, 1 },
		{ "FLAG_SEARCH_VOLUME", vl_id, no_checking, 86400.0 },
		{ "FLAG_HANDOVER_TIME", ht_id, no_checking, 1.0 },

		/* Assimilation_Efficiency Diet_Information parameters */
		{ "FLAG_E", E1_id, no_checking, 1 },
		{ "FLAG_EPLANT", E2_id, no_checking, 1 },
		{ "FLAG_EDL", E3_id, no_checking, 1 },
		{ "FLAG_EDR", E4_id, no_checking, 1 },
		{ "FLAG_Q10EFF", flagq10eff_id, integer_check, 1 },

				// Primary producer values
		{ "FLAG_KTUR", KTUR_id, no_checking, 1 },
		{ "FLAG_KIRR", KIRR_id, no_checking, 1 },
		{ "FLAG_DIN_HALF_SAT", KN_id, no_checking, 1.0 },
		{ "FLAG_SI_HALF_SAT", KS_id, no_checking, 1.0 },
		{ "FLAG_MICRONUTRIENT_HALF_SAT", KF_id, no_checking, 1.0 },
		{ "FLAG_KI_T15", KI_T15_id, no_checking, 1.0 },

		/** Mortality parameters */
		{ "FLAG_LYSIS_RATE", KLYS_id, proportion_check, 86400.0 },
		{ "FLAG_FSBDR", FSBDR_id, no_checking, 1.0 },
		{ "FLAG_mS_T15", mS_T15_id, proportion_check, 86400.0 },

		/** Oxygen_Mortality parameters */
		{ "FLAG_DEPTH_OXYGEN_MORTALITY", mD_id, proportion_check, 86400.0 },
		{ "FLAG_OXYGEN_DEP_MORTALITY", mO_id, proportion_check, 86400.0 },
		{ "FLAG_LETHAL_OXYGEN", KO2_id, no_checking, 1.0 },
		{ "FLAG_LIMITING_OXYGEN", KO2LIM_id, no_checking, 1.0 },

		/** Spatial_Threshold values */
		{ "FLAG_LOW", low_id, no_checking, 1.0 },
		{ "FLAG_MAX", max_id, no_checking, 1.0 },
		{ "FLAG_SAT", sat_id, no_checking, 1.0 },
		{ "FLAG_THRESH", thresh_id, no_checking, 1.0 },

		/** Movement values */
		{ "FLAG_DEPEND_MOVE", ddepend_move_id, integer_check, 1 },
		{ "FLAG_MAX_MOVE_TEMP", max_move_temp_id, no_checking, 1 },
		{ "FLAG_MIN_MOVE_TEMP", min_move_temp_id, no_checking, 1 },
		{ "FLAG_SPEED", Speed_id, no_checking, 3600 },
		{ "MIN_DEPTH", min_depth_id, no_checking, -1.0 },
		{ "MAX_DEPTH", max_depth_id, no_checking, -1.0 },

		/** Migration paremeters */
		{ "FLAG_MIGRATE", num_migrate_id, integer_check, 1 },

		//,
		//			{"FLAG_CHANNEL", flagchannel_id},
//			{"FLAG_MINDEPTH",				mindepth_id},
		//			{"FLAG_MAXDEPTH",				maxdepth_id},
		//			{"FLAG_HOMERANGE",				homerangerad_id},
		//			{"FLAG_OVERLAP",				rangeoverlap_id}

		};

//SpeciesParamStruct speciesParamStructArray[numSpeciesParams] = {
//			{"Functional_Group_Flags/Group_Functioning_Flag",flag_id,binary_check,1},
//			{"Functional_Group_Flags/Preferred_Location_Trend_Flag",flagdem_id,binary_check,1},
//			{"Functional_Group_Flags/IsPlanktivore_Flag",flagplankfish_id,binary_check,1},
//			{"Functional_Group_Flags/IsBird_Flag",isbird_id,binary_check,1},
//			{"Functional_Group_Flags/IsShark_Flag",isshark_id,binary_check,1},
//			{"Functional_Group_Flags/IsMammal_Flag",ismammal_id,binary_check,1},
//            {"Functional_Group_Flags/Flux_Threshhold",flux_thresh_id,no_checking,1},
//            {"Functional_Group_Flags/Flux_Damp",flux_damp_id,no_checking,1},
//
//			{"Reproduction/Bearlive_Flag",flagbearlive_id,binary_check,1},
//			{"Reproduction/Feed_While_Spawn_Flag",feed_while_spawn_id,binary_check,1},
//			{"Reproduction/Temp_Sensitive_Flag",flagtempsensitive_id,binary_check,1},
//			{"Reproduction/FLAG_MOTHER",flagmother_id,integer_check,1},
//			{"Reproduction/FLAG_RECRUIT",flagrecruit_id,integer_check,1},
//			{"Reproduction/FLAG_RECPEAK",flagrecpeak_id,integer_check,1},
//			{"Reproduction/FLAG_LOCALRECRUIT",flaglocalrecruit_id,integer_check,1},
//			{"Reproduction/FLAG_RECRUIT_PERIOD",Recruit_Period_id,integer_check,1},
//			{"Reproduction/FLAG_RECRUIT_TIME",   Recruit_Time_id,integer_check,1},
//			{"Reproduction/FLAG_SPAWN_PERIOD",spawn_period_id,integer_check,1},
//			{"Reproduction/FLAG_KSPA",KSPA_id,no_checking,1},
//			{"Reproduction/FLAG_FSP",FSP_id,no_checking,1},
//
//			{"Habitat/IsHabitat_Dependent_Flag",habitat_dependent_id,binary_check,1},
//			{"Habitat/FLAG_KCOV_JUV",Kcov_juv_id,no_checking,1},
//			{"Habitat/FLAG_BCOV_JUV",Bcov_juv_id,no_checking,1},
//			{"Habitat/FLAG_KCOV_AD",Kcov_ad_id,no_checking,1},
//			{"Habitat/FLAG_BCOV_AD",Bcov_ad_id,no_checking,1},
//
//			{"Recruitment/FLAG_AGE_MAT",age_mat_id,integer_check,1},
//			{"Recruitment/FLAG_RECOVERSTART",recover_start_id,integer_check,1},
//			{"Recruitment/FLAG_KWSR",KWSR_id,no_checking,1},
//			{"Recruitment/FLAG_KWRR",KWRR_id,no_checking,1},
//			{"Recruitment/FLAG_RECOVER_MULT",recover_mult_id,no_checking,1},
//			{"Recruitment/FLAG_BHBETA",BHbeta_id,no_checking,1},
//			{"Recruitment/FLAG_BHALPHA",BHalpha_id,no_checking,1},
//			{"Recruitment/FLAG_RBETA",Rbeta_id,no_checking,1},
//			{"Recruitment/FLAG_RALPHA",Ralpha_id,no_checking,1},
//			{"Recruitment/FLAG_PP",PP_id,no_checking,1},
//			{"Recruitment/FLAG_LOG_MULT",log_mult_id,no_checking,1},
//			{"Recruitment/FLAG_MIN_SPAWN_TEMP",min_spawn_temp_id,no_checking,1},
//			{"Recruitment/FLAG_MAX_SPAWN_TEMP",max_spawn_temp_id,no_checking,1},
//			{"Recruitment/FLAG_AGECLASSSIZE",AgeClassSize_id,no_checking,1},
//
//			{"Fish_Respiration/FLAG_KA",KA_id,no_checking,1},
//			{"Fish_Respiration/FLAG_KB",KB_id,no_checking,1},
//
//			{"Detritus_Conversion/FLAG_FDM",FDMort_id,no_checking,1},
//			{"Detritus_Conversion/FLAG_FDG",FDG_id,no_checking,1},
//			{"Detritus_Conversion/FLAG_FDGDL",FDGDL_id,no_checking,1},
//			{"Detritus_Conversion/FLAG_FDGDR",FDGDR_id,no_checking,1},
//
//			{"Diet_Information/FLAG_CATCHEATE",catcheater_id,integer_check,1},
//			{"Diet_Information/FLAG_ACTIVE",flagactive_id,integer_check,1},
//			{"Diet_Information/FLAG_VLA_T15",vla_T15_id,no_checking,1},
//			{"Diet_Information/FLAG_KL",KL_id,no_checking,1},
//			{"Diet_Information/FLAG_KU",KU_id,no_checking,1},
//			{"Diet_Information/FLAG_KUP",KUP_id,no_checking,1},
//			{"Diet_Information/FLAG_KLP",KLP_id,no_checking,1},
//			{"Diet_Information/FLAG_KDEP",KDEP_id,no_checking,1},
//			{"Diet_Information/FLAG_VLB",vlb_id,no_checking,1},
//			{"Diet_Information/FLAG_HTA",hta_id,no_checking,1},
//			{"Diet_Information/FLAG_HTB",htb_id,no_checking,1},
//			{"Diet_Information/FLAG_PR",pR_id,no_checking,1},
//			{"Diet_Information/FLAG_LI_A",li_a_id,no_checking,1},
//			{"Diet_Information/FLAG_LI_B",li_b_id,no_checking,1},
//			{"Diet_Information/FLAG_PREDCASE",predcase_id,integer_check,1},
//			{"Diet_Information/Cohort_Prey_Avail_Flag",age_structured_prey_id,binary_check,1},
//			{"Diet_Information/FLAG_SEARCH_VOLUME", vl_id, no_checking, 86400.0},
//			{"Diet_Information/FLAG_HANDOVER_TIME", ht_id, no_checking, 1.0},
//
//			{"Diet_Information/Assimilation_Efficiency/FLAG_E",E1_id,no_checking,1},
//			{"Diet_Information/Assimilation_Efficiency/FLAG_EPLANT",E2_id,no_checking,1},
//			{"Diet_Information/Assimilation_Efficiency/FLAG_EDL",E3_id,no_checking,1},
//			{"Diet_Information/Assimilation_Efficiency/FLAG_EDR",E4_id,no_checking,1},
//			{"Diet_Information/Assimilation_Efficiency/FLAG_Q10EFF",flagq10eff_id,integer_check,1},
//
//			{"Primary_Producer_Parameters/FLAG_KTUR", KTUR_id, no_checking, 1},
//			{"Primary_Producer_Parameters/FLAG_KIRR", KIRR_id, no_checking, 1},
//			{"Primary_Producer_Parameters/FLAG_DIN_HALF_SAT", KN_id, no_checking, 1.0},
//			{"Primary_Producer_Parameters/FLAG_SI_HALF_SAT", KS_id, no_checking, 1.0},
//			{"Primary_Producer_Parameters/FLAG_MICRONUTRIENT_HALF_SAT", KF_id, no_checking, 1.0},
//			{"Primary_Producer_Parameters/FLAG_KI_T15", KI_T15_id, no_checking, 1.0},
//
//			{"Mortality/FLAG_LYSIS_RATE", KLYS_id, proportion_check, 86400.0},
//			{"Mortality/FLAG_FSBDR", FSBDR_id, no_checking, 1.0},
//			{"Mortality/FLAG_mS_T15", mS_T15_id, proportion_check, 86400.0},
//
//			{"Mortality/Oxygen_Mortality/FLAG_DEPTH_OXYGEN_MORTALITY", mD_id, proportion_check, 86400.0},
//			{"Mortality/Oxygen_Mortality/FLAG_OXYGEN_DEP_MORTALITY", mO_id, proportion_check, 86400.0},
//			{"Mortality/Oxygen_Mortality/FLAG_LETHAL_OXYGEN", KO2_id, no_checking, 1.0},
//			{"Mortality/Oxygen_Mortality/FLAG_LIMITING_OXYGEN", KO2LIM_id, no_checking, 1.0},
//
//			{"Spatial_Threshold/FLAG_LOW", low_id, no_checking, 1.0},
//			{"Spatial_Threshold/FLAG_MAX", max_id, no_checking, 1.0},
//			{"Spatial_Threshold/FLAG_SAT", sat_id, no_checking, 1.0},
//			{"Spatial_Threshold/FLAG_THRESH", thresh_id, no_checking, 1.0},
//
//			{"Movement/FLAG_DEPEND_MOVE",ddepend_move_id,integer_check,1},
//			{"Movement/FLAG_MAX_MOVE_TEMP",max_move_temp_id,no_checking,1},
//			{"Movement/FLAG_MIN_MOVE_TEMP",min_move_temp_id,no_checking,1},
//			{"Movement/FLAG_SPEED",Speed_id,no_checking,3600},
//            {"Movement/MIN_DEPTH", min_depth_id, no_checking, -1.0},
//            {"Movement/MAX_DEPTH", max_depth_id, no_checking, -1.0}//,
////			{"FLAG_CHANNEL", flagchannel_id},
////			{"FLAG_MINDEPTH",				mindepth_id},
////			{"FLAG_MAXDEPTH",				maxdepth_id},
////			{"FLAG_HOMERANGE",				homerangerad_id},
////			{"FLAG_OVERLAP",				rangeoverlap_id}
//
//};


/*
 * 	mQ_T15_id,
 mL_T15_id,
 jmL_T15_id,
 jmQ_T15_id,
 mL_id ,
 mQ_id ,
 jmL_id,
 jmQ_id,
 num_migrate_id,
 Time_Spawn_id ,
 Time_Age_id
 */
int numCohortSpeciesParams = 4;
SpeciesParamStruct cohortSpeciesParamStructArray[4] = {

		/** Mortality values */
{ "FLAG_MQ_T15", mQ_T15_id, proportion_check, 86400.0 }, /* Divide by the number of seconds in a day*/
{ "FLAG_ML_T15", mL_T15_id, proportion_check, 86400.0 },

	/** 	Reproduction paremeters  */
{ "FLAG_TIME_SPAWN", Time_Spawn_id, integer_check, 1 },

/** Recruitment */
{ "FLAG_TIME_AGE", Time_Age_id, integer_check, 1 } };

void initialiseSpeciesParams(MSEBoxModel *bm, FILE *llogfp) {
	int i;
	for (i = 0; i < bm->K_num_tot_sp; i++) {
		FunctGroupArray[i].speciesParams[feed_while_spawn_id] = 1;
	}
}

double getSpeciesNodeValue(xmlNodePtr parent, int paramID, int guild, SpeciesParamStruct *paramStruct) {

	double value;
	xmlNodePtr attributeNode;

	attributeNode = getAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, parent, FunctGroupArray[guild].groupCode);

	if (attributeNode == NULL)
		quit("Error: Cannot find ecological parameter %s/%s.\n", paramStruct[paramID].tag, FunctGroupArray[guild].groupCode);

	/* Sucessfully found parameter - convert to FPTYPE, check and return.*/
	value = getAtlantisNodeValueDouble(ATLANTIS_ATTRIBUTE, attributeNode) / paramStruct[paramID].divider;

	if (verbose > 1)
		printf("Ecosystem parameter: %s = %e\n", FunctGroupArray[guild].groupCode, value);
	valueCheck(FunctGroupArray[guild].groupCode, value, paramStruct[paramID].checkType);

	return value;
}

FPTYPE *getSpeciesCohortNodeValue(xmlNodePtr parent, int paramID, int guild, int numCohorts, SpeciesParamStruct *paramStruct) {

	FPTYPE *values;
//	char xpath[100];
//	xmlXPathObjectPtr node;

	readAtlantisXMLArrayChecked(ATLANTIS_GROUP_ATTRIBUTE, parent, paramStruct[paramID].checkType,
			FunctGroupArray[guild].groupCode,&values, numCohorts);

//	sprintf(xpath, "/AtlantisBiology/%s/%s", paramStruct[paramID].tag, FunctGroupArray[guild].groupCode);
//
//	// Read the data into a temp array.
//	readXMLArray(doc, xpath, TRUE, &values, numCohorts, paramStruct[paramID].checkType);

	return values;
}

/**
 *  \brief Read in the species parameters from the input biology XML file.
 *
 *  This code is still quite complicated. For many parameters we check to see the group is
 *  and certain type of invertebrate before we try to load. It would be much simpler to
 *  always have a value for each group and then just to the load - the only
 *  problem with this is that the input file would be very large.
 *
 *
 */
//
//void readSpeciesParams(MSEBoxModel *bm, xmlDocPtr doc){
//	int paramID;
//	int guild;
//	int index;
//
//	for(index = 0; index < numSpeciesParams; index++){
//		paramID = speciesParamStructArray[index].paramID;
//
//		printf("Read species parameters %s\n", speciesParamStructArray[index].tag);
//		switch(paramID){
//
//		/* All functional groups */
//			case flag_id: /* No check to see if the group is active  - all others check this.*/
//				for(guild = 0; guild < bm->K_num_tot_sp; guild++)
//						if(strlen(FunctGroupArray[guild].name) > 0)
//							FunctGroupArray[guild].speciesParams[paramID] = getSpeciesNodeValue(doc, index, guild ,speciesParamStructArray);
//
//				break;
//
//			case catcheater_id:
//				for(guild = 0; guild < bm->K_num_tot_sp; guild++)
//					if(guild == PIN_id || guild == WHS_id || guild == WHT_id)
//						FunctGroupArray[guild].speciesParams[paramID] = getSpeciesNodeValue(doc, index, guild ,speciesParamStructArray);
//				break;
//			/* Deal with all the vertebrate only params first */
//			case flagplankfish_id:
//			case isbird_id:
//			case isshark_id:
//			case ismammal_id:
//			case flagbearlive_id:
//			case flagmother_id:
//			case flagrecpeak_id:
//			case flaglocalrecruit_id:
//			case flagq10eff_id:
//			case recover_start_id:
//			case Recruit_Period_id:
//			case habitat_dependent_id:
//			case Recruit_Time_id:
//			case age_mat_id:
//			case vla_T15_id:
//			case Kcov_juv_id:
//			case Bcov_juv_id:
//			case Kcov_ad_id:
//			case Bcov_ad_id:
//			case KWSR_id:
//			case KWRR_id:
//			case recover_mult_id:
//			case hta_id:
//			case htb_id:
//			case pR_id:
//			case li_a_id:
//			case li_b_id:
//			case KA_id:
//			case KB_id:
//			case KSPA_id:
//			case FSP_id:
//			case vlb_id:
//			case max_ove_temp_id:
//			case min_move_temp_id:
//			case min_spawn_temp_id:
//			case max_spawn_temp_id:
//			case homerangerad_id:
//			case AgeClassSize_id:
//			case Speed_id:
//			case E2_id:
//			case age_structured_prey_id:
//			case FSBDR_id:
//				for(guild = 0; guild < bm->K_num_tot_sp; guild++)
//					if(FunctGroupArray[guild].speciesParams[flag_id] == TRUE &&  FunctGroupArray[guild].isVertebrate == TRUE)
//						FunctGroupArray[guild].speciesParams[paramID] = getSpeciesNodeValue(doc, index, guild ,speciesParamStructArray);
//				break;
//
//			/* Vertebrates and age structured biomass groups */
//			case feed_while_spawn_id:
//			case flagtempsensitive_id:
//			case flagrecruit_id:
//			case spawn_period_id:
//			case BHbeta_id:			/* Beverton-Holt recruitment beta*/
//			case BHalpha_id:		/* Beverton-Holt recruitment alpha*/
//			case Rbeta_id:			/* Ricker recruitment beta*/
//			case Ralpha_id:			/* Ricker recruitment alpha*/
//			case PP_id:				/* Primary production dependent recruitment */
//			case log_mult_id:
//				for(guild = 0; guild < bm->K_num_tot_sp; guild++)
//					if(FunctGroupArray[guild].speciesParams[flag_id] == TRUE ){
//						if(FunctGroupArray[guild].groupType == AGE_STRUCTURED || FunctGroupArray[guild].groupType == AGE_STRUCTURED_BIOMASS)
//							FunctGroupArray[guild].speciesParams[paramID] = getSpeciesNodeValue(doc, index, guild ,speciesParamStructArray);
//					}
//				break;
//
//			/* All functional groups */
//			case FDMort_id:
//			case FDG_id:
//				for(guild = 0; guild < bm->K_num_tot_sp; guild++)
//					if(FunctGroupArray[guild].speciesParams[flag_id] == TRUE ){
//						if(strlen(FunctGroupArray[guild].name) > 0)
//							FunctGroupArray[guild].speciesParams[paramID] = getSpeciesNodeValue(doc, index, guild ,speciesParamStructArray);
//					}
//
//				break;
//
//			/* All consumers */
//			case flagactive_id:
//			case KL_id:
//			case KU_id:
//				for(guild = 0; guild < bm->K_num_tot_sp; guild++)
//					if(FunctGroupArray[guild].speciesParams[flag_id] == TRUE ){
//						if(FunctGroupArray[guild].isConsumer == TRUE){
//							FunctGroupArray[guild].speciesParams[paramID] = getSpeciesNodeValue(doc, index, guild ,speciesParamStructArray);
//						}
//					}
//				break;
//
//			/* Everything but detritus - which is everywhere */
//			case flagdem_id:
//				for(guild = 0; guild < bm->K_num_tot_sp; guild++)
//					if(FunctGroupArray[guild].speciesParams[flag_id] == TRUE ){
//						if(strlen(FunctGroupArray[guild].name) > 0
//							&& FunctGroupArray[guild].invert_type != REF_DET
//							&& FunctGroupArray[guild].invert_type != LAB_DET
//							&& FunctGroupArray[guild].invert_type != CARRION){
//								FunctGroupArray[guild].speciesParams[paramID] = getSpeciesNodeValue(doc, index, guild ,speciesParamStructArray);
//						}
//					}
//				break;
//
//			/* Predators paramaters*/
//			case predcase_id:
//			case KUP_id:
//			case KLP_id:
//			case FDGDL_id:	/* There is a value for FDS  - so load values for all vertebrates */
//			case E1_id:
//			case KDEP_id:
//				for(guild = 0; guild < bm->K_num_tot_sp; guild++)
//					if(FunctGroupArray[guild].speciesParams[flag_id] == TRUE ){
//						if(FunctGroupArray[guild].isPredator == TRUE){
//							FunctGroupArray[guild].speciesParams[paramID] = getSpeciesNodeValue(doc, index, guild ,speciesParamStructArray);
//						}
//					}
//				break;
//
//
//			/* Invertebrate predators paramaters*/
//			case vl_id:
//			case FDGDR_id:
//				for(guild = 0; guild < bm->K_num_tot_sp; guild++)
//					if(FunctGroupArray[guild].speciesParams[flag_id] == TRUE ){
//						if(FunctGroupArray[guild].isVertebrate == FALSE && FunctGroupArray[guild].isPredator == TRUE){
//							FunctGroupArray[guild].speciesParams[paramID] = getSpeciesNodeValue(doc, index, guild ,speciesParamStructArray);
//						}
//					}
//				break;
//
//				/* Invertebrate predators paramaters*/
//				case ht_id:
//					for(guild = 0; guild < bm->K_num_tot_sp; guild++)
//						if(FunctGroupArray[guild].speciesParams[flag_id] == TRUE ){
//							if(FunctGroupArray[guild].isVertebrate == FALSE && FunctGroupArray[guild].isPredator == TRUE){
//								FunctGroupArray[guild].speciesParams[paramID] = getSpeciesNodeValue(doc, index, guild ,speciesParamStructArray)* 86400.0;
//							}
//						}
//
//					break;
//
//				/* Invert consumers */
//				case E3_id:
//				case E4_id:
//					for(guild = 0; guild < bm->K_num_tot_sp; guild++)
//						if(FunctGroupArray[guild].speciesParams[flag_id] == TRUE ){
//							if(strlen(FunctGroupArray[guild].name) > 0){
//								if(FunctGroupArray[guild].invert_type != LAB_DET
//								&& FunctGroupArray[guild].invert_type != REF_DET
//								&& FunctGroupArray[guild].invert_type != CARRION){
//									FunctGroupArray[guild].speciesParams[paramID] = getSpeciesNodeValue(doc, index, guild ,speciesParamStructArray);
//								}
//							}
//						}
//					break;
//
//			case ddepend_move_id:
//				for(guild = 0; guild < bm->K_num_tot_sp; guild++)
//					if(FunctGroupArray[guild].speciesParams[flag_id] == TRUE ){
//						if(FunctGroupArray[guild].sp_geo_move == TRUE)
//							FunctGroupArray[guild].speciesParams[paramID] = getSpeciesNodeValue(doc, index, guild ,speciesParamStructArray);
//					}
//				break;
//
//
//			/* Age structured biomass only */
//			case flagseperate_id:
//				for(guild = 0; guild < bm->K_num_tot_sp; guild++)
//					if(FunctGroupArray[guild].speciesParams[flag_id] == TRUE ){
//						if(FunctGroupArray[guild].groupType == AGE_STRUCTURED_BIOMASS)
//							FunctGroupArray[guild].speciesParams[paramID] = getSpeciesNodeValue(doc, index, guild ,speciesParamStructArray);
//					}
//				break;
//
//			case KTUR_id:
//				for(guild = 0; guild < bm->K_num_tot_sp; guild++)
//					if(FunctGroupArray[guild].speciesParams[flag_id] == TRUE ){
//						if(FunctGroupArray[guild].invert_type == LG_INF
//							|| FunctGroupArray[guild].invert_type == MOB_EP_OTHER
//							|| FunctGroupArray[guild].invert_type == SED_EP_OTHER)
//							FunctGroupArray[guild].speciesParams[paramID] = getSpeciesNodeValue(doc, index, guild ,speciesParamStructArray);
//					}
//				break;
//			case KIRR_id:
//				for(guild = 0; guild < bm->K_num_tot_sp; guild++)
//					if(FunctGroupArray[guild].speciesParams[flag_id] == TRUE ){
//						if(FunctGroupArray[guild].invert_type == LG_INF
//							|| FunctGroupArray[guild].invert_type == SM_INF)
//							FunctGroupArray[guild].speciesParams[paramID] = getSpeciesNodeValue(doc, index, guild ,speciesParamStructArray);
//					}
//				break;
//
//			case KS_id:
//			case KF_id:
//			case KI_T15_id:
//				for(guild = 0; guild < bm->K_num_tot_sp; guild++)
//					if(FunctGroupArray[guild].speciesParams[flag_id] == TRUE ){
//						if(FunctGroupArray[guild].isVertebrate == FALSE){
//							if(FunctGroupArray[guild].invert_type == LG_PHY
//							|| FunctGroupArray[guild].invert_type == SM_PHY
//							|| FunctGroupArray[guild].invert_type == DINOFLAG
//							|| FunctGroupArray[guild].invert_type == PHYTOBEN
//							|| FunctGroupArray[guild].invert_type == MICROPHTYBENTHOS){
//								FunctGroupArray[guild].speciesParams[paramID] = getSpeciesNodeValue(doc, index, guild ,speciesParamStructArray);
//
//							}
//						}
//					}
//
//				break;
//
//			case KN_id:
//				for(guild = 0; guild < bm->K_num_tot_sp; guild++)
//					if(FunctGroupArray[guild].speciesParams[flag_id] == TRUE ){
//						if(FunctGroupArray[guild].isVertebrate == FALSE){
//							if(FunctGroupArray[guild].invert_type == LG_PHY
//							|| FunctGroupArray[guild].invert_type == SM_PHY
//							|| FunctGroupArray[guild].invert_type == PHYTOBEN
//							|| FunctGroupArray[guild].invert_type == DINOFLAG
//							|| FunctGroupArray[guild].invert_type == MICROPHTYBENTHOS
//							|| FunctGroupArray[guild].invert_type == SED_BACT){
//								FunctGroupArray[guild].speciesParams[paramID] = getSpeciesNodeValue(doc, index, guild ,speciesParamStructArray);
//
//							}
//						}
//					}
//
//				break;
//
//			case KLYS_id:
//				for(guild = 0; guild < bm->K_num_tot_sp; guild++)
//					if(FunctGroupArray[guild].speciesParams[flag_id] == TRUE ){
//						if(FunctGroupArray[guild].isVertebrate == FALSE){
//							if(FunctGroupArray[guild].invert_type == LG_PHY
//							|| FunctGroupArray[guild].invert_type == DINOFLAG
//							|| FunctGroupArray[guild].invert_type == SM_PHY
//							|| (FunctGroupArray[guild].invert_type == MICROPHTYBENTHOS)){
//								FunctGroupArray[guild].speciesParams[paramID] = getSpeciesNodeValue(doc, index, guild ,speciesParamStructArray);
//
//							}
//						}
//					}
//
//				break;
//
//			/* Read in the oxygen values */
//			case mO_id:
//			case mD_id:
//			case KO2_id:
//			case KO2LIM_id:
//				for(guild = 0; guild < bm->K_num_tot_sp; guild++)
//					if(FunctGroupArray[guild].speciesParams[flag_id] == TRUE ){
//					if(FunctGroupArray[guild].isVertebrate == FALSE){
//							if(FunctGroupArray[guild].invert_type == SED_BACT
//							|| FunctGroupArray[guild].invert_type == PL_BACT
//							|| FunctGroupArray[guild].invert_type == MOB_EP_OTHER
//							|| FunctGroupArray[guild].invert_type == LG_INF
//							|| FunctGroupArray[guild].invert_type == SM_INF
//							|| FunctGroupArray[guild].invert_type == SED_EP_OTHER
//							|| FunctGroupArray[guild].invert_type == SED_EP_FF){
//								FunctGroupArray[guild].speciesParams[paramID] = getSpeciesNodeValue(doc, index, guild ,speciesParamStructArray);
//							}
//						}
//					}
//
//
//				break;
//
//			case low_id:
//			case sat_id:
//			case thresh_id:
//				for(guild = 0; guild < bm->K_num_tot_sp; guild++)
//					if(FunctGroupArray[guild].speciesParams[flag_id] == TRUE ){
//						if(FunctGroupArray[guild].isVertebrate == FALSE){
//							if(FunctGroupArray[guild].invert_type == SED_EP_FF){
//								FunctGroupArray[guild].speciesParams[paramID] = getSpeciesNodeValue(doc, index, guild ,speciesParamStructArray);
//
//							}
//						}
//					}
//
//				break;
//			case max_id:
//				for(guild = 0; guild < bm->K_num_tot_sp; guild++)
//					if(FunctGroupArray[guild].speciesParams[flag_id] == TRUE ){
//						if(FunctGroupArray[guild].isVertebrate == FALSE){
//							if(FunctGroupArray[guild].invert_type == PHYTOBEN
//									|| FunctGroupArray[guild].invert_type ==  MICROPHTYBENTHOS
//									|| FunctGroupArray[guild].invert_type == SED_EP_FF
//									|| FunctGroupArray[guild].invert_type == SED_EP_OTHER
//									|| FunctGroupArray[guild].invert_type == LG_INF
//									|| FunctGroupArray[guild].invert_type ==  SM_INF){
//								FunctGroupArray[guild].speciesParams[paramID] = getSpeciesNodeValue(doc, index, guild ,speciesParamStructArray);
//							}
//						}
//					}
//				break;
//			case flagchannel_id:
//				/* Do nothing for now */
//				break;
//
//            case mS_T15_id:
//                for(guild = 0; guild < bm->K_num_tot_sp; guild++){
//                    if(FunctGroupArray[guild].speciesParams[flag_id] == TRUE ){
//                        if(FunctGroupArray[guild].invert_type == PHYTOBEN){
//                            FunctGroupArray[guild].speciesParams[paramID] = getSpeciesNodeValue(doc, index, guild ,speciesParamStructArray);
//                        }
//                    }
//                }
//                break;
//            case min_depth_id:  /*Benthic depth stratification markers.*/
//            case max_depth_id:
//                for(guild = 0; guild < bm->K_num_tot_sp; guild++){
//                    if(FunctGroupArray[guild].invert_type == SED_EP_FF ||
//                        FunctGroupArray[guild].invert_type == MOB_EP_OTHER){
//                            FunctGroupArray[guild].speciesParams[paramID] = getSpeciesNodeValue(doc, index, guild ,speciesParamStructArray);
//                        }
//                }
//                break;
//            /* Biomass groups threshhold and damping values - for now just present for BB but could be added for other groups */
//            case flux_thresh_id:
//            case flux_damp_id:
//                for(guild = 0; guild < bm->K_num_tot_sp; guild++){
//                    if(FunctGroupArray[guild].speciesParams[flag_id] == TRUE && FunctGroupArray[guild].invert_type == SED_BACT){
//                        FunctGroupArray[guild].speciesParams[paramID] = getSpeciesNodeValue(doc, index, guild ,speciesParamStructArray);
//                    }
//                }
//                break;
//
//
//			default:
//				quit("readSpeciesParams: paramID %s is not found \n", speciesParamStructArray[index].tag);
//		}
//	}
//}

int getSpeciesParamIndex(SpeciesParamStruct array[], int size, int paramID){
	int index;

	for(index = 0; index < size; index++){
		if(array[index].paramID == paramID)
			return index;
	}
	return -1;
}
/**
 * Might need to pass the node type to this function.
 *
 */
void readSpeciesParamValues(MSEBoxModel *bm, xmlNodePtr parent, int paramID) {
	int guild;
	xmlNodePtr attributeGroup;
	int index;

	index = getSpeciesParamIndex(speciesParamStructArray, numSpeciesParams, paramID);
	attributeGroup = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, speciesParamStructArray[index].tag);
	if (attributeGroup == NULL)
		quit("%s/%s attribute group not found.\n", parent->name, speciesParamStructArray[index].tag);

	printf("Read species parameters %s\n", speciesParamStructArray[index].tag);
	switch (paramID) {

	/* All functional groups */
	case flag_id: /* No check to see if the group is active  - all others check this.*/
		for (guild = 0; guild < bm->K_num_tot_sp; guild++)
			if (strlen(FunctGroupArray[guild].name) > 0)
				FunctGroupArray[guild].speciesParams[paramID] = getSpeciesNodeValue(attributeGroup, index, guild, speciesParamStructArray);

		break;

	case catcheater_id:
		for (guild = 0; guild < bm->K_num_tot_sp; guild++)
			if (guild == PIN_id || guild == WHS_id || guild == WHT_id)
				FunctGroupArray[guild].speciesParams[paramID] = getSpeciesNodeValue(attributeGroup, index, guild, speciesParamStructArray);
		break;
		/* Deal with all the vertebrate only params first */
	case flagplankfish_id:
	case isbird_id:
	case isshark_id:
	case ismammal_id:
	case flagbearlive_id:
	case flagmother_id:
	case flagrecpeak_id:
	case flaglocalrecruit_id:
	case flagq10eff_id:
	case recover_start_id:
	case Recruit_Period_id:
	case habitat_dependent_id:
	case Recruit_Time_id:
	case age_mat_id:
	case vla_T15_id:
	case Kcov_juv_id:
	case Bcov_juv_id:
	case Kcov_ad_id:
	case Bcov_ad_id:
	case KWSR_id:
	case KWRR_id:
	case recover_mult_id:
	case hta_id:
	case htb_id:
	case pR_id:
	case li_a_id:
	case li_b_id:
	case KA_id:
	case KB_id:
	case KSPA_id:
	case FSP_id:
	case vlb_id:
	case max_move_temp_id:
	case min_move_temp_id:
	case min_spawn_temp_id:
	case max_spawn_temp_id:
	case homerangerad_id:
	case AgeClassSize_id:
	case Speed_id:
	case E2_id:
	case age_structured_prey_id:
	case FSBDR_id:
		for (guild = 0; guild < bm->K_num_tot_sp; guild++)
			if (FunctGroupArray[guild].speciesParams[flag_id] == TRUE && FunctGroupArray[guild].isVertebrate == TRUE)
				FunctGroupArray[guild].speciesParams[paramID] = getSpeciesNodeValue(attributeGroup, index, guild, speciesParamStructArray);
		break;

		/* Vertebrates and age structured biomass groups */
	case feed_while_spawn_id:
	case flagtempsensitive_id:
	case flagrecruit_id:
	case spawn_period_id:
	case BHbeta_id: /* Beverton-Holt recruitment beta*/
	case BHalpha_id: /* Beverton-Holt recruitment alpha*/
	case Rbeta_id: /* Ricker recruitment beta*/
	case Ralpha_id: /* Ricker recruitment alpha*/
	case PP_id: /* Primary production dependent recruitment */
	case log_mult_id:
		for (guild = 0; guild < bm->K_num_tot_sp; guild++)
			if (FunctGroupArray[guild].speciesParams[flag_id] == TRUE) {
				if (FunctGroupArray[guild].groupType == AGE_STRUCTURED || FunctGroupArray[guild].groupType == AGE_STRUCTURED_BIOMASS)
					FunctGroupArray[guild].speciesParams[paramID] = getSpeciesNodeValue(attributeGroup, index, guild, speciesParamStructArray);
			}
		break;

		/* All functional groups */
	case FDMort_id:
	case FDG_id:
		for (guild = 0; guild < bm->K_num_tot_sp; guild++)
			if (FunctGroupArray[guild].speciesParams[flag_id] == TRUE) {
				if (strlen(FunctGroupArray[guild].name) > 0)
					FunctGroupArray[guild].speciesParams[paramID] = getSpeciesNodeValue(attributeGroup, index, guild, speciesParamStructArray);
			}

		break;

		/* All consumers */
	case flagactive_id:
	case KL_id:
	case KU_id:
		for (guild = 0; guild < bm->K_num_tot_sp; guild++)
			if (FunctGroupArray[guild].speciesParams[flag_id] == TRUE) {
				if (FunctGroupArray[guild].isConsumer == TRUE) {
					FunctGroupArray[guild].speciesParams[paramID] = getSpeciesNodeValue(attributeGroup, index, guild, speciesParamStructArray);
				}
			}
		break;

		/* Everything but detritus - which is everywhere */
	case flagdem_id:
		for (guild = 0; guild < bm->K_num_tot_sp; guild++)
			if (FunctGroupArray[guild].speciesParams[flag_id] == TRUE) {
				if (strlen(FunctGroupArray[guild].name) > 0 && FunctGroupArray[guild].invert_type != REF_DET && FunctGroupArray[guild].invert_type
						!= LAB_DET && FunctGroupArray[guild].invert_type != CARRION) {
					FunctGroupArray[guild].speciesParams[paramID] = getSpeciesNodeValue(attributeGroup, index, guild, speciesParamStructArray);
				}
			}
		break;

		/* Predators paramaters*/
	case predcase_id:
	case KUP_id:
	case KLP_id:
	case FDGDL_id: /* There is a value for FDS  - so load values for all vertebrates */
	case E1_id:
	case KDEP_id:
		for (guild = 0; guild < bm->K_num_tot_sp; guild++)
			if (FunctGroupArray[guild].speciesParams[flag_id] == TRUE) {
				if (FunctGroupArray[guild].isPredator == TRUE) {
					FunctGroupArray[guild].speciesParams[paramID] = getSpeciesNodeValue(attributeGroup, index, guild, speciesParamStructArray);
				}
			}
		break;

		/* Invertebrate predators paramaters*/
	case vl_id:
	case FDGDR_id:
		for (guild = 0; guild < bm->K_num_tot_sp; guild++)
			if (FunctGroupArray[guild].speciesParams[flag_id] == TRUE) {
				if (FunctGroupArray[guild].isVertebrate == FALSE && FunctGroupArray[guild].isPredator == TRUE) {
					FunctGroupArray[guild].speciesParams[paramID] = getSpeciesNodeValue(attributeGroup, index, guild, speciesParamStructArray);
				}
			}
		break;

		/* Invertebrate predators paramaters*/
	case ht_id:
		for (guild = 0; guild < bm->K_num_tot_sp; guild++)
			if (FunctGroupArray[guild].speciesParams[flag_id] == TRUE) {
				if (FunctGroupArray[guild].isVertebrate == FALSE && FunctGroupArray[guild].isPredator == TRUE) {
					FunctGroupArray[guild].speciesParams[paramID] = getSpeciesNodeValue(attributeGroup, index, guild, speciesParamStructArray)
							* 86400.0;
				}
			}

		break;

		/* Invert consumers */
	case E3_id:
	case E4_id:
		for (guild = 0; guild < bm->K_num_tot_sp; guild++)
			if (FunctGroupArray[guild].speciesParams[flag_id] == TRUE) {
				if (strlen(FunctGroupArray[guild].name) > 0) {
					if (FunctGroupArray[guild].invert_type != LAB_DET && FunctGroupArray[guild].invert_type != REF_DET
							&& FunctGroupArray[guild].invert_type != CARRION) {
						FunctGroupArray[guild].speciesParams[paramID] = getSpeciesNodeValue(attributeGroup, index, guild, speciesParamStructArray);
					}
				}
			}
		break;

	case ddepend_move_id:
		for (guild = 0; guild < bm->K_num_tot_sp; guild++)
			if (FunctGroupArray[guild].speciesParams[flag_id] == TRUE) {
				if (FunctGroupArray[guild].sp_geo_move == TRUE)
					FunctGroupArray[guild].speciesParams[paramID] = getSpeciesNodeValue(attributeGroup, index, guild, speciesParamStructArray);
			}
		break;

		/* Age structured biomass only */
	case flagseperate_id:
		for (guild = 0; guild < bm->K_num_tot_sp; guild++)
			if (FunctGroupArray[guild].speciesParams[flag_id] == TRUE) {
				if (FunctGroupArray[guild].groupType == AGE_STRUCTURED_BIOMASS)
					FunctGroupArray[guild].speciesParams[paramID] = getSpeciesNodeValue(attributeGroup, index, guild, speciesParamStructArray);
			}
		break;

	case KTUR_id:
		for (guild = 0; guild < bm->K_num_tot_sp; guild++)
			if (FunctGroupArray[guild].speciesParams[flag_id] == TRUE) {
				if (FunctGroupArray[guild].invert_type == LG_INF || FunctGroupArray[guild].invert_type == MOB_EP_OTHER
						|| FunctGroupArray[guild].invert_type == SED_EP_OTHER)
					FunctGroupArray[guild].speciesParams[paramID] = getSpeciesNodeValue(attributeGroup, index, guild, speciesParamStructArray);
			}
		break;
	case KIRR_id:
		for (guild = 0; guild < bm->K_num_tot_sp; guild++)
			if (FunctGroupArray[guild].speciesParams[flag_id] == TRUE) {
				if (FunctGroupArray[guild].invert_type == LG_INF || FunctGroupArray[guild].invert_type == SM_INF)
					FunctGroupArray[guild].speciesParams[paramID] = getSpeciesNodeValue(attributeGroup, index, guild, speciesParamStructArray);
			}
		break;

	case KS_id:
	case KF_id:
	case KI_T15_id:
		for (guild = 0; guild < bm->K_num_tot_sp; guild++)
			if (FunctGroupArray[guild].speciesParams[flag_id] == TRUE) {
				if (FunctGroupArray[guild].isVertebrate == FALSE) {
					if (FunctGroupArray[guild].invert_type == LG_PHY || FunctGroupArray[guild].invert_type == SM_PHY
							|| FunctGroupArray[guild].invert_type == DINOFLAG || FunctGroupArray[guild].invert_type == PHYTOBEN
							|| FunctGroupArray[guild].invert_type == MICROPHTYBENTHOS) {
						FunctGroupArray[guild].speciesParams[paramID] = getSpeciesNodeValue(attributeGroup, index, guild, speciesParamStructArray);

					}
				}
			}

		break;

	case KN_id:
		for (guild = 0; guild < bm->K_num_tot_sp; guild++)
			if (FunctGroupArray[guild].speciesParams[flag_id] == TRUE) {
				if (FunctGroupArray[guild].isVertebrate == FALSE) {
					if (FunctGroupArray[guild].invert_type == LG_PHY || FunctGroupArray[guild].invert_type == SM_PHY
							|| FunctGroupArray[guild].invert_type == PHYTOBEN || FunctGroupArray[guild].invert_type == DINOFLAG
							|| FunctGroupArray[guild].invert_type == MICROPHTYBENTHOS || FunctGroupArray[guild].invert_type == SED_BACT) {
						FunctGroupArray[guild].speciesParams[paramID] = getSpeciesNodeValue(attributeGroup, index, guild, speciesParamStructArray);

					}
				}
			}

		break;

	case KLYS_id:
		for (guild = 0; guild < bm->K_num_tot_sp; guild++)
			if (FunctGroupArray[guild].speciesParams[flag_id] == TRUE) {
				if (FunctGroupArray[guild].isVertebrate == FALSE) {
					if (FunctGroupArray[guild].invert_type == LG_PHY || FunctGroupArray[guild].invert_type == DINOFLAG
							|| FunctGroupArray[guild].invert_type == SM_PHY || (FunctGroupArray[guild].invert_type == MICROPHTYBENTHOS)) {
						FunctGroupArray[guild].speciesParams[paramID] = getSpeciesNodeValue(attributeGroup, index, guild, speciesParamStructArray);

					}
				}
			}

		break;

		/* Read in the oxygen values */
	case mO_id:
	case mD_id:
	case KO2_id:
	case KO2LIM_id:
		for (guild = 0; guild < bm->K_num_tot_sp; guild++)
			if (FunctGroupArray[guild].speciesParams[flag_id] == TRUE) {
				if (FunctGroupArray[guild].isVertebrate == FALSE) {
					if (FunctGroupArray[guild].invert_type == SED_BACT || FunctGroupArray[guild].invert_type == PL_BACT
							|| FunctGroupArray[guild].invert_type == MOB_EP_OTHER || FunctGroupArray[guild].invert_type == LG_INF
							|| FunctGroupArray[guild].invert_type == SM_INF || FunctGroupArray[guild].invert_type == SED_EP_OTHER
							|| FunctGroupArray[guild].invert_type == SED_EP_FF) {
						FunctGroupArray[guild].speciesParams[paramID] = getSpeciesNodeValue(attributeGroup, index, guild, speciesParamStructArray);
					}
				}
			}

		break;

	case low_id:
	case sat_id:
	case thresh_id:
		for (guild = 0; guild < bm->K_num_tot_sp; guild++)
			if (FunctGroupArray[guild].speciesParams[flag_id] == TRUE) {
				if (FunctGroupArray[guild].isVertebrate == FALSE) {
					if (FunctGroupArray[guild].invert_type == SED_EP_FF) {
						FunctGroupArray[guild].speciesParams[paramID] = getSpeciesNodeValue(attributeGroup, index, guild, speciesParamStructArray);

					}
				}
			}

		break;
	case max_id:
		for (guild = 0; guild < bm->K_num_tot_sp; guild++)
			if (FunctGroupArray[guild].speciesParams[flag_id] == TRUE) {
				if (FunctGroupArray[guild].isVertebrate == FALSE) {
					if (FunctGroupArray[guild].invert_type == PHYTOBEN || FunctGroupArray[guild].invert_type == MICROPHTYBENTHOS
							|| FunctGroupArray[guild].invert_type == SED_EP_FF || FunctGroupArray[guild].invert_type == SED_EP_OTHER
							|| FunctGroupArray[guild].invert_type == LG_INF || FunctGroupArray[guild].invert_type == SM_INF) {
						FunctGroupArray[guild].speciesParams[paramID] = getSpeciesNodeValue(attributeGroup, index, guild, speciesParamStructArray);
					}
				}
			}
		break;
	case flagchannel_id:
		/* Do nothing for now */
		break;

	case mS_T15_id:
		for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
			if (FunctGroupArray[guild].speciesParams[flag_id] == TRUE) {
				if (FunctGroupArray[guild].invert_type == PHYTOBEN) {
					FunctGroupArray[guild].speciesParams[paramID] = getSpeciesNodeValue(attributeGroup, index, guild, speciesParamStructArray);
				}
			}
		}
		break;
	case min_depth_id: /*Benthic depth stratification markers.*/
	case max_depth_id:
		for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
			if (FunctGroupArray[guild].invert_type == SED_EP_FF || FunctGroupArray[guild].invert_type == MOB_EP_OTHER) {
				FunctGroupArray[guild].speciesParams[paramID] = getSpeciesNodeValue(attributeGroup, index, guild, speciesParamStructArray);
			}
		}
		break;
		/* Biomass groups threshhold and damping values - for now just present for BB but could be added for other groups */
	case flux_thresh_id:
	case flux_damp_id:
		for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
			if (FunctGroupArray[guild].speciesParams[flag_id] == TRUE && FunctGroupArray[guild].invert_type == SED_BACT) {
				FunctGroupArray[guild].speciesParams[paramID] = getSpeciesNodeValue(attributeGroup, index, guild, speciesParamStructArray);
			}
		}
		break;

	case num_migrate_id:
		for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
			if (FunctGroupArray[guild].speciesParams[flag_id] == TRUE) {
				if (FunctGroupArray[guild].sp_geo_move == TRUE) {
					FunctGroupArray[guild].speciesParams[paramID] = getSpeciesNodeValue(attributeGroup, index, guild, speciesParamStructArray);
				}
			}
		}
		break;

	default:
		quit("readSpeciesParams: paramID %s is not found \n", speciesParamStructArray[index].tag);
	}
}

/**
 * \brief Read in the cohort species parameters.
 *
 *
 *
 */
void readCohortSpeciesParamValues(MSEBoxModel *bm, xmlNodePtr parent, int paramID) {
	int guild;
	int index;
	int cohort;
	FPTYPE *values;
	xmlNodePtr attributeGroup;

	printf("in here\n");

	index = getSpeciesParamIndex(cohortSpeciesParamStructArray, numCohortSpeciesParams, paramID);
	printf("Read species cohort parameters %s\n", cohortSpeciesParamStructArray[index].tag);
	attributeGroup = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, cohortSpeciesParamStructArray[index].tag);
	if (attributeGroup == NULL)
		quit("%s/%s attribute group not found.\n", parent->name, cohortSpeciesParamStructArray[index].tag);


	printf("numCohortSpeciesParams = %d\n", numCohortSpeciesParams);



	switch (paramID) {
	case mL_T15_id:
	case mQ_T15_id:

		for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
			if (FunctGroupArray[guild].speciesParams[flag_id] == TRUE) {
				if (strlen(FunctGroupArray[guild].name) > 0) {
					switch (FunctGroupArray[guild].groupType) {
					case AGE_STRUCTURED:
						/* We need to read in the adult and juv values and then store then in the cohort slots*/
						values = getSpeciesCohortNodeValue(attributeGroup, index, guild, 2, cohortSpeciesParamStructArray);
						for (cohort = 0; cohort < 2; cohort++) {
							FunctGroupArray[guild].cohortSpeciesParams[cohort][paramID] = values[cohort]
									/ cohortSpeciesParamStructArray[paramID].divider;
							//printf("FunctGroupArray[%d].cohortSpeciesParams[%d][paramID] = %e\n", guild, cohort, FunctGroupArray[guild].cohortSpeciesParams[cohort][paramID]);
						}
						free(values);
						break;
					case BIOMASS:
						FunctGroupArray[guild].cohortSpeciesParams[0][paramID] = getSpeciesNodeValue(attributeGroup, index, guild,
								cohortSpeciesParamStructArray);
						printf("FunctGroupArray[guild].cohortSpeciesParams[cohort][paramID] = %e\n",
								FunctGroupArray[guild].cohortSpeciesParams[0][paramID]);
						break;
					case AGE_STRUCTURED_BIOMASS:
						/* We need to read in the array of values and then store then in the cohort slots*/
						values = getSpeciesCohortNodeValue(attributeGroup, index, guild, FunctGroupArray[guild].numCohorts, cohortSpeciesParamStructArray);
						for (cohort = 0; cohort < FunctGroupArray[guild].numCohorts; cohort++) {
							FunctGroupArray[guild].cohortSpeciesParams[cohort][paramID] = values[cohort]
									/ cohortSpeciesParamStructArray[paramID].divider;
						}
						free(values);
						break;

					}
				}
			}
		}
		//quit("");
		break;

	case Time_Spawn_id:
		for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
			if (FunctGroupArray[guild].speciesParams[flag_id] == TRUE) {
				if (strlen(FunctGroupArray[guild].name) > 0) {
					if (FunctGroupArray[guild].groupType == AGE_STRUCTURED) {
						FunctGroupArray[guild].cohortSpeciesParams[0][paramID] = getSpeciesNodeValue(attributeGroup, index, guild,
								cohortSpeciesParamStructArray);
					} else if (FunctGroupArray[guild].groupType == AGE_STRUCTURED_BIOMASS) {
						/* We need to read in the array of values and then store then in the cohort slots*/
						values = getSpeciesCohortNodeValue(attributeGroup, index, guild, FunctGroupArray[guild].numCohorts, cohortSpeciesParamStructArray);
						for (cohort = 0; cohort < FunctGroupArray[guild].numCohorts; cohort++) {
							FunctGroupArray[guild].cohortSpeciesParams[cohort][paramID] = values[cohort];
						}
						free(values);
					}
				}
			}
		}
		break;
	case num_migrate_id:
		for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
			if (FunctGroupArray[guild].speciesParams[flag_id] == TRUE) {
				if (FunctGroupArray[guild].sp_geo_move == TRUE) {
					if (FunctGroupArray[guild].groupType == AGE_STRUCTURED || FunctGroupArray[guild].groupType == BIOMASS) {
						FunctGroupArray[guild].cohortSpeciesParams[0][paramID] = getSpeciesNodeValue(attributeGroup, index, guild,
								cohortSpeciesParamStructArray);
					} else if (FunctGroupArray[guild].groupType == AGE_STRUCTURED_BIOMASS) {
						/* We need to read in the array of values and then store then in the cohort slots*/
						values = getSpeciesCohortNodeValue(attributeGroup, index, guild, FunctGroupArray[guild].numCohorts, cohortSpeciesParamStructArray);
						for (cohort = 0; cohort < FunctGroupArray[guild].numCohorts; cohort++) {
							FunctGroupArray[guild].cohortSpeciesParams[cohort][paramID] = values[cohort];
						}
						free(values);
					}
				}
			}
		}
		break;

	case Time_Age_id:
		for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
			if (FunctGroupArray[guild].speciesParams[flag_id] == TRUE) {
				if (FunctGroupArray[guild].groupType == AGE_STRUCTURED_BIOMASS) {
					/* We need to read in the array of values and then store then in the cohort slots*/
					values = getSpeciesCohortNodeValue(attributeGroup, index, guild, FunctGroupArray[guild].numCohorts, cohortSpeciesParamStructArray);
					for (cohort = 0; cohort < FunctGroupArray[guild].numCohorts; cohort++) {
						FunctGroupArray[guild].cohortSpeciesParams[cohort][paramID] = values[cohort];
					}
					free(values);
				}
			}
		}
		break;

	default:
		quit("paramID not found = %d\n", paramID);
	}
	//quit("");
}

//
//void readCohortSpeciesParams(MSEBoxModel *bm, xmlDocPtr doc) {
//	int paramID;
//	int guild;
//	int index;
//	int cohort;
//	FPTYPE *values;
//
//	printf("in here\n");
//
//	printf("numCohortSpeciesParams = %d\n", numCohortSpeciesParams);
//	for (index = 0; index < numCohortSpeciesParams; index++) {
//		paramID = cohortSpeciesParamStructArray[index].paramID;
//
//		printf("Read species cohort parameters %s\n", cohortSpeciesParamStructArray[index].tag);
//		switch (paramID) {
//		case mL_T15_id:
//		case mQ_T15_id:
//
//			for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
//				if (FunctGroupArray[guild].speciesParams[flag_id] == TRUE) {
//					if (strlen(FunctGroupArray[guild].name) > 0) {
//						switch (FunctGroupArray[guild].groupType) {
//						case AGE_STRUCTURED:
//							/* We need to read in the adult and juv values and then store then in the cohort slots*/
//							values = getSpeciesCohortNodeValue(doc, index, guild, 2, cohortSpeciesParamStructArray);
//							for (cohort = 0; cohort < 2; cohort++) {
//								FunctGroupArray[guild].cohortSpeciesParams[cohort][paramID] = values[cohort]
//										/ cohortSpeciesParamStructArray[paramID].divider;
//								//printf("FunctGroupArray[%d].cohortSpeciesParams[%d][paramID] = %e\n", guild, cohort, FunctGroupArray[guild].cohortSpeciesParams[cohort][paramID]);
//							}
//							free(values);
//							break;
//						case BIOMASS:
//							FunctGroupArray[guild].cohortSpeciesParams[0][paramID] = getSpeciesNodeValue(doc, index, guild,
//									cohortSpeciesParamStructArray);
//							printf("FunctGroupArray[guild].cohortSpeciesParams[cohort][paramID] = %e\n",
//									FunctGroupArray[guild].cohortSpeciesParams[0][paramID]);
//							break;
//						case AGE_STRUCTURED_BIOMASS:
//							/* We need to read in the array of values and then store then in the cohort slots*/
//							values = getSpeciesCohortNodeValue(doc, index, guild, FunctGroupArray[guild].numCohorts, cohortSpeciesParamStructArray);
//							for (cohort = 0; cohort < FunctGroupArray[guild].numCohorts; cohort++) {
//								FunctGroupArray[guild].cohortSpeciesParams[cohort][paramID] = values[cohort]
//										/ cohortSpeciesParamStructArray[paramID].divider;
//							}
//							free(values);
//							break;
//
//						}
//					}
//				}
//			}
//			//quit("");
//			break;
//
//		case Time_Spawn_id:
//			for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
//				if (FunctGroupArray[guild].speciesParams[flag_id] == TRUE) {
//					if (strlen(FunctGroupArray[guild].name) > 0) {
//						if (FunctGroupArray[guild].groupType == AGE_STRUCTURED) {
//							FunctGroupArray[guild].cohortSpeciesParams[0][paramID] = getSpeciesNodeValue(doc, index, guild,
//									cohortSpeciesParamStructArray);
//						} else if (FunctGroupArray[guild].groupType == AGE_STRUCTURED_BIOMASS) {
//							/* We need to read in the array of values and then store then in the cohort slots*/
//							values = getSpeciesCohortNodeValue(doc, index, guild, FunctGroupArray[guild].numCohorts, cohortSpeciesParamStructArray);
//							for (cohort = 0; cohort < FunctGroupArray[guild].numCohorts; cohort++) {
//								FunctGroupArray[guild].cohortSpeciesParams[cohort][paramID] = values[cohort];
//							}
//							free(values);
//						}
//					}
//				}
//			}
//			break;
//		case num_migrate_id:
//			for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
//				if (FunctGroupArray[guild].speciesParams[flag_id] == TRUE) {
//					if (FunctGroupArray[guild].sp_geo_move == TRUE) {
//						if (FunctGroupArray[guild].groupType == AGE_STRUCTURED || FunctGroupArray[guild].groupType == BIOMASS) {
//							FunctGroupArray[guild].cohortSpeciesParams[0][paramID] = getSpeciesNodeValue(doc, index, guild,
//									cohortSpeciesParamStructArray);
//						} else if (FunctGroupArray[guild].groupType == AGE_STRUCTURED_BIOMASS) {
//							/* We need to read in the array of values and then store then in the cohort slots*/
//							values = getSpeciesCohortNodeValue(doc, index, guild, FunctGroupArray[guild].numCohorts, cohortSpeciesParamStructArray);
//							for (cohort = 0; cohort < FunctGroupArray[guild].numCohorts; cohort++) {
//								FunctGroupArray[guild].cohortSpeciesParams[cohort][paramID] = values[cohort];
//							}
//							free(values);
//						}
//					}
//				}
//			}
//			break;
//
//		case Time_Age_id:
//			for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
//				if (FunctGroupArray[guild].speciesParams[flag_id] == TRUE) {
//					if (FunctGroupArray[guild].groupType == AGE_STRUCTURED_BIOMASS) {
//						/* We need to read in the array of values and then store then in the cohort slots*/
//						values = getSpeciesCohortNodeValue(doc, index, guild, FunctGroupArray[guild].numCohorts, cohortSpeciesParamStructArray);
//						for (cohort = 0; cohort < FunctGroupArray[guild].numCohorts; cohort++) {
//							FunctGroupArray[guild].cohortSpeciesParams[cohort][paramID] = values[cohort];
//						}
//						free(values);
//					}
//				}
//			}
//			break;
//
//		default:
//			quit("paramID not found = %d\n", paramID);
//		}
//	}
//	//quit("");
//}
