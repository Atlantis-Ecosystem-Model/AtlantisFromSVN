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
#include "convertXML.h"
#include <atlantisutil.h>
#include <atTracer.h>

invertTypesStruct invertTypes[] =
	{
		{ LG_PHY, "LG_PHY" },
		{ SM_PHY, "SM_PHY" },
		{ SM_ZOO, "SM_ZOO" },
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

void checkFGValue(char *code, int value, int min, int max) {
	// Check that this value is within the expected range.
	if (value < min || value > max) {
		quit("Index %d of %s is outside the allowed range of %d - %d\n", value, code, min, max);
	}
}

void setInvertTypeEatIndex(MSEBoxModel *bm, INVERT_TYPES invert_type, int *index) {
	int sp;

	for (sp = 0; sp < bm->K_num_tot_sp; sp++) {
		if (FunctGroupArray[sp].invert_type == invert_type) {
			groupEatOrder[*index] = sp;
			(*index)++;
		}
	}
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
	char varStr[200];
	int j, i;
	int guild;
	int eatIndex = 0;

	if (strstr(fileName, ".csv") != NULL) {
		fprintf(
				stderr,
				"\n\nERROR. Util_Read_Functional_Group_XML: Trying to read in the functional group information from a csv file. This should now be read in from an XML input file\n\n");
		Usage();
		exit(-1);
	}

	FunctGroupArray = (FunctionalGroupStruct *) malloc(sizeof(FunctionalGroupStruct) * (bm->K_num_tot_sp + 1));
	groupEatOrder = AllocInit1DArrayInt(bm->K_num_tot_sp, 0);
	groupMovementOrder = AllocInit1DArrayInt(bm->K_num_tot_sp, 0);
	wcOrder = AllocInit1DArrayInt(bm->K_num_tot_sp, 0);
	sedOrder = AllocInit1DArrayInt(bm->K_num_tot_sp, 0);
	epiOrder = AllocInit1DArrayInt(bm->K_num_tot_sp, 0);

	inputDoc = xmlReadFile(fileName, NULL, 0);
	if (!inputDoc) {
		fprintf(
				stderr,
				"\n\nERROR. Util_Read_Functional_Group_XML: Failed to open functional group input file %s\nThis may be because the file does not exist or it may not be valid XML.\n", fileName);
		exit(-1);

	}

	/* Read in each of the functional groups */
	groupList = getAtlantisXMLNodeList(ATLANTIS_ATTRIBUTE_SUB_GROUP, inputDoc->children, "FunctionalGroup");

	if (groupList && groupList->nodesetval->nodeNr > 0) {

		/* Check the number of groups match the values in the run input file*/
		numGroups = groupList->nodesetval->nodeNr;
		if (numGroups != bm->K_num_tot_sp) {
			warn(
					"Util_Read_Functional_Group_XML: Number of groups specified (%d) in your group defintion file %s does not match the K_num_tot_sp value in your run file\n",
					numGroups, fileName, bm->K_num_tot_sp);
		}

		/* Now read in the groups. */
		for (groupIndex = 0; groupIndex < numGroups; groupIndex++) {
			groupNode = groupList->nodesetval->nodeTab[groupIndex];

			readXMLStringValue(ATLANTIS_ATTRIBUTE, TRUE, groupNode, "GroupCode", FunctGroupArray[groupIndex].groupCode);
			readXMLStringValue(ATLANTIS_ATTRIBUTE, TRUE, groupNode, "Name", FunctGroupArray[groupIndex].name);
			readXMLStringValue(ATLANTIS_ATTRIBUTE, TRUE, groupNode, "DiagName", FunctGroupArray[groupIndex].diagName);
			readXMLStringValue(ATLANTIS_ATTRIBUTE, TRUE, groupNode, "LongName", FunctGroupArray[groupIndex].fullName);
			// readXMLValueInteger(ATLANTIS_ATTRIBUTE, 0, TRUE, indicatorNode, integer_check, "IndicatorLocation", &bm->atCLAMLinkModule->indicators[indicatorID].indicatorLocation);

			readXMLValueInteger(ATLANTIS_ATTRIBUTE, 0, TRUE, groupNode, integer_check, "DiagTol", &FunctGroupArray[groupIndex].diagTol);
			// Set whether only executed once per timestep - for calculating total natural mortality (M) estimates
			FunctGroupArray[groupIndex].isOncePerDt = TRUE;
			if (FunctGroupArray[groupIndex].diagTol < 2)
				FunctGroupArray[groupIndex].isOncePerDt = FALSE;

			//readXMLValueInteger(ATLANTIS_ATTRIBUTE, 0, TRUE, groupNode, binary_check, "IsVertebrate", &FunctGroupArray[groupIndex].isVertebrate);
			readXMLValueInteger(ATLANTIS_ATTRIBUTE, 0, TRUE, groupNode, integer_check, "NumCohorts", &FunctGroupArray[groupIndex].numCohorts);

			/* See if this is the max number of cohorts so far */
			bm->K_num_max_cohort = max(bm->K_num_max_cohort, FunctGroupArray[groupIndex].numCohorts );

			readXMLValueInteger(ATLANTIS_ATTRIBUTE, 0, TRUE, groupNode, binary_check, "VerticallyMigrates", &FunctGroupArray[groupIndex].isMobile);
			readXMLValueInteger(ATLANTIS_ATTRIBUTE, 0, TRUE, groupNode, binary_check, "HorizontallyMigrates", &FunctGroupArray[groupIndex].sp_geo_move);
			readXMLValueInteger(ATLANTIS_ATTRIBUTE, 0, TRUE, groupNode, integer_check, "HabitatPreference", (int *) &FunctGroupArray[groupIndex].habitat_type);
			readXMLValueInteger(ATLANTIS_ATTRIBUTE, 0, TRUE, groupNode, binary_check, "FoundInWC", &FunctGroupArray[groupIndex].habitatCoeffs[WC]);
			readXMLValueInteger(ATLANTIS_ATTRIBUTE, 0, TRUE, groupNode, binary_check, "FoundInSED", &FunctGroupArray[groupIndex].habitatCoeffs[SED]);
			readXMLValueInteger(ATLANTIS_ATTRIBUTE, 0, TRUE, groupNode, binary_check, "FoundInEPI", &FunctGroupArray[groupIndex].habitatCoeffs[EPIFAUNA]);
			readXMLValueInteger(ATLANTIS_ATTRIBUTE, 0, TRUE, groupNode, binary_check, "IsFished", &FunctGroupArray[groupIndex].isFished);
			readXMLValueInteger(ATLANTIS_ATTRIBUTE, 0, TRUE, groupNode, binary_check, "IsImpacted", &FunctGroupArray[groupIndex].isImpacted);
			readXMLValueInteger(ATLANTIS_ATTRIBUTE, 0, TRUE, groupNode, binary_check, "IsTAC", &FunctGroupArray[groupIndex].isTAC);
			readXMLStringValue(ATLANTIS_ATTRIBUTE, TRUE, groupNode, "GroupType", varStr);

			/* Find the correct invert type */
			FunctGroupArray[groupIndex].invert_type = -1;
			for (j = 0; j < (int) (sizeof(invertTypes) / sizeof(invertTypesStruct)); j++) {
				if (strcmp(varStr, invertTypes[j].str) == 0) {
					FunctGroupArray[groupIndex].invert_type = invertTypes[j].invert_type;
					break;
				}
			}

			/* If we haven't found any invert type then it must be a vertebrate */
			if(FunctGroupArray[groupIndex].invert_type)
				FunctGroupArray[groupIndex].isVertebrate = TRUE;
			else
				FunctGroupArray[groupIndex].isVertebrate = FALSE;

			readXMLValueInteger(ATLANTIS_ATTRIBUTE, 0, TRUE, groupNode, binary_check, "IsPredator", &FunctGroupArray[groupIndex].isPredator);
			readXMLValueInteger(ATLANTIS_ATTRIBUTE, 0, TRUE, groupNode, binary_check, "IsCover", &FunctGroupArray[groupIndex].isCover);
			readXMLValueInteger(ATLANTIS_ATTRIBUTE, 0, TRUE, groupNode, binary_check, "IsGrazer", &FunctGroupArray[groupIndex].isGrazer);
			readXMLValueInteger(ATLANTIS_ATTRIBUTE, 0, TRUE, groupNode, binary_check, "IsSiliconDep", &FunctGroupArray[groupIndex].isSiliconDependant);
			FunctGroupArray[groupIndex].secondNutrientTracerIndex = -1;
			readXMLValueInteger(ATLANTIS_ATTRIBUTE, 0, TRUE, groupNode, binary_check, "IsAssessed", &FunctGroupArray[groupIndex].isAssessed);

			/* Is producer */
			FunctGroupArray[groupIndex].isProducer = FALSE;
			if (FunctGroupArray[groupIndex].isVertebrate == FALSE) {

				if (FunctGroupArray[groupIndex].invert_type != LAB_DET && FunctGroupArray[groupIndex].invert_type != REF_DET
						&& FunctGroupArray[groupIndex].invert_type != CARRION)
					FunctGroupArray[groupIndex].isProducer = TRUE;

			}

			/* Is consumer */
			FunctGroupArray[groupIndex].isConsumer = FALSE;
			if (FunctGroupArray[groupIndex].invert_type != LAB_DET && FunctGroupArray[groupIndex].invert_type != REF_DET
					&& FunctGroupArray[groupIndex].invert_type != PHYTOBEN && FunctGroupArray[groupIndex].invert_type != SEAGRASS
					&& FunctGroupArray[groupIndex].invert_type != MICROPHTYBENTHOS && FunctGroupArray[groupIndex].invert_type != LG_PHY
					&& FunctGroupArray[groupIndex].invert_type != SM_PHY && FunctGroupArray[groupIndex].invert_type != SED_BACT
					&& FunctGroupArray[groupIndex].invert_type != PL_BACT && FunctGroupArray[groupIndex].invert_type != CARRION

			) {
				FunctGroupArray[groupIndex].isConsumer = TRUE;

			}

			/* Check to see if phytoplankton - */
			FunctGroupArray[groupIndex].isWCActiveOnly = FALSE;
			if (FunctGroupArray[groupIndex].habitat_type == WC && (FunctGroupArray[groupIndex].invert_type == LG_PHY || FunctGroupArray[groupIndex].invert_type
					== SM_PHY)) {
				FunctGroupArray[groupIndex].isWCActiveOnly = TRUE;
			}

		}
	}

	xmlFreeDoc(inputDoc);
	/* Shutdown libxml */
	xmlCleanupParser();

	/** This needs to come out */
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isVertebrate == TRUE)
			FunctGroupArray[guild].groupType = AGE_STRUCTURED;
		else
			FunctGroupArray[guild].groupType = BIOMASS;
	}
	FunctGroupArray[PWNguild_id].groupType = AGE_STRUCTURED_BIOMASS;
	FunctGroupArray[CEPguild_id].groupType = AGE_STRUCTURED_BIOMASS;

	/* Set the additional flags */
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isVertebrate == TRUE) {
			if (FunctGroupArray[guild].invert_type == SM_INF || FunctGroupArray[guild].invert_type == LG_INF) {
				FunctGroupArray[guild].isInfauna = TRUE;
			} else {
				FunctGroupArray[guild].isInfauna = FALSE;
			}

			if (FunctGroupArray[guild].invert_type == SED_EP_FF || FunctGroupArray[guild].invert_type == SED_EP_OTHER || FunctGroupArray[guild].invert_type
					== MOB_EP_OTHER || FunctGroupArray[guild].invert_type == PHYTOBEN || FunctGroupArray[guild].invert_type == MICROPHTYBENTHOS
					|| FunctGroupArray[guild].invert_type == SEAGRASS) {
				FunctGroupArray[guild].isEpiFauna = TRUE;
			} else {
				FunctGroupArray[guild].isEpiFauna = FALSE;
			}

			/* Set the primary producer flag */
			if (FunctGroupArray[guild].invert_type == SM_PHY || FunctGroupArray[guild].invert_type == LG_PHY || FunctGroupArray[guild].invert_type == PHYTOBEN
					|| FunctGroupArray[guild].invert_type == MICROPHTYBENTHOS || FunctGroupArray[guild].invert_type == DINOFLAG) {
				FunctGroupArray[guild].isPrimaryProducer = TRUE;
			} else {
				FunctGroupArray[guild].isPrimaryProducer = FALSE;
			}

		} else {
			FunctGroupArray[guild].isInfauna = FALSE;
			FunctGroupArray[guild].isEpiFauna = FALSE;
		}
	}
	/* Set up the macrofauna flags */
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isVertebrate == FALSE) {
			if (FunctGroupArray[guild].invert_type == SM_PHY || FunctGroupArray[guild].invert_type == LG_PHY || FunctGroupArray[guild].invert_type == LG_ZOO
					|| FunctGroupArray[guild].invert_type == SM_ZOO || FunctGroupArray[guild].invert_type == CEP || FunctGroupArray[guild].invert_type == PWN
					|| FunctGroupArray[guild].invert_type == PL_BACT || FunctGroupArray[guild].invert_type == SED_BACT || FunctGroupArray[guild].invert_type
					== SM_INF) {
				FunctGroupArray[guild].isMicroFauna = TRUE;
			} else {
				FunctGroupArray[guild].isMicroFauna = FALSE;
			}
		}
	}
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isVertebrate == FALSE && FunctGroupArray[guild].invert_type != PHYTOBEN && FunctGroupArray[guild].invert_type != SEAGRASS
				&& FunctGroupArray[guild].invert_type != MICROPHTYBENTHOS) {

			FunctGroupArray[guild].isMacroFauna = TRUE;
		} else {
			FunctGroupArray[guild].isMacroFauna = FALSE;
		}
	}

	// Allocate the tracer array memory for each functional group.
	for (i = 0; i < bm->K_num_tot_sp; i++) {
		FunctGroupArray[i].CoverTracer = -1;

		if (FunctGroupArray[i].isVertebrate == TRUE) {
			FunctGroupArray[i].structNTracers = AllocInit1DArrayInt(FunctGroupArray[i].numCohorts, 0);
			FunctGroupArray[i].resNTracers = AllocInit1DArrayInt(FunctGroupArray[i].numCohorts, 0);
			FunctGroupArray[i].NumsTracers = AllocInit1DArrayInt(FunctGroupArray[i].numCohorts, 0);
			FunctGroupArray[i].GrowthTracers = AllocInit1DArrayInt(FunctGroupArray[i].numCohorts, 0);
			FunctGroupArray[i].EatTracers = AllocInit1DArrayInt(FunctGroupArray[i].numCohorts, 0);
			FunctGroupArray[i].CatchTracers = AllocInit1DArrayInt(FunctGroupArray[i].numCohorts, 0);
			FunctGroupArray[i].DiscardTracers = AllocInit1DArrayInt(FunctGroupArray[i].numCohorts, 0);
			FunctGroupArray[i].totNTracers = AllocInit1DArrayInt(FunctGroupArray[i].numCohorts, 0);
		} else {
			FunctGroupArray[i].totNTracers = AllocInit1DArrayInt(FunctGroupArray[i].numCohorts, 0);
			FunctGroupArray[i].prodnTracers = AllocInit1DArrayInt(FunctGroupArray[i].numCohorts, 0);
			FunctGroupArray[i].GrazingTracers = AllocInit1DArrayInt(FunctGroupArray[i].numCohorts, 0);
			FunctGroupArray[i].invertProps = (InvertProps *) malloc(sizeof(InvertProps));
			FunctGroupArray[i].invertProps->SP_IRR = 0.0;

			/* Initalise the values in case functional groups are not active */
			FunctGroupArray[i].invertProps->uptakeDL = 0.0;
			FunctGroupArray[i].invertProps->uptakeNO = 0.0;
			FunctGroupArray[i].invertProps->uptakeSi = 0.0;
			FunctGroupArray[i].invertProps->uptakeFe = 0.0;
			FunctGroupArray[i].invertProps->uptakeNH = 0.0;
			FunctGroupArray[i].invertProps->uptakeDR = 0.0;
			FunctGroupArray[i].invertProps->prodnDON = 0.0;
		}

		/* Allocate memory to store amount of this  group caught and discarded by each fishery */
		FunctGroupArray[i].CaughtByFisheryTracers = AllocInit1DArrayInt(bm->K_num_fisheries, 0);
		FunctGroupArray[i].DiscardedByFisheryTracers = AllocInit1DArrayInt(bm->K_num_fisheries, 0);

		FunctGroupArray[i].processProps = (ProcessProps *) malloc(sizeof(ProcessProps) * FunctGroupArray[i].numCohorts);
		FunctGroupArray[i].speciesParams = AllocInit1DArrayDouble(tot_prms, 0.0);

		switch (FunctGroupArray[i].groupType) {
		case AGE_STRUCTURED:
			FunctGroupArray[i].cohortSpeciesParams = AllocInit2DArrayDouble(cohortDepParams, 2, 0.0);
			FunctGroupArray[i].pSPEat = AllocInit3DArrayDouble(3, bm->K_num_tot_sp, 1, 0.0);
			break;
		case AGE_STRUCTURED_BIOMASS:
			FunctGroupArray[i].cohortSpeciesParams = AllocInit2DArrayDouble(cohortDepParams, FunctGroupArray[i].numCohorts, 0.0);
			FunctGroupArray[i].pSPEat = AllocInit3DArrayDouble(3, bm->K_num_tot_sp, FunctGroupArray[i].numCohorts, 0.0);
			/* Initialise invertebrate cohort sizes */
			FunctGroupArray[i].INVpopratio = AllocInit2DArrayDouble(FunctGroupArray[i].numCohorts, FunctGroupArray[i].numCohorts, 1.0
					/ (FunctGroupArray[i].numCohorts + small_num));
			FunctGroupArray[i].tempINVpopratio = AllocInit2DArrayDouble(invert_reprod_prm, FunctGroupArray[i].numCohorts, 0.0);
			FunctGroupArray[i].SpawnNow = AllocInit1DArrayInt(FunctGroupArray[i].numCohorts, 0.0);
			FunctGroupArray[i].AgeNow = AllocInit1DArrayInt(FunctGroupArray[i].numCohorts, 0.0);

			break;
		case BIOMASS:
			FunctGroupArray[i].cohortSpeciesParams = AllocInit2DArrayDouble(cohortDepParams, 1, 0.0);
			FunctGroupArray[i].pSPEat = AllocInit3DArrayDouble(3, bm->K_num_tot_sp, 1, 0.0);
			break;
		}
	}

	/* Add the DIN groupCode */
	strcpy(FunctGroupArray[bm->K_num_tot_sp].groupCode, "DIN");

	eatIndex = bm->K_num_vert_sp;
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
	groupMovementOrder[eatIndex++] = MBguild_id;
	groupMovementOrder[eatIndex++] = BGguild_id;
	groupMovementOrder[eatIndex++] = BFSguild_id;
	groupMovementOrder[eatIndex++] = BFFguild_id;
	groupMovementOrder[eatIndex++] = BFDguild_id;
	groupMovementOrder[eatIndex++] = BMSguild_id;
	groupMovementOrder[eatIndex++] = BMLguild_id;
	groupMovementOrder[eatIndex++] = BMDguild_id;
	groupMovementOrder[eatIndex++] = SGguild_id;
	groupMovementOrder[eatIndex++] = MAguild_id;
	groupMovementOrder[eatIndex++] = DLguild_id;
	groupMovementOrder[eatIndex++] = DCguild_id;

	eatIndex = 0;
	setInvertTypeEatIndex(bm, LG_PHY, &eatIndex);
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
		if (FunctGroupArray[guild].groupType == AGE_STRUCTURED)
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
		if (FunctGroupArray[guild].groupType == AGE_STRUCTURED)
			epiOrder[eatIndex++] = guild;

	for (i = eatIndex; i < bm->K_num_tot_sp; i++)
		epiOrder[eatIndex++] = -1;
	//quit("");
	return TRUE;
}
/*
 * /brief This function reads in the functional group definition input file.
 *
 *	The data from the functional group definition file is read in the FunctGroupArray array.
 *	This is an array of bm->K_num_tot_sp length of FunctionalGroupStruct structures.
 *	The arrays within the FunctionalGroupStruct structure are also allocated. Which arrays
 *	are allocated depends on the properties of the functional group.
 *
 *
 */
