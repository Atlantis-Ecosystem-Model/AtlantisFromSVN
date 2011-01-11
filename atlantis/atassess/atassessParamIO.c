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
 *
 *	5/11/2010 Bec Gorton
 *	Moved over to using input XML documents rather than the old text files.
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
void readFisheryParamXML(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, int paramID);
void readFisheryParamXMLFloat(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *paramName, int checkType, FPTYPE **targetArray, int size);
void readFisheryParamXMLInt(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *paramName, int checkType, int **targetArray, int size);
void readFishedGroupParamXML(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *paramName, int check_type, double **targetArray);
void readImpactedGroupFisheryParamXML(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, int paramID);
void readFishedGroupFisheryParamXML(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, int paramID);
void readVertebrateGroupFisheryParamXML(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, int paramID);

/**
 * Read in the input detritus values.
 *
 *
 */
void readZoneXML(MSEBoxModel *bm, char *fileName, xmlNodePtr parent, char *paramName, int paramIndex) {
	FPTYPE *values = 0;
	int b;

	if(readAtlantisXMLArrayChecked(ATLANTIS_ATTRIBUTE, fileName, parent, no_checking, paramName, &values, bm->nfzones) == FALSE){
		quit("ERROR: Cannot read parameter %s in input file %s\n", paramName, fileName);
	}

	for (b = 0; b < bm->nfzones; b++) {
		detrit_import[paramIndex][b] = values[b];
	}
	free(values);

}

