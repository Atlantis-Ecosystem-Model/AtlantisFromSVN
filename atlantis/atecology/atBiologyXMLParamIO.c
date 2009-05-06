/*******************************************************************//**
 \file
 \brief Functions to load parameters from the biology input XML file.
 \ingroup atecology

 File:			atbiologyXMLParamIO.c

 Purpose:        Functions to load parameters from the biology input XML file.

 Revisions:

 20/05/2008 Bec Gorton

 Made sure each function prints its name if the species index is not found.
 Also deleted getMoveSpeciesFG() as its no longer needed.

 20-07-2008 Bec Gorton

 Split the MIGRATEIO flag into seperate tags so that these values are
 printed as seperate groups in the database output file that will be
 used to load the model data into the database.

 31-03-2009 Bec Gorton
 Changed the readXMLArray function from
 int readXMLArray(FPTYPE **values, int size, char *valueStr, int entry_type)
 to
 int readXMLArray(xmlDocPtr doc, char *xpath, int doQuit, FPTYPE **values, int size, int entry_type)

 So the readXMLArray now takes the xpath, finds the node in the tree, allocates memory for
 the values array, checks each values is the correct entry_type and sets each value in the
 newly allocated values array.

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
//#include "atbiolsetup.h"
#include "convertXML.h"
#include <libxml/xmlmemory.h>
#include <libxml/parser.h>
#include <libxml/xpath.h>

#ifdef _WIN32
#ifdef _DEBUG
#include <crtdbg.h>
#endif
#endif

char *dayStrings[] = { "night", "day" };
char *cohortString[] = { "juv", "adult" };

void setupParamStrings(void);
void readSpeciesParams(MSEBoxModel *bm, xmlDocPtr doc);
void readSpeciesParamValues(MSEBoxModel *bm, xmlNodePtr parent, int paramID);
void readCohortSpeciesParams(MSEBoxModel *bm, xmlDocPtr doc);
void readCohortSpeciesParamValues(MSEBoxModel *bm, xmlNodePtr parent, int paramID);

/**
 * \brief Read in the physical limitation input parameters.
 *
 */
void readSetupValues(MSEBoxModel *bm, xmlNodePtr rootnode) {

	xmlNodePtr attributeGroupNode;
	attributeGroupNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, rootnode, "Setup");
	if (attributeGroupNode == NULL)
		quit("Setup attribute group not found.\n");

	bm->ecotest = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "ecotest");
	bm->do_availflag = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, binary_check, "availflag");
	bm->flagrandom = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, binary_check, "flagrandom");

	readin_popratio = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "readin_popratio");
	flagresp = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, binary_check, "flagresp");
	bm->flagavgmig = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, binary_check, "flagkdrop");
	flagbactstim = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, binary_check, "flagbactstim");
}

void readFunctionalGroupFlags(MSEBoxModel *bm, xmlNodePtr parent) {

	int guild;
	xmlNodePtr attributeGroupNode, attributeNode;

	attributeGroupNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, parent, "Functional_Group_Flags");
	if (attributeGroupNode == NULL)
		quit("Functional_Group_Flags attribute group not found.\n");

	for (guild = 0; guild < bm->K_num_tot_sp; guild++)
		if (FunctGroupArray[guild].isVertebrate == FALSE)
			FunctGroupArray[guild].invertProps->flagLim = FALSE;

	/* Read in the population limitation flag */
	attributeNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, attributeGroupNode, "flaglim");
	if (attributeNode == NULL)
			quit("Functional_Group_Flags/flaglim attribute group not found.\n");

	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isVertebrate == FALSE && (strlen(FunctGroupArray[guild].name) > 0)) {
			FunctGroupArray[guild].invertProps->flagLim = (int) readXMLValue(ATLANTIS_GROUP_ATTRIBUTE, bm->ecotest, 1, attributeNode, binary_check, FunctGroupArray[guild].groupCode);
		}
	}

	readSpeciesParamValues(bm, attributeGroupNode, flag_id);
	readSpeciesParamValues(bm, attributeGroupNode, flagdem_id);
	readSpeciesParamValues(bm, attributeGroupNode, flagplankfish_id);
	readSpeciesParamValues(bm, attributeGroupNode, isbird_id);
	readSpeciesParamValues(bm, attributeGroupNode, isshark_id);
	readSpeciesParamValues(bm, attributeGroupNode, ismammal_id);
	readSpeciesParamValues(bm, attributeGroupNode, flux_thresh_id);
	readSpeciesParamValues(bm, attributeGroupNode, flux_damp_id);

}

/**
 * \brief Read in the physical limitation input parameters.
 *
 */
void readPhysical_Limitation(MSEBoxModel *bm, xmlNodePtr rootnode) {

	xmlNodePtr attributeGroupNode;
	attributeGroupNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, rootnode, "Physical_Limitation");
	if (attributeGroupNode == NULL)
		quit("Physical_Limitation attribute group not found.\n");

	/* Those determining which temperature, light, oxygen and nutrient limitation
	 formulations are used */

	bm->flagtrackpops = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, binary_check, "flagtrackpops");
	bm->flagseason = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, binary_check, "flagseason");
	bm->flaglight = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, binary_check, "flaglight");
	bm->flaglightopt = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, integer_check, "flaglightopt");
	bm->flagmodeltemp = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, integer_check, "flagmodeltemp");
	bm->flagq10 = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, binary_check, "flagq10");
	bm->O2case = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, integer_check, "O2case");
	bm->flagnut = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, integer_check, "flagnut");
	bm->flagmicro = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, integer_check, "flagmicro");
	bm->flagtempchange = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, binary_check, "flagtempchange");
	bm->flagsaltchange = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, binary_check, "flagsaltchange");
	bm->flagstarve = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, binary_check, "flagstarve");
	bm->flagdegrade = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, binary_check, "flagdegrade");
	bm->flagroc = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, integer_check, "flagroc");
	bm->flaghomog_sp = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, binary_check, "flaghomog_sp");
	bm->flagagestruct = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, binary_check, "flagagestruct");
	bm->flagsenesce = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, binary_check, "flagtsforcerecruit");
}

void readPhysicalChemValues(MSEBoxModel *bm, xmlNodePtr rootnode) {
	FPTYPE numsec = 86400.0; /* number of seconds in a day */
	FPTYPE numsechr = 3600.0; /* number of seconds in a hour */
	int counter,  verifcounter = 0;
	FPTYPE nset = 0, base = 0, diff = 0;

	/** Biophysical constants ****************************************************************************************/
	xmlNodePtr attributeGroupNode, attributeGroup;
	attributeGroupNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, rootnode, "Physical_Chemical");
	if (attributeGroupNode == NULL)
		quit("Chemical_Limitation attribute group not found.\n");

	/* Bioturbation */
	attributeGroup = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, attributeGroupNode, "Bioturbation");
	if (attributeGroup == NULL)
		quit("Bioturbation attribute group not found.\n");

	Enviro_turb = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "Enviro_turb") / numsec;
	K_TUR = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "K_TUR") / numsec;
	K_TUR_DEP = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "K_TUR_DEP");
	K_MAX_TUR = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "K_MAX_TUR");

	/* Bioirrigation */
	attributeGroup = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, attributeGroupNode, "Bioirrigation");
	if (attributeGroup == NULL)
		quit("Bioirrigation attribute group not found.\n");

	K_IRR = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "K_IRR") / numsec;
	K_MAX_IRR = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "K_MAX_IRR");
	K_MIN_IRR = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "K_MIN_IRR");

	/* Detrital breakdown */
	attributeGroup = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, attributeGroupNode, "Detritus_Breakdown");
	if (attributeGroup == NULL)
		quit("Detritus_Breakdown attribute group not found.\n");

	r_DC_T15 = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "r_DC_T15") / numsec;
	r_DL_T15 = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "r_DL_T15") / numsec;
	r_DR_T15 = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "r_DR_T15") / numsec;
	r_DON_T15 = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "r_DON_T15") / numsec;
	r_DSi_T15 = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "r_DSi_T15") / numsec;

	FDR_DC = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "FDR_DC");
	FDR_DL = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "FDR_DL");
	FDON_D = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "FDON_D");

	/* Nitrification and denitrification */
	attributeGroup = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, attributeGroupNode, "Nitrification_And_Denitrification");
	if (attributeGroup == NULL)
		quit("Nitrification_And_Denitrification attribute group not found.\n");

	R_0_T15 = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "R_0_T15") / numsec;
	R_D_T15 = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "R_D_T15") / numsec;

	Dmax = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "Dmax");

	K_nit_T15 = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "K_nit_T15") / numsec;
	K_conc = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "K_conc");

	/* Adsorption */
	p_NH_anad = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "p_NH_anad");

	/* Redfield */
	attributeGroup = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, attributeGroupNode, "Redfield");
	if (attributeGroup == NULL)
		quit("Redfield attribute group not found.\n");

	X_ON = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "X_ON");
	bm->X_CN = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "X_CN");
	X_CHLN = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "X_CHLN");
	X_SiN = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "X_SiN");
	X_FeN = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "X_FeN");

	k_wetdry = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "k_wetdry");

	/* Light penetration through the water column. Note that the coastal-ocean split
	 depth is multipled by -1 as depths must be negative and program reads in positives */
	attributeGroup = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, attributeGroupNode, "Light_Penetration");
	if (attributeGroup == NULL)
		quit("Light_Penetration attribute group not found.\n");

	k_w_cdepth = -1.0 * readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "k_w_cdepth");
	k_w_depth = -1.0 * readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "k_w_depth");
	k_w_deep = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "k_w_deep");
	k_w_shallow = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "k_w_shallow");
	k_PN = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "k_PN");
	k_DON = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "k_DON");
	k_DL = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "k_DL");
	k_IS = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "k_IS");
	KIOP_min = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "KIOP_min");
	KIOP_shift = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "KIOP_shift") / numsec;
	KI_avail = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "KI_avail");
	K_addepth = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "K_addepth");

	/* Temperature effects */
	attributeGroup = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, attributeGroupNode, "Temperature_Effects");
	if (attributeGroup == NULL)
		quit("Temperature_Effects attribute group not found.\n");

	Q10 = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "Q10");

	Tchange_max_num = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "Tchange_max_num");
	readAtlantisXMLArrayChecked(ATLANTIS_ATTRIBUTE, attributeGroup, no_checking, "Tchange_start", &Tchange_starti, Tchange_max_num);
	readAtlantisXMLArrayChecked(ATLANTIS_ATTRIBUTE, attributeGroup, no_checking, "Tchange_period", &Tchange_periodi, Tchange_max_num);
	readAtlantisXMLArrayChecked(ATLANTIS_ATTRIBUTE, attributeGroup, no_checking, "Tchange_mult", &Tchange_multi, Tchange_max_num);

	/* Salinity effects */
	attributeGroup = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, attributeGroupNode, "Salinity_Effects");
	if (attributeGroup == NULL)
		quit("Salinity_Effects attribute group not found.\n");

	Schange_max_num = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "Schange_max_num");
	readAtlantisXMLArrayChecked(ATLANTIS_ATTRIBUTE, attributeGroup, no_checking, "Schange_start", &Schange_starti, Schange_max_num);
	readAtlantisXMLArrayChecked(ATLANTIS_ATTRIBUTE, attributeGroup, no_checking, "Schange_period", &Schange_periodi, Schange_max_num);
	readAtlantisXMLArrayChecked(ATLANTIS_ATTRIBUTE, attributeGroup, no_checking, "Schange_mult", &Schange_multi, Schange_max_num);

	/* Vertical differential in temperature and salinity scaling */

	Vchange_max_num = max(Schange_max_num, Tchange_max_num);

	/* Temperature effects */
	attributeGroup = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, attributeGroupNode, "Temperature_Effects");
	if (attributeGroup == NULL)
		quit("Temperature_Effects attribute group not found.\n");

	//TODO: Check this - we might need to quit if there are not the right number of entries. It might be safer.
	counter = Vchange_max_num * bm->wcnz;
	readAtlantisXMLArrayChecked(ATLANTIS_ATTRIBUTE, attributeGroup, no_checking, "vertTchange_mult", &vertTchange_multi, Vchange_max_num * bm->wcnz);
	base = Vchange_max_num * bm->wcnz;
	nset = counter / 1.0;
	diff = fabs(base - nset);
	if (diff > 0) {
		quit("Incomplete set of entries for vertTchange_mult (says there are %e entries instead of %e = %d * %d (Vchange_num * wcnz)\n", nset, base, Vchange_max_num, bm->wcnz);
	}

	attributeGroup = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, attributeGroupNode, "Salinity_Effects");
	if (attributeGroup == NULL)
		quit("Salinity_Effects attribute group not found.\n");


	readAtlantisXMLArrayChecked(ATLANTIS_ATTRIBUTE, attributeGroup, no_checking, "vertSchange_mult", &vertSchange_multi, Vchange_max_num * bm->wcnz);
	nset = counter / bm->wcnz;
	base = floor(nset);
	diff = fabs(base - nset);
	if (diff > 0) {
		quit("Incomplete set of entries for vertSchange_mult (says there are %e entries instead of %d = %d * %d (Vchange_num * wcnz)\n", nset, Vchange_max_num * bm->wcnz, Vchange_max_num, bm->wcnz);
	}
}

void readToleranceValues(MSEBoxModel *bm, xmlNodePtr parent) {
	xmlNodePtr attributeGroupNode;

	attributeGroupNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, parent, "Tolerance");
	if (attributeGroupNode == NULL)
		quit("Tolerance attribute group not found.\n");


	/* Tolerances and boundaries */
	RelTol = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "RelTol");
	Flux_tol = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "Flux_tol");
	bm->min_pool = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "min_pool");
	bm->min_dens = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "min_dens");
}

