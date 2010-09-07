/**
 *	\file
 *	\brief Functions to load the assessment parameters from the manage.xml input document.
 *	Created: 26-10-2009 Bec Gorton CSIRO 2009
 *
 *	Changes:
 *
 *	08-04-2010 Bec Gorton
 *	Removed the CON input array as we can just use the isConsumer flag in the functional group input file.
 *
 *	14-05-2010 Bec Gorton
 *	Added code to read in the assessDataStream_id species params.
 *
 *	2-06-2010 Bec Gorton
 *	Merged trunk changes 1698 into bec_dev. Added code to read in the tClassicalAssessStart parameter.
 */

/*  Open library routines */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <ctype.h>
#include <sjwlib.h>
#include <netcdf.h>
#include <atsample.h>
#include "convertXML.h"
#include <libxml/xmlmemory.h>
#include <libxml/parser.h>
#include <libxml/xpath.h>

/* These functions are defined in the harvest input files */
void readFisheryParamXML(MSEBoxModel *bm, xmlNodePtr parent, int paramID);
void readFisheryParamXMLFloat(MSEBoxModel *bm, xmlNodePtr parent, char *paramName, int checkType, FPTYPE **targetArray, int size);
void readFisheryParamXMLInt(MSEBoxModel *bm, xmlNodePtr parent, char *paramName, int checkType, int **targetArray, int size);

void readFishedGroupParamXML(MSEBoxModel *bm, xmlNodePtr parent, char *paramName, int check_type, double **targetArray);

void readImpactedGroupFisheryParamXML(MSEBoxModel *bm, xmlNodePtr parent, int paramID);
void readFishedGroupFisheryParamXML(MSEBoxModel *bm, xmlNodePtr parent, int paramID);
void readVertebrateGroupFisheryParamXML(MSEBoxModel *bm, xmlNodePtr parent, int paramID);

/**
 * Read in the input detritus values.
 *
 *
 */
void readZoneXML(MSEBoxModel *bm, xmlNodePtr parent, char *paramName, int paramIndex) {
	FPTYPE *values = 0;
	int b;

	readAtlantisXMLArrayChecked(ATLANTIS_ATTRIBUTE, parent, no_checking, paramName,
			&values, bm->nfzones);

	for (b = 0; b < bm->nfzones; b++) {
		detrit_import[paramIndex][b] = values[b];
	}
	free(values);

}