void readAssessFlagXML(MSEBoxModel *bm, char *fileName, xmlNodePtr rootnode) {
	int numMacro;
	int b, nsb;
	xmlNodePtr groupingNode;
	FPTYPE *zsi;

	printf("Assessment - Reading in Assess_Run_Params\n");
	groupingNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Assess_Run_Params");
	if (groupingNode == NULL)
		quit("readAssessFlagXML: Assess_Run_Params attribute group not found in input file %s.\n", fileName);

	readXMLValueDouble(fileName,ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "tassessstart", &bm->tassessstart );

	if (bm->tassessstart > bm->tstop)
		bm->do_assessing = 0;
	else
		bm->do_assessing = 1;

	/* Basic assessment increment */
	readXMLValueDouble(fileName,ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "tassessinc", &bm->tassessinc);
	/* Year of the stomach record increment */
	readXMLValueDouble(fileName,ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "teatassessinc", &bm->teatassessinc);
	/* Time that classical assessment model starts */
	readXMLValueDouble(fileName,ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "tClassicalAssessStart", &bm->tClassicalAssessStart);

	if (bm->tClassicalAssessStart < (bm->tassessstart + 3650.0))
		warn("Time between start of surveys (day %e) and start of assessments (day %e) is less than 10 years (3650.0 days), this may cause problems\n",
				bm->tassessstart, bm->tClassicalAssessStart);

	/* Whether generating or loading sampling frequency */
	readXMLValueInteger(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, binary_check, "flaggen", &bm->flaggen);
	/* Whether using patchy sampling */
	bm->flagpatchy = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, binary_check, "flagpatchy");
	/* Whether using patchy sampling */
	bm->flagcont = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, binary_check, "flagcont");
	/* Minimum patchy sampling record increment */
	bm->minfreq = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, integer_check, "minfreq");

	if (bm->minfreq < bm->tassessinc)
		bm->minfreq = bm->tassessinc;
	if (bm->minfreq > bm->tassessinc)
		bm->minfreq = bm->tassessinc;

	/* Maximum patchy sampling record increment */
	bm->maxfreq = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, integer_check, "maxfreq");
	/* Whether doing ecosystem assessments or not */
	bm->flagecosysassess = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, binary_check, "flagecosysassess");
	/* Whether have observer data or not */
	bm->flagobsdata = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, binary_check, "flagobsdata");
	/* Whether have observer data or not */
	bm->flagareacorrect = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, binary_check, "flagareacorrect");
	/* Number of fishing zones */
	bm->nfzones = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, integer_check, "nfzones");
	/* Number of sampling boxes */
	bm->nsbox_i = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, integer_check, "nsbox_i");
	bm->nsbox_o = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, integer_check, "nsbox_o");

	/* Now the number of sites has been read in we can allocate arrays */
	printf("Create global assessment box arrays\n");
	nsb = max(bm->nsbox_i, bm->nsbox_o);
	bm->nsboxes = (int *) i_alloc1d(nsb); //number of sampling locations

	//bm->nsboxes_other = (int *) i_alloc1d(bm->nsbox_o); //number of sampling locations
	//bm->nsboxes_intense = (int *) i_alloc1d(bm->nsbox_i); //number of sampling locations

	/* Critical depth split for inshore-offshore division */
	bm->cdz = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "crit_depth");

	bm->nsbox = bm->nsbox_i;
	bm->last_snap = 0;

	/* Number of groups in the model */
	bm->K_num_tot_assess = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, integer_check, "K_num_tot_assess");
	bm->K_num_live = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, integer_check, "K_num_live");
	bm->K_num_eweinvert = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, integer_check, "K_num_eweinvert");
	//bm->K_num_charis = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, integer_check, "K_num_charis");

	if (bm->K_num_eweinvert != (bm->K_num_invert - 3))
		quit(
				"The code assumes K_num_eweinvert = K_num_invert - 3 (ignores bacteria and meiobenthos groups). Please reset the parameters to match this assumption\n");

	/* Number of vertebrates with explicit length-weight relationships */
	bm->K_num_sampleage = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, integer_check, "K_num_sampleage");

	if (bm->K_num_sampleage != bm->K_num_max_cohort)
		quit(
				"Currently code assumes K_num_cohorts = K_num_sampleage. This will be changed in future cases, but for now set K_num_sampleage to K_num_cohorts value\n");

	/* Number of invertebrate groups who's production and consumption is sampled */
	//bm->K_num_prod = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, integer_check, "K_num_prod");
	//bm->K_num_eat = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, integer_check, "K_num_eat");

	/* Number of fished groups in the model */
	//bm->K_num_invfished = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, integer_check, "K_num_invfished");

	/* Maximum recorded age of any vertebrate in the model */
	bm->maxage = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, integer_check, "maxage");

	/* Number of vertebrate size bins */
	K_num_stomaches = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, integer_check, "K_num_stomaches");
	bm->K_num_size = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, integer_check, "K_num_size");
	bm->K_num_pelbin = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, integer_check, "K_num_pelbin");
	bm->K_num_sedbin = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, integer_check, "K_num_sedbin");
	bm->K_num_abcbin = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, integer_check, "K_num_abcbin");
	bm->K_num_trophbin = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, integer_check, "K_num_trophbin");

	/* Check the number of macro fauna */
	numMacro = bm->K_num_tot_sp - bm->K_num_detritus;
	if (bm->K_num_abcbin < numMacro) {
		warn("Number of abc bins < number of groups to be binned - reseting K_num_abcbin = numMacro = %d\n", numMacro);
		bm->K_num_abcbin = numMacro;
	}

	bm->maxTL = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, integer_check, "maxTL");

	/* Read flag indicating whether sampled diets and age info are output */
	bm->samplediet = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, binary_check, "samplediet");
	bm->ageout = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, binary_check, "ageout");

	if(readAtlantisXMLArrayChecked(ATLANTIS_ATTRIBUTE, fileName, groupingNode, integer_check, "zones", &zsi, bm->nbox) == FALSE){
		quit("Error: Unable to read parameter 'Assess_Run_Params/zones' from input file %s\n", fileName);
	}
	for (b = 0; b < bm->nbox; b++) {
		if (!zsi[b])
			quit(
					"readAssess: The sampling (monitoring) Zones must be numbered beginning with 1 not 0, please re-number the zones array in the assess (sampling) prm file\n");
		bm->boxes[b].zone = (int) (zsi[b]);
	}
	free1d(zsi);

	if(readAtlantisXMLIntArrayChecked(ATLANTIS_ATTRIBUTE, fileName, groupingNode, integer_check, "sites_intense", &bm->nsboxes_intense, bm->nsbox_i) == FALSE){
		quit("Error: Unable to read parameter 'Assess_Run_Params/sites_intense' from input file %s\n", fileName);
	}
	if(readAtlantisXMLIntArrayChecked(ATLANTIS_ATTRIBUTE, fileName, groupingNode, integer_check, "sites_other", &bm->nsboxes_other, bm->nsbox_o) == FALSE){
		quit("Error: Unable to read parameter 'Assess_Run_Params/sites_other' from input file %s\n", fileName);
	}

	for (b = 0; b < bm->nsbox_i; b++) {
		bm->nsboxes[b] = bm->nsboxes_intense[b];
	}
	if(readAtlantisXMLIntArrayChecked(ATLANTIS_ATTRIBUTE, fileName, groupingNode, integer_check, "InOffshore", &InOffshorei, bm->nfzones) == FALSE){
		quit("Error: Unable to read parameter 'Assess_Run_Params/InOffshore' from input file %s\n", fileName);
	}

	phys_samplingsize = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, integer_check, "phys_samplingsize");

}

