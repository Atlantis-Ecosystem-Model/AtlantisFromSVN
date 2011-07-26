/************************************************************************//**
 *	\file
 *	\brief This file contains function associated with loading the functional group information.
 *	\brief \ingroup atUtil
 *
 * Revisions:
 *
 * 			28-05-2008 Bec Gorton
 * 			Fixed a bug in the code that sets the Growth and Eat tracer arrays. The
 * 			Demersal_M_fish was being allocated to FDE and Demeral_P_Fish was being
 * 			allocated to FDF. Changed these to be set correctly.
 *
 *          06-06-2008 Bec Gorton
 *          Added code to read in the full functional group name, the diagnositic
 *          name and the diagnostic tolerance. The full functional group name is used
 *          to build the functional group tracer names. The diagnostic parameters are
 *          used to build the diagnostic tracer names.
 *          Changed the readFunctionalGroupInput function to expect a pointer to the log
 *          file. If debug is set to true the functional group values will be printed out
 *          to the log file as they are read in.
 *          Added code to read in the isPrey and isCover from the input file. Also added code
 *          to determine if the functional group is a producer and if its a grazer.
 *
 *          14-06-2008 Bec Gorton
 *          Added code to read in isGrazer from the functional group input file.
 *          Also removed the assignTracerArrays function as its no longer used.
 *
 *           19/08/2008 Bec Gorton
 *            Added preyID and spawnID to the FunctGroup array. These will eventually be removed.
 *            The values for each functional group are set in assignTracerArrays().
 *
 *            29-10-2008 Bec Gorton
 *            Added the pSPeat array to the Funct Group structure. This has been resized to
 *            include habitat data - thus allowing us to no longer need to DRsed_is index variables
 *            in the atecology lib.
 *
 *			2-12-2008 Beth Fulton
 *			Replace isVerticalMigrator with isMobile (so clearly covers horizontal and vertical movements)
 *
 * 			16-01-2009 Bec Gorton
 * 			Replaced isHarvested with isFished and isImpacted.
 *
 * 			23-01-2009 Bec Gorton
 * 			Changed the size of the cohortSpeciesParams for AGE_STRUCTURED groups from 1 to 2 to allow
 * 			for storage of the adult and juv linear and quatratic mortality values.
 *
 *			02-20-2009 Bec Gorton
 *			Fixed a bug in the new code that sets the functional group isOncePerDT value. This was being
 *			set the wrong way around. Also removed a heap of commented out code.
 *
 *
 *			22-04-2009 Bec Gorton
 *			Added the isSiliconDependant functional group variable. This is currently used by PL and MB
 *			to track the groups silicon tracer.
 *
 *			10-06-2009 Bec Gorton
 *			Added the SEAGRASS invertebrate type.
 *
 *			24-06-2009 Bec Gorton
 *			Changed the size of the FunctGroupArray to bm->K_tot_num_sp + 1
 *			to allow for DIN.
 *
 *			21-10-2009 Bec Gorton
 *			Added the isTAC parameter so i can get rid of the K_num_fishedTac value.
 *
 * 	29-01-2010 Bec Gorton
 * 	Added the CaughtByFisheryTracers and DiscardedByFisheryTracers arrays to
 * 	store the harvest tracers. This means that old tracer variables are no longer required.
 *
 *	07-04-2010 Bec Gorton
 *		Add a couple of new flags to the FunctGroup structure:
 *		isInfauna - true if invert_type is SM_INF or LG_INF
 *		isEpifauna - true if invert_type is one of the filter feeder groups, phytoben, seagrass or MB.
 *		 The values for these flags are set here.
 */
/*  Open library routines */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <ctype.h>
#include <sjwlib.h>
#include <atlantisboxmodel.h>
#include <atUtilLib.h>
#include <atEcologyLib.h>
static regmatch_t pmatch[32];

#ifdef ORIGINAL_GROUP_ORDER
int *groupEatOrder;
int *groupMovementOrder;
int *TLorder2;
int *TLorder3;
int *wcOrder;
int *sedOrder;
int *epiOrder;
#endif

static void Setup_Cover_Groups(MSEBoxModel *bm, FILE *llogfp);
//static void Set_Group_Habitats(MSEBoxModel *bm);

typedef struct {
	GROUP_TYPES group_type;
    char *str;
}GroupTypesStruct;


/**
 * Structure linking the names of the GroupType values in the input XML file and the
 * definitions in the code.
 */
GroupTypesStruct groupTypes[] =
	{
		{ BIRD, "BIRD" },
		{ MAMMAL, "MAMMAL" },
		{ SHARK, "SHARK" },
		{ FISH, "FISH" },
		{ LG_PHY, "LG_PHY" },
		{ SM_PHY, "SM_PHY" },
		{ SM_ZOO, "SM_ZOO" },
		{ MED_ZOO, "MED_ZOO" },
		{ LG_ZOO, "LG_ZOO" },
		{ CEP, "CEP" },
		{ PWN, "PWN" },
		{ PL_BACT, "PL_BACT" },
		{ SED_BACT, "SED_BACT" },
		{ SM_INF, "SM_INF" },
		{ LG_INF, "LG_INF" },
		{ SED_EP_FF, "SED_EP_FF" },
		{ SED_EP_OTHER, "SED_EP_OTHER" },
		{ MOB_EP_OTHER, "MOB_EP_OTHER" },
		{ MICROPHTYBENTHOS, "MICROPHTYBENTHOS" },
		{ PHYTOBEN, "PHYTOBEN" },
		{ LAB_DET, "LAB_DET" },
		{ REF_DET, "REF_DET" },
		{ CARRION, "CARRION" },
		{ DINOFLAG, "DINOFLAG" },
		{ SEAGRASS, "SEAGRASS" } };

#ifdef ORIGINAL_GROUP_ORDER
void setInvertTypeEatIndex(MSEBoxModel *bm, GROUP_TYPES group_type, int *index) {
	int sp;

	for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
		if (FunctGroupArray[sp].groupType == group_type) {
			groupEatOrder[*index] = sp;
			(*index)++;
		}
	}
}
#endif


static int Is_Valid_Group_Code(MSEBoxModel *bm, char *groupStr){
	regex_t regBuffer;
	char GroupCode[] = "^[A-Z]{2,3}$";
	// Cannot contain ad or juv

	at_compileRegExpression(&regBuffer, GroupCode);
	if (regexec(&(regBuffer), groupStr, elementsof ( pmatch ), pmatch, 0) == 0) {
		regfree(&(regBuffer));
		return TRUE;
	}
	regfree(&(regBuffer));
	return FALSE;

}
/*
 * <AttributeGroup AttributeGroupName="AtlantisFunctionalGroups">
 <AttributeSubGroup AttributeGroupName="FunctionalGroup" AttributeDescription="The defintion of a functional group">
 <Attribute AttributeName = "GroupCode" AttributeValue = "FPL"/>
 <Attribute AttributeName = "Name" AttributeValue = "Planktiv_L_Fish"/>
 <Attribute AttributeName = "Diag Name" AttributeValue = "Planktiv_L_Fish"/>
 <Attribute AttributeName = "Long Name" AttributeValue = "Large planktivorous fish"/>
 <Attribute AttributeName = "DiagTol" AttributeValue = "2"/>
 <Attribute AttributeName = "isVertebrate" AttributeValue = "1"/>
 <Attribute AttributeName = "NumCohorts" AttributeValue = "10"/>
 <Attribute AttributeName = "VerticallyMigrates" AttributeValue = "1"/>
 <Attribute AttributeName = "MigratesOutOfModel" AttributeValue = "1"/>
 <Attribute AttributeName = "HabitatPreference" AttributeValue = "0"/>
 <Attribute AttributeName = "FoundInWC" AttributeValue = "1"/>
 <Attribute AttributeName = "FoundInSED" AttributeValue = "0"/>
 <Attribute AttributeName = "FoundInEPI" AttributeValue = "0"/>
 <Attribute AttributeName = "isFished" AttributeValue = "1"/>
 <Attribute AttributeName = "isImpacted" AttributeValue = "1"/>
 <Attribute AttributeName = "isTAC" AttributeValue = "1"/>
 <Attribute AttributeName = "InvertType" AttributeValue = "-1"/>
 <Attribute AttributeName = "isPredator" AttributeValue = "1"/>
 <Attribute AttributeName = "isCover" AttributeValue = "0"/>
 <Attribute AttributeName = "isGrazer" AttributeValue = "1"/>
 <Attribute AttributeName = "isSiliconDep" AttributeValue = "0"/>
 <Attribute AttributeName = "isAssessed" AttributeValue = "1"/>
 </AttributeSubGroup>
 <AttributeGroup>

 */