void readAssessFlagXML(MSEBoxModel *bm, xmlNodePtr rootnode) {
	int sp, numMacro;
	int b, nsb;
	xmlNodePtr groupingNode;
	FPTYPE *zsi = alloc1d(bm->nbox);

	groupingNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Assess_Run_Params");
	if (groupingNode == NULL)
		quit("readAssessFlagXML: Assess_Run_Params attribute group not found.\n");

	bm->tassessstart = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "tassessstart");

	if (bm->tassessstart > bm->tstop)
		bm->do_assessing = 0;
	else
		bm->do_assessing = 1;

	/* Basic assessment increment */
	bm->tassessinc = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "tassessinc");
	/* Year of the stomach record increment */
	bm->teatassessinc = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "teatassessinc");
	/* Time that classical assessment model starts */
	bm->tClassicalAssessStart = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "tClassicalAssessStart");

	if(bm->tClassicalAssessStart < (bm->tassessstart + 3650.0))
		warn("Time between start of surveys (day %e) and start of assessments (day %e) is less than 10 years (3650.0 days), this may cause problems\n", bm->tassessstart, bm->tClassicalAssessStart);

	/* Whether generating or loading sampling frequency */
	bm->flaggen = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, binary_check, "flaggen");
	/* Whether using patchy sampling */
	bm->flagpatchy = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, binary_check, "flagpatchy");
	/* Whether using patchy sampling */
	bm->flagcont = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, binary_check, "flagcont");
	/* Minimum patchy sampling record increment */
	bm->minfreq = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "minfreq");

	if (bm->minfreq < bm->tassessinc)
		bm->minfreq = bm->tassessinc;
	if (bm->minfreq > bm->tassessinc)
		bm->minfreq = bm->tassessinc;

	/* Maximum patchy sampling record increment */
	bm->maxfreq = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "maxfreq");
	/* Whether doing ecosystem assessments or not */
	bm->flagecosysassess = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, binary_check, "flagecosysassess");
	/* Whether have observer data or not */
	bm->flagobsdata = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, binary_check, "flagobsdata");
	/* Whether have observer data or not */
	bm->flagareacorrect = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, binary_check, "flagareacorrect");
	/* Number of fishing zones */
	bm->nfzones = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "nfzones");
	/* Number of sampling boxes */
	bm->nsbox_i = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "nsbox_i");
	bm->nsbox_o = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "nsbox_o");

	/* Now the number of sites has been read in we can allocate arrays */
	printf("Create global assessment box arrays\n");
	nsb = max(bm->nsbox_i, bm->nsbox_o);
	bm->nsboxes = (int *) i_alloc1d(nsb); //number of sampling locations

	bm->nsboxes_other = (int *) i_alloc1d(bm->nsbox_o); //number of sampling locations
	bm->nsboxes_intense = (int *) i_alloc1d(bm->nsbox_i); //number of sampling locations

	/* Critical depth split for inshore-offshore division */
	bm->cdz = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "crit_depth");

	bm->nsbox = bm->nsbox_i;
	bm->last_snap = 0;

	/* Number of groups in the model */
	bm->K_num_tot_assess = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "K_num_tot_assess");
	bm->K_num_live = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "K_num_live");
	bm->K_num_eweinvert = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "K_num_eweinvert");
	bm->K_num_charis = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "K_num_charis");

	if (bm->K_num_eweinvert != (bm->K_num_invert - 3))
		quit(
				"The code assumes K_num_eweinvert = K_num_invert - 3 (ignores bacteria and meiobenthos groups). Please reset the parameters to match this assumption\n");

	/* Number of vertebrates with explicit length-weight relationships */
	bm->K_num_sampleage = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "K_num_sampleage");

	if (bm->K_num_sampleage != bm->K_num_cohorts)
		quit(
				"Currently code assumes K_num_cohorts = K_num_sampleage. This will be changed in future cases, but for now set K_num_sampleage to K_num_cohorts value\n");

	/* Number of invertebrate groups who's production and consumption is sampled */
	//bm->K_num_prod = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "K_num_prod");
	//bm->K_num_eat = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "K_num_eat");

	/* Number of fished groups in the model */
	bm->K_num_invfished = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "K_num_invfished");

	/* Maximum recorded age of any vertebrate in the model */
	bm->maxage = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "maxage");

	/* Number of vertebrate size bins */
	K_num_stomaches = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "K_num_stomaches");
	bm->K_num_size = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "K_num_size");
	bm->K_num_pelbin = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "K_num_pelbin");
	bm->K_num_sedbin = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "K_num_sedbin");
	bm->K_num_abcbin = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "K_num_abcbin");
	bm->K_num_trophbin = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "K_num_trophbin");

	/* Check the number of macro fauna */
	numMacro = 0;
	for(sp = 0; sp < bm->K_num_tot_sp; sp++){
		if(FunctGroupArray[sp].isMacroFauna == TRUE)
			numMacro++;
	}
	if (bm->K_num_abcbin < numMacro) {
		warn("Number of abc bins < number of groups to be binned - reseting K_num_abcbin = numMacro = %d\n", numMacro);
		bm->K_num_abcbin = numMacro;
	}

	bm->maxTL = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "maxTL");

	/* Read flag indicating whether sampled diets and age info are output */
	bm->samplediet = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, binary_check, "samplediet");
	bm->ageout = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, binary_check, "ageout");

	readAtlantisXMLArrayChecked(ATLANTIS_ATTRIBUTE, groupingNode, integer_check, "zones", &zsi, bm->nbox);
	for (b = 0; b < bm->nbox; b++) {
		if (!zsi[b])
			quit(
					"readAssess: The sampling (monitoring) Zones must be numbered beginning with 1 not 0, please re-number the zones array in the assess (sampling) prm file\n");
		bm->boxes[b].zone = (int) (zsi[b]);
	}
	free1d(zsi);

	readAtlantisXMLArrayChecked(ATLANTIS_ATTRIBUTE, groupingNode, integer_check, "sites_intense", (FPTYPE **) &bm->nsboxes_intense, bm->nsbox_i);
	readAtlantisXMLArrayChecked(ATLANTIS_ATTRIBUTE, groupingNode, integer_check, "sites_other", (FPTYPE **) &bm->nsboxes_other, bm->nsbox_o);
	readAtlantisXMLArrayChecked(ATLANTIS_ATTRIBUTE, groupingNode, integer_check, "InOffshore", (FPTYPE **) &InOffshorei, bm->nfzones);

	phys_samplingsize = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "phys_samplingsize");

}