/**
 * \brief Read in the error input values.
 */
void readErrorStructureXML(MSEBoxModel *bm, char *fileName, xmlNodePtr rootnode) {

	xmlNodePtr groupingNode;

	printf("Assessment - Reading in Error_Structure\n");

	groupingNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Error_Structure");
	if (groupingNode == NULL)
		quit("readErrorStructureXML: Error_Structure attribute group not found in input file %s.\n", fileName);

	/* Sampling model error distribution parameters */
	flagphys = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, integer_check, "flagphys");
	flaginvpbiom = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, integer_check, "flaginvpbiom");
	flagepibiom = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, integer_check, "flagepibiom");
	flaginfbiom = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, integer_check, "flaginfbiom");
	flagdetbiom = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, integer_check, "flagdetbiom");
	flagfishbiom = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, integer_check, "flagfishbiom");
	flagverts = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, integer_check, "flagverts");
	flagprod = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, integer_check, "flagprod");
	flageat = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, integer_check, "flageat");
	flagcatch = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, integer_check, "flagcatch");
	flageffort = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, integer_check, "flageffort");
	flagdiscrd = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, integer_check, "flagdiscrd");
	flagcount = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, integer_check, "flagcount");
	flagcurve = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, integer_check, "flagcurve");
	flagprms = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, integer_check, "flagprms");
	flagage = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, integer_check, "flagage");
}
/**
 * \brief Read in the bias input values.
 */