int Util_Read_Functional_Group_XML(MSEBoxModel *bm, char *fileName, FILE *llogfp) {

	xmlDocPtr inputDoc;
	xmlXPathObjectPtr groupList;
	int groupIndex, numGroups;
	xmlNodePtr groupNode;
	char varStr[STRLEN];
	int j, i;
	int guild;
	int nlayer = bm->wcnz;
	int ncells = bm->nbox;
	int nstock = bm->K_num_stocks_per_sp;
	int count;
#ifdef ORIGINAL_GROUP_ORDER
	int eatIndex = 0;
	int vertCount = 0;
#endif

	if (strstr(fileName, ".csv") != NULL) {
		fprintf(
				stderr,
				"\n\nERROR. Util_Read_Functional_Group_XML: Trying to read in the functional group information from a csv file. This should now be read in from an XML input file\n\n");
		Util_Usage();
		exit(-1);
	}

	inputDoc = xmlReadFile(fileName, NULL, 0);
	if (!inputDoc) {
		fprintf(
				stderr,
				"\n\nERROR. Util_Read_Functional_Group_XML: Failed to open functional group input file %s\nThis may be because the file does not exist or it may not be valid XML.\n",
				fileName);
		exit(-1);

	}

	/* Read in each of the functional groups */
	groupList = Util_XML_Get_Node_List(ATLANTIS_ATTRIBUTE_SUB_GROUP, inputDoc->children, "FunctionalGroup");

	if (groupList && groupList->nodesetval->nodeNr > 0) {

		/* Check the number of groups match the values in the run input file*/
		numGroups = groupList->nodesetval->nodeNr;
		if (numGroups != bm->K_num_tot_sp) {
			quit(
					"Util_Read_Functional_Group_XML: Number of groups specified (%d) in your group definition file %s does not match the K_num_tot_sp value (%d) in your run file\n",
					numGroups, fileName, bm->K_num_tot_sp);
		}

		FunctGroupArray = (FunctionalGroupStruct *) malloc(sizeof(FunctionalGroupStruct) * (bm->K_num_tot_sp + 1));

#ifdef ORIGINAL_GROUP_ORDER
		if(numGroups > 62)
			quit("Cannot use original order if you have extra groups\n");
#endif
		/* Now read in the groups. */
		for (groupIndex = 0; groupIndex < numGroups; groupIndex++) {

			FunctGroupArray[groupIndex].speciesParams = Util_Alloc_Init_1D_Double(tot_prms, 0.0);

			groupNode = groupList->nodesetval->nodeTab[groupIndex];

			Util_XML_Get_Value_String(fileName, ATLANTIS_ATTRIBUTE, TRUE, groupNode, "GroupCode", FunctGroupArray[groupIndex].groupCode);
			if (verbose > 0)
				printf("Reading in definition of %s\n", FunctGroupArray[groupIndex].groupCode);

			/* Check the group code is a valid code */
			if(!Is_Valid_Group_Code(bm,  FunctGroupArray[groupIndex].groupCode))
				quit("The group code must be a 2 or 3 letter code of upper case letters used to identify each functional group in the input files read into Atlantis.\nThe value %s is not valid\n\n",
						FunctGroupArray[groupIndex].groupCode);

			Util_XML_Get_Value_Double(fileName, ATLANTIS_ATTRIBUTE, 0, TRUE, groupNode, integer_check, "IsTurnedOn",
					&FunctGroupArray[groupIndex].speciesParams[flag_id]);
			Util_XML_Get_Value_String(fileName, ATLANTIS_ATTRIBUTE, TRUE, groupNode, "Name", FunctGroupArray[groupIndex].name);

			//Util_XML_Get_Value_String(fileName, ATLANTIS_ATTRIBUTE, TRUE, groupNode, "DiagName", FunctGroupArray[groupIndex].diagName);
//
//			if(strcmp(FunctGroupArray[groupIndex].name, FunctGroupArray[groupIndex].diagName) != 0)
//				quit("names are different %s\n", FunctGroupArray[groupIndex].diagName);

			Util_XML_Get_Value_String(fileName, ATLANTIS_ATTRIBUTE, TRUE, groupNode, "LongName", FunctGroupArray[groupIndex].fullName);
			// Util_XML_Get_Value_Integer(fileName, ATLANTIS_ATTRIBUTE, 0, TRUE, indicatorNode, integer_check, "IndicatorLocation", &bm->atCLAMLinkModule->indicators[indicatorID].indicatorLocation);

			//Util_XML_Get_Value_Integer(fileName, ATLANTIS_ATTRIBUTE, 0, TRUE, groupNode, integer_check, "DiagTol", &FunctGroupArray[groupIndex].diagTol);
			// Set whether only executed once per timestep - for calculating total natural mortality (M) estimates
//			FunctGroupArray[groupIndex].isOncePerDt = TRUE;
//			if (FunctGroupArray[groupIndex].diagTol < 2)
//				FunctGroupArray[groupIndex].isOncePerDt = FALSE;

			//Util_XML_Get_Value_Integer(fileName, ATLANTIS_ATTRIBUTE, 0, TRUE, groupNode, binary_check, "IsVertebrate", &FunctGroupArray[groupIndex].isVertebrate);
			Util_XML_Get_Value_Integer(fileName, ATLANTIS_ATTRIBUTE, 0, TRUE, groupNode, integer_check, "NumCohorts", &FunctGroupArray[groupIndex].numCohorts);

			/* See if this is the max number of cohorts so far */
			bm->K_num_max_cohort = max(bm->K_num_max_cohort, FunctGroupArray[groupIndex].numCohorts );

			Util_XML_Get_Value_Integer(fileName, ATLANTIS_ATTRIBUTE, 0, TRUE, groupNode, binary_check, "VerticallyMigrates",
					&FunctGroupArray[groupIndex].isMobile);
			Util_XML_Get_Value_Integer(fileName, ATLANTIS_ATTRIBUTE, 0, TRUE, groupNode, binary_check, "HorizontallyMigrates",
					&FunctGroupArray[groupIndex].sp_geo_move);
			Util_XML_Get_Value_Integer(fileName, ATLANTIS_ATTRIBUTE, 0, TRUE, groupNode, integer_check, "HabitatPreference",
					(int *) &FunctGroupArray[groupIndex].habitatType);
			Util_XML_Get_Value_Integer(fileName, ATLANTIS_ATTRIBUTE, 0, TRUE, groupNode, binary_check, "FoundInWC",
					&FunctGroupArray[groupIndex].habitatCoeffs[WC]);
			Util_XML_Get_Value_Integer(fileName, ATLANTIS_ATTRIBUTE, 0, TRUE, groupNode, binary_check, "FoundInSED",
					&FunctGroupArray[groupIndex].habitatCoeffs[SED]);
			Util_XML_Get_Value_Integer(fileName, ATLANTIS_ATTRIBUTE, 0, TRUE, groupNode, binary_check, "FoundInEPI",
					&FunctGroupArray[groupIndex].habitatCoeffs[EPIFAUNA]);
			Util_XML_Get_Value_Integer(fileName, ATLANTIS_ATTRIBUTE, 0, TRUE, groupNode, binary_check, "IsFished", &FunctGroupArray[groupIndex].isFished);
			Util_XML_Get_Value_Integer(fileName, ATLANTIS_ATTRIBUTE, 0, TRUE, groupNode, binary_check, "IsImpacted", &FunctGroupArray[groupIndex].isImpacted);
			Util_XML_Get_Value_Integer(fileName, ATLANTIS_ATTRIBUTE, 0, TRUE, groupNode, binary_check, "IsTAC", &FunctGroupArray[groupIndex].isTAC);
			Util_XML_Get_Value_String(fileName, ATLANTIS_ATTRIBUTE, TRUE, groupNode, "GroupType", varStr);

			/* Find the correct invert type */
			FunctGroupArray[groupIndex].groupType = UNDEFINED;
			for (j = 0; j < (int) (sizeof(groupTypes) / sizeof(GroupTypesStruct)); j++) {
				if (strcmp(varStr, groupTypes[j].str) == 0) {
					FunctGroupArray[groupIndex].groupType = groupTypes[j].group_type;
					break;
				}
			}

			if (FunctGroupArray[groupIndex].groupType == UNDEFINED) {
				quit("Util_Read_Functional_Group_XML: The 'GroupType' parameter value %s is not defined \n", varStr);
			}

			/* If we haven't found any invert type then it must be a vertebrate */
			if (FunctGroupArray[groupIndex].groupType == BIRD || FunctGroupArray[groupIndex].groupType == FISH || FunctGroupArray[groupIndex].groupType
					== MAMMAL || FunctGroupArray[groupIndex].groupType == SHARK)
				FunctGroupArray[groupIndex].isVertebrate = TRUE;
			else
				FunctGroupArray[groupIndex].isVertebrate = FALSE;

			Util_XML_Get_Value_Integer(fileName, ATLANTIS_ATTRIBUTE, 0, TRUE, groupNode, binary_check, "IsPredator", &FunctGroupArray[groupIndex].isPredator);
			Util_XML_Get_Value_Integer(fileName, ATLANTIS_ATTRIBUTE, 0, TRUE, groupNode, binary_check, "IsCover", &FunctGroupArray[groupIndex].isCover);




			Util_XML_Get_Value_Integer(fileName, ATLANTIS_ATTRIBUTE, 0, TRUE, groupNode, binary_check, "IsSiliconDep",
					&FunctGroupArray[groupIndex].isSiliconDependant);
			FunctGroupArray[groupIndex].secondNutrientTracerIndex = -1;
			Util_XML_Get_Value_Integer(fileName, ATLANTIS_ATTRIBUTE, 0, TRUE, groupNode, binary_check, "IsAssessed", &FunctGroupArray[groupIndex].isAssessed);
			Util_XML_Get_Value_Double(fileName, ATLANTIS_ATTRIBUTE, 0, TRUE, groupNode, binary_check, "IsCatchGrazer",
					&FunctGroupArray[groupIndex].speciesParams[catcheater_id]);

			/* Is producer */
			FunctGroupArray[groupIndex].isProducer = FALSE;
			if (FunctGroupArray[groupIndex].isVertebrate == FALSE) {

				if (FunctGroupArray[groupIndex].groupType != LAB_DET && FunctGroupArray[groupIndex].groupType != REF_DET
						&& FunctGroupArray[groupIndex].groupType != CARRION)
					FunctGroupArray[groupIndex].isProducer = TRUE;

			}

			/* Check to see if phytoplankton - */
			FunctGroupArray[groupIndex].isWCActiveOnly = FALSE;
			if (FunctGroupArray[groupIndex].habitatType == WC && (FunctGroupArray[groupIndex].groupType == LG_PHY || FunctGroupArray[groupIndex].groupType
					== SM_PHY)) {
				FunctGroupArray[groupIndex].isWCActiveOnly = TRUE;
			}

			if(FunctGroupArray[groupIndex].groupType == REF_DET){
				RefDetIndex = groupIndex;
			}else if(FunctGroupArray[groupIndex].groupType == LAB_DET){
				LabDetIndex = groupIndex;
			}else if(FunctGroupArray[groupIndex].groupType == SED_BACT){
				SedBactIndex = groupIndex;
			}else if(FunctGroupArray[groupIndex].groupType == PL_BACT){
				pelagicBactIndex = groupIndex;
			}else if(FunctGroupArray[groupIndex].groupType == CARRION){
				CarrionIndex = groupIndex;
			}

		}
		xmlXPathFreeObject(groupList);
	}

	xmlFreeDoc(inputDoc);
	/* Shutdown libxml */
	xmlCleanupParser();

	/* Set the habitats of the groups based on the group type */
	//Set_Group_Habitats(bm);


	/* now check that the detritus and bacteria groups have been found */
	if (SedBactIndex == -1)
		quit("ERROR: There must be one sediment bacteria group in your functional group input file.");
	if (pelagicBactIndex == -1)
		quit("ERROR: There must be one pelagic bacteria group in your functional group input file.");
	if (LabDetIndex == -1)
		quit("ERROR: There must be one Labile detritus group in your functional group input file.");
	if (RefDetIndex == -1)
		quit("ERROR: There must be one Refractory detritus group in your functional group input file.");
	if (CarrionIndex == -1)
		quit("ERROR: There must be one Carrion group in your functional group input file.");


	/* Work out the groupAgeType based on number of cohorts */
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isVertebrate == TRUE)
			FunctGroupArray[guild].groupAgeType = AGE_STRUCTURED;
		else {
			if (FunctGroupArray[guild].numCohorts > 1) {
				if(FunctGroupArray[guild].numCohorts > 2){
					quit("ERROR: Invertebrates cannot have more than 2 cohorts adult and juv\n");
				}
				FunctGroupArray[guild].groupAgeType = AGE_STRUCTURED_BIOMASS;
			} else {
				FunctGroupArray[guild].groupAgeType = BIOMASS;
			}
		}
	}

	/* Set the additional flags */
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		FunctGroupArray[guild].isInfauna = FALSE;
		FunctGroupArray[guild].isEpiFauna = FALSE;
		FunctGroupArray[guild].isPrimaryProducer = FALSE;
		FunctGroupArray[guild].isBacteria = FALSE;
		FunctGroupArray[guild].isMicroFauna = FALSE;

		if (FunctGroupArray[guild].isVertebrate == FALSE) {

			/* Cover groups must be in the epibethic layer */
			if(FunctGroupArray[guild].habitatCoeffs[EPIFAUNA] == FALSE && FunctGroupArray[guild].isCover == TRUE){
				quit("ERROR: Cover groups must be active in the epibenthic layer. You have specified %s as a Cover group (isCover) but its not found in the epibenthic layer", FunctGroupArray[guild].groupCode);
			}

			if (FunctGroupArray[guild].groupType == SM_INF || FunctGroupArray[guild].groupType == LG_INF) {
				FunctGroupArray[guild].isInfauna = TRUE;
			}

			if (FunctGroupArray[guild].groupType == SED_EP_FF ||
					FunctGroupArray[guild].groupType == SED_EP_OTHER ||
					FunctGroupArray[guild].groupType	== MOB_EP_OTHER ||
					FunctGroupArray[guild].groupType == PHYTOBEN ||
					FunctGroupArray[guild].groupType == MICROPHTYBENTHOS ||
					FunctGroupArray[guild].groupType == SEAGRASS) {
				FunctGroupArray[guild].isEpiFauna = TRUE;
			}

			/* Set the primary producer flag */
			if (FunctGroupArray[guild].groupType == SM_PHY ||
					FunctGroupArray[guild].groupType == LG_PHY ||
					FunctGroupArray[guild].groupType == PHYTOBEN ||
					FunctGroupArray[guild].groupType == MICROPHTYBENTHOS ||
					FunctGroupArray[guild].groupType == DINOFLAG
					|| FunctGroupArray[guild].groupType == SEAGRASS) {
				FunctGroupArray[guild].isPrimaryProducer = TRUE;
			}

			if (FunctGroupArray[guild].groupType == PL_BACT || FunctGroupArray[guild].groupType == SED_BACT) {
				FunctGroupArray[guild].isBacteria = TRUE;
			}
			/* Set up the macrofauna flags */
			if (FunctGroupArray[guild].groupType == SM_PHY ||
					FunctGroupArray[guild].groupType == LG_PHY ||
					FunctGroupArray[guild].groupType == DINOFLAG ||
					FunctGroupArray[guild].groupType == LG_ZOO ||
					FunctGroupArray[guild].groupType == MED_ZOO ||
					FunctGroupArray[guild].groupType == SM_ZOO ||
					FunctGroupArray[guild].groupType == SM_INF) {
				FunctGroupArray[guild].isMicroFauna = TRUE;
			}
		}

		if(FunctGroupArray[guild].isBacteria == TRUE || FunctGroupArray[guild].isPredator == TRUE )
			FunctGroupArray[guild].isGrazer = TRUE;
		else
			FunctGroupArray[guild].isGrazer = FALSE;



		if(FunctGroupArray[guild].isVertebrate == TRUE){
			FunctGroupArray[guild].diagTol = 2;
		}else{
			if (FunctGroupArray[guild].groupType == CARRION)
				FunctGroupArray[guild].diagTol = 3;
			else if (FunctGroupArray[guild].groupType == SED_EP_OTHER ||
					FunctGroupArray[guild].groupType == MOB_EP_OTHER	||
					FunctGroupArray[guild].groupType == PWN ||
					FunctGroupArray[guild].groupType == CEP ||
					FunctGroupArray[guild].groupType == LG_ZOO ||
					FunctGroupArray[guild].groupType == LG_INF)
				FunctGroupArray[guild].diagTol = 2;
			else
				FunctGroupArray[guild].diagTol = 1;
		}

		FunctGroupArray[guild].isOncePerDt = TRUE;
		if (FunctGroupArray[guild].diagTol < 2)
			FunctGroupArray[guild].isOncePerDt = FALSE;

	}

	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		FunctGroupArray[guild].isMacroFauna = FALSE;
		if (FunctGroupArray[guild].isVertebrate == TRUE || FunctGroupArray[guild].groupType == LG_INF || FunctGroupArray[guild].groupType == CEP
				|| FunctGroupArray[guild].groupType == PWN || FunctGroupArray[guild].groupType == SED_EP_FF || FunctGroupArray[guild].groupType
				== SED_EP_OTHER || FunctGroupArray[guild].groupType == MOB_EP_OTHER) {
			FunctGroupArray[guild].isMacroFauna = TRUE;
		}
	}

	/* Set the isDetritus flag */
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		FunctGroupArray[guild].isDetritus = FALSE;
		if (FunctGroupArray[guild].groupType == LAB_DET || FunctGroupArray[guild].groupType == REF_DET || FunctGroupArray[guild].groupType == CARRION) {
			FunctGroupArray[guild].isDetritus = TRUE;
		}
	}

	/* Check all the counts in the paramIO file are correct */
	count = 0;
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if(FunctGroupArray[guild].isDetritus)
			count++;
	}
	if(count != bm->K_num_detritus){
		quit(
				"Util_Read_Functional_Group_XML: Number of detritus groups specified (%d) in your group definition file %s does not match the K_num_detritus value (%d) in your run file\n",
				count, fileName, bm->K_num_detritus);
	}
	/* now check they are the last groups in the file */
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if(FunctGroupArray[guild].isDetritus)
			if(guild < (bm->K_num_tot_sp - bm->K_num_detritus))
				quit(
						"\nUtil_Read_Functional_Group_XML: The detritus groups most be defined last in your functional group input file %s\n\n", fileName);
	}

	// Allocate the tracer array memory for each functional group.
	for (i = 0; i < bm->K_num_tot_sp; i++) {
		if (FunctGroupArray[i].isVertebrate == TRUE) {
			FunctGroupArray[i].structNTracers = Util_Alloc_Init_1D_Int(FunctGroupArray[i].numCohorts, -1);
			FunctGroupArray[i].resNTracers = Util_Alloc_Init_1D_Int(FunctGroupArray[i].numCohorts, -1);
			FunctGroupArray[i].NumsTracers = Util_Alloc_Init_1D_Int(FunctGroupArray[i].numCohorts, -1);
			FunctGroupArray[i].GrowthTracers = Util_Alloc_Init_1D_Int(FunctGroupArray[i].numCohorts, -1);
			FunctGroupArray[i].EatTracers = Util_Alloc_Init_1D_Int(FunctGroupArray[i].numCohorts, -1);
			FunctGroupArray[i].CatchTracers = Util_Alloc_Init_1D_Int(FunctGroupArray[i].numCohorts, -1);
			FunctGroupArray[i].DiscardTracers = Util_Alloc_Init_1D_Int(FunctGroupArray[i].numCohorts, -1);
			FunctGroupArray[i].totNTracers = Util_Alloc_Init_1D_Int(FunctGroupArray[i].numCohorts, -1);
			FunctGroupArray[i].grow = Util_Alloc_Init_2D_Double(2, FunctGroupArray[i].numCohorts, -1);


		} else {
			FunctGroupArray[i].totNTracers = Util_Alloc_Init_1D_Int(FunctGroupArray[i].numCohorts, -1);
			FunctGroupArray[i].prodnTracers = Util_Alloc_Init_1D_Int(FunctGroupArray[i].numCohorts, -1);
			FunctGroupArray[i].GrazingTracers = Util_Alloc_Init_1D_Int(FunctGroupArray[i].numCohorts, -1);
			FunctGroupArray[i].SP_IRR = 0.0;
			FunctGroupArray[i].Light_Adaptn_TracerID = -1;

			/* Initalise the values in case functional groups are not active */
			FunctGroupArray[i].uptakeDL = 0.0;
			FunctGroupArray[i].uptakeDR = 0.0;
			FunctGroupArray[i].prodnDON = 0.0;

			FunctGroupArray[i].releaseNH = Util_Alloc_Init_1D_Double(FunctGroupArray[i].numCohorts, 0.0);
			FunctGroupArray[i].uptakeNH = Util_Alloc_Init_1D_Double(FunctGroupArray[i].numCohorts, 0.0);
			FunctGroupArray[i].prodnDR = Util_Alloc_Init_1D_Double(FunctGroupArray[i].numCohorts, 0.0);
			FunctGroupArray[i].prodnDL = Util_Alloc_Init_1D_Double(FunctGroupArray[i].numCohorts, 0.0);
			FunctGroupArray[i].growth = Util_Alloc_Init_1D_Double(FunctGroupArray[i].numCohorts, 0.0);
			FunctGroupArray[i].mortality = Util_Alloc_Init_1D_Double(FunctGroupArray[i].numCohorts, 0.0);
			FunctGroupArray[i].grazing = Util_Alloc_Init_1D_Double(FunctGroupArray[i].numCohorts, 0.0);
			FunctGroupArray[i].lysis = Util_Alloc_Init_1D_Double(FunctGroupArray[i].numCohorts, 0.0);
			FunctGroupArray[i].sn = Util_Alloc_Init_1D_Double(FunctGroupArray[i].numCohorts, 0.0);
			FunctGroupArray[i].transDR = Util_Alloc_Init_1D_Double(FunctGroupArray[i].numCohorts, 0.0);
		}

		if (FunctGroupArray[i].isMobile) {
			FunctGroupArray[i].distrib_VERTICAL = Util_Alloc_Init_3D_Double(2, bm->wcnz, 2, 0.0);
		}

		/* Allocate memory to store amount of this  group caught and discarded by each fishery */
		FunctGroupArray[i].CaughtByFisheryTracers = Util_Alloc_Init_1D_Int(bm->K_num_fisheries, 0);
		FunctGroupArray[i].DiscardedByFisheryTracers = Util_Alloc_Init_1D_Int(bm->K_num_fisheries, 0);

		FunctGroupArray[i].C_T15 = Util_Alloc_Init_1D_Double(FunctGroupArray[i].numCohorts, 0.0);
		FunctGroupArray[i].C_T15_per_day = Util_Alloc_Init_1D_Double(FunctGroupArray[i].numCohorts, 0.0);
		FunctGroupArray[i].SP_C = Util_Alloc_Init_1D_Double(FunctGroupArray[i].numCohorts, 0.0);
		FunctGroupArray[i].SP_C_per_day = Util_Alloc_Init_1D_Double(FunctGroupArray[i].numCohorts, 0.0);
		FunctGroupArray[i].mum_T15 = Util_Alloc_Init_1D_Double(FunctGroupArray[i].numCohorts, 0.0);
		FunctGroupArray[i].mum_T15_per_day = Util_Alloc_Init_1D_Double(FunctGroupArray[i].numCohorts, 0.0);
		FunctGroupArray[i].mum = Util_Alloc_Init_1D_Double(FunctGroupArray[i].numCohorts, 0.0);
		FunctGroupArray[i].scaled_mum = Util_Alloc_Init_1D_Double(FunctGroupArray[i].numCohorts, 0.0);
		FunctGroupArray[i].mum_per_day = Util_Alloc_Init_1D_Double(FunctGroupArray[i].numCohorts, 0.0);
		FunctGroupArray[i].CLEAR = Util_Alloc_Init_1D_Double(FunctGroupArray[i].numCohorts, 0.0);
		FunctGroupArray[i].GrazeLive = Util_Alloc_Init_1D_Double(FunctGroupArray[i].numCohorts, 0.0);
		FunctGroupArray[i].dead = Util_Alloc_Init_1D_Double(FunctGroupArray[i].numCohorts, 0.0);
		FunctGroupArray[i].deadGlobal = Util_Alloc_Init_1D_Double(FunctGroupArray[i].numCohorts, 0.0);

		FunctGroupArray[i].preyEaten = Util_Alloc_Init_2D_Double(3, FunctGroupArray[i].numCohorts, 0.0);
		FunctGroupArray[i].preyEatenGlobal = Util_Alloc_Init_3D_Double(3, 3, FunctGroupArray[i].numCohorts, 0.0);


		switch (FunctGroupArray[i].groupAgeType) {
		case AGE_STRUCTURED:
			FunctGroupArray[i].cohortSpeciesParams = Util_Alloc_Init_2D_Double(cohortDepParams, 2, 0.0);
			FunctGroupArray[i].pSPEat = Util_Alloc_Init_3D_Double(3, bm->K_num_tot_sp, 1, 0.0);
			FunctGroupArray[i].FSPB = Util_Alloc_Init_1D_Double(FunctGroupArray[i].numCohorts, 0.0);
			//TODO: Should really only allocate this is we are scaling - not really used yet?
			FunctGroupArray[i].scaled_FSPB = Util_Alloc_Init_1D_Double(FunctGroupArray[i].numCohorts, 0.0);
			FunctGroupArray[i].AGEnewden = Util_Alloc_Init_3D_Double(ncells, nlayer, FunctGroupArray[i].numCohorts, 0.0);
			FunctGroupArray[i].agingVERT = Util_Alloc_Init_3D_Double(3, nstock, FunctGroupArray[i].numCohorts, 0.0);
			FunctGroupArray[i].SizeDiscard = Util_Alloc_Init_3D_Double(bm->nbox, bm->K_num_fisheries, FunctGroupArray[i].numCohorts, 0.0);
			FunctGroupArray[i].SizeCaught = Util_Alloc_Init_3D_Double(bm->nbox, bm->K_num_fisheries, FunctGroupArray[i].numCohorts, 0.0);
			break;
		case AGE_STRUCTURED_BIOMASS:
			FunctGroupArray[i].cohortSpeciesParams = Util_Alloc_Init_2D_Double(cohortDepParams, FunctGroupArray[i].numCohorts, 0.0);
			FunctGroupArray[i].pSPEat = Util_Alloc_Init_3D_Double(3, bm->K_num_tot_sp, FunctGroupArray[i].numCohorts, 0.0);

			/* Initialise invertebrate cohort sizes */
			FunctGroupArray[i].INVpopratio = Util_Alloc_Init_2D_Double(FunctGroupArray[i].numCohorts, FunctGroupArray[i].numCohorts, 1.0
					/ (FunctGroupArray[i].numCohorts + small_num));
			FunctGroupArray[i].tempINVpopratio = Util_Alloc_Init_2D_Double(invert_reprod_prm, FunctGroupArray[i].numCohorts, 0.0);
			FunctGroupArray[i].SpawnNow = Util_Alloc_Init_1D_Int(FunctGroupArray[i].numCohorts, 0.0);
			FunctGroupArray[i].AgeNow = Util_Alloc_Init_1D_Int(FunctGroupArray[i].numCohorts, 0.0);

			break;
		case BIOMASS:
			FunctGroupArray[i].cohortSpeciesParams = Util_Alloc_Init_2D_Double(cohortDepParams, 1, 0.0);
			FunctGroupArray[i].pSPEat = Util_Alloc_Init_3D_Double(3, bm->K_num_tot_sp, 1, 0.0);
			break;
		}
	}

	/* Add the DIN groupCode */
	strcpy(FunctGroupArray[bm->K_num_tot_sp].groupCode, "DIN");