void readPrimaryProducerValues(MSEBoxModel *bm, xmlNodePtr parent) {
	xmlNodePtr attributeGroupNode;

	attributeGroupNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, parent, "Primary_Producer_Parameters");
	if (attributeGroupNode == NULL)
		quit("Primary_Producer_Parameters attribute group not found.\n");

	MB_wc = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "MB_wc");

	bm->eddy_scale = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "eddy_scale");

	readSpeciesParamValues(bm, attributeGroupNode, KTUR_id);
	readSpeciesParamValues(bm, attributeGroupNode, KIRR_id);
	readSpeciesParamValues(bm, attributeGroupNode, KN_id);
	readSpeciesParamValues(bm, attributeGroupNode, KS_id);
	readSpeciesParamValues(bm, attributeGroupNode, KF_id);
	readSpeciesParamValues(bm, attributeGroupNode, KI_T15_id);
}

void readBacteriaValues(MSEBoxModel *bm, xmlNodePtr parent) {
	xmlNodePtr attributeGroupNode;

	attributeGroupNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, parent, "Bacteria");
	if (attributeGroupNode == NULL)
		quit("Bacteria attribute group not found.\n");

	/* Bacterial population parameters (how much bacterial biomass detritus can support) */
	XPB_DL = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "XPB_DL");
	XBB_DL = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "XBB_DL");

	XPB_DR = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "XPB_DR");
	XBB_DR = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "XBB_DR");

	k_PB = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "k_PB");
	k_BB = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "k_BB");
}



/**
 *	\brief Read the data into the recruit_vdistrib array from the input XML file.
 */
void ReadHabitatXML(MSEBoxModel *bm, xmlNodePtr parent) {

	FPTYPE *values = 0;
	int guild, b, cohort;
	xmlNodePtr attributeGroup, speciesNode;


	if (verbose)
		printf("Reading habitat values\n");

	attributeGroup = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, "Group_Habitat_Preference");
	if (attributeGroup == NULL)
		quit("Group_Habitat_Preference attribute group not found.\n");

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		switch (FunctGroupArray[guild].groupType) {
		case BIOMASS:
			if (FunctGroupArray[guild].invert_type == SED_EP_FF || FunctGroupArray[guild].invert_type == SED_EP_OTHER || FunctGroupArray[guild].invert_type == MOB_EP_OTHER
					|| FunctGroupArray[guild].invert_type == LG_ZOO || FunctGroupArray[guild].invert_type == LG_INF || FunctGroupArray[guild].invert_type == PHYTOBEN
					|| FunctGroupArray[guild].invert_type == MICROPHTYBENTHOS) {

				// Read the data into a temp array.
				readAtlantisXMLArrayChecked(ATLANTIS_GROUP_ATTRIBUTE, attributeGroup, no_checking, FunctGroupArray[guild].groupCode, &values, bm->K_num_cover_types);

				for (b = 0; b < bm->K_num_cover_types; b++) {
					bm->HABITATlike[guild][0][b] = values[b];
					bm->HABITATlike[guild][1][b] = values[b];
				}
				free(values);
			}
			break;
		case AGE_STRUCTURED_BIOMASS: /* Intentional follow through */
		case AGE_STRUCTURED:
			/* get the species node */
			speciesNode = getAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, attributeGroup, FunctGroupArray[guild].groupCode);
			if (speciesNode == NULL)
				quit("Group_Habitat_Preference/%s attribute group not found.\n", FunctGroupArray[guild].groupCode);

			for (cohort = 0; cohort < 2; cohort++) {
				readAtlantisXMLArrayChecked(ATLANTIS_AGE_CLASS_ATTRIBUTE, speciesNode, no_checking, cohortString[cohort], &values, bm->K_num_cover_types);
				for (b = 0; b < bm->K_num_cover_types; b++) {
					bm->HABITATlike[guild][cohort][b] = values[b];
				}
				free(values);
			}
			break;
		}
	}
}


void readHabitatValues(MSEBoxModel *bm, xmlNodePtr parent) {
	xmlNodePtr attributeGroupNode, attributeGroup;


	attributeGroupNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, parent, "Habitat");
	if (attributeGroupNode == NULL)
		quit("Habitat attribute group not found.\n");

	bm->flaghabdepend = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, binary_check, "flaghabdepend");


	/* Habitat degradation effects */
	attributeGroup = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, attributeGroupNode, "Habitat_Degradation");
	if (attributeGroup == NULL)
		quit("Habitat_Degradation attribute group not found.\n");

	REEFchange_max_num = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "REEFchange_max_num");
	FLATchange_max_num = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "FLATchange_max_num");
	SOFTchange_max_num = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "SOFTchange_max_num");

	attributeGroup = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, attributeGroupNode, "Habitat_Change_Start");
	if (attributeGroup == NULL)
		quit("Habitat_Change_Start attribute group not found.\n");

	readAtlantisXMLArrayChecked(ATLANTIS_ATTRIBUTE, attributeGroup, no_checking, "REEFchange_start", &REEFchange_starti, REEFchange_max_num);
	readAtlantisXMLArrayChecked(ATLANTIS_ATTRIBUTE, attributeGroup, no_checking, "FLATchange_start", &FLATchange_starti, FLATchange_max_num);
	readAtlantisXMLArrayChecked(ATLANTIS_ATTRIBUTE, attributeGroup, no_checking, "SOFTchange_start", &SOFTchange_starti, SOFTchange_max_num);

	attributeGroup = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, attributeGroupNode, "Habitat_Change_Period");
	if (attributeGroup == NULL)
		quit("Habitat_Change_Period attribute group not found.\n");

	readAtlantisXMLArrayChecked(ATLANTIS_ATTRIBUTE, attributeGroup, no_checking, "REEFchange_period", &REEFchange_periodi, REEFchange_max_num);
	readAtlantisXMLArrayChecked(ATLANTIS_ATTRIBUTE, attributeGroup, no_checking, "FLATchange_period", &FLATchange_periodi, FLATchange_max_num);
	readAtlantisXMLArrayChecked(ATLANTIS_ATTRIBUTE, attributeGroup, no_checking, "SOFTchange_period", &SOFTchange_periodi, SOFTchange_max_num);


	attributeGroup = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, attributeGroupNode, "Habitat_Change_Mult");
	if (attributeGroup == NULL)
		quit("Habitat_Change_Period attribute group not found.\n");

	readAtlantisXMLArrayChecked(ATLANTIS_ATTRIBUTE, attributeGroup, no_checking, "REEFchange_mult", &REEFchange_multi, REEFchange_max_num);
	readAtlantisXMLArrayChecked(ATLANTIS_ATTRIBUTE, attributeGroup, no_checking, "FLATchange_mult", &FLATchange_multi, FLATchange_max_num);
	readAtlantisXMLArrayChecked(ATLANTIS_ATTRIBUTE, attributeGroup, no_checking, "SOFTchange_mult", &SOFTchange_multi, SOFTchange_max_num);


	readSpeciesParamValues(bm, attributeGroupNode, habitat_dependent_id);
	readSpeciesParamValues(bm, attributeGroupNode, Kcov_juv_id);
	readSpeciesParamValues(bm, attributeGroupNode, Bcov_juv_id);
	readSpeciesParamValues(bm, attributeGroupNode, Kcov_ad_id);
	readSpeciesParamValues(bm, attributeGroupNode, Bcov_ad_id);

	ReadHabitatXML(bm, attributeGroupNode);
}

void readSpatialThresholdValues(MSEBoxModel *bm, xmlNodePtr parent) {
	xmlNodePtr attributeGroupNode;


	attributeGroupNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, parent, "Spatial_Threshold");
	if (attributeGroupNode == NULL)
		quit("Spatial_Threshold attribute group not found.\n");

	readSpeciesParamValues(bm, attributeGroupNode, low_id);
	readSpeciesParamValues(bm, attributeGroupNode, max_id);
	readSpeciesParamValues(bm, attributeGroupNode, sat_id);
	readSpeciesParamValues(bm, attributeGroupNode, thresh_id);
}


/**
 *	/brief Load the vertical distribution data from the biology input file.
 *
 *	Data will be read into the distribVERT_VERTICAL array.
 *
 **/
void ReadVERTFunction(MSEBoxModel *bm, xmlNodePtr parent) {
	FPTYPE *values = 0;
	int b;
	int cohort, dayIndex;
	int guild;
	xmlNodePtr attributeNode, specieNode, tempNode;


	attributeNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, "VerticalDistribution");
	if (attributeNode == NULL)
		quit("Movement/VerticalDistribution attribute group not found.\n");

	if (verbose)
		printf("Reading VerticalDistribution values\n");

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {


		if (FunctGroupArray[guild].groupType == AGE_STRUCTURED) {
			specieNode = getAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, attributeNode, FunctGroupArray[guild].groupCode);
			if (specieNode == NULL)
				quit("Movement/VerticalDistribution/%s species attribute group not found.\n", FunctGroupArray[guild].groupCode);

			for (dayIndex = 0; dayIndex < 2; dayIndex++) {
				tempNode = getAtlantisXMLNode(ATLANTIS_TEMPORAL_ATTRIBUTE, specieNode, dayStrings[dayIndex]);
				if (tempNode == NULL)
					quit("Movement/VerticalDistribution/%s/%s species attribute group not found.\n", FunctGroupArray[guild].groupCode, dayStrings[dayIndex]);

				for (cohort = 0; cohort < 2; cohort++) {
					readAtlantisXMLArrayChecked(ATLANTIS_AGE_CLASS_ATTRIBUTE, tempNode, probability_check, cohortString[cohort], &values,  bm->wcnz);
					for (b = 0; b < bm->wcnz; b++)
						distrib_VERTICAL[dayIndex][b][cohort][guild] = values[b];

					free(values);
				}
			}
		}

		if (FunctGroupArray[guild].groupType == AGE_STRUCTURED_BIOMASS || FunctGroupArray[guild].invert_type == LG_ZOO || FunctGroupArray[guild].invert_type == SM_ZOO) {
			specieNode = getAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, attributeNode, FunctGroupArray[guild].groupCode);
			if (specieNode == NULL)
				quit("Movement/VerticalDistribution/%s species attribute group not found.\n", FunctGroupArray[guild].groupCode);

			for (dayIndex = 0; dayIndex < 2; dayIndex++) {

				readAtlantisXMLArrayChecked(ATLANTIS_TEMPORAL_ATTRIBUTE, specieNode, probability_check, dayStrings[dayIndex], &values,  bm->wcnz);

				for (b = 0; b < bm->wcnz; b++) {
					distrib_VERTICAL[dayIndex][b][adult_id][guild] = values[b];
					distrib_VERTICAL[dayIndex][b][juv_id][guild] = values[b];
				}
				free(values);
			}
		}
	}
}

/**
 *	\brief Create the XML structure to hold the seasonal distribution data for all functional groups.
 */
void ReadSesonalDistXML(MSEBoxModel *bm, xmlNodePtr parent) {

	FPTYPE *values = 0;
	char xpath[100];
	int cohort, guild, b, season;
	xmlNodePtr attributeNode, specieNode, cohortNode;
	char str[100];


	attributeNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, "SeasonalDistribution");
	if (attributeNode == NULL)
		quit("Movement/SeasonalDistribution attribute group not found.\n");

	if (verbose)
		printf("Reading SeasonalDistribution values\n");

	/* Read in the data for each functional group.*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {

		if (FunctGroupArray[guild].sp_geo_move) {
			specieNode = getAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, attributeNode, FunctGroupArray[guild].groupCode);
			if (specieNode == NULL)
				quit("Movement/SeasonalDistribution/%s species attribute group not found.\n", FunctGroupArray[guild].groupCode);

			switch (FunctGroupArray[guild].groupType) {
			case AGE_STRUCTURED: /* Follow through */
			case AGE_STRUCTURED_BIOMASS:

				for (cohort = 0; cohort <= 1; cohort++) {
					cohortNode = getAtlantisXMLNode(ATLANTIS_AGE_CLASS_ATTRIBUTE, specieNode, cohortString[cohort]);
					if (cohortNode == NULL)
						quit("Movement/SeasonalDistribution/%s/%s cohort attribute group not found.\n", FunctGroupArray[guild].groupCode, cohortString[cohort]);

					for (season = 1; season <= 4; season++) {
						sprintf(str, "season%d",season);
						readAtlantisXMLArrayChecked(ATLANTIS_TEMPORAL_ATTRIBUTE, cohortNode, proportion_check, str, &values,  bm->nbox);

						for (b = 0; b < bm->nbox; b++)
							bm->distrib[b][season - 1][cohort][guild] = values[b];

						free(values);
					}
				}
				break;
			case BIOMASS:

				cohortNode = getAtlantisXMLNode(ATLANTIS_AGE_CLASS_ATTRIBUTE, specieNode, "adult");
				if (cohortNode == NULL)
					quit("Movement/SeasonalDistribution/%s/%s cohort attribute group not found.\n", FunctGroupArray[guild].groupCode, cohortString[cohort]);


				for (season = 1; season <= 4; season++) {
					sprintf(str, "season%d",season);
					readAtlantisXMLArrayChecked(ATLANTIS_TEMPORAL_ATTRIBUTE, cohortNode, proportion_check, str, &values,  bm->nbox);

					for (b = 0; b < bm->nbox; b++)
						bm->distrib[b][season - 1][adult_id][guild] = values[b];

					free(values);
				}
			}
		}
	}
}


void readMovementValues(MSEBoxModel *bm, xmlNodePtr parent) {
	xmlNodePtr attributeGroupNode;


	attributeGroupNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, parent, "Movement");
	if (attributeGroupNode == NULL)
		quit("Movement attribute group not found.\n");

	/* Vertebrate movement - these can represent the total prescribed movement
	 or the contribution due to spawning migration pressure */
	roc_wgt = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "roc_wgt");
	k_roc_food = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "k_roc_food");
	ReadVERTFunction(bm, attributeGroupNode);
	ReadSesonalDistXML(bm, attributeGroupNode);

	bm->flagtempdepend = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, integer_check, "flagtempdepend");

	readSpeciesParamValues(bm, attributeGroupNode, ddepend_move_id);
	readSpeciesParamValues(bm, attributeGroupNode, max_move_temp_id);
	readSpeciesParamValues(bm, attributeGroupNode, min_move_temp_id);
	readSpeciesParamValues(bm, attributeGroupNode, Speed_id);
	readSpeciesParamValues(bm, attributeGroupNode, min_depth_id);
	readSpeciesParamValues(bm, attributeGroupNode, max_depth_id);

}