int readFunctionalGroupInput(MSEBoxModel *bm, char *fileName, FILE *llogfp) {
	int buflen = 2000, i = 0;
	char ch, buf[2000], seps[] = ",";
	char *varStr;
	FILE *inputFP;
	int j;
	int debug = FALSE;
	int numExpectedTokens = 22;
	int count = 0;
	int habitatIndex;
	int guild;
	int eatIndex = 0;

	//    if(verbose > 1)
	//    	fprintf(llogfp, "reading in the functional group input file - %s\n", fileName);

	FunctGroupArray = (FunctionalGroupStruct *) malloc(sizeof(FunctionalGroupStruct) * (bm->K_num_tot_sp + 1));
	groupEatOrder = AllocInit1DArrayInt(bm->K_num_tot_sp, 0);
	groupMovementOrder = AllocInit1DArrayInt(bm->K_num_tot_sp, 0);
	wcOrder = AllocInit1DArrayInt(bm->K_num_tot_sp, 0);
	sedOrder = AllocInit1DArrayInt(bm->K_num_tot_sp, 0);
	epiOrder = AllocInit1DArrayInt(bm->K_num_tot_sp, 0);

	// Open the file.
	if ((inputFP = fopen(fileName, "rt")) == NULL) {
		fprintf(stderr, "Cannot open functional group input file '%s'. \n", fileName);
		return FALSE;
	}

	fseek(inputFP, 0L, 0);

	/* Get the first line */
	fgets(buf, buflen, inputFP);
	printf("buf = %s\n", buf);

	/* First we need to check that the number of tokens is correct */
	varStr = strtok(buf, seps);
	while (varStr != NULL) {
		varStr = strtok(NULL, seps);
		count++;
	}

	if (count != numExpectedTokens) {
		quit("\n\nERROR: The functionalGroup input file does not have the correct number of columns %d it has %d columns\n\n", numExpectedTokens, count);
	}

	/* Set the max number of cohorts to -1 for now so we pick up the max */
	bm->K_num_max_cohort = -1;
	while (fgets(buf, buflen, inputFP) != NULL) {

		if (strstr(buf, "Code") != NULL)
			continue;

		ch = buf[0];

		if (ch != '\t' && ch != '\n' && ch != '#') {
			//			if(verbose > 1)
			//				fprintf(llogfp, "buf = %s\n",buf);
			// Get the group code.
			// Get the first token in the line.
			varStr = strtok(buf, seps);
			strcpy(FunctGroupArray[i].groupCode, varStr);
			//printf("FunctGroupArray: %s, varStr: %s\n", FunctGroupArray[i].groupCode, varStr);

			if (debug)
				fprintf(llogfp, "FunctGroupArray[%d].groupCode = '%s'\n", i, FunctGroupArray[i].groupCode);

			// Get the name
			varStr = strtok(NULL, seps);
			if (strcmp(varStr, "-1") == 0)
				strcpy(FunctGroupArray[i].name, "");
			else
				strcpy(FunctGroupArray[i].name, varStr);

			if (debug)
				fprintf(llogfp, "FunctGroupArray[%d].name = '%s'\n", i, FunctGroupArray[i].name);

			// Get the diagName
			varStr = strtok(NULL, seps);
			if (strcmp(varStr, "-1") == 0)
				strcpy(FunctGroupArray[i].diagName, "");
			else
				strcpy(FunctGroupArray[i].diagName, varStr);

			// Get the fullName
			varStr = strtok(NULL, seps);
			if (strcmp(varStr, "-1") == 0)
				strcpy(FunctGroupArray[i].fullName, "");
			else
				strcpy(FunctGroupArray[i].fullName, varStr);

			if (debug)
				fprintf(llogfp, "FunctGroupArray[%d].diagName = '%s'\n", i, FunctGroupArray[i].diagName);

			if (debug)
				fprintf(llogfp, "FunctGroupArray[%d].fullName = '%s'\n", i, FunctGroupArray[i].fullName);

			// Get the diagnostic tolerance value.
			varStr = strtok(NULL, seps);
			FunctGroupArray[i].diagTol = atoi(varStr);
			if (debug)
				fprintf(llogfp, "FunctGroupArray[%d].diagTol = %d\n", i, FunctGroupArray[i].diagTol);

			// Set whether only executed once per timestep - for calculating total natural mortality (M) estimates
			FunctGroupArray[i].isOncePerDt = TRUE;
			if (FunctGroupArray[i].diagTol < 2)
				FunctGroupArray[i].isOncePerDt = FALSE;

			// Get the isVertebrate value.
			varStr = strtok(NULL, seps);
			FunctGroupArray[i].isVertebrate = atoi(varStr);
			if (debug)
				fprintf(llogfp, "FunctGroupArray[%d].isVertebrate = %d\n", i, FunctGroupArray[i].isVertebrate);

			// Get the number of cohorts
			varStr = strtok(NULL, seps);
			FunctGroupArray[i].numCohorts = atoi(varStr);
			if (debug)
				fprintf(llogfp, "FunctGroupArray[%d].numCohorts = %d\n", i, FunctGroupArray[i].numCohorts);

			/* See if this is the max number of cohorts so far */
			bm->K_num_max_cohort = max(bm->K_num_max_cohort, FunctGroupArray[i].numCohorts );
			// get the isMobile value.
			varStr = strtok(NULL, seps);
			FunctGroupArray[i].isMobile = atoi(varStr);
			if (debug)
				fprintf(llogfp, "FunctGroupArray[%d].isMobile = %d\n", i, FunctGroupArray[i].isMobile);

			// get the sp_geo_move value.
			varStr = strtok(NULL, seps);
			FunctGroupArray[i].sp_geo_move = atoi(varStr);
			if (debug)
				fprintf(llogfp, "FunctGroupArray[%d].sp_geo_move = %d\n", i, FunctGroupArray[i].sp_geo_move);

			// Get the habitat type
			varStr = strtok(NULL, seps);
			FunctGroupArray[i].habitat_type = atoi(varStr);
			if (debug)
				fprintf(llogfp, "FunctGroupArray[%d].habitat_type = %d\n", i, FunctGroupArray[i].habitat_type);

			/* Get the habitat coefficent values*/
			for (habitatIndex = WC; habitatIndex <= EPIFAUNA; habitatIndex++) {
				varStr = strtok(NULL, seps);
				FunctGroupArray[i].habitatCoeffs[habitatIndex] = atoi(varStr);
				if (debug)
					fprintf(llogfp, "FunctGroupArray[%d].habitatCoeffs[%d] = %d\n", i, habitatIndex, FunctGroupArray[i].habitatCoeffs[habitatIndex]);

			}

			//isFished
			varStr = strtok(NULL, seps);
			FunctGroupArray[i].isFished = atoi(varStr);
			if (debug)
				fprintf(llogfp, "FunctGroupArray[%d].isFished = %d\n", i, FunctGroupArray[i].isFished);

			//isImpacted
			varStr = strtok(NULL, seps);
			FunctGroupArray[i].isImpacted = atoi(varStr);
			if (debug)
				fprintf(llogfp, "FunctGroupArray[%d].isImpacted = %d\n", i, FunctGroupArray[i].isImpacted);

			//isImpacted
			varStr = strtok(NULL, seps);
			FunctGroupArray[i].isTAC = atoi(varStr);
			if (debug)
				fprintf(llogfp, "FunctGroupArray[%d].isTAC = %d\n", i, FunctGroupArray[i].isTAC);

			//invert type
			varStr = strtok(NULL, seps);
			FunctGroupArray[i].invert_type = -1;
			if (FunctGroupArray[i].isVertebrate == FALSE) {
				for (j = 0; j < (int) (sizeof(invertTypes) / sizeof(invertTypesStruct)); j++) {
					if (strcmp(varStr, invertTypes[j].str) == 0) {
						FunctGroupArray[i].invert_type = invertTypes[j].invert_type;
						break;
					}
				}
				if (debug)
					fprintf(llogfp, "FunctGroupArray[%d].invert_type = %d\n", i, FunctGroupArray[i].invert_type);

			}

			/* Is predator */
			varStr = strtok(NULL, seps);
			FunctGroupArray[i].isPredator = atoi(varStr);
			if (debug)
				fprintf(llogfp, "FunctGroupArray[%d].isPredator = %d\n\n", i, FunctGroupArray[i].isPredator);

			/* Is Cover */
			varStr = strtok(NULL, seps);
			FunctGroupArray[i].isCover = atoi(varStr);
			if (debug)
				fprintf(llogfp, "FunctGroupArray[%d].isCover = %d\n", i, FunctGroupArray[i].isCover);

			/* Is Grazer */
			varStr = strtok(NULL, seps);
			FunctGroupArray[i].isGrazer = atoi(varStr);
			if (debug)
				fprintf(llogfp, "FunctGroupArray[%d].isGrazer = %d\n\n", i, FunctGroupArray[i].isGrazer);

			/* Is Silicon Dependant */
			varStr = strtok(NULL, seps);
			FunctGroupArray[i].isSiliconDependant = atoi(varStr);
			if (debug)
				fprintf(llogfp, "FunctGroupArray[%d].isSiliconDependant = %d\n\n", i, FunctGroupArray[i].isSiliconDependant);

			FunctGroupArray[i].secondNutrientTracerIndex = -1;

			/* Is assessed */
			varStr = strtok(NULL, seps);
			FunctGroupArray[i].isAssessed = atoi(varStr);
			if (debug)
				fprintf(llogfp, "FunctGroupArray[%d].isAssessed = %d\n\n", i, FunctGroupArray[i].isAssessed);

			/* Is producer */
			FunctGroupArray[i].isProducer = FALSE;
			if (FunctGroupArray[i].isVertebrate == FALSE) {

				if (FunctGroupArray[i].invert_type != LAB_DET && FunctGroupArray[i].invert_type != REF_DET && FunctGroupArray[i].invert_type != CARRION)
					FunctGroupArray[i].isProducer = TRUE;

			}

			/* Is consumer */
			FunctGroupArray[i].isConsumer = FALSE;
			if (strlen(FunctGroupArray[i].name) > 0 && FunctGroupArray[i].invert_type != LAB_DET && FunctGroupArray[i].invert_type != REF_DET
					&& FunctGroupArray[i].invert_type != PHYTOBEN && FunctGroupArray[i].invert_type != SEAGRASS && FunctGroupArray[i].invert_type
					!= MICROPHTYBENTHOS && FunctGroupArray[i].invert_type != LG_PHY && FunctGroupArray[i].invert_type != SM_PHY
					&& FunctGroupArray[i].invert_type != SED_BACT && FunctGroupArray[i].invert_type != PL_BACT && FunctGroupArray[i].invert_type != CARRION

			) {
				FunctGroupArray[i].isConsumer = TRUE;

			}
			if (i == DFguild_id)
				FunctGroupArray[i].isConsumer = TRUE;

			/* Check to see if phytoplankton - */
			FunctGroupArray[i].isWCActiveOnly = FALSE;
			if (FunctGroupArray[i].habitat_type == WC && (FunctGroupArray[i].invert_type == LG_PHY || FunctGroupArray[i].invert_type == SM_PHY)) {
				FunctGroupArray[i].isWCActiveOnly = TRUE;
			}

			i++;
		}
	}

	/** This needs to come out */
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isVertebrate == TRUE)
			FunctGroupArray[guild].groupType = AGE_STRUCTURED;
		else
			FunctGroupArray[guild].groupType = BIOMASS;
	}
	FunctGroupArray[PWNguild_id].groupType = AGE_STRUCTURED_BIOMASS;
	FunctGroupArray[CEPguild_id].groupType = AGE_STRUCTURED_BIOMASS;

	/* Set the additional flags */
	for (guild = 0; guild < bm->K_num_tot_sp; guild++) {
		if (FunctGroupArray[guild].isVertebrate == TRUE) {
			if (FunctGroupArray[guild].invert_type == SM_INF || FunctGroupArray[guild].invert_type == LG_INF) {
				FunctGroupArray[guild].isInfauna = TRUE;
			} else {
				FunctGroupArray[guild].isInfauna = FALSE;
			}

			if (FunctGroupArray[guild].invert_type == SED_EP_FF || FunctGroupArray[guild].invert_type == SED_EP_OTHER || FunctGroupArray[guild].invert_type
					== MOB_EP_OTHER || FunctGroupArray[guild].invert_type == PHYTOBEN || FunctGroupArray[guild].invert_type == MICROPHTYBENTHOS
					|| FunctGroupArray[guild].invert_type == SEAGRASS) {
				FunctGroupArray[guild].isEpiFauna = TRUE;
			} else {
				FunctGroupArray[guild].isEpiFauna = FALSE;
			}

			/* Set the primary producer flag */
			if (FunctGroupArray[guild].invert_type == SM_PHY || FunctGroupArray[guild].invert_type == LG_PHY || FunctGroupArray[guild].invert_type == PHYTOBEN
					|| FunctGroupArray[guild].invert_type == MICROPHTYBENTHOS || FunctGroupArray[guild].invert_type == DINOFLAG) {
				FunctGroupArray[guild].isPrimaryProducer = TRUE;
			} else {
				FunctGroupArray[guild].isPrimaryProducer = FALSE;
			}

		} else {
			FunctGroupArray[guild].isInfauna = FALSE;
			FunctGroupArray[guild].isEpiFauna = FALSE;
		}

	}

	// Allocate the tracer array memory for each functional group.
	for (i = 0; i < bm->K_num_tot_sp; i++) {
		FunctGroupArray[i].CoverTracer = -1;

		if (FunctGroupArray[i].isVertebrate == TRUE) {
			FunctGroupArray[i].structNTracers = AllocInit1DArrayInt(FunctGroupArray[i].numCohorts, 0);
			FunctGroupArray[i].resNTracers = AllocInit1DArrayInt(FunctGroupArray[i].numCohorts, 0);
			FunctGroupArray[i].NumsTracers = AllocInit1DArrayInt(FunctGroupArray[i].numCohorts, 0);
			FunctGroupArray[i].GrowthTracers = AllocInit1DArrayInt(FunctGroupArray[i].numCohorts, 0);
			FunctGroupArray[i].EatTracers = AllocInit1DArrayInt(FunctGroupArray[i].numCohorts, 0);
			FunctGroupArray[i].CatchTracers = AllocInit1DArrayInt(FunctGroupArray[i].numCohorts, 0);
			FunctGroupArray[i].DiscardTracers = AllocInit1DArrayInt(FunctGroupArray[i].numCohorts, 0);
			FunctGroupArray[i].totNTracers = AllocInit1DArrayInt(FunctGroupArray[i].numCohorts, 0);
		} else {
			FunctGroupArray[i].totNTracers = AllocInit1DArrayInt(FunctGroupArray[i].numCohorts, 0);
			FunctGroupArray[i].prodnTracers = AllocInit1DArrayInt(FunctGroupArray[i].numCohorts, 0);
			FunctGroupArray[i].GrazingTracers = AllocInit1DArrayInt(FunctGroupArray[i].numCohorts, 0);
			FunctGroupArray[i].invertProps = (InvertProps *) malloc(sizeof(InvertProps));
			FunctGroupArray[i].invertProps->SP_IRR = 0.0;

			/* Initalise the values in case functional groups are not active */
			FunctGroupArray[i].invertProps->uptakeDL = 0.0;
			FunctGroupArray[i].invertProps->uptakeNO = 0.0;
			FunctGroupArray[i].invertProps->uptakeSi = 0.0;
			FunctGroupArray[i].invertProps->uptakeFe = 0.0;
			FunctGroupArray[i].invertProps->uptakeNH = 0.0;
			FunctGroupArray[i].invertProps->uptakeDR = 0.0;
			FunctGroupArray[i].invertProps->prodnDON = 0.0;
		}

		/* Allocate memory to store amount of this  group caught and discarded by each fishery */
		FunctGroupArray[i].CaughtByFisheryTracers = AllocInit1DArrayInt(bm->K_num_fisheries, 0);
		FunctGroupArray[i].DiscardedByFisheryTracers = AllocInit1DArrayInt(bm->K_num_fisheries, 0);

		FunctGroupArray[i].processProps = (ProcessProps *) malloc(sizeof(ProcessProps) * FunctGroupArray[i].numCohorts);
		FunctGroupArray[i].speciesParams = AllocInit1DArrayDouble(tot_prms, 0.0);

		switch (FunctGroupArray[i].groupType) {
		case AGE_STRUCTURED:
			FunctGroupArray[i].cohortSpeciesParams = AllocInit2DArrayDouble(cohortDepParams, 2, 0.0);
			FunctGroupArray[i].pSPEat = AllocInit3DArrayDouble(3, bm->K_num_tot_sp, 1, 0.0);
			break;
		case AGE_STRUCTURED_BIOMASS:
			FunctGroupArray[i].cohortSpeciesParams = AllocInit2DArrayDouble(cohortDepParams, FunctGroupArray[i].numCohorts, 0.0);
			FunctGroupArray[i].pSPEat = AllocInit3DArrayDouble(3, bm->K_num_tot_sp, FunctGroupArray[i].numCohorts, 0.0);
			/* Initialise invertebrate cohort sizes */
			FunctGroupArray[i].INVpopratio = AllocInit2DArrayDouble(FunctGroupArray[i].numCohorts, FunctGroupArray[i].numCohorts, 1.0
					/ (FunctGroupArray[i].numCohorts + small_num));
			FunctGroupArray[i].tempINVpopratio = AllocInit2DArrayDouble(invert_reprod_prm, FunctGroupArray[i].numCohorts, 0.0);
			FunctGroupArray[i].SpawnNow = AllocInit1DArrayInt(FunctGroupArray[i].numCohorts, 0.0);
			FunctGroupArray[i].AgeNow = AllocInit1DArrayInt(FunctGroupArray[i].numCohorts, 0.0);

			break;
		case BIOMASS:
			FunctGroupArray[i].cohortSpeciesParams = AllocInit2DArrayDouble(cohortDepParams, 1, 0.0);
			FunctGroupArray[i].pSPEat = AllocInit3DArrayDouble(3, bm->K_num_tot_sp, 1, 0.0);
			break;
		}
	}
	fclose(inputFP);

	/* Add the DIN groupCode */
	strcpy(FunctGroupArray[bm->K_num_tot_sp].groupCode, "DIN");

	eatIndex = bm->K_num_vert_sp;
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
	groupMovementOrder[eatIndex++] = MBguild_id;
	groupMovementOrder[eatIndex++] = BGguild_id;
	groupMovementOrder[eatIndex++] = BFSguild_id;
	groupMovementOrder[eatIndex++] = BFFguild_id;
	groupMovementOrder[eatIndex++] = BFDguild_id;
	groupMovementOrder[eatIndex++] = BMSguild_id;
	groupMovementOrder[eatIndex++] = BMLguild_id;
	groupMovementOrder[eatIndex++] = BMDguild_id;
	groupMovementOrder[eatIndex++] = SGguild_id;
	groupMovementOrder[eatIndex++] = MAguild_id;
	groupMovementOrder[eatIndex++] = DLguild_id;
	groupMovementOrder[eatIndex++] = DCguild_id;

	eatIndex = 0;
	setInvertTypeEatIndex(bm, LG_PHY, &eatIndex);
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
		if (FunctGroupArray[guild].groupType == AGE_STRUCTURED)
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
		if (FunctGroupArray[guild].groupType == AGE_STRUCTURED)
			epiOrder[eatIndex++] = guild;

	for (i = eatIndex; i < bm->K_num_tot_sp; i++)
		epiOrder[eatIndex++] = -1;

	//TODO: check that the larger groups have diagtol== 2
	//quit("");
	if (debug)
		quit("");

	return TRUE;
}