void readErrorStructureXML(MSEBoxModel *bm, xmlNodePtr rootnode) {

	xmlNodePtr groupingNode;
	groupingNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Error_Structure");
	if (groupingNode == NULL)
		quit("readErrorStructureXML: Error_Structure attribute group not found.\n");

	/* Sampling model error distribution parameters */
	flagphys = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "flagphys");
	flaginvpbiom = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "flaginvpbiom");
	flagepibiom = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "flagepibiom");
	flaginfbiom = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "flaginfbiom");
	flagdetbiom = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "flagdetbiom");
	flagfishbiom = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "flagfishbiom");
	flagverts = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "flagverts");
	flagprod = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "flagprod");
	flageat = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "flageat");
	flagcatch = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "flagcatch");
	flageffort = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "flageffort");
	flagdiscrd = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "flagdiscrd");
	flagcount = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "flagcount");
	flagcurve = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "flagcurve");
	flagprms = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "flagprms");
	flagage = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "flagage");
}

void readBiasedSampleXML(MSEBoxModel *bm, xmlNodePtr rootnode) {

	xmlNodePtr groupingNode;
	groupingNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Biased_Sample");
	if (groupingNode == NULL)
		quit("readBiasedSampleXML: Biased_Sample attribute group not found.\n");

	k_avgsalt = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_avgsalt");
	k_avgphys = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_avgphys");
	k_avgnuts = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_avgnuts");
	k_avgprocs = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_avgprocs");
	k_avgphytl = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_avgphytl");
	k_avgphyts = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_avgphyts");
	k_avgzoops = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_avgzoops");
	k_avgzoopl = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_avgzoopl");
	k_avgcep = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_avgcep");
	k_avgpbact = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_avgpbact");
	k_avgsbact = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_avgsbact");
	k_avginfs = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_avginfs");
	k_avginfl = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_avginfl");
	k_avgepif1 = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_avgepif1");
	k_avgepif2 = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_avgepif2");
	k_avgppben = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_avgppben");
	k_avgrdet = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_avgrdet");
	k_avgldet = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_avgldet");
	k_avgfish = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_avgfish");
	k_avgpelpp = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_avgpelpp");
	k_avgzoopp = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_avgzoopp");
	k_avgcepp = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_avgcepp");
	k_avgpbactp = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_avgpbactp");
	k_avgsbactp = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_avgsbactp");
	k_avginfsp = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_avginfsp");
	k_avginflp = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_avginflp");
	k_avgepi1p = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_avgepi1p");
	k_avgepi2p = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_avgepi2p");
	k_avgbenpp = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_avgbenpp");
	k_avgzoopeat = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_avgzoopeat");
	k_avgcepeat = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_avgcepeat");
	k_avgpbacteat = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_avgpbacteat");
	k_avgsbacteat = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_avgsbacteat");
	k_avginfseat = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_avginfseat");
	k_avginfleat = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_avginfleat");
	k_avgepi1eat = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_avgepi1eat");
	k_avgepi2eat = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_avgepi2eat");
	k_avgweight = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_avgweight");
	k_avgprodn = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_avgprodn");
	k_avgeat = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_avgeat");
	k_avgdiscrd = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_avgdiscrd");
	k_avgcatch = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_avgcatch");
	k_avgeffort = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_avgeffort");
	k_avgtdiscrd = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_avgtdiscrd");
	k_avgcount = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_avgcount");
	k_avgcobs = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_avgcobs");
	k_avgcurve = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_avgcurve");
	k_avgprms = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_avgprms");
	k_avgage = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_avgage");
}
void readErrorVarianceXML(MSEBoxModel *bm, xmlNodePtr rootnode) {

	xmlNodePtr groupingNode;
	groupingNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Error_Variance");
	if (groupingNode == NULL)
		quit("readErrorVarianceXML: Error_Variance attribute group not found.\n");

	k_varsalt = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_varsalt");
	k_varphys = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_varphys");
	k_varnuts = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_varnuts");
	k_varprocs = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_varprocs");
	k_varphytl = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_varphytl");
	k_varphyts = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_varphyts");
	k_varzoops = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_varzoops");
	k_varzoopl = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_varzoopl");
	k_varcep = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_varcep");
	k_varpbact = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_varpbact");
	k_varsbact = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_varsbact");
	k_varinfs = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_varinfs");
	k_varinfl = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_varinfl");
	k_varepif1 = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_varepif1");
	k_varepif2 = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_varepif2");
	k_varppben = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_varppben");
	k_varrdet = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_varrdet");
	k_varldet = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_varldet");
	k_varfish = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_varfish");
	k_varpelpp = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_varpelpp");
	k_varzoopp = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_varzoopp");
	k_varcepp = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_varcepp");
	k_varpbactp = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_varpbactp");
	k_varsbactp = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_varsbactp");
	k_varinfsp = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_varinfsp");
	k_varinflp = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_varinflp");
	k_varepi1p = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_varepi1p");
	k_varepi2p = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_varepi2p");
	k_varbenpp = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_varbenpp");
	k_varzoopeat = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_varzoopeat");
	k_varcepeat = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_varcepeat");
	k_varpbacteat = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_varpbacteat");
	k_varsbacteat = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_varsbacteat");
	k_varinfseat = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_varinfseat");
	k_varinfleat = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_varinfleat");
	k_varepi1eat = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_varepi1eat");
	k_varepi2eat = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_varepi2eat");
	k_varweight = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_varweight");
	k_varprodn = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_varprodn");
	k_vareat = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_vareat");
	k_vardiscrd = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_vardiscrd");
	k_varcatch = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_varcatch");
	k_vareffort = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_vareffort");
	k_vartdiscrd = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_vartdiscrd");
	k_varcount = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_varcount");
	k_varcobs = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_varcobs");
	k_varcurve = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_varcurve");
	k_varprms = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_varprms");
	k_varage = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "k_varage");
}