/**
 *	\brief Read the data into the MigBoxIO array from the input XML file.
 */
void ReadMigrateIOBoxXML(MSEBoxModel *bm, xmlNodePtr parent) {

	char str[100];
	FPTYPE *values = 0;
	int guild, cohort, migrate, b;
	xmlNodePtr attributeNode, specieNode, cohortNode;

	if (verbose)
		printf("Reading MigrateIOBox values\n");

	attributeNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, "MigrateIOBox");
	if (attributeNode == NULL)
		quit("Migration_Information/MigrateIOBox attribute group not found.\n");


	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].sp_geo_move == TRUE) {
			specieNode = getAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, attributeNode, FunctGroupArray[guild].groupCode);
			if (specieNode == NULL)
				quit("Migration_Information/MigrateIOBox/%s species attribute group not found.\n", FunctGroupArray[guild].groupCode);


			switch (FunctGroupArray[guild].groupType) {
			case AGE_STRUCTURED_BIOMASS:
			case AGE_STRUCTURED:
				for (cohort = 0; cohort < 2; cohort++) {
					cohortNode = getAtlantisXMLNode(ATLANTIS_AGE_CLASS_ATTRIBUTE, specieNode, cohortString[cohort]);
					if (cohortNode == NULL)
						quit("Migration_Information/MigrateIOBox/%s/%s cohort attribute group not found.\n", FunctGroupArray[guild].groupCode, cohortString[cohort]);


					for (migrate = 0; migrate < K_max_num_mig; migrate++) {
						sprintf(str, "Migrate%d",migrate + 1);
						readAtlantisXMLArrayChecked(ATLANTIS_ATTRIBUTE, cohortNode, proportion_check, str, &values,  bm->nbox);
						for (b = 0; b < bm->nbox; b++)
							MigIOBox[b][migrate][cohort][guild] = values[b];

						free(values);

					}
				}
				break;
			case BIOMASS:
				cohort = juv_id;
				for (migrate = 0; migrate < K_max_num_mig; migrate++) {
					sprintf(str, "Migrate%d",migrate + 1);
					readAtlantisXMLArrayChecked(ATLANTIS_ATTRIBUTE, specieNode, proportion_check, str, &values,  bm->nbox);
					for (b = 0; b < bm->nbox; b++)
						MigIOBox[b][migrate][cohort][guild] = values[b];

					free(values);
				}
				break;
			}
		}
	}
}

/**
 *	\brief Read the data into the MigrateIO array from the input XML file.
 */
void ReadMigrateIOXML(MSEBoxModel *bm, xmlNodePtr parent, char *parameterName, int parameterIndex) {

	FPTYPE *values = 0;
//	char xpath[100];
	int guild, cohort, b;
	int counter;
	xmlNodePtr attributeNode, specieNode;


	if (verbose)
		printf("Reading MigrateIO%s values\n", parameterName);

	attributeNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, parameterName);
	if (attributeNode == NULL)
		quit("Migration_Information/%s attribute group not found.\n", parameterName);


	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].sp_geo_move == TRUE) {
			switch (FunctGroupArray[guild].groupType) {
			case AGE_STRUCTURED_BIOMASS:
				if (parameterIndex != returnstock_id) {
					specieNode = getAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, attributeNode, FunctGroupArray[guild].groupCode);
					if (specieNode == NULL)
						quit("Migration_Information/%s/%s species attribute group not found.\n", parameterName, FunctGroupArray[guild].groupCode);


					for (cohort = 0; cohort < 2; cohort++) {
						counter = (int) (FunctGroupArray[guild].cohortSpeciesParams[cohort][num_migrate_id]);
						readAtlantisXMLArrayChecked(ATLANTIS_AGE_CLASS_ATTRIBUTE, specieNode, no_checking, cohortString[cohort], &values,  counter);
//
//						sprintf(xpath, "/AtlantisBiology/Migration_Information/%s/%s/%s", parameterName, FunctGroupArray[guild].groupCode, cohortString[cohort]);
//
//						// Read the data into a temp array.
//						readXMLArray(doc, xpath, TRUE, &values, counter, no_checking);

						for (b = 0; b < counter; b++)
							MigrateIO[guild][cohort][b][parameterIndex] = values[b];

						free(values);

					}
				}
				break;

			case AGE_STRUCTURED:
				specieNode = getAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, attributeNode, FunctGroupArray[guild].groupCode);
				if (specieNode == NULL)
					quit("Migration_Information/%s/%s species attribute group not found.\n", parameterName, FunctGroupArray[guild].groupCode);


				counter = (int) (FunctGroupArray[guild].cohortSpeciesParams[0][num_migrate_id]);
				for (cohort = 0; cohort < 2; cohort++) {
					readAtlantisXMLArrayChecked(ATLANTIS_AGE_CLASS_ATTRIBUTE, specieNode, no_checking, cohortString[cohort], &values,  counter);
					for (b = 0; b < counter; b++)
						MigrateIO[guild][cohort][b][parameterIndex] = values[b];

					free(values);
				}
				break;
			case BIOMASS:
				if (parameterIndex != returnstock_id) {
					counter = (int) (FunctGroupArray[guild].cohortSpeciesParams[0][num_migrate_id]);
					readAtlantisXMLArrayChecked(ATLANTIS_GROUP_ATTRIBUTE, attributeNode, no_checking, FunctGroupArray[guild].groupCode, &values,  counter);
					for (b = 0; b < counter; b++)
						MigrateIO[guild][0][b][parameterIndex] = values[b];

					free(values);
				}
				break;
			}
		}
	}
}

/**
 *	\brief Read the data into the recruit_vdistrib array from the input XML file.
 */
void ReadKMIGXML(MSEBoxModel *bm, xmlNodePtr parent, char *parameterName, int parameterIndex) {

	FPTYPE *values = 0;
//	char xpath[100];
	int guild, b;
	xmlNodePtr attributeNode;

	if (verbose)
		printf("Reading %s values\n", parameterName);

	attributeNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, parameterName);
	if (attributeNode == NULL)
		quit("Migration_Information/%s attribute group not found.\n", parameterName);

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isVertebrate == TRUE) {
			readAtlantisXMLArrayChecked(ATLANTIS_GROUP_ATTRIBUTE, attributeNode, no_checking, FunctGroupArray[guild].groupCode, &values,  bm->K_num_cohorts);
			for (b = 0; b < bm->K_num_cohorts; b++)
				KMIGa_i[guild][b][parameterIndex] = values[b];
			free(values);
		}
	}
}

void readMigrationInformation(MSEBoxModel *bm, xmlNodePtr parent) {
	xmlNodePtr attributeGroupNode;


	attributeGroupNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, parent, "Migration_Information");
	if (attributeGroupNode == NULL)
		quit("Migration_Information attribute group not found.\n");


	readCohortSpeciesParamValues(bm, attributeGroupNode, num_migrate_id);
	ReadMigrateIOBoxXML(bm, attributeGroupNode);

	ReadMigrateIOXML(bm, attributeGroupNode, "MigrateReturn", Return_id);
	ReadMigrateIOXML(bm, attributeGroupNode, "MigratePeriod", Period_id);
	ReadMigrateIOXML(bm, attributeGroupNode, "MigrateTime", Time_id);

	k_migslow = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "k_migslow");

	ReadMigrateIOXML(bm, attributeGroupNode, "MigrateStockReturn", returnstock_id);
	ReadMigrateIOXML(bm, attributeGroupNode, "MigrateProportionIncrease", FSMG_id);
	ReadMigrateIOXML(bm, attributeGroupNode, "MigrateSurvivorshipProportion", FSM_id);

	ReadKMIGXML(bm, attributeGroupNode, "KMIG_DEN", DEN_id);
	ReadKMIGXML(bm, attributeGroupNode, "KMIG_RN", RN_id);
	ReadKMIGXML(bm, attributeGroupNode, "KMIG_SN", SN_id);

//	readAtlantisXMLArrayChecked(ATLANTIS_GROUP_ATTRIBUTE, attributeNode, no_checking, FunctGroupArray[guild].groupCode, &values,  bm->K_num_cohorts);

	readAtlantisXMLArrayChecked(ATLANTIS_ATTRIBUTE, attributeGroupNode, no_checking, "Migration_Information/KMIGa_INVERT", &KMIGa_INVERTi, K_num_inv_move);

}


void readVertBodyValues(MSEBoxModel *bm, xmlNodePtr parent) {
	xmlNodePtr attributeGroupNode;


	attributeGroupNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, parent, "Vert_Body");
	if (attributeGroupNode == NULL)
		quit("Vert_Body attribute group not found.\n");

	/* Fish body form and aging details */
	X_RS = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "X_RS");

	Kthresh1 = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "Kthresh1");
	Kthresh2 = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "Kthresh1");
	KHTD = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "KHTD");
	KHTI = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "KHTI");
}


/**
 *	\brief Read in the detritus sediment food availability data from the input file.
 *	Data is read into the bm->pSPVERTeat array.
 */
void ReadDetritusSedimentFoodAvail(MSEBoxModel *bm, xmlNodePtr parent) {

	FPTYPE *values = 0;
	//char xpath[100];
	int cohort, guild, b;
	int prey;
	xmlNodePtr attributeNode, specieNode;

	if (verbose)
		printf("Reading Detritus Sediment values\n");


	attributeNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, "DetritusSedimentFoodAvail");
	if (attributeNode == NULL)
		quit("Diet_Information/DetritusSedimentFoodAvail attribute group not found.\n");


	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {

		if (FunctGroupArray[guild].isPredator == TRUE) {

			switch (FunctGroupArray[guild].groupType) {
			case AGE_STRUCTURED:
				specieNode = getAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, attributeNode, FunctGroupArray[guild].groupCode);
				if (specieNode == NULL)
					quit("Diet_Information/DetritusSedimentFoodAvail/%s species attribute group not found.\n", FunctGroupArray[guild].groupCode);


				for (cohort = 0; cohort < 2; cohort++) {
					readAtlantisXMLArrayChecked(ATLANTIS_AGE_CLASS_ATTRIBUTE, specieNode, no_checking, cohortString[cohort], &values,  bm->K_num_detritus);


//					sprintf(xpath, "/AtlantisBiology/Diet_Information/DetritusSedimentFoodAvail/%s/%s", FunctGroupArray[guild].groupCode, cohortString[cohort]);
//
//					printf("xpath  = %s\n", xpath);
//					// Read the data into a temp array.
//					readXMLArray(doc, xpath, TRUE, &values, bm->K_num_detritus, no_checking);

					for (b = 0; b < bm->K_num_detritus; b++) {
						prey = b + (bm->K_num_tot_sp - bm->K_num_detritus);
						if (FunctGroupArray[guild].pSPEat[0][prey][SED] == 0 && values[b] > 0)
							FunctGroupArray[guild].pSPEat[0][prey][SED] = values[b];
					}
					free(values);
				}
				break;
			case AGE_STRUCTURED_BIOMASS:
				specieNode = getAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, attributeNode, FunctGroupArray[guild].groupCode);
				if (specieNode == NULL)
					quit("Diet_Information/DetritusSedimentFoodAvail/%s species attribute group not found.\n", FunctGroupArray[guild].groupCode);


				for (cohort = 0; cohort < 2; cohort++) {

					readAtlantisXMLArrayChecked(ATLANTIS_AGE_CLASS_ATTRIBUTE, specieNode, no_checking, cohortString[cohort], &values,  bm->K_num_detritus);

//
//					sprintf(xpath, "/AtlantisBiology/Diet_Information/DetritusSedimentFoodAvail/%s/%s", FunctGroupArray[guild].groupCode, cohortString[cohort]);
//
//					// Read the data into a temp array.
//					readXMLArray(doc, xpath, TRUE, &values, bm->K_num_detritus, no_checking);

					for (b = 0; b < bm->K_num_detritus; b++) {
						prey = b + (bm->K_num_tot_sp - bm->K_num_detritus);
						FunctGroupArray[guild].pSPEat[cohort][prey][SED] = values[b];
					}
					free(values);
				}
				break;
			case BIOMASS:
				readAtlantisXMLArrayChecked(ATLANTIS_GROUP_ATTRIBUTE, attributeNode, no_checking, FunctGroupArray[guild].groupCode, &values,  bm->K_num_detritus);

//
//				sprintf(xpath, "/AtlantisBiology/Diet_Information/DetritusSedimentFoodAvail/%s", FunctGroupArray[guild].groupCode);
//
//				// Read the data into a temp array.
//				readXMLArray(doc, xpath, TRUE, &values, bm->K_num_detritus, no_checking);
//
				for (b = 0; b < bm->K_num_detritus; b++) {
					prey = b + (bm->K_num_tot_sp - bm->K_num_detritus);
					FunctGroupArray[guild].pSPEat[0][prey][SED] = values[b];
				}
				free(values);
				break;
			}
		}
	}
}


/**
 *	\brief Read in the vertebrate food availability data from the input file.
 *	Data is read into the bm->pSPVERTeat array.
 */