void readBiasedSampleXML(MSEBoxModel *bm, char *fileName, xmlNodePtr rootnode) {

	xmlNodePtr groupingNode;

	printf("Assessment - Reading in Biased_Sample\n");

	groupingNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Biased_Sample");
	if (groupingNode == NULL)
		quit("readBiasedSampleXML: Biased_Sample attribute group not found in input file %s.\n", fileName);

	k_avgsalt = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_avgsalt");
	k_avgphys = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_avgphys");
	k_avgnuts = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_avgnuts");
	k_avgprocs = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_avgprocs");
	k_avgphytl = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_avgphytl");
	k_avgphyts = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_avgphyts");
	k_avgzoops = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_avgzoops");
	k_avgzoopl = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_avgzoopl");
	k_avgcep = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_avgcep");
	k_avgpbact = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_avgpbact");
	k_avgsbact = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_avgsbact");
	k_avginfs = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_avginfs");
	k_avginfl = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_avginfl");
	k_avgepif1 = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_avgepif1");
	k_avgepif2 = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_avgepif2");
	k_avgppben = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_avgppben");
	k_avgrdet = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_avgrdet");
	k_avgldet = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_avgldet");
	k_avgfish = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_avgfish");
	k_avgpelpp = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_avgpelpp");
	k_avgzoopp = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_avgzoopp");
	k_avgcepp = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_avgcepp");
	k_avgpbactp = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_avgpbactp");
	k_avgsbactp = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_avgsbactp");
	k_avginfsp = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_avginfsp");
	k_avginflp = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_avginflp");
	k_avgepi1p = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_avgepi1p");
	k_avgepi2p = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_avgepi2p");
	k_avgbenpp = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_avgbenpp");
	k_avgzoopeat = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_avgzoopeat");
	k_avgcepeat = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_avgcepeat");
	k_avgpbacteat = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_avgpbacteat");
	k_avgsbacteat = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_avgsbacteat");
	k_avginfseat = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_avginfseat");
	k_avginfleat = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_avginfleat");
	k_avgepi1eat = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_avgepi1eat");
	k_avgepi2eat = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_avgepi2eat");
	k_avgweight = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_avgweight");
	k_avgprodn = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_avgprodn");
	k_avgeat = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_avgeat");
	k_avgdiscrd = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_avgdiscrd");
	k_avgcatch = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_avgcatch");
	k_avgeffort = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_avgeffort");
	k_avgtdiscrd = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_avgtdiscrd");
	k_avgcount = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_avgcount");
	k_avgcobs = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_avgcobs");
	k_avgcurve = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_avgcurve");
	k_avgprms = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_avgprms");
	k_avgage = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_avgage");
}

/**
 * \brief Read in the error variance variables from the input file.
 */
void readErrorVarianceXML(MSEBoxModel *bm, char *fileName, xmlNodePtr rootnode) {

	xmlNodePtr groupingNode;

	printf("Assessment - Reading in Error_Variance\n");

	groupingNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Error_Variance");
	if (groupingNode == NULL)
		quit("readErrorVarianceXML: Error_Variance attribute group not found in input file %s.\n", fileName);

	k_varsalt = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_varsalt");
	k_varphys = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_varphys");
	k_varnuts = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_varnuts");
	k_varprocs = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_varprocs");
	k_varphytl = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_varphytl");
	k_varphyts = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_varphyts");
	k_varzoops = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_varzoops");
	k_varzoopl = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_varzoopl");
	k_varcep = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_varcep");
	k_varpbact = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_varpbact");
	k_varsbact = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_varsbact");
	k_varinfs = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_varinfs");
	k_varinfl = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_varinfl");
	k_varepif1 = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_varepif1");
	k_varepif2 = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_varepif2");
	k_varppben = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_varppben");
	k_varrdet = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_varrdet");
	k_varldet = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_varldet");
	k_varfish = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_varfish");
	k_varpelpp = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_varpelpp");
	k_varzoopp = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_varzoopp");
	k_varcepp = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_varcepp");
	k_varpbactp = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_varpbactp");
	k_varsbactp = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_varsbactp");
	k_varinfsp = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_varinfsp");
	k_varinflp = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_varinflp");
	k_varepi1p = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_varepi1p");
	k_varepi2p = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_varepi2p");
	k_varbenpp = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_varbenpp");
	k_varzoopeat = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_varzoopeat");
	k_varcepeat = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_varcepeat");
	k_varpbacteat = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_varpbacteat");
	k_varsbacteat = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_varsbacteat");
	k_varinfseat = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_varinfseat");
	k_varinfleat = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_varinfleat");
	k_varepi1eat = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_varepi1eat");
	k_varepi2eat = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_varepi2eat");
	k_varweight = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_varweight");
	k_varprodn = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_varprodn");
	k_vareat = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_vareat");
	k_vardiscrd = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_vardiscrd");
	k_varcatch = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_varcatch");
	k_vareffort = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_vareffort");
	k_vartdiscrd = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_vartdiscrd");
	k_varcount = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_varcount");
	k_varcobs = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_varcobs");
	k_varcurve = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_varcurve");
	k_varprms = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_varprms");
	k_varage = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "k_varage");
}

/**
 * \brief Read in the size based parameters.
 */
