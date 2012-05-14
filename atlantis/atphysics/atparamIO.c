/*******************************************************************//**
 \file
 \brief  Routine to read Box Model parameters
 File:           atparamIO.c

 Created:        Mon Nov 21 13:58:12 EST 1994

 Author:         Stephen Walker
 CSIRO Division of Oceanography

 Purpose:        Routine to read Box Model parameters. These parameters
 may change from run to run, but are usually constant for any given
 run. The parameters are assumed to be in an ascii file,
 where blank lines and lines beginning with # (comment
 lines) are ignored, and each line containing
 parameter data starts with a key which is used to find
 the parameter. For example:

 # End time for model run
 tstop	86400

 Arguments:      name - Name of parameter file.
 bm    - Pointer to box model.

 Returns:        void

 Revisions:      8/8/2004 EA Fulton
 Ported across the code from the southeast (sephys) model

 21/8/2004 EA Fulton
 Added essential biological and fisheries parameters to
 end of read-in in readRunParams()

 17/11/2004 EA Fulton
 Converted original routine definitions from
 void
 routine_name(blah,blahblah)
 int blah;
 double blahblah;

 to

 void routine_name(int blah, double blahblah)


 29/3/2004 Added bm->DIN_id so can track "stock size" of DIN,
 set this dynamically to K_num_tot_sp rather than defined
 constant as always want tit to be the highest/last entry
 in the totbiom, totfishpop, totinitpop arrays.


 22-04-2009 Bec Gorton
 Added the habitat check so the user can specify the habitat that
 they want the which_check species diagnostic output for. So from now in
 if you want the DR values in the sediment use the habitat_check value of 1 and
 a which_check value of the index of DR.
 Removed the bm->spSTRNAME array.


 23-07-2009 Bec Gorton
 Added the new flagIsEstuary flag to the run prm file. If this is true
 the initial conditions file must have the new SED tracer - this is then
 used in the light attenuation equation in biophysics to model light attenuation
 due to sediment in the water column.

 28-10-2009 Bec Gorton
 Removed the code that set the bm->K_num_fishedtac_sp value.

 30-10-2009 Bec Gorton
 Removed the K_num_invcohorts value.

 *********************************************************************/
#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>
#include <math.h>
#include <string.h>
#include <sjwlib.h>
#include <atlantisboxmodel.h>
#include <atUtilLib.h>
#include <convertXML.h>

static int Read_Run_Parameters(MSEBoxModel *bm, char *filename);

int Util_Read_Run_XML(MSEBoxModel *bm, char *fileName) {

	char *convertedXMLFileName = (char *)malloc(STRLEN * sizeof(char));

	/* Check to see if we are reading in an XML file or a prm file */
	if (strstr(fileName, ".xml") == NULL) {
		/* Build the converted filename */
		sprintf(convertedXMLFileName, "%s", fileName);
		*(strstr(convertedXMLFileName, ".prm")) = '\0';
		strcat(convertedXMLFileName, ".xml");

		printf("convertedXMLFileName = %s\n", convertedXMLFileName);

		/* Convert the input file to XML */
		Convert_Run_To_XML(bm, fileName, convertedXMLFileName);
	} else {
		sprintf(convertedXMLFileName, "%s", fileName);
	}

	Read_Run_Parameters(bm, convertedXMLFileName);

	free(convertedXMLFileName);
	return TRUE;
}

/**
 *	This routine reads all parameters of the ecological models
 *
 *  Input:  char *filename: pointer to biology input XML file.
 *
 */