void ReadVertebrateFoodAvail(MSEBoxModel *bm, xmlNodePtr parent) {

	FPTYPE *values = 0;
	int cohort, guild, preyCohort, b;
	xmlNodePtr attributeNode, specieNode, cohortNode;

	if (verbose)
		printf("Reading VertebrateFoodAvail values\n");


	attributeNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, "VertebrateFoodAvail");
	if (attributeNode == NULL)
		quit("Diet_Information/VertebrateFoodAvail attribute group not found.\n");



	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isVertebrate == TRUE) {

			specieNode = getAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, attributeNode, FunctGroupArray[guild].groupCode);
			if (specieNode == NULL)
				quit("Diet_Information/VertebrateFoodAvail/%s species attribute group not found.\n", FunctGroupArray[guild].groupCode);


			for (cohort = 0; cohort < 2; cohort++) {
				cohortNode = getAtlantisXMLNode(ATLANTIS_AGE_CLASS_ATTRIBUTE, specieNode, cohortString[cohort]);
				if (cohortNode == NULL)
					quit("Migration_Information/VertebrateFoodAvail/%s/%s cohort attribute group not found.\n", FunctGroupArray[guild].groupCode, cohortString[cohort]);


				for (preyCohort = 0; preyCohort < 2; preyCohort++) {

					readAtlantisXMLArrayChecked(ATLANTIS_AGE_CLASS_ATTRIBUTE, cohortNode, proportion_check, cohortString[preyCohort], &values,  bm->K_num_tot_sp);

//
//					sprintf(xpath, "/AtlantisBiology/Diet_Information/VertebrateFoodAvail/%s/%s/%sprey", FunctGroupArray[guild].groupCode, cohortString[cohort], cohortString[preyCohort]);
//
//					// Read the data into a temp array.
//					readXMLArray(doc, xpath, TRUE, &values, bm->K_num_tot_sp, proportion_check);

					for (b = 0; b < bm->K_num_tot_sp; b++)
						bm->pSPVERTeat[guild][b][cohort][preyCohort] = values[b];
					free(values);
				}
			}
		}
	}
}

/**
 *	\brief Read in the invertebrate food availability data.
 */
void ReadInvertebrateFoodAvail(MSEBoxModel *bm, xmlNodePtr parent) {

	FPTYPE *values = 0;
	//char xpath[100];
	int cohort, guild, b;
	xmlNodePtr attributeNode, specieNode;

	if (verbose)
		printf("Reading InvertebrateFoodAvail values\n");


	attributeNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, "InvertebrateFoodAvail");
	if (attributeNode == NULL)
		quit("Diet_Information/InvertebrateFoodAvail attribute group not found.\n");



	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isVertebrate == FALSE && FunctGroupArray[guild].isPredator == TRUE) {

			switch (FunctGroupArray[guild].groupType) {
			case AGE_STRUCTURED_BIOMASS:

				specieNode = getAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, attributeNode, FunctGroupArray[guild].groupCode);
				if (specieNode == NULL)
					quit("Diet_Information/InvertebrateFoodAvail/%s species attribute group not found.\n", FunctGroupArray[guild].groupCode);



				for (cohort = 0; cohort < 2; cohort++) {


					readAtlantisXMLArrayChecked(ATLANTIS_AGE_CLASS_ATTRIBUTE, specieNode, proportion_check, cohortString[cohort], &values,  bm->K_num_tot_sp);
//
//
//					sprintf(xpath, "/AtlantisBiology/Diet_Information/InvertebrateFoodAvail/%s/%s", FunctGroupArray[guild].groupCode, cohortString[cohort]);
//
//					// Read the data into a temp array.
//					readXMLArray(doc, xpath, TRUE, &values, bm->K_num_tot_sp, proportion_check);

					for (b = 0; b < bm->K_num_tot_sp; b++) {
						bm->pSPVERTeat[guild][b][cohort][juv_id] = values[b];
						bm->pSPVERTeat[guild][b][cohort][adult_id] = values[b];
						FunctGroupArray[guild].pSPEat[cohort][b][wc_id] = values[b];
					}
					free(values);
				}
				break;
			case BIOMASS:

				readAtlantisXMLArrayChecked(ATLANTIS_GROUP_ATTRIBUTE, attributeNode, proportion_check, FunctGroupArray[guild].groupCode, &values,  bm->K_num_tot_sp);

				//

//				sprintf(xpath, "/AtlantisBiology/Diet_Information/InvertebrateFoodAvail/%s", FunctGroupArray[guild].groupCode);
//
//				// Read the data into a temp array.
//				readXMLArray(doc, xpath, TRUE, &values, bm->K_num_tot_sp, proportion_check);

				for (b = 0; b < bm->K_num_tot_sp; b++) {
					bm->pSPVERTeat[guild][b][juv_id][juv_id] = values[b];
					bm->pSPVERTeat[guild][b][juv_id][adult_id] = values[b];

					bm->pSPVERTeat[guild][b][adult_id][juv_id] = values[b];
					bm->pSPVERTeat[guild][b][adult_id][adult_id] = values[b];

					FunctGroupArray[guild].pSPEat[0][b][wc_id] = values[b];

				}
				free(values);
				break;
			case AGE_STRUCTURED:
				/* Do nothing */
				break;
			}
		}
	}
}


/**
 *	\brief Read in the age diet availability data. There won't be data for all groups
 *	here. In the future we might add functionality to allow users to provide this for
 *	all functional groups.
 */
void ReadAgeDietAvailXML(MSEBoxModel *bm, xmlNodePtr parent) {

	FPTYPE *values = 0;
	//char xpath[100];
	int guild, vertGuild, b;
	xmlNodePtr attributeNode, specieNode;

	if (verbose)
		printf("Reading AgeDietAvail values\n");


	attributeNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, "AgeDietAvail");
	if (attributeNode == NULL)
		quit("Diet_Information/AgeDietAvail attribute group not found.\n");

	for (vertGuild = 0; vertGuild < bm->K_num_tot_sp; vertGuild++) {
		if (FunctGroupArray[vertGuild].isVertebrate) {

			specieNode = getAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, attributeNode, FunctGroupArray[vertGuild].groupCode);
			if (specieNode == NULL)
				quit("Diet_Information/AgeDietAvail/%s species attribute group not found.\n", FunctGroupArray[vertGuild].groupCode);

			for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
				if (FunctGroupArray[guild].invert_type == LG_ZOO || FunctGroupArray[guild].invert_type == SM_ZOO || FunctGroupArray[guild].invert_type == LG_INF || FunctGroupArray[guild].invert_type
						== SED_EP_FF || FunctGroupArray[guild].invert_type == SED_EP_OTHER || FunctGroupArray[guild].invert_type == MOB_EP_OTHER) {

					readAtlantisXMLArrayChecked(ATLANTIS_GROUP_ATTRIBUTE, attributeNode, proportion_check, FunctGroupArray[guild].groupCode, &values,  bm->K_num_cohorts);



//					sprintf(xpath, "/AtlantisBiology/Diet_Information/AgeDietAvail/%s/%s", FunctGroupArray[vertGuild].groupCode, FunctGroupArray[guild].groupCode);
//					// Read the data into a temp array.
//					readXMLArray(doc, xpath, TRUE, &values, bm->K_num_cohorts, proportion_check);

					for (b = 0; b < bm->K_num_cohorts; b++)
						bm->pSPageeat[vertGuild][b][guild] = values[b];

					free(values);
				}
			}
		}
	}
}


/**
 *	\brief Read the data into the recruit_vdistrib array from the input XML file.
 */
void ReadpStockXML(MSEBoxModel *bm, xmlNodePtr parent) {

	FPTYPE *values = 0;
	//char xpath[100];
	int guild, b, cohort;
	int counter;
	xmlNodePtr attributeNode, specieNode;

	if (verbose)
		printf("Reading pStock values\n");


	attributeNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, "pStock");
	if (attributeNode == NULL)
		quit("Diet_Information/pStock attribute group not found.\n");


	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isVertebrate == TRUE) {

			specieNode = getAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, attributeNode, FunctGroupArray[guild].groupCode);
			if (specieNode == NULL)
				quit("Diet_Information/pStock/%s species attribute group not found.\n", FunctGroupArray[guild].groupCode);


			for (cohort = 0; cohort < 2; cohort++) {

				counter = (int) FunctGroupArray[guild].speciesParams[numstock_id];
				readAtlantisXMLArrayChecked(ATLANTIS_AGE_CLASS_ATTRIBUTE, specieNode, no_checking, cohortString[cohort], &values, counter);


//
//				sprintf(xpath, "/AtlantisBiology/Diet_Information/pStock/%s/%s", FunctGroupArray[guild].groupCode, cohortString[cohort]);
//
//				// Read the data into a temp array.
//				readXMLArray(doc, xpath, TRUE, &values, counter, no_checking);

				for (b = 0; b < counter; b++) {
					pSTOCK[guild][b][cohort] = values[b];
				}
				free(values);
			}
		}
	}
}


/**
 *	\brief Read data into the 2 d Array. Assumes the guild is the first index in the array.
 */
void ReadInvertebrateSNXML(MSEBoxModel *bm, xmlNodePtr parent) {

	//  numsec = 86400.0;		/* number of seconds in a day */
	FPTYPE *values = 0;
	//char xpath[100];
	int guild, b;
	xmlNodePtr attributeNode;

	if (verbose)
		printf("Reading InvertebrateSN values\n");

	attributeNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, "InvertebrateSN");
	if (attributeNode == NULL)
		quit("Diet_Information/InvertebrateSN attribute group not found.\n");

	/* Clearance rates for invertebrate consumers */
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		//TODO: Get rid of once functional groups are cleaned up.
		if (strlen(FunctGroupArray[guild].name) > 0) {
			if (FunctGroupArray[guild].groupType == AGE_STRUCTURED_BIOMASS || FunctGroupArray[guild].groupType == BIOMASS) {
				if (FunctGroupArray[guild].isGrazer == TRUE || FunctGroupArray[guild].invert_type == PHYTOBEN || FunctGroupArray[guild].invert_type == MICROPHTYBENTHOS
						|| FunctGroupArray[guild].invert_type == LG_PHY || FunctGroupArray[guild].invert_type == DINOFLAG || FunctGroupArray[guild].invert_type == SM_PHY) {

					readAtlantisXMLArrayChecked(ATLANTIS_GROUP_ATTRIBUTE, attributeNode, no_checking, FunctGroupArray[guild].groupCode, &values, FunctGroupArray[guild].numCohorts);
					for (b = 0; b < FunctGroupArray[guild].numCohorts; b++)
						FunctGroupArray[guild].processProps[b].sn = values[b];
					free(values);
				}
			}
		}
	}
}


/**
 *	\brief Read in the vertebrate clearance rate data. This data is stored in the SP_C parameter.
 */
void ReadClearanceRatesXML(MSEBoxModel *bm, xmlNodePtr parent) {

	FPTYPE numsec = 86400.0; /* number of seconds in a day */
	FPTYPE *values = 0;
	char xpath[100];
	int guild, b;
	xmlNodePtr attributeNode;

	if (verbose)
		printf("Reading ClearanceRate values\n");

	attributeNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, "ClearanceRate");
	if (attributeNode == NULL)
		quit("Diet_Information/ClearanceRate attribute group not found.\n");

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isVertebrate == TRUE) {

			readAtlantisXMLArrayChecked(ATLANTIS_GROUP_ATTRIBUTE, attributeNode, no_checking, FunctGroupArray[guild].groupCode, &values, FunctGroupArray[guild].numCohorts);
//
//			sprintf(xpath, "/AtlantisBiology/Diet_Information/ClearanceRate/%s", FunctGroupArray[guild].groupCode);
//			// Read the data into a temp array.
//			readXMLArray(doc, xpath, TRUE, &values, FunctGroupArray[guild].numCohorts, no_checking);

			for (b = 0; b < FunctGroupArray[guild].numCohorts; b++) {
				FunctGroupArray[guild].processProps[b].SP_C = values[b] / numsec;
				FunctGroupArray[guild].processProps[b].SP_C_per_day = values[b];
			}
			free(values);
		}
	}
}

/**
 *	\brief Read in the invertebrate clearance rates. These are only read in for the grazing functional groups.
 */
void ReadInvertebrateClearanceRatesXML(MSEBoxModel *bm, xmlNodePtr parent) {

	FPTYPE numsec = 86400.0; /* number of seconds in a day */
	FPTYPE *values = 0;
//	char xpath[100];
	int guild, b;
	xmlNodePtr attributeNode;

	if (verbose)
		printf("Reading InvertebrateClearanceRate values\n");

	attributeNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, "InvertebrateClearanceRate");
	if (attributeNode == NULL)
		quit("Diet_Information/InvertebrateClearanceRate attribute group not found.\n");

	/* Clearance rates for invertebrate consumers */
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].groupType == AGE_STRUCTURED_BIOMASS || FunctGroupArray[guild].groupType == BIOMASS) {
			if (FunctGroupArray[guild].isGrazer == TRUE && strlen(FunctGroupArray[guild].name) > 0) {

				readAtlantisXMLArrayChecked(ATLANTIS_GROUP_ATTRIBUTE, attributeNode, no_checking, FunctGroupArray[guild].groupCode, &values, FunctGroupArray[guild].numCohorts);


//				sprintf(xpath, "/AtlantisBiology/Diet_Information/InvertebrateClearanceRate/%s", FunctGroupArray[guild].groupCode);
//				// Read the data into a temp array.
//				readXMLArray(doc, xpath, TRUE, &values, FunctGroupArray[guild].numCohorts, no_checking);

				for (b = 0; b < FunctGroupArray[guild].numCohorts; b++) {
					FunctGroupArray[guild].processProps[b].C_T15 = values[b] / numsec;
					FunctGroupArray[guild].processProps[b].SP_C_per_day = values[b];
				}
				free(values);
			}
		}
	}
}


/**
 *	\brief Read in the invertebrate maximum growth rates.
 */