void readVertParamsXML(MSEBoxModel *bm, xmlNodePtr rootnode) {

	int needobs, b;
	xmlNodePtr groupingNode;
	groupingNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Size_Parameters");
	if (groupingNode == NULL)
		quit("readVertParamsXML: Size_Parameters attribute group not found.\n");

	readSpeciesParamValues(bm, groupingNode, samplesize_id);

	needobs = 0;
	for (b = 0; b < bm->K_num_tot_sp; b++) {
		if(FunctGroupArray[b].isVertebrate == TRUE){
			if (FunctGroupArray[b].speciesParams[samplesize_id] > 0)
				needobs = 1;
		}
	}
	if (needobs && (!bm->flagobsdata))
		warn("Have flagobsdata = 0, but also have non zero vertebrate sample sizes, this means you will have fisheries independent data but no catchnum data\n");

	readSpeciesParamValues(bm, groupingNode, allometic_li_a_id);
	readSpeciesParamValues(bm, groupingNode, allometic_li_b_id);
	readSpeciesParamValues(bm, groupingNode, allometic_bin_size_id);
	readSpeciesParamValues(bm, groupingNode, allometic_bin_start_id);

	readSpeciesParamValues(bm, groupingNode, max_length_id);
}


void readAssessFishingSelectivityXML(MSEBoxModel *bm, xmlNodePtr rootnode) {

	xmlNodePtr groupingNode;
	groupingNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Fishing_Selectivity");
	if (groupingNode == NULL)
		quit("Fishing_Selectivity: Fishing_Selectivity attribute group not found.\n");

	readFisheryParamXML(bm, groupingNode, q_lsm_id);
	readFisheryParamXML(bm, groupingNode, q_sigma_id);
	readFisheryParamXML(bm, groupingNode, assess_selcurve_id);

	readVertebrateGroupFisheryParamXML(bm, groupingNode, avail_id);
}