void readVertParamsXML(MSEBoxModel *bm, char *fileName, xmlNodePtr rootnode) {

	int needobs, b;
	xmlNodePtr groupingNode;

	printf("Assessment - Reading in Size_Parameters\n");

	groupingNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Size_Parameters");
	if (groupingNode == NULL)
		quit("readVertParamsXML: Size_Parameters attribute group not found in input file %s.\n", fileName);

	readSpeciesParamValues(bm, fileName, groupingNode, samplesize_id);

	needobs = 0;
	for (b = 0; b < bm->K_num_tot_sp; b++) {
		if (FunctGroupArray[b].isVertebrate == TRUE) {
			if (FunctGroupArray[b].speciesParams[samplesize_id] > 0)
				needobs = 1;
		}
	}
	if (needobs && (!bm->flagobsdata))
		warn("Have flagobsdata = 0, but also have non zero vertebrate sample sizes, this means you will have fisheries independent data but no catchnum data\n");

	readSpeciesParamValues(bm, fileName, groupingNode, allometic_li_a_id);
	readSpeciesParamValues(bm, fileName, groupingNode, allometic_li_b_id);
	readSpeciesParamValues(bm, fileName, groupingNode, allometic_bin_size_id);
	readSpeciesParamValues(bm, fileName, groupingNode, allometic_bin_start_id);

	readSpeciesParamValues(bm, fileName, groupingNode, max_length_id);
}

/**
 * \brief Read in the fishing selectivity values.
 */
void readAssessFishingSelectivityXML(MSEBoxModel *bm, char *fileName, xmlNodePtr rootnode) {

	xmlNodePtr groupingNode;

	printf("Assessment - Reading in Fishing_Selectivity\n");

	groupingNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Fishing_Selectivity");
	if (groupingNode == NULL)
		quit("Fishing_Selectivity: Fishing_Selectivity attribute group not found in input file %s.\n", fileName);

	readFisheryParamXML(bm, fileName, groupingNode, q_lsm_id);
	readFisheryParamXML(bm, fileName, groupingNode, q_sigma_id);
	readFisheryParamXML(bm, fileName, groupingNode, assess_selcurve_id);

	readVertebrateGroupFisheryParamXML(bm, fileName, groupingNode, avail_id);
}

/**
 * \brief Read in the detritus input parameters.
 */
void readDetritusXML(MSEBoxModel *bm, char *fileName, xmlNodePtr rootnode) {

	xmlNodePtr groupingNode;
	xmlNodePtr attributeNode, groupNode;
	int guild, index;

	printf("Assessment - Reading in Detritus_Input\n");

	groupingNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Detritus_Input");
	if (groupingNode == NULL)
		quit("readDetritusXML: Detritus_Input attribute group not found in input file %s.\n", fileName);

	readZoneXML(bm, fileName, groupingNode, "input_DLwc", 0);
	readZoneXML(bm, fileName, groupingNode, "input_DRwc", 1);
	readZoneXML(bm, fileName, groupingNode, "input_DLsed", 2);
	readZoneXML(bm, fileName, groupingNode, "input_DRsed", 3);

	/* Read in the discard fate values for detritus */
	attributeNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE, groupingNode, "Discard_Fate");
	if (attributeNode == NULL)
		quit("Detritus_Input/Discard_Fate attribute group not found in input file %s.\n", fileName);

	index = 0;
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isDetritus == TRUE) {
			groupNode = getAtlantisXMLNode(ATLANTIS_GROUP_ATTRIBUTE, attributeNode, FunctGroupArray[guild].groupCode);
			if (attributeNode == NULL)
				quit("Detritus_Input/Discard_Fate/%s attribute group not found.\n", FunctGroupArray[guild].groupCode);

			DiscardFate[index][WC] = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupNode, no_checking, "WC");
			DiscardFate[index][SED] = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupNode, no_checking, "SED");
			index++;
		}
	}

	readSpeciesParamValues(bm, fileName, groupingNode, r_max_id);
	readSpeciesParamValues(bm, fileName, groupingNode, avg_inv_size_id);
}