void ReadInvertebrateGrowthRatesXML(MSEBoxModel *bm, xmlNodePtr parent) {

	FPTYPE numsec = 86400.0; /* number of seconds in a day */
	FPTYPE *values = 0;
	char xpath[100];
	int guild, b;
	xmlNodePtr attributeNode;

	if (verbose)
		printf("Reading InvertebrateGrowthRate values\n");

	attributeNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, "InvertebrateGrowthRate");
	if (attributeNode == NULL)
		quit("Diet_Information/InvertebrateGrowthRate attribute group not found.\n");


	/* Create a node for each functional group*/
	/* Clearance rates for invertevrate consumers */
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].groupType == AGE_STRUCTURED_BIOMASS || FunctGroupArray[guild].groupType == BIOMASS) {
			if (strlen(FunctGroupArray[guild].name) > 0 && (FunctGroupArray[guild].isGrazer == TRUE || FunctGroupArray[guild].invert_type == PHYTOBEN || FunctGroupArray[guild].invert_type
					== MICROPHTYBENTHOS || FunctGroupArray[guild].invert_type == LG_PHY || FunctGroupArray[guild].invert_type == DINOFLAG || FunctGroupArray[guild].invert_type == SM_PHY)) {

				readAtlantisXMLArrayChecked(ATLANTIS_GROUP_ATTRIBUTE, attributeNode, no_checking, FunctGroupArray[guild].groupCode, &values, FunctGroupArray[guild].numCohorts);
//
//
//				sprintf(xpath, "/AtlantisBiology/Diet_Information/Growth_Rates/InvertebrateGrowthRate/%s", FunctGroupArray[guild].groupCode);
//				// Read the data into a temp array.
//				readXMLArray(doc, xpath, TRUE, &values, FunctGroupArray[guild].numCohorts, no_checking);

				for (b = 0; b < FunctGroupArray[guild].numCohorts; b++) {
					FunctGroupArray[guild].processProps[b].mum_T15 = values[b] / numsec;
					FunctGroupArray[guild].processProps[b].mum_T15_per_day = values[b];
				}
				free(values);
			}
		}
	}
}

/**
 *	\brief Read data into the 2 d Array. Assumes the guild is the first index in the array.
 */
void ReadVertebrateGrowthRateXML(MSEBoxModel *bm, xmlNodePtr parent) {

	FPTYPE numsec = 86400.0; /* number of seconds in a day */
	FPTYPE *values = 0;
	char xpath[100];
	int guild, b;
	xmlNodePtr attributeNode;

	if (verbose)
		printf("Reading VertebrateGrowthRate values\n");

	attributeNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, "VertebrateGrowthRate");
	if (attributeNode == NULL)
		quit("Diet_Information/VertebrateGrowthRate attribute group not found.\n");


	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isVertebrate == TRUE) {
			readAtlantisXMLArrayChecked(ATLANTIS_GROUP_ATTRIBUTE, attributeNode, no_checking, FunctGroupArray[guild].groupCode, &values, FunctGroupArray[guild].numCohorts);

//
//			sprintf(xpath, "/AtlantisBiology/Diet_Information/Growth_Rates/VertebrateGrowthRate/%s", FunctGroupArray[guild].groupCode);
//			// Read the data into a temp array.
//			readXMLArray(doc, xpath, TRUE, &values, FunctGroupArray[guild].numCohorts, no_checking);

			for (b = 0; b < FunctGroupArray[guild].numCohorts; b++) {
				FunctGroupArray[guild].processProps[b].mum = values[b] / numsec;
				FunctGroupArray[guild].processProps[b].mum_per_day = values[b];
			}
			free(values);
		}
	}
}

void readDietInformationValues(MSEBoxModel *bm, xmlNodePtr parent) {
	xmlNodePtr attributeGroupNode, attributeGroup;
	int sp;

	if(verbose)
		printf("Reading the Diet_Information values\n");

	attributeGroupNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, parent, "Diet_Information");
	if (attributeGroupNode == NULL)
		quit("Diet_Information attribute group not found.\n");

	readSpeciesParamValues(bm, attributeGroupNode, predcase_id);
	readSpeciesParamValues(bm, attributeGroupNode, catcheater_id);
	readSpeciesParamValues(bm, attributeGroupNode, flagactive_id);

	ReadDetritusSedimentFoodAvail(bm, attributeGroupNode);
	ReadVertebrateFoodAvail(bm, attributeGroupNode);
	ReadInvertebrateFoodAvail(bm, attributeGroupNode);

	readSpeciesParamValues(bm, attributeGroupNode, age_structured_prey_id);

	ReadAgeDietAvailXML(bm, attributeGroupNode);

	ReadpStockXML(bm, attributeGroupNode);


	attributeGroup = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, attributeGroupNode, "Catch_Opportunity");
	if (attributeGroup == NULL)
		quit("Diet_Information/Catch_Opportunity attribute group not found.\n");

	readAtlantisXMLArrayChecked(ATLANTIS_ATTRIBUTE, attributeGroup, proportion_check, "pFCPIN", &pFCPINi, bm->K_num_tot_sp);
	readAtlantisXMLArrayChecked(ATLANTIS_ATTRIBUTE, attributeGroup, proportion_check, "pFCWHT", &pFCWHTi, bm->K_num_tot_sp);
	readAtlantisXMLArrayChecked(ATLANTIS_ATTRIBUTE, attributeGroup, proportion_check, "pFCWHS", &pFCWHSi, bm->K_num_tot_sp);

	p_linePIN = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, proportion_check, "p_linePIN");
	p_netPIN = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, proportion_check, "p_netPIN");
	p_trawlPIN = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, proportion_check, "p_trawlPIN");
	p_mtrawlPIN = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, proportion_check, "p_mtrawlPIN");

	p_lineWHT = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, proportion_check, "p_lineWHT");
	p_lineWHS = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, proportion_check, "p_lineWHS");


	/* Availability of bacteria being cleaned from ingested detritus is done on
	 a general medium rather than group based level */

	attributeGroup = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, attributeGroupNode, "Bacteria_availability");
	if (attributeGroup == NULL)
		quit("Diet_Information/Bacteria_availability attribute group not found.\n");

	p_BBfish = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, proportion_check, "p_BBfish");
	p_BBben = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, proportion_check, "p_BBben");
	p_PBwc = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, proportion_check, "p_PBwc");
	p_PBben = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, proportion_check, "p_PBben");

	for (sp = 0; sp < bm->K_num_vert_sp; sp++) {
		if (FunctGroupArray[sp].speciesParams[flagdem_id])
			FunctGroupArray[sp].speciesParams[PBscale_id] = p_PBben;
		else
			FunctGroupArray[sp].speciesParams[PBscale_id] = p_PBwc;
		FunctGroupArray[sp].speciesParams[BBscale_id] = p_BBfish;
	}

	readSpeciesParamValues(bm, attributeGroupNode, KDEP_id);
	readSpeciesParamValues(bm, attributeGroupNode, KLP_id);
	readSpeciesParamValues(bm, attributeGroupNode, KUP_id);
	ReadInvertebrateSNXML(bm, attributeGroupNode);

	/* Detritus handling parameters (transfer rates to sediment by filter feeders,
	 and reference levels for omnivores supplementing on detritus) */

	attributeGroup = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, attributeGroupNode, "Detritus_Handover");
	if (attributeGroup == NULL)
		quit("Diet_Information/Detritus_Handover attribute group not found.\n");

	//TODO: Change this to a species param - the BFS group should have this value, all other groups it should be set to 1.
	k_trans = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "k_trans");
	k_refDL = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "k_refDL");
	k_refDR = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "k_refDR");
	k_refsDL = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroup, no_checking, "k_refsDL");

	bm->flagfishrates = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "flagfishrates");



	ReadClearanceRatesXML(bm, attributeGroupNode);
	ReadInvertebrateClearanceRatesXML(bm, attributeGroupNode);

	attributeGroup = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, attributeGroupNode, "Growth_Rates");
	if (attributeGroup == NULL)
		quit("Diet_Information/Growth_Rates attribute group not found.\n");

	ReadVertebrateGrowthRateXML(bm, attributeGroup);
	ReadInvertebrateGrowthRatesXML(bm, attributeGroup);

	readSpeciesParamValues(bm, attributeGroupNode, KL_id);
	readSpeciesParamValues(bm, attributeGroupNode, KU_id);
	readSpeciesParamValues(bm, attributeGroupNode, vl_id);
	readSpeciesParamValues(bm, attributeGroupNode, vla_T15_id);
	readSpeciesParamValues(bm, attributeGroupNode, vlb_id);
	readSpeciesParamValues(bm, attributeGroupNode, ht_id);
	readSpeciesParamValues(bm, attributeGroupNode, hta_id);
	readSpeciesParamValues(bm, attributeGroupNode, htb_id);
	readSpeciesParamValues(bm, attributeGroupNode, pR_id);
	readSpeciesParamValues(bm, attributeGroupNode, li_a_id);
	readSpeciesParamValues(bm, attributeGroupNode, li_b_id);


	attributeGroup = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, attributeGroupNode, "Assimilation_Efficiency");
	if (attributeGroup == NULL)
		quit("Diet_Information/Assimilation_Efficiency attribute group not found.\n");

	readSpeciesParamValues(bm, attributeGroup, E1_id);
	readSpeciesParamValues(bm, attributeGroup, E1_id);
	readSpeciesParamValues(bm, attributeGroup, E3_id);
	readSpeciesParamValues(bm, attributeGroup, E4_id);
	readSpeciesParamValues(bm, attributeGroup, flagq10eff_id);

	/* In case need temperature dependent efficiencies store original values */
	for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
		if (FunctGroupArray[sp].isVertebrate == TRUE) {
			FunctGroupArray[sp].speciesParams[E1orig_id] = FunctGroupArray[sp].speciesParams[E1_id];
			FunctGroupArray[sp].speciesParams[E2orig_id] = FunctGroupArray[sp].speciesParams[E2_id];
			FunctGroupArray[sp].speciesParams[E3orig_id] = FunctGroupArray[sp].speciesParams[E3_id];
			FunctGroupArray[sp].speciesParams[E4orig_id] = FunctGroupArray[sp].speciesParams[E4_id];
		}
	}

}

void readFishRespirationValues(MSEBoxModel *bm, xmlNodePtr parent) {
	xmlNodePtr attributeGroupNode;
	int sp;

	if(verbose)
		printf("Reading the Fish_Respiration values\n");

	attributeGroupNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, parent, "Fish_Respiration");
	if (attributeGroupNode == NULL)
		quit("Fish_Respiration attribute group not found.\n");

	KST_fish = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "KST_fish");
	KST_shark = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "KST_shark");
	KST_bird = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "KST_bird");
	KST_mammal = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "KST_mammal");

	for (sp = 0; sp < bm->K_num_vert_sp; sp++) {
		if (FunctGroupArray[sp].speciesParams[isfish_id] > 0)
			FunctGroupArray[sp].speciesParams[KST_id] = KST_fish;
		else if (FunctGroupArray[sp].speciesParams[isshark_id] > 0)
			FunctGroupArray[sp].speciesParams[KST_id] = KST_shark;
		else if (FunctGroupArray[sp].speciesParams[isbird_id] > 0)
			FunctGroupArray[sp].speciesParams[KST_id] = KST_bird;
		else
			FunctGroupArray[sp].speciesParams[KST_id] = KST_mammal;
	}

	Ktmp_fish = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "Ktmp_fish");
	Ktmp_shark = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "Ktmp_shark");
	Ktmp_bird = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "Ktmp_bird");
	Ktmp_mammal = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "Ktmp_mammal");

	readSpeciesParamValues(bm, attributeGroupNode, KA_id);
	readSpeciesParamValues(bm, attributeGroupNode, KB_id);
}

/**
 *	\brief Read data into the 2 d Array. Assumes the guild is the first index in the array.
 */
void ReadImplicitMortalityRateXML(MSEBoxModel *bm, xmlNodePtr parent) {

	FPTYPE *values = 0;
	//char xpath[100];
	int guild, b;
	xmlNodePtr attributeNode;

	if (verbose)
		printf("Reading ImplicitSeabirdMortalityRate values\n");

	attributeNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, "ImplicitSeabirdMortalityRate");
	if (attributeNode == NULL)
		quit("Mortality/ImplicitSeabirdMortalityRate attribute group not found.\n");

	/* Read in the seabird data first */
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isVertebrate == TRUE) {

			readAtlantisXMLArrayChecked(ATLANTIS_GROUP_ATTRIBUTE, attributeNode, no_checking, FunctGroupArray[guild].groupCode, &values, 4);
			for (b = 0; b < 4; b++)
				bm->mS[guild][b][0] = values[b];

			free(values);
		}
	}

	attributeNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, "ImplicitFishMortalityRate");
	if (attributeNode == NULL)
		quit("Mortality/ImplicitFishMortalityRate attribute group not found.\n");

	/* Read in the seabird data first */
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isVertebrate == TRUE) {

			readAtlantisXMLArrayChecked(ATLANTIS_GROUP_ATTRIBUTE, attributeNode, no_checking, FunctGroupArray[guild].groupCode, &values, 4);

			for (b = 0; b < 4; b++)
				bm->mS[guild][b][1] = values[b];
			free(values);

		}
	}
}