//void readDietInformationXML(MSEBoxModel *bm, xmlNodePtr rootnode) {
//
//	xmlNodePtr groupingNode;
//	groupingNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Diet_Information");
//	if (groupingNode == NULL)
//		quit("readdietInformationXML: Diet_Information attribute group not found.\n");
//
//
//	readAtlantisXMLArrayChecked(ATLANTIS_ATTRIBUTE, groupingNode, binary_check, "CONid", (FPTYPE **) &CON, bm->K_num_tot_assess);
//
//
//	//createNodeValueNextLine(fp, groupingNode, "CONid", "Vector identifying each group as a consumer (1) or non-consumer (0)", "", BOOLEAN);
//}


void readDetritusXML(MSEBoxModel *bm,  xmlNodePtr rootnode) {

	xmlNodePtr groupingNode;
	groupingNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Detritus_Input");
	if (groupingNode == NULL)
		quit("readDetritusXML: Detritus_Input attribute group not found.\n");

	readZoneXML(bm, groupingNode, "input_DLwc", 0);
	readZoneXML(bm, groupingNode, "input_DRwc", 1);
	readZoneXML(bm, groupingNode, "input_DLsed", 2);
	readZoneXML(bm, groupingNode, "input_DRsed", 3);

	readAtlantisXMLArrayChecked(ATLANTIS_ATTRIBUTE, groupingNode, no_checking, "Discard_Fate", (FPTYPE **) &DiscardFate, bm->K_num_detritus * 2);

	readSpeciesParamValues(bm, groupingNode, r_max_id);
	readSpeciesParamValues(bm, groupingNode, avg_inv_size_id);
}



void readAssessmentParamsXML(MSEBoxModel *bm, xmlNodePtr rootnode) {

	int sp, dataid;
	xmlNodePtr groupingNode;
	groupingNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Assessment_Parameters");
	if (groupingNode == NULL)
		quit("readAssessmentParamsXML: Assessment_Parameters attribute group not found.\n");

		/* Assessment parameters */
	bm->Assess_Tol = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "Assess_Tol");
	bm->Assess_Btol = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "Assess_Btol");
	bm->Assess_Max_Int = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "Assess_Max_Int");

	/* Length of assessment model run out */
	bm->assessnyr = readXMLValue(ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "AssessNyr");


	readSpeciesParamValues(bm, groupingNode, assess_flag_id);

	/* Now check these values and change if required */
	for(sp=0; sp<bm->K_num_tot_sp; sp++){
		if(FunctGroupArray[sp].isFished == TRUE){

			switch(FunctGroupArray[sp].groupType)
			{
				case AGE_STRUCTURED_BIOMASS:	/* intentional fall though */
				case BIOMASS:
					/* So far only doing estimates for vertebrate species */
					if(FunctGroupArray[sp].speciesParams[assess_flag_id] == TRUE)
						warn("%s originally set to being assessed in assess (sampling) prm, but no biomass pool groups may be assessed as yet\n", FunctGroupArray[sp].groupCode);

					FunctGroupArray[sp].speciesParams[assess_flag_id] = 0.0;
					break;

				case AGE_STRUCTURED:
					/* Do nothing */
					break;

			}
		}
	}


	readSpeciesParamValues(bm, groupingNode, assess_bootstrap_id);
	readSpeciesParamValues(bm, groupingNode, assess_nat_mort_id);
	readSpeciesParamValues(bm, groupingNode, flag_prod_model_id);
	readSpeciesParamValues(bm, groupingNode, top_pcnt_id);
	readSpeciesParamValues(bm, groupingNode, bot_pcnt_id);
	readSpeciesParamValues(bm, groupingNode, assessDataStream_id);

	/* Check data stream fidelity */
	for(sp=0; sp<bm->K_num_tot_sp; sp++){
		if((FunctGroupArray[sp].speciesParams[isbird_id] < 1) && (FunctGroupArray[sp].speciesParams[ismammal_id] < 1)){
			dataid = (int)(FunctGroupArray[sp].speciesParams[assessDataStream_id]);
			if(dataid == survey_id)
				warn("Data stream for assessment of %s set to survey - how get survey CPUE estimate? Better to reset and use commercial for now\n", FunctGroupArray[sp].groupCode);
		}
	}
}