#ifdef ORIGINAL_GROUP_ORDER

	groupEatOrder = Util_Alloc_Init_1D_Int(bm->K_num_tot_sp, -1);
	groupMovementOrder = Util_Alloc_Init_1D_Int(bm->K_num_tot_sp, -1);
	TLorder2 = Util_Alloc_Init_1D_Int(bm->K_num_tot_sp, -1);
	TLorder3 = Util_Alloc_Init_1D_Int(bm->K_num_tot_sp, -1);
	wcOrder = Util_Alloc_Init_1D_Int(bm->K_num_tot_sp, -1);
	sedOrder = Util_Alloc_Init_1D_Int(bm->K_num_tot_sp, -1);
	epiOrder = Util_Alloc_Init_1D_Int(bm->K_num_tot_sp, -1);


	/* count the number of vert species */
	for(i = 0; i < bm->K_num_tot_sp; i++){
		if(FunctGroupArray[i].isVertebrate == TRUE)
			vertCount++;
	}
	eatIndex = vertCount;
	groupMovementOrder[eatIndex++] = PLguild_id;
	groupMovementOrder[eatIndex++] = ZGguild_id;
	groupMovementOrder[eatIndex++] = ZLguild_id;
	groupMovementOrder[eatIndex++] = ZMguild_id;
	groupMovementOrder[eatIndex++] = ZSguild_id;
	groupMovementOrder[eatIndex++] = CEPguild_id;
	groupMovementOrder[eatIndex++] = PWNguild_id;
	groupMovementOrder[eatIndex++] = BOguild_id;
	groupMovementOrder[eatIndex++] = BDguild_id;
	groupMovementOrder[eatIndex++] = BCguild_id;
	groupMovementOrder[eatIndex++] = BGguild_id;
	groupMovementOrder[eatIndex++] = BFSguild_id;
	groupMovementOrder[eatIndex++] = BFFguild_id;
	groupMovementOrder[eatIndex++] = BFDguild_id;
	groupMovementOrder[eatIndex++] = BMSguild_id;
	groupMovementOrder[eatIndex++] = BMLguild_id;
	groupMovementOrder[eatIndex++] = BMDguild_id;
	groupMovementOrder[eatIndex++] = SGguild_id;
	groupMovementOrder[eatIndex++] = MAguild_id;
	groupMovementOrder[eatIndex++] = MBguild_id;
	groupMovementOrder[eatIndex++] = DLguild_id;
	groupMovementOrder[eatIndex++] = DCguild_id;

	eatIndex = 0;
	setInvertTypeEatIndex(bm, LG_PHY, &eatIndex);
	setInvertTypeEatIndex(bm, DINOFLAG, &eatIndex);
	setInvertTypeEatIndex(bm, SM_PHY, &eatIndex);
	setInvertTypeEatIndex(bm, SM_ZOO, &eatIndex);
	groupEatOrder[eatIndex++] = ZMguild_id;
	groupEatOrder[eatIndex++] = ZLguild_id;
	groupEatOrder[eatIndex++] = ZGguild_id;

	setInvertTypeEatIndex(bm, CEP, &eatIndex);
	setInvertTypeEatIndex(bm, PWN, &eatIndex);
	setInvertTypeEatIndex(bm, PL_BACT, &eatIndex);
	setInvertTypeEatIndex(bm, SED_BACT, &eatIndex);
	setInvertTypeEatIndex(bm, SM_INF, &eatIndex);
	setInvertTypeEatIndex(bm, LG_INF, &eatIndex);
	setInvertTypeEatIndex(bm, SED_EP_FF, &eatIndex);
	setInvertTypeEatIndex(bm, SED_EP_OTHER, &eatIndex);
	groupEatOrder[eatIndex++] = BMSguild_id;
	groupEatOrder[eatIndex++] = BMLguild_id;
	groupEatOrder[eatIndex++] = BMDguild_id;

	groupEatOrder[eatIndex++] = MAguild_id;
	groupEatOrder[eatIndex++] = SGguild_id;
	groupEatOrder[eatIndex++] = MBguild_id;

	setInvertTypeEatIndex(bm, LAB_DET, &eatIndex);
	setInvertTypeEatIndex(bm, CARRION, &eatIndex);
	setInvertTypeEatIndex(bm, REF_DET, &eatIndex);
	//	for(i = 0; i < bm->K_num_tot_sp; i++){
	//		printf("groupEatOrder[%d] = %d\n", i, groupEatOrder[i]);
	//		printf("groupMovementOrder[%d] = %d\n", i, groupMovementOrder[i]);
	//	}
	eatIndex = 0;
	wcOrder[eatIndex++] = MBguild_id;
	wcOrder[eatIndex++] = PLguild_id;
	wcOrder[eatIndex++] = PSguild_id;
	wcOrder[eatIndex++] = DFguild_id;
	wcOrder[eatIndex++] = ZSguild_id;
	wcOrder[eatIndex++] = ZMguild_id;
	wcOrder[eatIndex++] = ZLguild_id;
	wcOrder[eatIndex++] = ZGguild_id;
	wcOrder[eatIndex++] = CEPguild_id;
	wcOrder[eatIndex++] = PWNguild_id;
	wcOrder[eatIndex++] = DLguild_id;
	wcOrder[eatIndex++] = DRguild_id;

	for (guild = 0; guild < bm->K_num_tot_sp; guild++)
		if (FunctGroupArray[guild].groupAgeType == AGE_STRUCTURED)
			wcOrder[eatIndex++] = guild;
	wcOrder[eatIndex++] = PBguild_id;
	wcOrder[eatIndex++] = DCguild_id;

	for (i = eatIndex; i < bm->K_num_tot_sp; i++)
		wcOrder[eatIndex++] = -1;

	eatIndex = 0;
	sedOrder[eatIndex++] = MBguild_id;
	sedOrder[eatIndex++] = PLguild_id;
	sedOrder[eatIndex++] = PSguild_id;
	sedOrder[eatIndex++] = DFguild_id;
	sedOrder[eatIndex++] = BOguild_id;
	sedOrder[eatIndex++] = BDguild_id;
	sedOrder[eatIndex++] = BCguild_id;
	sedOrder[eatIndex++] = BBguild_id;
	sedOrder[eatIndex++] = DLguild_id;
	sedOrder[eatIndex++] = DRguild_id;
	sedOrder[eatIndex++] = DCguild_id;

	for (i = eatIndex; i < bm->K_num_tot_sp; i++)
		sedOrder[eatIndex++] = -1;

	eatIndex = 0;
	epiOrder[eatIndex++] = MAguild_id;
	epiOrder[eatIndex++] = SGguild_id;
	epiOrder[eatIndex++] = BFSguild_id;
	epiOrder[eatIndex++] = BFFguild_id;
	epiOrder[eatIndex++] = BFDguild_id;
	epiOrder[eatIndex++] = BMLguild_id;
	epiOrder[eatIndex++] = BMSguild_id;
	epiOrder[eatIndex++] = BMDguild_id;
	epiOrder[eatIndex++] = BGguild_id;
	epiOrder[eatIndex++] = CEPguild_id;
	epiOrder[eatIndex++] = PWNguild_id;
	for (guild = 0; guild < bm->K_num_tot_sp; guild++)
		if (FunctGroupArray[guild].groupAgeType == AGE_STRUCTURED)
			epiOrder[eatIndex++] = guild;

	for (i = eatIndex; i < bm->K_num_tot_sp; i++)
		epiOrder[eatIndex++] = -1;