static int Read_Run_Parameters(MSEBoxModel *bm, char *fileName) {
	xmlDocPtr inputDoc;
	int dt_scale;
	xmlNodePtr groupingNode;

	inputDoc = xmlReadFile(fileName, NULL, 0);

	groupingNode = Util_XML_Get_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, inputDoc->children, "SubModelSetup");
	if (groupingNode == NULL)
		quit("Setup attribute group not found in input file %s.\n", fileName);

	bm->flagecon_on = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, binary_check, "flagecon_on");
	bm->flag_fisheries_on = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, binary_check, "flag_fisheries_on");
	bm->flag_skip_biol = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, binary_check, "flag_skip_biol");
	bm->flag_skip_phys = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, binary_check, "flag_skip_phys");

	if (!bm->flagecon_on)
		warn("flagecon_on in %s set to zero - assume economics model disabled\n", fileName);

	if (!bm->flag_fisheries_on)
		warn("flag_fisheries_on in %s set to zero - assume fisheries and management models disabled\n", fileName);

	if (bm->flagecon_on && !bm->flag_fisheries_on)
		quit("Can't have economic model (flagecon_on) active without fisheries (flag_fisheries_on) active - reset one or the other in %s\n", fileName);

	if (bm->flag_skip_biol)
		warn("flag_skip_biol in %s set to one - biology is disabled\n", fileName);

	if (bm->flag_skip_phys)
		warn("flag_skip_phys in %s set to one - physics is disabled\n", fileName);

	if(!do_economics && bm->flagecon_on){
		quit("Can't have economic model (flagecon_on) active without providing an economics input file.\n");
	}

	groupingNode = Util_XML_Get_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, inputDoc->children, "ScenarioOptions");
	if (groupingNode == NULL)
		quit("ScenarioOptions attribute group not found in input file %s.\n", fileName);

	Util_XML_Get_Value_String(fileName, ATLANTIS_ATTRIBUTE, 1, groupingNode, "title", bm->title);
	Util_XML_Get_Value_Time(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "dt", &bm->dt);
	Util_XML_Get_Value_Time(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "tstop", &bm->tstop);

	bm->flagIsEstuary = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, binary_check, "flagIsEstuary");
	bm->fishmove = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, binary_check, "fishmove");
	bm->flaghemisphere = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, binary_check, "flaghemisphere");

	if (!bm->fishmove)
		warn("Vertebrate movement has been turned off (fishmove set to 0)\n");

	groupingNode = Util_XML_Get_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, inputDoc->children, "OutputOptions");
	if (groupingNode == NULL)
		quit("OutputOptions attribute group not found in input file %s.\n", fileName);

	Util_XML_Get_Value_Time(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "toutstart", &bm->toutstart);
	Util_XML_Get_Value_Time(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "toutinc", &bm->toutinc);
	Util_XML_Get_Value_Time(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "toutfinc", &bm->toutfinc);
	Util_XML_Get_Value_Time(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "tburnday", &bm->tburnday);
	Util_XML_Get_Value_Time(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "tsumout", &bm->tsumout);

	bm->flag_age_output = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, binary_check, "flag_age_output");
	bm->fishout = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, binary_check, "fishout");

	if(bm->fishout && !bm->flag_fisheries_on){
		warn("Can't have fishout turned on without the fishery model on. Have turned off fishout\n");
		bm->fishout = FALSE;
	}
	bm->flagreusefile = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "flagreusefile");
	bm->flagannual_Mest = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, binary_check, "flagannual_Mest");

	if (!bm->flagannual_Mest)
		warn("flagannual_Mest set to %d, this means that estimates based on less than an annual cycle of the model will be included in the output file\n",
				bm->flagannual_Mest);

	groupingNode = Util_XML_Get_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, inputDoc->children, "DiagnosticOutput");
	if (groupingNode == NULL)
		quit("DiagnosticOutput attribute group not found in input file %s.\n", fileName);

	verbose = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "verbose");
	bm->checkbox = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "checkbox");
	//bm->checkstart = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "checkstart");

	Util_XML_Get_Value_Time(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "checkstart", &bm->checkstart);
	Util_XML_Get_Value_Time(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, no_checking, "checkstop", &bm->checkstop);