/**
 *\brief Free up the functGroupArray memory.
 *
 *	Frees up each of the tracer arrays and then the functGroupArray array.
 */
void freeFunctionalGroupMemory(MSEBoxModel *bm) {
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
		} else {
			i_free1d(FunctGroupArray[i].totNTracers);
			i_free1d(FunctGroupArray[i].prodnTracers);
			i_free1d(FunctGroupArray[i].GrazingTracers);
			free(FunctGroupArray[i].invertProps);
		}
		i_free1d(FunctGroupArray[i].CaughtByFisheryTracers);
		i_free1d(FunctGroupArray[i].DiscardedByFisheryTracers);

		free(FunctGroupArray[i].processProps);
		d_free1d(FunctGroupArray[i].speciesParams);

		/* Free the group type dependant arrays */
		switch (FunctGroupArray[i].groupType) {
		case AGE_STRUCTURED:
			free2d(FunctGroupArray[i].cohortSpeciesParams);
			free3d(FunctGroupArray[i].pSPEat);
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

	i_free1d(groupEatOrder);
	i_free1d(groupMovementOrder);
	i_free1d(wcOrder);
	i_free1d(sedOrder);
	i_free1d(epiOrder);
}

void assignTracerArrays(MSEBoxModel *bm) {

	//	int guild;

	//	for(guild = 0; guild < bm->K_num_tot_sp; guild++)
	//		if(FunctGroupArray[guild].isVertebrate == FALSE)
	//			FunctGroupArray[guild].secondNutrientTracerIndex = -1;

	FunctGroupArray[PLguild_id].invertProps->Light_Adaptn_TracerID = Light_Adaptn_PL_i;
	FunctGroupArray[PSguild_id].invertProps->Light_Adaptn_TracerID = Light_Adaptn_PS_i;
	FunctGroupArray[MBguild_id].invertProps->Light_Adaptn_TracerID = Light_Adaptn_MB_i;
	FunctGroupArray[DFguild_id].invertProps->Light_Adaptn_TracerID = -1;//Light_Adaptn_DF_i;
	FunctGroupArray[SGguild_id].invertProps->Light_Adaptn_TracerID = -1;//Light_Adaptn_SG_i;
	FunctGroupArray[MAguild_id].invertProps->Light_Adaptn_TracerID = -1;//Light_Adaptn_MA_i;


	/*Set up conversion guilds to nids for Eat()
	 Note no entry for availfish_id included */

	//	FunctGroupArray[PWNguild_id].spawnID = PWNspawn_id;
	//	FunctGroupArray[CEPguild_id].spawnID = CEPspawn_id;
}

void outputTracerArrays(MSEBoxModel *bm, FILE *fp) {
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
 *  \brief This function is used to output the functional group data that is set
 *  when the model loads. It can be used to check that the groups have been set up correctly.
 *
 *
 */
void outputFunctionalGroupLoadState(MSEBoxModel *bm, FILE *llogfp) {
	outputTracerArrays(bm, llogfp);
}