void readMortalityValues(MSEBoxModel *bm, xmlNodePtr parent) {
	xmlNodePtr attributeGroupNode, attributeGroup;
	FPTYPE numsec = 86400.0; /* number of seconds in a day */
	int sp;

	if(verbose)
		printf("Reading the Mortality values\n");

	attributeGroupNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, parent, "Mortality");
	if (attributeGroupNode == NULL)
		quit("Mortality attribute group not found.\n");


	readSpeciesParamValues(bm, attributeGroupNode, KLYS_id);
	readCohortSpeciesParamValues(bm, attributeGroupNode, mL_T15_id);
	readCohortSpeciesParamValues(bm, attributeGroupNode, mQ_T15_id);

	ReadImplicitMortalityRateXML(bm, attributeGroupNode);

	/* Starvation mortality for fish (based on condition) */
	mStarve = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, proportion_check, "mStarve") / numsec;
	Kthreshm = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, proportion_check, "Kthreshm");

	attributeGroup = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, attributeGroupNode, "Oxygen_Mortality");
	if (attributeGroup == NULL)
		quit("Mortality/Oxygen_Mortality attribute group not found.\n");

	readSpeciesParamValues(bm, attributeGroup, mD_id);
	readSpeciesParamValues(bm, attributeGroup, mO_id);
	readSpeciesParamValues(bm, attributeGroup, KO2_id);
	readSpeciesParamValues(bm, attributeGroup, KO2LIM_id);


	readSpeciesParamValues(bm, attributeGroupNode, FSBDR_id);
	/* Demersal fish sloppy feeding */
	FFDDR = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, no_checking, "FFDDR");

}
void readDetritusConversionValues(MSEBoxModel *bm, xmlNodePtr parent) {
	xmlNodePtr attributeGroupNode, attributeGroup;
	FPTYPE numsec = 86400.0; /* number of seconds in a day */
	int sp;

	if(verbose)
		printf("Reading the Detritus_Conversion values\n");

	attributeGroupNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, parent, "Detritus_Conversion");
	if (attributeGroupNode == NULL)
		quit("Detritus_Conversion attribute group not found.\n");

	readSpeciesParamValues(bm, attributeGroupNode, FDG_id);
	readSpeciesParamValues(bm, attributeGroupNode, FDGDL_id);
	readSpeciesParamValues(bm, attributeGroupNode, FDGDR_id);
	readSpeciesParamValues(bm, attributeGroupNode, FDMort_id);

	/* Split up of losses to detritus between labile and refractory detritus */
	FDL_fish = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, proportion_check, "FDL_fish");
	FDL_benth = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, proportion_check, "FDL_benth");
	FDL_top = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, proportion_check, "FDL_top");
	FDL_wc = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, proportion_check, "FDL_wc");

	for (sp = 0; sp < bm->K_num_vert_sp; sp++) {
		if ((FunctGroupArray[sp].speciesParams[isfish_id] > 0) || (FunctGroupArray[sp].speciesParams[isshark_id] > 0))
			FunctGroupArray[sp].speciesParams[FDL_id] = FDL_fish;
		else
			FunctGroupArray[sp].speciesParams[FDL_id] = FDL_top;
	}

	/* Fraction of bacterial losses sent to detritus */
	FPB_DR = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, proportion_check, "FPB_DR");
	FBB_DR = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, proportion_check, "FBB_DR");

	/* Fraction of bacterial losses sent to DON */
	FPB_DON = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, proportion_check, "FPB_DON");
	FBB_DON = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, proportion_check, "FBB_DON");

	/* Fraction of infaunal NH involved in denitrification */
	Fben_den = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, proportion_check, "Fben_den");


}


/**
 *	\brief Read the data into the recruit_vdistrib array from the input XML file.
 */
void ReadKDENRXML(MSEBoxModel *bm, xmlNodePtr parent) {

	FPTYPE *values = 0;
	//char xpath[100];
	int guild, b;
	int counter;
	FPTYPE sum;

	xmlNodePtr attributeNode;

	if (verbose)
		printf("Reading KDENR values\n");

	attributeNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, parent, "KDENR");
	if (attributeNode == NULL)
		quit("KDENR attribute group not found.\n");

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isVertebrate == TRUE) {
			counter = (int) FunctGroupArray[guild].speciesParams[numstock_id];

			readAtlantisXMLArrayChecked(ATLANTIS_GROUP_ATTRIBUTE, attributeNode, no_checking, FunctGroupArray[guild].groupCode, &values, counter);


//
//			sprintf(xpath, "/AtlantisBiology/Recruitment/KDENR/%s", FunctGroupArray[guild].groupCode);
//
//			// Read the data into a temp array.
//			readXMLArray(doc, xpath, TRUE, &values, counter, no_checking);
			sum = 0.0;

			for (b = 0; b < counter; b++) {
				KDENR[guild][b] = values[b];
				sum = sum + values[b];
			}
			FunctGroupArray[guild].speciesParams[KDENR_id] = sum;

			free(values);

		}
	}
}

void readRecruitmentValues(MSEBoxModel *bm, xmlNodePtr parent) {
	xmlNodePtr attributeGroupNode, attributeGroup;
	FPTYPE numsec = 86400.0; /* number of seconds in a day */
	int sp;

	if(verbose)
		printf("Reading the Recruitment values\n");

	attributeGroupNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_GROUP, parent, "Recruitment");
	if (attributeGroupNode == NULL)
		quit("Recruitment attribute group not found.\n");



		/* Spawning related */
	flagtrecruitdistrib = (int) readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, attributeGroupNode, binary_check, "Recruitment/flagtrecruitdistrib");
	ReadKDENRXML(bm, attributeGroupNode);
}
/**
 *	\brief Create the XML structure to hold the vertebrate seasonal distribution data.
 */
void ReadVertSpeciesXML(MSEBoxModel *bm, xmlDocPtr doc, char *parameterName, FPTYPE **array, int size, int checkType) {

	FPTYPE *values = 0;
	char xpath[100];
	int guild, b;

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isVertebrate == TRUE) {
			sprintf(xpath, "/AtlantisBiology/%s/%s", parameterName, FunctGroupArray[guild].groupCode);
			// Read the data into a temp array.
			readXMLArray(doc, xpath, TRUE, &values, size, checkType);

			for (b = 0; b < size; b++)
				array[b][guild] = values[b];
			free(values);
		}
	}
}

/**
 *	\brief Read data into the 2 d Array. Assumes the guild is the first index in the array.
 */
void ReadVertSpeciesFirstXML(MSEBoxModel *bm, xmlDocPtr doc, char *parameterName, FPTYPE **array, int size, int checkType) {

	FPTYPE *values = 0;
	char xpath[100];
	int guild, b;

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isVertebrate == TRUE) {
			sprintf(xpath, "/AtlantisBiology/%s/%s", parameterName, FunctGroupArray[guild].groupCode);
			// Read the data into a temp array.
			readXMLArray(doc, xpath, TRUE, &values, size, checkType);

			for (b = 0; b < size; b++)
				array[guild][b] = values[b];
			free(values);
		}
	}
}

/**
 *	\brief Create the XML structure to hold the vertebrate seasonal distribution data.
 */
void ReadVertSpeciesIntegerXML(MSEBoxModel *bm, xmlDocPtr doc, char *parameterName, int **array, int size, int checkType) {

	FPTYPE *values = 0;
	char xpath[100];
	int guild, b;

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isVertebrate == TRUE) {
			sprintf(xpath, "/AtlantisBiology/%s/%s", parameterName, FunctGroupArray[guild].groupCode);
			// Read the data into a temp array.
			readXMLArray(doc, xpath, TRUE, &values, size, checkType);

			for (b = 0; b < size; b++)
				array[b][guild] = (int) values[b];

			free(values);
		}
	}
}
//
///**
// *	\brief Read in the vertebrate clearance rate data. This data is stored in the SP_C parameter.
// */
//void ReadClearanceRatesXML(MSEBoxModel *bm, xmlDocPtr doc) {
//
//	FPTYPE numsec = 86400.0; /* number of seconds in a day */
//	FPTYPE *values = 0;
//	char xpath[100];
//	int guild, b;
//
//	if (verbose)
//		printf("Reading ClearanceRate values\n");
//
//	/* Create a node for each functional group*/
//	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
//		if (FunctGroupArray[guild].isVertebrate == TRUE) {
//			sprintf(xpath, "/AtlantisBiology/Diet_Information/ClearanceRate/%s", FunctGroupArray[guild].groupCode);
//			// Read the data into a temp array.
//			readXMLArray(doc, xpath, TRUE, &values, FunctGroupArray[guild].numCohorts, no_checking);
//
//			for (b = 0; b < FunctGroupArray[guild].numCohorts; b++) {
//				FunctGroupArray[guild].processProps[b].SP_C = values[b] / numsec;
//				FunctGroupArray[guild].processProps[b].SP_C_per_day = values[b];
//			}
//			free(values);
//		}
//	}
//}




/**
 *	\brief Read the data into the recruit_vdistrib array from the input XML file.
 */
void ReadVerticalRecruitLocationXML(MSEBoxModel *bm, xmlDocPtr doc) {

	FPTYPE *values = 0;
	char xpath[100];
	int guild, b;

	if (verbose)
		printf("Reading VerticalRecruitLocation values\n");

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isVertebrate == TRUE) {
			sprintf(xpath, "/AtlantisBiology/Recruitment/VerticalRecruitLocation/%s", FunctGroupArray[guild].groupCode);
			// Read the data into a temp array.
			readXMLArray(doc, xpath, TRUE, &values, bm->wcnz, no_checking);

			for (b = 0; b < bm->wcnz; b++)
				recruit_vdistrib[b][guild] = values[b];
			free(values);
		}
	}
}

/**
 *	\brief Read the data into the recruit_vdistrib array from the input XML file.
 */
void ReadKMIG_DENXML(MSEBoxModel *bm, xmlDocPtr doc) {

	ReadKMIGXML(bm, doc, "KMIG_DEN", DEN_id);
}

/**
 *	\brief Read the data into the reserve KMIG values into the KMIG array from the input XML file.
 */
void ReadKMIG_RNXML(MSEBoxModel *bm, xmlDocPtr doc) {

	ReadKMIGXML(bm, doc, "KMIG_RN", RN_id);
}

/**
 *	\brief Read the data into the structual KMIG values into the KMIG array from the input XML file.
 */
void ReadKMIG_SNXML(MSEBoxModel *bm, xmlDocPtr doc) {

	ReadKMIGXML(bm, doc, "KMIG_SN", SN_id);
}

/**
 *	\brief Read the data into the recruit_vdistrib array from the input XML file.
 */
void ReadpopratioStockXML(MSEBoxModel *bm, xmlDocPtr doc) {

	FPTYPE *values = 0;
	char xpath[100];
	int guild, b, cohort, stock_id, i, counter;

	if (verbose)
		printf("Reading popratioStock values\n");

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isVertebrate == TRUE) {
			for (cohort = 0; cohort < FunctGroupArray[guild].numCohorts; cohort++) {

				stock_id = FunctGroupArray[guild].speciesParams[numstock_id];

				for (i = 0; i < stock_id; i++) {
					counter = (int) (FunctGroupArray[guild].speciesParams[AgeClassSize_id]);

					sprintf(xpath, "/AtlantisBiology/Recruitment/popratioStock/%s/cohort%d/stock%d", FunctGroupArray[guild].groupCode, cohort + 1, i + 1);

					// Read the data into a temp array.
					readXMLArray(doc, xpath, TRUE, &values, counter, no_checking);

					for (b = 0; b < counter; b++) {
						readinpopratio[i][guild][cohort][b] = values[b];
					}
					free(values);
				}
			}
		}
	}
}

/**
 *	\brief Read the data into the recruit_vdistrib array from the input XML file.
 */
void ReadrecSTOCKXML(MSEBoxModel *bm, xmlDocPtr doc) {

	FPTYPE *values = 0;
	char xpath[100];
	int guild, b;
	int counter;

	if (verbose)
		printf("Reading recSTOCK values\n");

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isVertebrate == TRUE) {
			counter = (int) FunctGroupArray[guild].speciesParams[numstock_id];

			sprintf(xpath, "/AtlantisBiology/Recruitment/recSTOCK/%s", FunctGroupArray[guild].groupCode);
			// Read the data into a temp array.
			readXMLArray(doc, xpath, TRUE, &values, counter, no_checking);

			for (b = 0; b < counter; b++) {
				recSTOCK[guild][b] = values[b];
			}
			free(values);
		}
	}
}


/* Read in the SpawningProportion data.
 * */

void ReadSpawningProportion(MSEBoxModel *bm, xmlDocPtr doc) {

	FPTYPE *values = 0;
	char xpath[100];
	int guild, b;

	if (verbose)
		printf("Reading SpawningProportion values\n");

	/* Create a node for each functional group*/
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isVertebrate == TRUE) {

			sprintf(xpath, "/AtlantisBiology/Reproduction/SpawningProportion/%s", FunctGroupArray[guild].groupCode);
			// Read the data into a temp array.
			readXMLArray(doc, xpath, TRUE, &values, FunctGroupArray[guild].numCohorts, proportion_check);

			for (b = 0; b < FunctGroupArray[guild].numCohorts; b++) {
				bm->FSPB[guild][b] = values[b];
			}
			free(values);
		}
	}
}

/**************************************************************************//**
 *	This routine reads all parameters of the ecological models
 *
 *  Input:  char *filename: pointer to biology input XML file.
 *
 *****************************************************************************/