//	bm->checkstop = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "checkstop");

	/* Correct checkstart and checkstop from seconds to days */
	bm->checkstart /= 86400.0;
	bm->checkstop /= 86400.0;

	fishtest = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "fishtest");
	bm->flaggape = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, binary_check, "flaggape");
	bm->flagchecksize = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, binary_check, "flagchecksize");
	bm->flagagecheck = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, binary_check, "flagagecheck");
	bm->flagdietcheck = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, binary_check, "flagdietcheck");
	bm->checkNH = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, binary_check, "checkNH");
	bm->checkDL = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, binary_check, "checkDL");
	bm->checkDR = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, binary_check, "checkDR");
	bm->checkbiom = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, binary_check, "checkbiom");
	bm->which_fleet = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "which_fleet");
	bm->which_check = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "which_check");
	bm->move_check = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "move_check");
	bm->debug = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "debug");
	bm->debug_it = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, binary_check, "debug_it");

	if (bm->debug) {
		warn("Debugging code - Activated\n");
		warn("Debugging code - Log file may grow VERY large if this is a long run\n");
		warn("Debugging code - Run times could be much slower than usual\n");
	}

	groupingNode = Util_XML_Get_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, inputDoc->children, "GroupOptions");
	if (groupingNode == NULL)
		quit("GroupOptions attribute group not found in input file %s.\n", fileName);

	bm->K_num_tot_sp = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "K_num_tot_sp");
	//bm->K_num_vert_sp = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "K_num_vert_sp");
	bm->K_num_stocks_per_sp = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "K_num_stocks_per_sp");
	bm->K_num_detritus = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "K_num_detritus");
	bm->K_num_bed_types = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "K_num_bed_types");
	bm->K_num_cover_types = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "K_num_cover_types");

	if (bm->K_num_bed_types != 3)
		quit("Model code currently assumes three types of seabed, rough (reef), flat and soft. Reset K_num_bed_types to 3.\n");