//	for(i = 0; i < bm->K_num_tot_sp; i++){
//		wcOrder[i] = i;
//		//sedOrder[i] = i;
//		//epiOrder[i] = i;
//	}

	/*
	 * #define PLinv_id 0
	 #define DFinv_id 1
	 #define PSinv_id 2
	 #define ZSinv_id 3
	 #define ZMinv_id 4
	 #define ZLinv_id 5
	 #define ZGinv_id 6
	 #define CEPinv_id 7
	 #define PWNinv_id 8
	 #define PBinv_id 9
	 #define BBinv_id 10
	 #define BOinv_id 11
	 #define BDinv_id 12
	 #define BCinv_id 13
	 #define BFSinv_id 14
	 #define BFFinv_id 15
	 #define BFDinv_id 16
	 #define BGinv_id 17
	 #define BMSinv_id 18
	 #define BMLinv_id 19
	 #define BMDinv_id 20

	 #define PLpred_id 0
	 #define DFpred_id 1
	 #define PSpred_id 2
	 #define ZSpred_id 3
	 #define ZMpred_id 4
	 #define ZLpred_id 5
	 #define ZGpred_id 6
	 #define CEPpred_id 7
	 #define PWNpred_id 8
	 #define BDpred_id 9
	 #define BCpred_id 10
	 #define BFSpred_id 11
	 #define BFFpred_id 12
	 #define BFDpred_id 13
	 #define BGpred_id 14
	 #define BMSpred_id 15
	 #define BMLpred_id 16
	 #define BMDpred_id 17
	 #define MApred_id 18
	 #define MBpred_id 19
	 #define SGpred_id 20

	 */
	eatIndex = 0;

	//	TLorder[PLguild_id] = eatIndex++;
	//	TLorder[DFguild_id] = eatIndex++;
	//	TLorder[PSguild_id] = eatIndex++;
	//	TLorder[ZSguild_id] = eatIndex++;
	//	TLorder[ZMguild_id] = eatIndex++;
	//	TLorder[ZLguild_id] = eatIndex++;
	//	TLorder[ZGguild_id] = eatIndex++;
	//	TLorder[CEPguild_id] = eatIndex++;
	//	TLorder[PWNguild_id] = eatIndex++;
	//	TLorder[BDguild_id] = eatIndex++;
	//	TLorder[BCguild_id] = eatIndex++;
	//	TLorder[BFSguild_id] = eatIndex++;
	//	TLorder[BFFguild_id] = eatIndex++;
	//	TLorder[BFDguild_id] = eatIndex++;
	//	TLorder[BGguild_id] = eatIndex++;
	//	TLorder[BMSguild_id] = eatIndex++;
	//	TLorder[BMLguild_id] = eatIndex++;
	//	TLorder[BMDguild_id] = eatIndex++;
	//	TLorder[MAguild_id] = eatIndex++;
	//	TLorder[MBguild_id] = eatIndex++;
	//	TLorder[SGguild_id] = eatIndex++;
	//
	//	for (i = 0; i < bm->K_num_vert_sp; i++) {
	//		TLorder[i] = eatIndex++;
	//	}
	//
	//	TLorder[DLguild_id] = eatIndex++;
	//	TLorder[DRguild_id] = eatIndex++;
	//	TLorder[DCguild_id] = eatIndex++;

	eatIndex = 0;
	TLorder2[eatIndex++] = PLguild_id;
	TLorder2[eatIndex++] = DFguild_id;
	TLorder2[eatIndex++] = PSguild_id;
	TLorder2[eatIndex++] = ZSguild_id;
	TLorder2[eatIndex++] = ZMguild_id;
	TLorder2[eatIndex++] = ZLguild_id;
	TLorder2[eatIndex++] = ZGguild_id;
	TLorder2[eatIndex++] = CEPguild_id;
	TLorder2[eatIndex++] = PWNguild_id;
	TLorder2[eatIndex++] = BDguild_id;
	TLorder2[eatIndex++] = BCguild_id;
	TLorder2[eatIndex++] = BFSguild_id;
	TLorder2[eatIndex++] = BFFguild_id;
	TLorder2[eatIndex++] = BFDguild_id;
	TLorder2[eatIndex++] = BGguild_id;
	TLorder2[eatIndex++] = BMSguild_id;
	TLorder2[eatIndex++] = BMLguild_id;
	TLorder2[eatIndex++] = BMDguild_id;
	TLorder2[eatIndex++] = MAguild_id;
	TLorder2[eatIndex++] = MBguild_id;
	TLorder2[eatIndex++] = SGguild_id;

	for (i = 0; i < bm->K_num_vert_sp; i++) {
		TLorder2[eatIndex++] = i;
	}
	TLorder2[eatIndex++] = DLguild_id;
	TLorder2[eatIndex++] = DRguild_id;
	TLorder2[eatIndex++] = DCguild_id;

	eatIndex = 0;

	for (i = 0; i < bm->K_num_tot_sp; i++) {
		if (FunctGroupArray[i].isVertebrate == FALSE && FunctGroupArray[i].isDetritus == FALSE) {
			TLorder3[eatIndex++] = i;
		}
	}

	for (i = 0; i < bm->K_num_tot_sp; i++) {
		if (FunctGroupArray[i].isVertebrate == TRUE) {
			TLorder3[eatIndex++] = i;
		}
	}

	for (i = 0; i < bm->K_num_tot_sp; i++) {
		if (FunctGroupArray[i].isDetritus == TRUE) {
			TLorder3[eatIndex++] = i;
		}
	}