int readModelBioParameter(MSEBoxModel *bm, char *filename) {
	FILE *infile;
	FPTYPE numsec = 86400.0; /* number of seconds in a day */
	FPTYPE numsechr = 3600.0; /* number of seconds in a hour */
	int counter = 0; /* spare counter for use when reading in arrays */
	int numbox = bm->nbox;
	int numlayer = bm->wcnz;
	int sp = 0, verifcounter = 0, i = 0;
	FPTYPE nset = 0, base = 0, diff = 0;
	int guild;
	char str[100];
	int cohort;
	double *tempArray;
	xmlDocPtr inputDoc;
	char xpath[100];
	int b;
	//    FPTYPE *Tchange_periodi = 0, *Tchange_multi = 0, *Tchange_starti = 0, *vertTchange_multi = 0,
	//	*Schange_periodi = 0, *Schange_multi = 0, *Schange_starti = 0, *vertSchange_multi = 0,
	//	*REEFchange_starti = 0, *REEFchange_periodi = 0,
	//	*REEFchange_multi = 0, *FLATchange_starti = 0, *FLATchange_periodi = 0, *FLATchange_multi = 0,
	//	*SOFTchange_periodi = 0, *SOFTchange_multi = 0, *SOFTchange_starti = 0;

	inputDoc = xmlReadFile(filename, NULL, 0);

	printf("Calling ecol_setUpTagStruct\n");
	//ecol_setUpTagStruct();

	printf("Opening files\n");

	infile = NULL;
	//	// Open the file.
	//	if ((infile = fopen(filename, "rt")) == NULL)
	//	{
	//	  fprintf(stderr, "Cannot open biological input file. \n");
	//	  return FALSE;
	//	}
	/** Flags and switches **********************************************************************************************/

	/* Flags and switches determining set-up and recording */
	printf("Biological parameter file loading\n");
	printf("0                                 100\n");
	printf("**");
	fflush(stdout);

	readSetupValues(bm, inputDoc->children);
	readFunctionalGroupFlags(bm, inputDoc->children);
	readPhysical_Limitation(bm, inputDoc->children);
	readPhysicalChemValues(bm, inputDoc->children);
	readToleranceValues(bm, inputDoc->children);
	readPrimaryProducerValues(bm, inputDoc->children);
	readBacteriaValues(bm, inputDoc->children);
	readHabitatValues(bm, inputDoc->children);


	readAtlantisXMLArrayChecked(ATLANTIS_ATTRIBUTE, inputDoc->children, binary_check, "Box_degraded", &Box_degradedi, bm->nbox);

	readSpatialThresholdValues(bm, inputDoc->children);
	readMovementValues(bm, inputDoc->children);
	readMigrationInformation(bm, inputDoc->children);
	readVertBodyValues(bm, inputDoc->children);
	readDietInformationValues(bm, inputDoc->children);
	readFishRespirationValues(bm, inputDoc->children);
	readMortalityValues(bm, inputDoc->children);
	readDetritusConversionValues(bm, inputDoc->children);
	readRecruitmentValues(bm, inputDoc->children);
	quit("");

//	/* Initalise the min and max depth values for each group - this is only used for the shallow and deep benthic groups.*/
//	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
//		FunctGroupArray[guild].speciesParams[min_depth_id] = 0;
//		FunctGroupArray[guild].speciesParams[max_depth_id] = -1000000; /* Just a large number */
//	}
//	/*
//	 Read in the speciesParamters
//	 */
//
//	//readSpeciesParams(bm, inputDoc);
//	readCohortSpeciesParams(bm, inputDoc);
//	//quit("");
//
//	// Calculate the number of active functional groups.
//	bm->num_active_funcGroups = 0;
//	for (i = 0; i < bm->K_num_vert_sp; i++)
//		if (FunctGroupArray[i].speciesParams[flag_id] == TRUE)
//			bm->num_active_funcGroups++;
//
//	ReadVERTFunction(bm, inputDoc);
//	ReadDetritusSedimentFoodAvail(bm, inputDoc);
//	ReadVertebrateFoodAvail(bm, inputDoc);
//	ReadInvertebrateFoodAvail(bm, inputDoc);
//	ReadSesonalDistXML(bm, inputDoc);
//	ReadVertSpeciesXML(bm, inputDoc, "Reproduction/RecruitDistribution", bm->recruit_hdistrib, bm->nbox, proportion_check);
//	ReadVertSpeciesIntegerXML(bm, inputDoc, "Stock_Structure/StockStructure", bm->stock_struct, bm->nbox, integer_check);
//	ReadVertSpeciesIntegerXML(bm, inputDoc, "Stock_Structure/VerticalStockStructure", bm->v_stock_struct, bm->wcnz, integer_check);
//	ReadAgeDietAvailXML(bm, inputDoc);
//
//	ReadClearanceRatesXML(bm, inputDoc);
//	ReadVertebrateGrowthRateXML(bm, inputDoc);
//	ReadInvertebrateClearanceRatesXML(bm, inputDoc);
//	ReadInvertebrateGrowthRatesXML(bm, inputDoc);
//	ReadInvertebrateSNXML(bm, inputDoc);
//	ReadImplicitMortalityRateXML(bm, inputDoc);
//	ReadMigrateIOBoxXML(bm, inputDoc);
//
//	ReadMigrateIOXML(bm, inputDoc, "MigrateTime", Time_id);
//	ReadMigrateIOXML(bm, inputDoc, "MigrateReturn", Return_id);
//	ReadMigrateIOXML(bm, inputDoc, "MigratePeriod", Period_id);
//	ReadMigrateIOXML(bm, inputDoc, "MigrateStockReturn", returnstock_id);
//	ReadMigrateIOXML(bm, inputDoc, "MigrateProportionIncrease", FSMG_id);
//	ReadMigrateIOXML(bm, inputDoc, "MigrateSurvivorshipProportion", FSM_id);
//
//	ReadVerticalRecruitLocationXML(bm, inputDoc);
//	ReadKMIG_DENXML(bm, inputDoc);
//	ReadKMIG_RNXML(bm, inputDoc);
//	ReadKMIG_SNXML(bm, inputDoc);
//	ReadHabitatXML(bm, inputDoc);
//	ReadSpawningProportion(bm, inputDoc);
//
//	/* Check for fish based on ismammal, isbird and isshark - assume if not one of these then isfish */
//	for (sp = 0; sp < bm->K_num_vert_sp; sp++) {
//		if ((FunctGroupArray[sp].speciesParams[ismammal_id] < 1) && (FunctGroupArray[sp].speciesParams[isshark_id] < 1) && (FunctGroupArray[sp].speciesParams[isbird_id] < 1))
//			FunctGroupArray[sp].speciesParams[isfish_id] = 1;
//		else
//			FunctGroupArray[sp].speciesParams[isfish_id] = 0;
//	}
//
//	/* Record habitat defining groups */
//	for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
//		if (FunctGroupArray[sp].invert_type == MICROPHTYBENTHOS || FunctGroupArray[sp].invert_type == SED_EP_FF || FunctGroupArray[sp].invert_type == PHYTOBEN)
//			FunctGroupArray[sp].speciesParams[isbiogenhab_id] = TRUE;
//	}
//
//	/* Spawning related */
//	flagtrecruitdistrib = (int) readXMLValue(bm->ecotest, 1, inputDoc, binary_check, "Recruitment/flagtrecruitdistrib");
//
//	bm->flagtempdepend = (int) readXMLValue(bm->ecotest, 1, inputDoc, integer_check, "Movement/flagtempdepend");
//
//	bm->K_num_migout = K_max_num_mig;
//
//	/* Get the max number of cohorts in/out of the model. This value is used to allocate the migration arrays */
//	for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
//		switch (FunctGroupArray[sp].groupType) {
//		case AGE_STRUCTURED_BIOMASS:
//			for (cohort = 0; cohort < FunctGroupArray[sp].numCohorts; cohort++)
//				if (FunctGroupArray[sp].cohortSpeciesParams[cohort][num_migrate_id] > bm->K_num_migout)
//					bm->K_num_migout = (int) (FunctGroupArray[sp].cohortSpeciesParams[cohort][num_migrate_id]);
//
//			break;
//
//		default: /* Other groups */
//			if (FunctGroupArray[sp].cohortSpeciesParams[0][num_migrate_id] > bm->K_num_migout)
//				bm->K_num_migout = (int) (FunctGroupArray[sp].cohortSpeciesParams[0][num_migrate_id]);
//		}
//	}
//	printf("**");
//	fflush(stdout);
//
//
//	/* Tolerances and boundaries */
////	RelTol = readXMLValue(bm->ecotest, 1, inputDoc, no_checking, "Tolerance/RelTol");
////	Flux_tol = readXMLValue(bm->ecotest, 1, inputDoc, no_checking, "Tolerance/Flux_tol");
////	bm->min_pool = readXMLValue(bm->ecotest, 1, inputDoc, no_checking, "Tolerance/min_pool");
////	bm->min_dens = readXMLValue(bm->ecotest, 1, inputDoc, no_checking, "Tolerance/min_dens");
//
//	/** Microfauna and primary producers *****************************************************************************/
//
//	MB_wc = readXMLValue(bm->ecotest, 1, inputDoc, no_checking, "Primary_Producer_Parameters/MB_wc");
//
//	bm->eddy_scale = readXMLValue(bm->ecotest, 1, inputDoc, no_checking, "Primary_Producer_Parameters/eddy_scale");
//	printf("**");
//	fflush(stdout);
//
//	/* Bacterial nutrient requirements */
//	//KN_BB = readValue(bm->ecotest, 1, infile, no_checking, "KN_BB");
//
//	/* Bacterial population parameters (how much bacterial biomass detritus can support) */
//	XPB_DL = readXMLValue(bm->ecotest, 1, inputDoc, no_checking, "Bacteria/XPB_DL");
//	XBB_DL = readXMLValue(bm->ecotest, 1, inputDoc, no_checking, "Bacteria/XBB_DL");
//
//	XPB_DR = readXMLValue(bm->ecotest, 1, inputDoc, no_checking, "Bacteria/XPB_DR");
//	XBB_DR = readXMLValue(bm->ecotest, 1, inputDoc, no_checking, "Bacteria/XBB_DR");
//
//	k_PB = readXMLValue(bm->ecotest, 1, inputDoc, no_checking, "Bacteria/k_PB");
//	k_BB = readXMLValue(bm->ecotest, 1, inputDoc, no_checking, "Bacteria/k_BB");
//
//	/** Habitat **********************************************************************************************/
//
//	/* Vertebrate habitat dependency parameters */
//	counter = bm->K_num_cover_types;
//
//	/* Benthic depth stratification markers. Multipled by -1 as depths must be
//	 negative and program reads in positives */
//	//Bmindepth = -1.0 * readXMLValue(bm->ecotest, 1, inputDoc, no_checking, "Bacteria/Bmindepth");
//	//Bmaxdepth = -1.0 * readXMLValue(bm->ecotest, 1, inputDoc, no_checking, "Bacteria/Bmaxdepth");
//
//	/* Habitat degradation effects */
//	REEFchange_max_num = (int) readXMLValue(bm->ecotest, 1, inputDoc, no_checking, "Habitat/Habitat_Degradation/REEFchange_max_num");
//	FLATchange_max_num = (int) readXMLValue(bm->ecotest, 1, inputDoc, no_checking, "Habitat/Habitat_Degradation/FLATchange_max_num");
//	SOFTchange_max_num = (int) readXMLValue(bm->ecotest, 1, inputDoc, no_checking, "Habitat/Habitat_Degradation/SOFTchange_max_num");
//
//	counter = REEFchange_max_num;
//	readXMLArrayChecked(inputDoc, no_checking, "Habitat/Habitat_Change_Start/REEFchange_start", &REEFchange_starti, &counter, REEFchange_max_num);
//	readXMLArrayChecked(inputDoc, no_checking, "Habitat/Habitat_Change_Period/REEFchange_period", &REEFchange_periodi, &counter, REEFchange_max_num);
//	readXMLArrayChecked(inputDoc, no_checking, "Habitat/Habitat_Change_Mult/REEFchange_mult", &REEFchange_multi, &counter, REEFchange_max_num);
//
//	counter = FLATchange_max_num;
//	readXMLArrayChecked(inputDoc, no_checking, "Habitat/Habitat_Change_Start/FLATchange_start", &FLATchange_starti, &counter, FLATchange_max_num);
//	readXMLArrayChecked(inputDoc, no_checking, "Habitat/Habitat_Change_Period/FLATchange_period", &FLATchange_periodi, &counter, FLATchange_max_num);
//	readXMLArrayChecked(inputDoc, no_checking, "Habitat/Habitat_Change_Mult/FLATchange_mult", &FLATchange_multi, &counter, FLATchange_max_num);
//
//	counter = SOFTchange_max_num;
//	readXMLArrayChecked(inputDoc, no_checking, "Habitat/Habitat_Change_Start/SOFTchange_start", &SOFTchange_starti, &counter, SOFTchange_max_num);
//	readXMLArrayChecked(inputDoc, no_checking, "Habitat/Habitat_Change_Period/SOFTchange_period", &SOFTchange_periodi, &counter, SOFTchange_max_num);
//	readXMLArrayChecked(inputDoc, no_checking, "Habitat/Habitat_Change_Mult/SOFTchange_mult", &SOFTchange_multi, &counter, SOFTchange_max_num);
//
//	readXMLArrayChecked(inputDoc, binary_check, "Box_degraded", &Box_degradedi, &numbox, bm->nbox);
//
//	/** Movement **********************************************************************************************/
//
//	/* Vertebrate movement - these can represent the total prescribed movement
//	 or the contribution due to spawning migration pressure */
//	roc_wgt = readXMLValue(bm->ecotest, 1, inputDoc, no_checking, "Movement/roc_wgt");
//	k_roc_food = readXMLValue(bm->ecotest, 1, inputDoc, no_checking, "Movement/k_roc_food");
//
//	printf("**");
//	fflush(stdout);
//
//	k_migslow = readXMLValue(bm->ecotest, 1, inputDoc, no_checking, "Migration_Information/k_migslow");
//
//	printf("**");
//	fflush(stdout);
//
//	/* Numbers of migrating groups beginning outside model domain */
//	counter = K_num_inv_move;
//	readXMLArrayChecked(inputDoc, no_checking, "Migration_Information/KMIGa_INVERT", &KMIGa_INVERTi, &counter, K_num_inv_move);
//
//	/** Feeding and growth **********************************************************************************************/
//
//	/* Fish body form and aging details */
//	X_RS = readXMLValue(bm->ecotest, 1, inputDoc, no_checking, "Vert_Body/X_RS");
//
//	Kthresh1 = readXMLValue(bm->ecotest, 1, inputDoc, no_checking, "Vert_Body/Kthresh1");
//	Kthresh2 = readXMLValue(bm->ecotest, 1, inputDoc, no_checking, "Vert_Body/Kthresh1");
//	KHTD = readXMLValue(bm->ecotest, 1, inputDoc, no_checking, "Vert_Body/KHTD");
//	KHTI = readXMLValue(bm->ecotest, 1, inputDoc, no_checking, "Vert_Body/KHTI");
//
//	/* Food preferences and availabilty */
//	counter = bm->K_num_tot_sp;
//
//	printf("**");
//	fflush(stdout);
//
//	p_linePIN = readXMLValue(bm->ecotest, 1, inputDoc, proportion_check, "Diet_Information/Catch_Opportunity/p_linePIN");
//	p_netPIN = readXMLValue(bm->ecotest, 1, inputDoc, proportion_check, "Diet_Information/Catch_Opportunity/p_netPIN");
//	p_trawlPIN = readXMLValue(bm->ecotest, 1, inputDoc, proportion_check, "Diet_Information/Catch_Opportunity/p_trawlPIN");
//	p_mtrawlPIN = readXMLValue(bm->ecotest, 1, inputDoc, proportion_check, "Diet_Information/Catch_Opportunity/p_mtrawlPIN");
//
//	p_lineWHT = readXMLValue(bm->ecotest, 1, inputDoc, proportion_check, "Diet_Information/Catch_Opportunity/p_lineWHT");
//	p_lineWHS = readXMLValue(bm->ecotest, 1, inputDoc, proportion_check, "Diet_Information/Catch_Opportunity/p_lineWHS");
//
//	readXMLArrayChecked(inputDoc, proportion_check, "Diet_Information/Catch_Opportunity/pFCPIN", &pFCPINi, &counter, bm->K_num_tot_sp);
//	readXMLArrayChecked(inputDoc, proportion_check, "Diet_Information/Catch_Opportunity/pFCWHT", &pFCWHTi, &counter, bm->K_num_tot_sp);
//	readXMLArrayChecked(inputDoc, proportion_check, "Diet_Information/Catch_Opportunity/pFCWHS", &pFCWHSi, &counter, bm->K_num_tot_sp);
//
//	/* Availability of bacteria being cleaned from ingested detritus is done on
//	 a general medium rather than group based level */
//	p_BBfish = readXMLValue(bm->ecotest, 1, inputDoc, proportion_check, "Diet_Information/Bacteria_availability/p_BBfish");
//	p_BBben = readXMLValue(bm->ecotest, 1, inputDoc, proportion_check, "Diet_Information/Bacteria_availability/p_BBben");
//	p_PBwc = readXMLValue(bm->ecotest, 1, inputDoc, proportion_check, "Diet_Information/Bacteria_availability/p_PBwc");
//	p_PBben = readXMLValue(bm->ecotest, 1, inputDoc, proportion_check, "Diet_Information/Bacteria_availability/p_PBben");
//
//	for (sp = 0; sp < bm->K_num_vert_sp; sp++) {
//		if (FunctGroupArray[sp].speciesParams[flagdem_id])
//			FunctGroupArray[sp].speciesParams[PBscale_id] = p_PBben;
//		else
//			FunctGroupArray[sp].speciesParams[PBscale_id] = p_PBwc;
//		FunctGroupArray[sp].speciesParams[BBscale_id] = p_BBfish;
//	}
//
//	printf("**");
//	fflush(stdout);
//
//	/* Detritus handling parameters (transfer rates to sediment by filter feeders,
//	 and reference levels for omnivores supplementing on detritus) */
//
//	//TODO: Change this to a species param - the BFS group should have this value, all other groups it should be set to 1.
//	k_trans = readXMLValue(bm->ecotest, 1, inputDoc, no_checking, "Diet_Information/Detritus_Handover/k_trans");
//	k_refDL = readXMLValue(bm->ecotest, 1, inputDoc, no_checking, "Diet_Information/Detritus_Handover/k_refDL");
//	k_refDR = readXMLValue(bm->ecotest, 1, inputDoc, no_checking, "Diet_Information/Detritus_Handover/k_refDR");
//	k_refsDL = readXMLValue(bm->ecotest, 1, inputDoc, no_checking, "Diet_Information/Detritus_Handover/k_refsDL");
//
//	bm->flagfishrates = (int) readXMLValue(bm->ecotest, 1, inputDoc, no_checking, "Diet_Information/flagfishrates");
//
//	printf("**");
//	fflush(stdout);
//	printf("\n\n");
//
//	/* In case need temperature dependent efficiencies store original values */
//	for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
//		if (FunctGroupArray[sp].isVertebrate == TRUE) {
//			FunctGroupArray[sp].speciesParams[E1orig_id] = FunctGroupArray[sp].speciesParams[E1_id];
//			FunctGroupArray[sp].speciesParams[E2orig_id] = FunctGroupArray[sp].speciesParams[E2_id];
//			FunctGroupArray[sp].speciesParams[E3orig_id] = FunctGroupArray[sp].speciesParams[E3_id];
//			FunctGroupArray[sp].speciesParams[E4orig_id] = FunctGroupArray[sp].speciesParams[E4_id];
//		}
//	}
//
//	printf("**");
//	fflush(stdout);
//
//	KST_fish = readXMLValue(bm->ecotest, 1, inputDoc, no_checking, "Fish_Respiration/KST_fish");
//	KST_shark = readXMLValue(bm->ecotest, 1, inputDoc, no_checking, "Fish_Respiration/KST_shark");
//	KST_bird = readXMLValue(bm->ecotest, 1, inputDoc, no_checking, "Fish_Respiration/KST_bird");
//	KST_mammal = readXMLValue(bm->ecotest, 1, inputDoc, no_checking, "Fish_Respiration/KST_mammal");
//
//	for (sp = 0; sp < bm->K_num_vert_sp; sp++) {
//		if (FunctGroupArray[sp].speciesParams[isfish_id] > 0)
//			FunctGroupArray[sp].speciesParams[KST_id] = KST_fish;
//		else if (FunctGroupArray[sp].speciesParams[isshark_id] > 0)
//			FunctGroupArray[sp].speciesParams[KST_id] = KST_shark;
//		else if (FunctGroupArray[sp].speciesParams[isbird_id] > 0)
//			FunctGroupArray[sp].speciesParams[KST_id] = KST_bird;
//		else
//			FunctGroupArray[sp].speciesParams[KST_id] = KST_mammal;
//	}
//
//	Ktmp_fish = readXMLValue(bm->ecotest, 1, inputDoc, no_checking, "Fish_Respiration/Ktmp_fish");
//	Ktmp_shark = readXMLValue(bm->ecotest, 1, inputDoc, no_checking, "Fish_Respiration/Ktmp_shark");
//	Ktmp_bird = readXMLValue(bm->ecotest, 1, inputDoc, no_checking, "Fish_Respiration/Ktmp_bird");
//	Ktmp_mammal = readXMLValue(bm->ecotest, 1, inputDoc, no_checking, "Fish_Respiration/Ktmp_mammal");
//
//	for (sp = 0; sp < bm->K_num_vert_sp; sp++) {
//		if (FunctGroupArray[sp].speciesParams[isfish_id] > 0)
//			FunctGroupArray[sp].speciesParams[Ktmp_id] = Ktmp_fish;
//		else if (FunctGroupArray[sp].speciesParams[isshark_id] > 0)
//			FunctGroupArray[sp].speciesParams[Ktmp_id] = Ktmp_shark;
//		else if (FunctGroupArray[sp].speciesParams[isbird_id] > 0)
//			FunctGroupArray[sp].speciesParams[Ktmp_id] = Ktmp_bird;
//		else
//			FunctGroupArray[sp].speciesParams[Ktmp_id] = Ktmp_mammal;
//	}
//
//	/* Starvation mortality for fish (based on condition) */
//	mStarve = readXMLValue(bm->ecotest, 1, inputDoc, proportion_check, "Mortality/mStarve") / numsec;
//	Kthreshm = readXMLValue(bm->ecotest, 1, inputDoc, proportion_check, "Mortality/Kthreshm");
//
//	printf("**");
//	fflush(stdout);
//
//	/** Waste related **********************************************************************************************/
//
//	/* Demersal fish sloppy feeding */
//	FFDDR = readXMLValue(bm->ecotest, 1, inputDoc, no_checking, "Mortality/FFDDR");
//
//	/* Split up of losses to detritus between labile and refractory detritus */
//	FDL_fish = readXMLValue(bm->ecotest, 1, inputDoc, proportion_check, "Detritus_Conversion/FDL_fish");
//	FDL_benth = readXMLValue(bm->ecotest, 1, inputDoc, proportion_check, "Detritus_Conversion/FDL_benth");
//	FDL_top = readXMLValue(bm->ecotest, 1, inputDoc, proportion_check, "Detritus_Conversion/FDL_top");
//	FDL_wc = readXMLValue(bm->ecotest, 1, inputDoc, proportion_check, "Detritus_Conversion/FDL_wc");
//
//	for (sp = 0; sp < bm->K_num_vert_sp; sp++) {
//		if ((FunctGroupArray[sp].speciesParams[isfish_id] > 0) || (FunctGroupArray[sp].speciesParams[isshark_id] > 0))
//			FunctGroupArray[sp].speciesParams[FDL_id] = FDL_fish;
//		else
//			FunctGroupArray[sp].speciesParams[FDL_id] = FDL_top;
//	}
//
//	/* Fraction of bacterial losses sent to detritus */
//	FPB_DR = readXMLValue(bm->ecotest, 1, inputDoc, proportion_check, "Detritus_Conversion/FPB_DR");
//	FBB_DR = readXMLValue(bm->ecotest, 1, inputDoc, proportion_check, "Detritus_Conversion/FBB_DR");
//
//	/* Fraction of bacterial losses sent to DON */
//	FPB_DON = readXMLValue(bm->ecotest, 1, inputDoc, proportion_check, "Detritus_Conversion/FPB_DON");
//	FBB_DON = readXMLValue(bm->ecotest, 1, inputDoc, proportion_check, "Detritus_Conversion/FBB_DON");
//
//	/* Fraction of infaunal NH involved in denitrification */
//	Fben_den = readXMLValue(bm->ecotest, 1, inputDoc, proportion_check, "Detritus_Conversion/Fben_den");
//
//	printf("**");
//	fflush(stdout);
//
//	/* Age class of maturity */
//	for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
//		if (FunctGroupArray[sp].isVertebrate == FALSE)
//			FunctGroupArray[sp].speciesParams[age_mat_id] = 1;
//	}
//
//	/* Distribution of recruits within recruitment period */
//	rec_m = readXMLValue(bm->ecotest, 1, inputDoc, no_checking, "Reproduction/rec_m");
//	rec_sigma = readXMLValue(bm->ecotest, 1, inputDoc, no_checking, "Reproduction/rec_sigma");
//
//	bm->recruitRange = readXMLValue(bm->ecotest, 1, inputDoc, no_checking, "Reproduction/recruitRange");
//	bm->recruitRangeFlat = readXMLValue(bm->ecotest, 1, inputDoc, no_checking, "Reproduction/recruitRangeFlat");
//
//	printf("**");
//	fflush(stdout);
//
//	ref_chl = readXMLValue(bm->ecotest, 1, inputDoc, no_checking, "ref_chl");
//
//	/* Pulse dynamics for recruitment - e.g. recovery pulses */
//
//	recover_trigger = readXMLValue(bm->ecotest, 1, inputDoc, no_checking, "Recruitment/recover_trigger");
//	recover_span = readXMLValue(bm->ecotest, 1, inputDoc, no_checking, "Recruitment/recover_span");
//	recover_subseq = readXMLValue(bm->ecotest, 1, inputDoc, no_checking, "Recruitment/recover_subseq");
//
//	printf("**");
//	fflush(stdout);
//
//	/* Prescribed recovery start time */
//
//	/* Log-normal random recruitment */
//	lognorm_mu = readXMLValue(bm->ecotest, 1, inputDoc, no_checking, "Recruitment/lognorm_mu");
//	lognorm_sigma = readXMLValue(bm->ecotest, 1, inputDoc, no_checking, "Recruitment/lognorm_sigma");
//
//	readXMLArrayChecked(inputDoc, integer_check, regids, &regIDi, &numbox, bm->nbox);
//
//	/** Invading species related ****************************************************************************************/
//
//	bm->invading_sp_model = (int) readXMLValue(bm->ecotest, 1, inputDoc, integer_check, "Invading_Species/invading_sp_model");
//	bm->InvaderIndex = (int) readXMLValue(bm->ecotest, 1, inputDoc, integer_check, "Invading_Species/InvaderIndex");
//	bm->minInvaderAge = (int) readXMLValue(bm->ecotest, 1, inputDoc, integer_check, "Invading_Species/minInvaderAge");
//	bm->maxInvaderAge = (int) readXMLValue(bm->ecotest, 1, inputDoc, integer_check, "Invading_Species/maxInvaderAge");
//	bm->InvaderEntryBox = (int) readXMLValue(bm->ecotest, 1, inputDoc, integer_check, "Invading_Species/InvaderEntryBox");
//	bm->InvaderMinDepth = readXMLValue(bm->ecotest, 1, inputDoc, no_checking, "Invading_Species/InvaderMinDepth");
//	bm->InvaderMaxDepth = readXMLValue(bm->ecotest, 1, inputDoc, no_checking, "Invading_Species/InvaderMaxDepth");
//	bm->InvaderStartDay = readXMLValue(bm->ecotest, 1, inputDoc, no_checking, "Invading_Species/InvaderStartDay");
//	bm->InvaderEndDay = readXMLValue(bm->ecotest, 1, inputDoc, no_checking, "Invading_Species/InvaderEndDay");
//	bm->InvaderScalar = readXMLValue(bm->ecotest, 1, inputDoc, no_checking, "Invading_Species/InvaderScalar");
//	bm->InvaderSpeed = readXMLValue(bm->ecotest, 1, inputDoc, no_checking, "Invading_Species/InvaderSpeed") / numsechr;
//
//	printf("* done \n");

	printf("Checking the loaded biology data\n");

	//	if(fclose(infile) != 0)
	//		quit("Failed to close the biology input file\n");

	xmlFreeDoc(inputDoc);
	/* Shutdown libxml */
	xmlCleanupParser();

	return TRUE;
}

/**
 * \brief Read in the stock parameters from the input file.
 *
 *
 */
int readStockParameters(MSEBoxModel *bm, char *filename) {
	xmlDocPtr inputDoc;
	inputDoc = xmlReadFile(filename, NULL, 0);

	if (readin_popratio) {
		ReadpopratioStockXML(bm, inputDoc);
	}
	ReadpStockXML(bm, inputDoc);
	ReadrecSTOCKXML(bm, inputDoc);
	ReadKDENRXML(bm, inputDoc);

	xmlFreeDoc(inputDoc);

	/* Shutdown libxml */
	xmlCleanupParser();
}