//	if (bm->K_num_cover_types != 10)
//		quit(
//				"Model code currently assumes ten types of benthic habitat (cover): BFS, BFF, BFD, MA, SG, MB, reef, flat, soft, canyon. Reset K_num_cover_types to 10.\n");

	bm->DIN_id = bm->K_num_tot_sp;

	groupingNode = Util_XML_Get_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, inputDoc->children, "FishingOptions");

	if (groupingNode == NULL)
		quit("FishingOptions attribute group not found in input file %s.\n", fileName);

	bm->K_num_catchqueue = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "K_num_catchqueue");
	bm->K_num_fisheries = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "K_num_fisheries");
	//bm->K_num_subfleet = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "K_num_subfleet");
	bm->K_num_ports = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "K_num_ports");
	bm->K_num_reg = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "K_num_reg");
	bm->K_num_markets = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, integer_check, "K_num_markets");

	dt_scale = (int) (floor((86400 / bm->dt) + 0.5));
	bm->K_num_catchqueue *= dt_scale;
	if (bm->K_num_catchqueue < 1)
		bm->K_num_catchqueue = 1;

	if (bm->K_num_fisheries != No_such_fishery_id)
		quit("The code assumes K_num_fisheries = %d. Please reset the parameters to match this assumption\n", No_such_fishery_id);

	groupingNode = Util_XML_Get_Node(ATLANTIS_ATTRIBUTE_SUB_GROUP, inputDoc->children, "ScaleGroupDensities");
	if (groupingNode == NULL)
		quit("ScaleGroupDensities attribute group not found in input file %s.\n", fileName);

	bm->flagscaleinit = (int) Util_XML_Read_Value(fileName, ATLANTIS_ATTRIBUTE, bm->ecotest, 1, groupingNode, binary_check, "flagscaleinit");

	/* In case of emergencies (such as emocc) have vertebrate density scalar
	 to bring values in cdf up to actual values intended */

	//bm->init_scalar = (double *) alloc1d(bm->K_num_tot_sp);

	if (Util_XML_Read_Array_Double(ATLANTIS_ATTRIBUTE, fileName, "ScaleGroupDensities", groupingNode, no_checking, "init_scalar", &bm->init_scalar, bm->K_num_tot_sp) == FALSE) {
		quit("Error: Unable to read parameter 'ScaleGroupDensities/init_scalar' from input file %s\n", fileName);
	}

	/* Print a heading on stdout if verbose enough */
	if (verbose > 1) {
		printf("# Run parameters\n");
		keyprm_verbose = max(0,verbose - 2);
	}

	xmlFreeDoc(inputDoc);
	/* Shutdown libxml */
	xmlCleanupParser();
	return TRUE;
}
//
//void readRunParams(char *name, MSEBoxModel *bm) {
//	int counter, dt_scale;
//	FILE *fp;
//	char *init_scalars = "init_scalar";
//	xmlNodePtr attributeGroupNode;
//
//	printf("Opening run time parameters file %s\n", name);
//	/* Open the file */
//	if ((fp = fopen(name, "r")) == NULL)
//		quit("readMSEBoxModelParams: Can't open %s\n", name);
//
//	/* Read verbose flag */
//	readkeyprm_i(fp, "verbose", &verbose);
//
//	if (verbose)
//		fprintf(stderr, "readMSEBoxModelParams: reading from %s\n", name);
//
//	/* Print a heading on stdout if verbose enough */
//	if (verbose > 1) {
//		printf("# Run parameters\n");
//		keyprm_verbose = max(0,verbose - 2);
//	}
//
//	/* Read whether expect fisheries and economics code to be on */
//	readkeyprm_i(fp, "flagecon_on", &bm->flagecon_on);
//	readkeyprm_i(fp, "flag_fisheries_on", &bm->flag_fisheries_on);
//	readkeyprm_i(fp, "flag_skip_biol", &bm->flag_skip_biol);
//	readkeyprm_i(fp, "flag_skip_phys", &bm->flag_skip_phys);
//
//	if (!bm->flagecon_on)
//		warn("flagecon_on in %s set to zero - assume economics model disabled\n", name);
//
//	if (!bm->flag_fisheries_on)
//		warn("flag_fisheries_on in %s set to zero - assume fisheries and management models disabled\n", name);
//
//	if (bm->flagecon_on && !bm->flag_fisheries_on)
//		quit("Can't have economic model (flagecon_on) active without fisheries (flag_fisheries_on) active - reset one or the other in %s\n", name);
//
//	if (bm->flag_skip_biol)
//		warn("flag_skip_biol in %s set to one - biology is disabled\n", name);
//
//	if (bm->flag_skip_phys)
//		warn("flag_skip_phys in %s set to one - physics is disabled\n", name);
//
//	/* Read diagnostic and debug flags */
//	readkeyprm_i(fp, "checkbox", &bm->checkbox);
//	time_sec_param(fp, "checkstart", &bm->checkstart);
//	time_sec_param(fp, "checkstop", &bm->checkstop);
//
//	/* Correct checkstart and checkstop from seconds to days */
//	bm->checkstart /= 86400.0;
//	bm->checkstop /= 86400.0;
//
//	readkeyprm_i(fp, "fishtest", &fishtest);
//	readkeyprm_i(fp, "flaggape", &bm->flaggape);
//	readkeyprm_i(fp, "flagchecksize", &bm->flagchecksize);
//	readkeyprm_i(fp, "flagagecheck", &bm->flagagecheck);
//	readkeyprm_i(fp, "flagdietcheck", &bm->flagdietcheck);
//
//	readkeyprm_i(fp, "checkNH", &bm->checkNH);
//	readkeyprm_i(fp, "checkDL", &bm->checkDL);
//	readkeyprm_i(fp, "checkDR", &bm->checkDR);
//	readkeyprm_i(fp, "checkbiom", &bm->checkbiom);
//	readkeyprm_i(fp, "which_fleet", &bm->which_fleet);
//	readkeyprm_i(fp, "which_check", &bm->which_check);
//	readkeyprm_i(fp, "habitat_check", (int *) &bm->habitat_check);
//	readkeyprm_i(fp, "move_check", &bm->move_check);
//	readkeyprm_i(fp, "fishmove", &bm->fishmove);
//
//	if (!bm->fishmove)
//		warn("Vertebrate movement has been turned off (fishmove set to 0)\n");
//
//	readkeyprm_i(fp, "debug", &bm->debug);
//
//	if (bm->debug) {
//		warn("Debugging code - Activated\n");
//		warn("Debugging code - Log file may grow VERY large if this is a long run\n");
//		warn("Debugging code - Run times could be much slower than usual\n");
//	}
//
//	readkeyprm_i(fp, "debug_it", &bm->debug_it);
//
//	/* This is where the parameters are read. */
//	/* Model title */
//	readkeyprm_s(fp, "title", bm->title);
//	/* Time step */
//	/*
//	 time_sec_param will read in a string such as 12 hour or 3 day and convert it to seconds.
//	 */
//	time_sec_param(fp, "dt", &bm->dt);
//	/* Model stop time */
//	time_sec_param(fp, "tstop", &bm->tstop);
//	/* Output start time */
//	time_sec_param(fp, "toutstart", &bm->toutstart);
//	/* Output time increment */
//	time_sec_param(fp, "toutinc", &bm->toutinc);
//	/* Output of fisheries data time increment */
//	time_sec_param(fp, "toutfinc", &bm->toutfinc);
//
//	/* Output of stock state summary  increment */
//	time_sec_param(fp, "tsumout", &bm->tsumout);
//
//	/* Length of time to use as burn in period for initalising model behaviour */
//	time_sec_param(fp, "tburnday", &bm->tburnday);
//	bm->tburnday /= 86400.0;
//
//	/* Flag indicating whether mortality estimates are output annually or not */
//	readkeyprm_i(fp, "flagannual_Mest", &bm->flagannual_Mest);
//	if (!bm->flagannual_Mest)
//		warn("flagannual_Mest set to %d, this means that estimates based on less than an annual cycle of the model will be included in the output file\n",
//				bm->flagannual_Mest);
//
//	bm->tsumoutnext = 0;
//	/* Fisheries output switch, on = 1, off = 0*/
//	readkeyprm_i(fp, "fishout", &bm->fishout);
//	if (!bm->flag_fisheries_on && bm->fishout == TRUE)
//		quit("You have set the fishout flag to 1 but the fisheries model is not activated.\n");
//
//	/* Check if tidal - if (dt < 43200) */
//	bm->tidal = 0;
//	if (bm->dt < 43200.0)
//		bm->tidal = 1;
//
//	/* Check to see if want to reuse output files, no = 0, yes = 1, replace = 2 */
//	readkeyprm_i(fp, "flagreusefile", &bm->flagreusefile);
//
//	/* Essential biological parameters */
//	//readkeyprm_i(fp,"K_num_tot_sp",&bm->K_num_tot_sp);
//	readkeyprm_i(fp, "K_num_vert_sp", &bm->K_num_vert_sp);
//	readkeyprm_i(fp, "K_num_stocks_per_sp", &bm->K_num_stocks_per_sp);
//	//readkeyprm_i(fp,"K_num_cohorts",&bm->K_num_cohorts);
//	//readkeyprm_i(fp,"K_num_invert",&bm->K_num_invert);
//	//readkeyprm_i(fp,"K_num_invcohorts",&bm->K_num_invcohorts);
//	//	readkeyprm_i(fp,"K_num_invmig",&bm->K_num_invmig);
//	readkeyprm_i(fp, "K_num_detritus", &bm->K_num_detritus);
//
//	//	if(bm->K_num_invmig > K_num_inv_move)
//	//		quit("Code currently assumes %d as maximum size of K_num_invmig. Reset or recode\n", K_num_inv_move);
//	//	if(bm->K_num_invmig != K_num_inv_move)
//	//		quit("Code optimised assuming %d as size of K_num_invmig. Be attentive for unanticipated consequences of your choice\n", K_num_inv_move);
//
//	readkeyprm_i(fp, "K_num_bed_types", &bm->K_num_bed_types);
//	readkeyprm_i(fp, "K_num_cover_types", &bm->K_num_cover_types);
//
//	//bm->K_num_macrofauna = bm->K_num_tot_sp - bm->K_num_detritus - bm->K_num_invcohorts; /* As one entry each for juvenile prawns and squid we need to ignore */
//	//bm->K_num_microfauna = BDinv_id;  /* As all microfauna listed before this group */
//	//bm->K_num_bacteria = BOinv_id - PBinv_id; /* As all bacteria fall between these groups */
//
//	//printf("bm->K_num_macrofauna = %d\n", bm->K_num_macrofauna);
//	//quit("");
//	/* Check essential parameters of correct size, otherwise arrays not correct size */
//	//	if(bm->K_num_vert_sp != WDG_id+1)
//	//		quit("Model code currently assumes %d types of vertebrate. Reset K_num_vert_sp.\n", WDG_id+1);
//	//	if(bm->K_num_invert != MBinv_id+1)
//	//		quit("Model code currently assumes %d types of invertebrate. Reset K_num_invert.\n", MBinv_id+1);
//	if (bm->K_num_bed_types != 3)
//		quit("Model code currently assumes three types of seabed, rough (reef), flat and soft. Reset K_num_bed_types to 3.\n");
//	if (bm->K_num_cover_types != 10)
//		quit(
//				"Model code currently assumes ten types of benthic habitat (cover): BFS, BFF, BFD, MA, SG, MB, reef, flat, soft, canyon. Reset K_num_cover_types to 10.\n");
//
//	bm->DIN_id = bm->K_num_tot_sp;
//
//	/* Essential fisheries parameters */
//	readkeyprm_i(fp, "K_num_fisheries", &bm->K_num_fisheries);
//	readkeyprm_i(fp, "K_num_subfleet", &bm->K_num_subfleet);
//	//readkeyprm_i(fp,"K_num_fished_sp",&bm->K_num_fished_sp);
//	//readkeyprm_i(fp,"K_num_impacted_sp",&bm->K_num_impacted_sp);
//	readkeyprm_i(fp, "K_num_ports", &bm->K_num_ports);
//	readkeyprm_i(fp, "K_max_num_zoning", &bm->K_max_num_zoning);
//	readkeyprm_i(fp, "K_num_reg", &bm->K_num_reg);
//	readkeyprm_i(fp, "K_num_markets", &bm->K_num_markets);
//	readkeyprm_i(fp, "K_num_catchqueue", &bm->K_num_catchqueue);
//
//	dt_scale = (int) (floor((86400 / bm->dt) + 0.5));
//	bm->K_num_catchqueue *= dt_scale;
//	if (bm->K_num_catchqueue < 1)
//		bm->K_num_catchqueue = 1;
//
//	if (bm->K_num_fisheries != No_such_fishery_id)
//		quit("The code assumes K_num_fisheries = %d. Please reset the parameters to match this assumption\n", No_such_fishery_id);
//
//	//	bm->K_num_fishedtac_sp = bm->K_num_fished_sp + K_num_extra_tac;
//	//	if(bm->K_num_fishedtac_sp < bm->K_num_impacted_sp){
//	//		bm->K_num_fishedtac_sp = bm->K_num_impacted_sp;
//	//		warn("Increasing K_num_fishedtac_sp to %d\n", bm->K_num_fishedtac_sp);
//	//	}
//
//	/* Identify hemisphere model is in */
//	readkeyprm_i(fp, "flaghemisphere", &bm->flaghemisphere);
//	readkeyprm_i(fp, "flagIsEstuary", &bm->flagIsEstuary);
//
//	/* In case of emergencies (such as emocc) have vertebrate density scalar
//	 to bring values in cdf up to actual values intended */
//
//	bm->init_scalar = (double *) alloc1d(bm->K_num_tot_sp);
//	//init_scalari = (double *)alloc1d(bm->K_num_tot_sp);
//
//	readkeyprm_i(fp, "flagscaleinit", &bm->flagscaleinit);
//	if (bm->flagscaleinit) {
//		counter = bm->K_num_tot_sp;
//		readkeyprm_darray_checked(fp, no_checking, init_scalars, &bm->init_scalar, &counter, bm->K_num_tot_sp);
//
//		//		/* Allocate values to the scalar array */
//		//		for(sp=0; sp<bm->K_num_vert_sp; sp++){
//		//			bm->init_scalar[sp] = init_scalari[sp];
//		//		}
//	}
//
//	/* Free local vectors */
//	//free1d(init_scalari);
//
//	/* Close the file */
//	fclose(fp);
//
//	return;
//}