/**
 *	This routine reads all parameters of the management models
 *
 *  Input:  char *filename: The name of the management xml input file.
 *
 */
int readModelAssessmentParameters(MSEBoxModel *bm, char *filename) {
	xmlDocPtr inputDoc;
	inputDoc = xmlReadFile(filename, NULL, 0);

	printf("Assessment parameter file loading\n");
	printf("0                                 100\n");
	printf("***");

	readAssessFlagXML(bm, inputDoc->children);

	/* form of lwprm assumes
	 lwprm[0][vert] = li_a = coefficient in allometric relationship between weight and length
	 lwprm[1][vert] = li_b = exponent in allometric relationship between weight and length
	 lwprm[2][vert] = size of length bin
	 lwprm[3][vert] = size length bin start with (so if 0 then first bin size <= length bin
	 but if x then first bin size <= length bin + x
	 */
	printf("Create global assessment parameter arrays\n");
	//lwprm = (FPTYPE **) alloc2d(bm->K_num_vert_sp, 4);
	//limaxi = (FPTYPE *) alloc1d(bm->K_num_impacted_sp);
	/* form of qprm assumes
	 qprm[0][fish] = q_lsm = length half the population is selected
	 qprm[1][fish] = q_sigma = spread of selectivity curve
	 qprm[2][fish] = selcurve = flag for selectivity curve
	 */
	qprm = (FPTYPE **) alloc2d(bm->K_num_fisheries, 3);

	/* form of qprm assumes
	 qprm[chrt][fish] = availability of chrt of fish to fishing gear
	 (to save memory, adults treated as same chrt as have same availability)
	 */
	aprm = (FPTYPE **) alloc2d(bm->K_num_fisheries, bm->K_num_tot_sp);


	/* identifier as producer or consumer
	 CON = 0 if a non-consumer, 1 for consumer */
	//printf("Create assessment consumer parameter vectors\n");
	//CON = (int *) i_alloc1d(bm->K_num_tot_assess);

	/* detritus inputs and flows */
	printf("Create assessment detritus flow vectors\n");

	detrit_import = (FPTYPE **) alloc2d(bm->nfzones, bm->K_num_detritus * 2);
	DiscardFate = (FPTYPE *) alloc1d(bm->K_num_detritus * 2);

	/* PBR parameters */
	printf("Create assessment PBR parameter vector\n");
	Rmax = (FPTYPE *) alloc1d(bm->K_num_tot_sp);

	/* Create vector of average invertebrate sizes */
	printf("Create assessment average invertebrate size parameter vector\n");
	avginvsze = (FPTYPE *) alloc1d(bm->K_num_invert);

	/* Classification of zone as inshore or offshore */
	printf("Create assessment inshore-offshore classification vector\n");
	InOffshorei = (int *) i_alloc1d(bm->nfzones);

	/* Read the rest of the model run parameters */
	printf("Read the rest of the parameter values\n");

	readErrorStructureXML(bm, inputDoc->children);
	readBiasedSampleXML(bm, inputDoc->children);
	readErrorVarianceXML(bm, inputDoc->children);
	readVertParamsXML(bm, inputDoc->children);
	readAssessFishingSelectivityXML(bm, inputDoc->children);
	//readDietInformationXML(bm, inputDoc->children);
	readDetritusXML(bm, inputDoc->children);
	readAssessmentParamsXML(bm, inputDoc->children);

	xmlFreeDoc(inputDoc);
	/* Shutdown libxml */
	xmlCleanupParser();
	//quit("");
	return TRUE;
}