#endif
	/* Setup the cover indices */
	Setup_Cover_Groups(bm, llogfp);

	//quit("");
	return TRUE;
}

/**
 *\brief Free up the functGroupArray memory.
 *
 *	Frees up each of the tracer arrays and then the functGroupArray array.
 */
void Free_Functional_Group_Memory(MSEBoxModel *bm) {
	int i;

	for (i = 0; i < bm->K_num_tot_sp; i++) {
		if (FunctGroupArray[i].isVertebrate == TRUE) {
			i_free1d(FunctGroupArray[i].structNTracers);
			i_free1d(FunctGroupArray[i].resNTracers);
			i_free1d(FunctGroupArray[i].NumsTracers);
			i_free1d(FunctGroupArray[i].GrowthTracers);
			i_free1d(FunctGroupArray[i].EatTracers);
			i_free1d(FunctGroupArray[i].CatchTracers);
			i_free1d(FunctGroupArray[i].DiscardTracers);
			i_free1d(FunctGroupArray[i].totNTracers);
			free2d(FunctGroupArray[i].grow);
		} else {
			i_free1d(FunctGroupArray[i].totNTracers);
			i_free1d(FunctGroupArray[i].prodnTracers);
			i_free1d(FunctGroupArray[i].GrazingTracers);
			free1d(FunctGroupArray[i].releaseNH);
			free1d(FunctGroupArray[i].uptakeNH);
			free1d(FunctGroupArray[i].prodnDR);
			free1d(FunctGroupArray[i].prodnDL);
			free1d(FunctGroupArray[i].growth);
			free1d(FunctGroupArray[i].mortality);
			free1d(FunctGroupArray[i].grazing);
			free1d(FunctGroupArray[i].lysis);
			free1d(FunctGroupArray[i].sn);
			free1d(FunctGroupArray[i].transDR);
			//free(FunctGroupArray[i].invertProps);
		}
		i_free1d(FunctGroupArray[i].CaughtByFisheryTracers);
		i_free1d(FunctGroupArray[i].DiscardedByFisheryTracers);

		free1d(FunctGroupArray[i].speciesParams);
		free1d(FunctGroupArray[i].C_T15);
		free1d(FunctGroupArray[i].C_T15_per_day);
		free1d(FunctGroupArray[i].SP_C_per_day);
		free1d(FunctGroupArray[i].SP_C);
		free1d(FunctGroupArray[i].mum_T15);
		free1d(FunctGroupArray[i].mum_T15_per_day);
		free1d(FunctGroupArray[i].mum);
		free1d(FunctGroupArray[i].scaled_mum);
		free1d(FunctGroupArray[i].mum_per_day);
		free1d(FunctGroupArray[i].CLEAR);
		free1d(FunctGroupArray[i].GrazeLive);
		free1d(FunctGroupArray[i].dead);
		free1d(FunctGroupArray[i].deadGlobal);

		free2d(FunctGroupArray[i].preyEaten);
		free3d(FunctGroupArray[i].preyEatenGlobal);



		if (FunctGroupArray[i].isMobile) {
			free3d(FunctGroupArray[i].distrib_VERTICAL);
		}

		/* Free the group type dependant arrays */
		switch (FunctGroupArray[i].groupAgeType) {
		case AGE_STRUCTURED:
			free2d(FunctGroupArray[i].cohortSpeciesParams);
			free3d(FunctGroupArray[i].pSPEat);
			free1d(FunctGroupArray[i].FSPB);
			free1d(FunctGroupArray[i].scaled_FSPB);
			free3d(FunctGroupArray[i].AGEnewden);
			free3d(FunctGroupArray[i].agingVERT);
			free3d(FunctGroupArray[i].SizeDiscard);
			free3d(FunctGroupArray[i].SizeCaught);
			free4d(FunctGroupArray[i].boxVERTpopratio);

			break;
		case AGE_STRUCTURED_BIOMASS:
			free2d(FunctGroupArray[i].cohortSpeciesParams);
			free3d(FunctGroupArray[i].pSPEat);
			free2d(FunctGroupArray[i].INVpopratio);
			free2d(FunctGroupArray[i].tempINVpopratio);

			i_free1d(FunctGroupArray[i].SpawnNow);
			i_free1d(FunctGroupArray[i].AgeNow);

			break;
		case BIOMASS:
			free2d(FunctGroupArray[i].cohortSpeciesParams);
			free3d(FunctGroupArray[i].pSPEat);
			break;
		}

	}

	free(FunctGroupArray);

#ifdef ORIGINAL_GROUP_ORDER
	i_free1d(groupEatOrder);
	i_free1d(groupMovementOrder);
	//i_free1d(TLorder);
	i_free1d(TLorder2);
	i_free1d(TLorder3);
	i_free1d(wcOrder);
	i_free1d(sedOrder);
	i_free1d(epiOrder);
#endif
}