void readAssessmentParamsXML(MSEBoxModel *bm, char *fileName, xmlNodePtr rootnode) {

	int sp, dataid;
	xmlNodePtr groupingNode;

	printf("Assessment - Reading in Assessment_Parameters\n");

	groupingNode = getAtlantisXMLNode(ATLANTIS_ATTRIBUTE_SUB_GROUP, rootnode, "Assessment_Parameters");
	if (groupingNode == NULL)
		quit("readAssessmentParamsXML: Assessment_Parameters attribute group not found in input file %s.\n", fileName);

	/* Assessment parameters */
	bm->Assess_Tol = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "Assess_Tol");
	bm->Assess_Btol = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, no_checking, "Assess_Btol");
	bm->Assess_Max_Int = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, integer_check, "Assess_Max_Int");

	/* Length of assessment model run out */
	bm->assessnyr = readXMLValue(fileName, ATLANTIS_ATTRIBUTE,  bm->ecotest, 1, groupingNode, integer_check, "AssessNyr");

	readSpeciesParamValues(bm, fileName, groupingNode, assess_flag_id);

	/* Now check these values and change if required */
	for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
		if (FunctGroupArray[sp].isFished == TRUE) {

			switch (FunctGroupArray[sp].groupType) {
			case AGE_STRUCTURED_BIOMASS: /* intentional fall though */
			case BIOMASS:
				/* So far only doing estimates for vertebrate species */
				if (FunctGroupArray[sp].speciesParams[assess_flag_id] == TRUE)
					warn("%s originally set to being assessed in assess (sampling) prm, but no biomass pool groups may be assessed as yet\n",
							FunctGroupArray[sp].groupCode);

				FunctGroupArray[sp].speciesParams[assess_flag_id] = 0.0;
				break;

			case AGE_STRUCTURED:
				/* Do nothing */
				break;

			}
		}
	}

	readSpeciesParamValues(bm, fileName, groupingNode, assess_bootstrap_id);
	readSpeciesParamValues(bm, fileName, groupingNode, assess_nat_mort_id);
	readSpeciesParamValues(bm, fileName, groupingNode, flag_prod_model_id);
	readSpeciesParamValues(bm, fileName, groupingNode, top_pcnt_id);
	readSpeciesParamValues(bm, fileName, groupingNode, bot_pcnt_id);
	readSpeciesParamValues(bm, fileName, groupingNode, assessDataStream_id);

	/* Check data stream fidelity */
	for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
		if ((FunctGroupArray[sp].speciesParams[isbird_id] < 1) && (FunctGroupArray[sp].speciesParams[ismammal_id] < 1)) {
			dataid = (int) (FunctGroupArray[sp].speciesParams[assessDataStream_id]);
			if (dataid == survey_id)
				warn("Data stream for assessment of %s set to survey - how get survey CPUE estimate? Better to reset and use commercial for now\n",
						FunctGroupArray[sp].groupCode);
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

	/* read in the flags */
	readAssessFlagXML(bm, filename, inputDoc->children);

	/* detritus inputs and flows */
	printf("Create assessment detritus flow vectors\n");

	detrit_import = (FPTYPE **) alloc2d(bm->nfzones, bm->K_num_detritus * 2);
	DiscardFate = (FPTYPE **) alloc2d(2, bm->K_num_detritus);

	/* Read the rest of the model run parameters */
	readErrorStructureXML(bm, filename, inputDoc->children);
	readBiasedSampleXML(bm, filename,inputDoc->children);
	readErrorVarianceXML(bm, filename,inputDoc->children);
	readVertParamsXML(bm, filename,inputDoc->children);
	readAssessFishingSelectivityXML(bm, filename,inputDoc->children);
	readDetritusXML(bm, filename,inputDoc->children);
	readAssessmentParamsXML(bm, filename,inputDoc->children);

	/* Shutdown libxml */
	xmlFreeDoc(inputDoc);

	xmlCleanupParser();

	return TRUE;
}