void Output_Tracer_Arrays(MSEBoxModel *bm, FILE *fp) {
	int i, cohort;

	for (i = 0; i < bm->K_num_tot_sp; i++) {
		if (FunctGroupArray[i].isVertebrate == TRUE) {
			for (cohort = 0; cohort < FunctGroupArray[i].numCohorts; cohort++)
				fprintf(fp, "FunctGroupArray[%d].totNTracers = %d\n", i, FunctGroupArray[i].totNTracers[cohort]);

			for (cohort = 0; cohort < FunctGroupArray[i].numCohorts; cohort++)
				fprintf(fp, "FunctGroupArray[%d].structNTracers = %d\n", i, FunctGroupArray[i].structNTracers[cohort]);

			for (cohort = 0; cohort < FunctGroupArray[i].numCohorts; cohort++)
				fprintf(fp, "FunctGroupArray[%d].resNTracers = %d\n", i, FunctGroupArray[i].resNTracers[cohort]);

			for (cohort = 0; cohort < FunctGroupArray[i].numCohorts; cohort++)
				fprintf(fp, "FunctGroupArray[%d].NumsTracers = %d\n", i, FunctGroupArray[i].NumsTracers[cohort]);

			for (cohort = 0; cohort < FunctGroupArray[i].numCohorts; cohort++)
				fprintf(fp, "FunctGroupArray[%d].GrowthTracers = %d\n", i, FunctGroupArray[i].GrowthTracers[cohort]);

			for (cohort = 0; cohort < FunctGroupArray[i].numCohorts; cohort++)
				fprintf(fp, "FunctGroupArray[%d].EatTracers = %d\n", i, FunctGroupArray[i].EatTracers[cohort]);

			for (cohort = 0; cohort < FunctGroupArray[i].numCohorts; cohort++)
				fprintf(fp, "FunctGroupArray[%d].CatchTracers = %d\n", i, FunctGroupArray[i].CatchTracers[cohort]);

			for (cohort = 0; cohort < FunctGroupArray[i].numCohorts; cohort++)
				fprintf(fp, "FunctGroupArray[%d].DiscardTracers = %d\n", i, FunctGroupArray[i].DiscardTracers[cohort]);
		} else {
			for (cohort = 0; cohort < FunctGroupArray[i].numCohorts; cohort++) {
				fprintf(fp, "FunctGroupArray[%d].totNTracers = %d\n", i, FunctGroupArray[i].totNTracers[cohort]);
			}

			for (cohort = 0; cohort < FunctGroupArray[i].numCohorts; cohort++) {
				fprintf(fp, "FunctGroupArray[%d].prodnTracers = %d\n", i, FunctGroupArray[i].prodnTracers[cohort]);
			}

			for (cohort = 0; cohort < FunctGroupArray[i].numCohorts; cohort++) {
				fprintf(fp, "FunctGroupArray[%d].GrazingTracers = %d\n", i, FunctGroupArray[i].GrazingTracers[cohort]);
			}

		}
	}
}

/**
 * \brief Setup the cover indices of the reef, flat, soft and canyon.
 *
 * These are calculated based on the number of cover groups that are in the functional group definition file.
 */
void Setup_Cover_Groups(MSEBoxModel *bm, FILE *llogfp) {
	int sp;
	int coverIndex = 0;

	for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
		if (FunctGroupArray[sp].isCover == TRUE) {
			FunctGroupArray[sp].coverID = coverIndex;
			coverIndex++;
		}
	}
	bm->REEFcover_id = coverIndex;
	coverIndex++;
	bm->FLATcover_id = coverIndex;
	coverIndex++;
	bm->SOFTcover_id = coverIndex;
	coverIndex++;
	bm->CANYONcover_id = coverIndex;

	if(bm->K_num_cover_types != coverIndex + 1){
		quit("Setup_Cover_Groups. Incorrect value in your run input file for 'K_num_cover_types'. There are %d cover types defined in your functional group definition file.\n", (coverIndex + 1));
	}
}


///**
// *	\brief Set the function pointers for the biologicalProcessFunction function for each functional group
// *	type.
// *
// *
// *
// */
//static void Set_Group_Habitats(MSEBoxModel *bm) {
//	int guild;
//
//	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
//		FunctGroupArray[guild].habitatCoeffs[WC] = 0;
//		FunctGroupArray[guild].habitatCoeffs[SED] = 0;
//		FunctGroupArray[guild].habitatCoeffs[EPIFAUNA] = 0;
//
//		switch (FunctGroupArray[guild].groupType) {
//		case BIRD:
//		case MAMMAL:
//		case SHARK:
//		case FISH:
//		case CEP:
//		case PWN:
//		case LG_ZOO:
//		case SM_ZOO:
//		case MED_ZOO:
//		case PL_BACT:
//			FunctGroupArray[guild].habitatType = WC;
//			FunctGroupArray[guild].habitatCoeffs[WC] = 1;
//			break;
//		case DINOFLAG:
//		case LG_PHY:
//		case SM_PHY:
//		case LAB_DET:
//		case REF_DET:
//		case CARRION:
//			FunctGroupArray[guild].habitatType = WC;
//			FunctGroupArray[guild].habitatCoeffs[WC] = 1;
//			FunctGroupArray[guild].habitatCoeffs[SED] = 1;
//			break;
//
//		case SED_EP_FF:
//		case MOB_EP_OTHER:
//		case SED_EP_OTHER:
//		case PHYTOBEN:
//		case SEAGRASS:
//			FunctGroupArray[guild].habitatType = EPIFAUNA;
//			FunctGroupArray[guild].habitatCoeffs[EPIFAUNA] = 1;
//			break;
//
//		case LG_INF:
//		case SM_INF:
//		case SED_BACT:
//			FunctGroupArray[guild].habitatType = SED;
//			FunctGroupArray[guild].habitatCoeffs[SED] = 1;
//			break;
//
//		case MICROPHTYBENTHOS:
//			FunctGroupArray[guild].habitatType = SED;
//			FunctGroupArray[guild].habitatCoeffs[WC] = 1;
//			FunctGroupArray[guild].habitatCoeffs[SED] = 1;
//			FunctGroupArray[guild].habitatCoeffs[EPIFAUNA] = 1;
//
//			break;
//		default:
//			quit("%d is not a recognised invertebrate type\n", FunctGroupArray[guild].groupType);
//
//		}
//	}
//}
