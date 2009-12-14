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

***************************************************************************/
/*  Open library routines */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <ctype.h>
#include <malloc.h>
#include <sjwlib.h>
#include <netcdf.h>
#include <atmanage.h>

invertTypesStruct invertTypes[] =
{
	{LG_PHY, "LG_PHY"},
	{SM_PHY, "SM_PHY"},
	{SM_ZOO, "SM_ZOO"},
	{LG_ZOO, "LG_ZOO"},
	{CEP, "CEP"},
	{PWN, "PWN"},
	{PL_BACT, "PL_BACT"},
	{SED_BACT, "SED_BACT"},
	{SM_INF, "SM_INF"},
	{LG_INF, "LG_INF"},
	{SED_EP_FF, "SED_EP_FF"},
	{SED_EP_OTHER, "SED_EP_OTHER"},
	{MOB_EP_OTHER, "MOB_EP_OTHER"},
	{MICROPHTYBENTHOS, "MICROPHTYBENTHOS"},
	{PHYTOBEN, "PHYTOBEN"},
    {LAB_DET, "LAB_DET"},
    {REF_DET, "REF_DET"},
    {CARRION, "CARRION"},
    {DINOFLAG, "DINOFLAG"},
    {SEAGRASS, "SEAGRASS"}
};


void checkFGValue(char *code, int value, int min, int max)
{
	// Check that this value is within the expected range.
	if(value < min || value > max)
	{
		quit("Index %d of %s is outside the allowed range of %d - %d\n",
			value,
			code,
			min,
			max
			);
	}
}

void setInvertTypeEatIndex(MSEBoxModel *bm, INVERT_TYPES invert_type, int *index)
{
	int sp;

	for(sp =0; sp < bm->K_num_tot_sp; sp++)
	{
		if(FunctGroupArray[sp].invert_type == invert_type){
			groupEatOrder[*index] = sp;
			(*index)++;
		}
	}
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
int readFunctionalGroupInput(MSEBoxModel *bm, char *fileName, FILE *llogfp)
{
	int		buflen = 2000, i = 0;
    char	ch,  buf[2000], seps[] = ",";
    char	*varStr;
	FILE *inputFP;
	int j;
    int debug = FALSE;
	int numExpectedTokens = 25;
	int count = 0;
    int habitatIndex;
    int guild;
    int eatIndex= 0;

//    if(verbose > 1)
//    	fprintf(llogfp, "reading in the functional group input file - %s\n", fileName);


	FunctGroupArray = (FunctionalGroupStruct *)malloc(sizeof(FunctionalGroupStruct) * (bm->K_num_tot_sp + 1));
	groupEatOrder = AllocInit1DArrayInt(bm->K_num_tot_sp, 0);
	groupMovementOrder = AllocInit1DArrayInt(bm->K_num_tot_sp, 0);
	wcOrder = AllocInit1DArrayInt(bm->K_num_tot_sp, 0);
	sedOrder = AllocInit1DArrayInt(bm->K_num_tot_sp, 0);
	epiOrder = AllocInit1DArrayInt(bm->K_num_tot_sp, 0);

	// Open the file.
	if ((inputFP = fopen(fileName, "rt")) == NULL)
	{
	  fprintf(stderr, "Cannot open functional group input file. \n");
	  return FALSE;
	}

    fseek ( inputFP, 0L, 0 );

	/* Get the first line */
	fgets ( buf, buflen, inputFP );

	/* First we need to check that the number of tokens is correct */
	varStr = strtok ( buf, seps );
	while(varStr != NULL){
		varStr = strtok ( NULL, seps );
		count++;
	}

	if(count != numExpectedTokens){
		quit("\n\nERROR: The functionalGroup input file does not have the correct number of columns %d it has %d columns\n\n", numExpectedTokens, count);
	}

    while ( fgets ( buf, buflen, inputFP ) != NULL )
    {

		if(strstr(buf, "Code") != NULL)
			continue;

		ch = buf[0];

		if(ch != '\t' && ch != '\n' && ch != '#')
		{
//			if(verbose > 1)
//				fprintf(llogfp, "buf = %s\n",buf);
			// Get the group code.
			// Get the first token in the line.
			varStr = strtok ( buf, seps );
			strcpy(FunctGroupArray[i].groupCode, varStr);
			//printf("FunctGroupArray: %s, varStr: %s\n", FunctGroupArray[i].groupCode, varStr);

            if(debug)
                fprintf(llogfp, "FunctGroupArray[%d].groupCode = '%s'\n", i, FunctGroupArray[i].groupCode);

			// Get the index.
			varStr = strtok ( NULL, seps );
			FunctGroupArray[i].index = atoi(varStr);
            if(debug)
                fprintf(llogfp, "FunctGroupArray[%d].index = %d\n", i, FunctGroupArray[i].index);


			// Check that this value is within the expected range.
			checkFGValue(FunctGroupArray[i].groupCode, FunctGroupArray[i].index, 0, bm->K_num_tot_sp);

			// Get the name
			varStr = strtok ( NULL, seps );
			if(strcmp(varStr, "-1")==0)
				strcpy(FunctGroupArray[i].name, "");
			else
				strcpy(FunctGroupArray[i].name, varStr);

            if(debug)
                fprintf(llogfp, "FunctGroupArray[%d].name = '%s'\n", i, FunctGroupArray[i].name);


            // Get the diagName
            varStr = strtok ( NULL, seps );
            if(strcmp(varStr, "-1")==0)
                strcpy(FunctGroupArray[i].diagName, "");
            else
                strcpy(FunctGroupArray[i].diagName, varStr);

             // Get the fullName
            varStr = strtok ( NULL, seps );
            if(strcmp(varStr, "-1")==0)
                strcpy(FunctGroupArray[i].fullName, "");
            else
                strcpy(FunctGroupArray[i].fullName, varStr);


            if(debug)
                fprintf(llogfp, "FunctGroupArray[%d].diagName = '%s'\n", i, FunctGroupArray[i].diagName);

              if(debug)
                fprintf(llogfp, "FunctGroupArray[%d].fullName = '%s'\n", i, FunctGroupArray[i].fullName);

            // Get the diagnostic tolerance value.
            varStr = strtok ( NULL, seps );
            FunctGroupArray[i].diagTol = atoi(varStr);
            if(debug)
                fprintf(llogfp, "FunctGroupArray[%d].diagTol = %d\n", i, FunctGroupArray[i].diagTol);

			// Set whether only executed once per timestep - for calculating total natural mortality (M) estimates
			FunctGroupArray[i].isOncePerDt = TRUE;
			if(FunctGroupArray[i].diagTol < 2)
				FunctGroupArray[i].isOncePerDt = FALSE;


			// Get the isVertebrate value.
			varStr = strtok ( NULL, seps );
			FunctGroupArray[i].isVertebrate = atoi(varStr);
            if(debug)
                fprintf(llogfp, "FunctGroupArray[%d].isVertebrate = %d\n", i, FunctGroupArray[i].isVertebrate);


			// Get the number of cohorts
			varStr = strtok ( NULL, seps );
			FunctGroupArray[i].numCohorts = atoi(varStr);
            if(debug)
               fprintf(llogfp, "FunctGroupArray[%d].numCohorts = %d\n", i, FunctGroupArray[i].numCohorts);

			// get the isMobile value.
			varStr = strtok ( NULL, seps );
			FunctGroupArray[i].isMobile = atoi(varStr);
            if(debug)
               fprintf(llogfp, "FunctGroupArray[%d].isMobile = %d\n", i, FunctGroupArray[i].isMobile);

			// get the sp_geo_move value.
			varStr = strtok ( NULL, seps );
			FunctGroupArray[i].sp_geo_move = atoi(varStr);
            if(debug)
               fprintf(llogfp, "FunctGroupArray[%d].sp_geo_move = %d\n", i, FunctGroupArray[i].sp_geo_move);

			// Get the move_id
			varStr = strtok ( NULL, seps );
			FunctGroupArray[i].moveID = atoi(varStr);
            if(debug)
               fprintf(llogfp, "FunctGroupArray[%d].moveID = %d\n", i, FunctGroupArray[i].moveID);

			// Get the habitat type
			varStr = strtok ( NULL, seps );
			FunctGroupArray[i].habitat_type = atoi(varStr);
            if(debug)
               fprintf(llogfp, "FunctGroupArray[%d].habitat_type = %d\n", i, FunctGroupArray[i].habitat_type);

            /* Get the habitat coefficent values*/
            for(habitatIndex = WC; habitatIndex <= EPIFAUNA; habitatIndex++){
                varStr = strtok ( NULL, seps );
                FunctGroupArray[i].habitatCoeffs[habitatIndex] = atoi(varStr);
                if(debug)
                    fprintf(llogfp, "FunctGroupArray[%d].habitatCoeffs[%d] = %d\n", i, habitatIndex, FunctGroupArray[i].habitatCoeffs[habitatIndex]);

            }

			//isFished
			varStr = strtok ( NULL, seps );
			FunctGroupArray[i].isFished = atoi(varStr);
            if(debug)
               fprintf(llogfp, "FunctGroupArray[%d].isFished = %d\n", i, FunctGroupArray[i].isFished);

            //isImpacted
			varStr = strtok ( NULL, seps );
			FunctGroupArray[i].isImpacted = atoi(varStr);
            if(debug)
               fprintf(llogfp, "FunctGroupArray[%d].isImpacted = %d\n", i, FunctGroupArray[i].isImpacted);

            //isImpacted
			varStr = strtok ( NULL, seps );
			FunctGroupArray[i].isTAC = atoi(varStr);
			  if(debug)
				 fprintf(llogfp, "FunctGroupArray[%d].isTAC = %d\n", i, FunctGroupArray[i].isTAC);


			//invert type
			varStr = strtok ( NULL, seps );
            FunctGroupArray[i].invert_type = -1;
			if(FunctGroupArray[i].isVertebrate == FALSE){
				for(j = 0; j < (int)(sizeof(invertTypes)/sizeof(invertTypesStruct)); j++){
					if(strcmp(varStr, invertTypes[j].str) == 0){
						FunctGroupArray[i].invert_type = invertTypes[j].invert_type;
						break;
					}
				}
                if(debug)
                    fprintf(llogfp, "FunctGroupArray[%d].invert_type = %d\n", i, FunctGroupArray[i].invert_type);

			}

            /* Is Prey */
            varStr = strtok ( NULL, seps );
            FunctGroupArray[i].isPrey = atoi(varStr);
            if(debug)
               fprintf(llogfp, "FunctGroupArray[%d].isPrey = %d\n", i, FunctGroupArray[i].isPrey);


            /* Is Cover */
            varStr = strtok ( NULL, seps );
            FunctGroupArray[i].isCover = atoi(varStr);
            if(debug)
               fprintf(llogfp, "FunctGroupArray[%d].isCover = %d\n", i, FunctGroupArray[i].isCover);

             /* Is Grazer */
            varStr = strtok ( NULL, seps );
            FunctGroupArray[i].isGrazer = atoi(varStr);
            if(debug)
               fprintf(llogfp, "FunctGroupArray[%d].isGrazer = %d\n\n", i, FunctGroupArray[i].isGrazer);

            /* Is Nitrogen Dependant */
            varStr = strtok ( NULL, seps );
            FunctGroupArray[i].isNitrogenDependant = atoi(varStr);
            if(debug)
               fprintf(llogfp, "FunctGroupArray[%d].isNitrogenDependant = %d\n\n", i, FunctGroupArray[i].isNitrogenDependant);

            /* Is Silicon Dependant */
            varStr = strtok ( NULL, seps );
            FunctGroupArray[i].isSiliconDependant = atoi(varStr);
            if(debug)
               fprintf(llogfp, "FunctGroupArray[%d].isSiliconDependant = %d\n\n", i, FunctGroupArray[i].isSiliconDependant);

            FunctGroupArray[i].secondNutrientTracerIndex = -1;

			 /* Is predator */
            varStr = strtok ( NULL, seps );
            FunctGroupArray[i].isPredator = atoi(varStr);
            if(debug)
               fprintf(llogfp, "FunctGroupArray[%d].isPredator = %d\n\n", i, FunctGroupArray[i].isPredator);

            /* Is producer */
            FunctGroupArray[i].isProducer = FALSE;
            if(FunctGroupArray[i].isVertebrate == FALSE){

                if(FunctGroupArray[i].invert_type != LAB_DET && FunctGroupArray[i].invert_type != REF_DET && FunctGroupArray[i].invert_type != CARRION)
                    FunctGroupArray[i].isProducer = TRUE;

            }

            /* Is consumer */
            FunctGroupArray[i].isConsumer = FALSE;
            if(	strlen(FunctGroupArray[i].name ) > 0 && FunctGroupArray[i].invert_type != LAB_DET
            	&& FunctGroupArray[i].invert_type != REF_DET
            	&& FunctGroupArray[i].invert_type != PHYTOBEN
            	&& FunctGroupArray[i].invert_type != SEAGRASS
            	&& FunctGroupArray[i].invert_type != MICROPHTYBENTHOS
            	&& FunctGroupArray[i].invert_type != LG_PHY
            	&& FunctGroupArray[i].invert_type != SM_PHY
            	&& FunctGroupArray[i].invert_type != SED_BACT
            	&& FunctGroupArray[i].invert_type != PL_BACT
            	&& FunctGroupArray[i].invert_type != CARRION

            ){
				  FunctGroupArray[i].isConsumer = TRUE;

            }
            if(i == DFguild_id)
            	FunctGroupArray[i].isConsumer = TRUE;


			/* Check to see if phytoplankton - */
			FunctGroupArray[i].isWCActiveOnly = FALSE;
			if(FunctGroupArray[i].habitat_type == WC && (FunctGroupArray[i].invert_type == LG_PHY ||FunctGroupArray[i].invert_type == SM_PHY)){
				FunctGroupArray[i].isWCActiveOnly = TRUE;
			}

			i++;
		}
    }

    /** This needs to come out */
	for(guild = 0; guild < bm->K_num_tot_sp; guild++){
        if(FunctGroupArray[guild].isVertebrate == TRUE)
            FunctGroupArray[guild].groupType = AGE_STRUCTURED;
        else
            FunctGroupArray[guild].groupType = BIOMASS;
    }
	FunctGroupArray[PWNguild_id].groupType = AGE_STRUCTURED_BIOMASS;
	FunctGroupArray[CEPguild_id].groupType = AGE_STRUCTURED_BIOMASS;


	// Allocate the tracer array memory for each functional group.
	for(i = 0; i < bm->K_num_tot_sp; i++){
		FunctGroupArray[i].CoverTracer = -1;

		if(FunctGroupArray[i].isVertebrate == TRUE){
			FunctGroupArray[i].structNTracers = AllocInit1DArrayInt(bm->K_num_cohorts, 0);
			FunctGroupArray[i].resNTracers = AllocInit1DArrayInt(bm->K_num_cohorts, 0);
			FunctGroupArray[i].NumsTracers = AllocInit1DArrayInt(bm->K_num_cohorts, 0);
			FunctGroupArray[i].GrowthTracers = AllocInit1DArrayInt(bm->K_num_cohorts, 0);
			FunctGroupArray[i].EatTracers = AllocInit1DArrayInt(bm->K_num_cohorts, 0);
			FunctGroupArray[i].CatchTracers = AllocInit1DArrayInt(bm->K_num_cohorts, 0);
			FunctGroupArray[i].DiscardTracers = AllocInit1DArrayInt(bm->K_num_cohorts, 0);
			FunctGroupArray[i].totNTracers = AllocInit1DArrayInt(bm->K_num_cohorts, 0);
		}
		else{
			FunctGroupArray[i].totNTracers = AllocInit1DArrayInt(bm->K_num_cohorts, 0);
			FunctGroupArray[i].prodnTracers = AllocInit1DArrayInt(bm->K_num_cohorts, 0);
			FunctGroupArray[i].GrazingTracers = AllocInit1DArrayInt(bm->K_num_cohorts, 0);
			FunctGroupArray[i].invertProps = (InvertProps *)malloc(sizeof(InvertProps));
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

       FunctGroupArray[i].processProps =  (ProcessProps *)malloc(sizeof(ProcessProps) * FunctGroupArray[i].numCohorts);
       FunctGroupArray[i].speciesParams = AllocInit1DArrayDouble(tot_prms, 0.0);

       switch(FunctGroupArray[i].groupType){
            case AGE_STRUCTURED:
                FunctGroupArray[i].cohortSpeciesParams = AllocInit2DArrayDouble(cohortDepParams, 2, 0.0);
                FunctGroupArray[i].pSPEat = AllocInit3DArrayDouble(3, bm->K_num_tot_sp, 1, 0.0);
                break;
            case AGE_STRUCTURED_BIOMASS:
                FunctGroupArray[i].cohortSpeciesParams = AllocInit2DArrayDouble(cohortDepParams, FunctGroupArray[i].numCohorts,  0.0);
                FunctGroupArray[i].pSPEat = AllocInit3DArrayDouble(3, bm->K_num_tot_sp, FunctGroupArray[i].numCohorts, 0.0);
                /* Initialise invertebrate cohort sizes */
                FunctGroupArray[i].INVpopratio = AllocInit2DArrayDouble(FunctGroupArray[i].numCohorts, FunctGroupArray[i].numCohorts, 1.0 / (FunctGroupArray[i].numCohorts + small_num));
                FunctGroupArray[i].tempINVpopratio = AllocInit2DArrayDouble(invert_reprod_prm, FunctGroupArray[i].numCohorts, 0.0);
                FunctGroupArray[i].SpawnNow = AllocInit1DArrayInt(FunctGroupArray[i].numCohorts, 0.0);
                FunctGroupArray[i].AgeNow = AllocInit1DArrayInt(FunctGroupArray[i].numCohorts, 0.0);

                break;
            case BIOMASS:
                FunctGroupArray[i].cohortSpeciesParams = AllocInit2DArrayDouble(cohortDepParams, 1, 0.0);
                FunctGroupArray[i].pSPEat = AllocInit3DArrayDouble(3, bm->K_num_tot_sp,  1,0.0);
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

	for(guild = 0; guild < bm->K_num_tot_sp; guild++)
		if(FunctGroupArray[guild].groupType == AGE_STRUCTURED)
			wcOrder[eatIndex++] = guild;
	wcOrder[eatIndex++] = PBguild_id;
	wcOrder[eatIndex++] = DCguild_id;

	for(i = eatIndex; i < bm->K_num_tot_sp; i++)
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

	for(i = eatIndex; i < bm->K_num_tot_sp; i++)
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
	for(guild = 0; guild < bm->K_num_tot_sp; guild++)
		if(FunctGroupArray[guild].groupType == AGE_STRUCTURED)
			epiOrder[eatIndex++] = guild;

	for(i = eatIndex; i < bm->K_num_tot_sp; i++)
		epiOrder[eatIndex++] = -1;

	//TODO: check that the larger groups have diagtol== 2
	//quit("");
	if(debug)
        quit("");

	return TRUE;
}

/**
 *\brief Free up the functGroupArray memory.
 *
 *	Frees up each of the tracer arrays and then the functGroupArray array.
 */
void freeFunctionalGroupMemory(MSEBoxModel *bm)
{
	int i;

	for(i = 0; i < bm->K_num_tot_sp; i++){
		if(FunctGroupArray[i].isVertebrate == TRUE){
			i_free1d(FunctGroupArray[i].structNTracers);
			i_free1d(FunctGroupArray[i].resNTracers);
			i_free1d(FunctGroupArray[i].NumsTracers);
			i_free1d(FunctGroupArray[i].GrowthTracers);
			i_free1d(FunctGroupArray[i].EatTracers);
			i_free1d(FunctGroupArray[i].CatchTracers);
			i_free1d(FunctGroupArray[i].DiscardTracers);
			i_free1d(FunctGroupArray[i].totNTracers);
		}
		else{
			i_free1d(FunctGroupArray[i].totNTracers);
			i_free1d(FunctGroupArray[i].prodnTracers);
			i_free1d(FunctGroupArray[i].GrazingTracers);
			free(FunctGroupArray[i].invertProps);
		}
		free(FunctGroupArray[i].processProps);
        d_free1d(FunctGroupArray[i].speciesParams);

        /* Free the group type dependant arrays */
        switch(FunctGroupArray[i].groupType){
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


void assignTracerArrays(MSEBoxModel *bm)
{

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

    FunctGroupArray[PWNguild_id].spawnID = PWNspawn_id;;
    FunctGroupArray[CEPguild_id].spawnID = CEPspawn_id;

	//int fgIndex, cohort;
		FunctGroupArray[FPL_id].CatchTracers[0] = Planktiv_L_Fish1_Catch_i ;
		FunctGroupArray[FPL_id].CatchTracers[1] = Planktiv_L_Fish2_Catch_i ;
		FunctGroupArray[FPL_id].CatchTracers[2] = Planktiv_L_Fish3_Catch_i ;
		FunctGroupArray[FPL_id].CatchTracers[3] = Planktiv_L_Fish4_Catch_i ;
		FunctGroupArray[FPL_id].CatchTracers[4] = Planktiv_L_Fish5_Catch_i ;
		FunctGroupArray[FPL_id].CatchTracers[5] = Planktiv_L_Fish6_Catch_i ;
		FunctGroupArray[FPL_id].CatchTracers[6] = Planktiv_L_Fish7_Catch_i ;
		FunctGroupArray[FPL_id].CatchTracers[7] = Planktiv_L_Fish8_Catch_i ;
		FunctGroupArray[FPL_id].CatchTracers[8] = Planktiv_L_Fish9_Catch_i ;
		FunctGroupArray[FPL_id].CatchTracers[9] = Planktiv_L_Fish10_Catch_i ;
		FunctGroupArray[FPL_id].DiscardTracers[0] = Planktiv_L_Fish1_Discards_i;
		FunctGroupArray[FPL_id].DiscardTracers[1] = Planktiv_L_Fish2_Discards_i;
		FunctGroupArray[FPL_id].DiscardTracers[2] = Planktiv_L_Fish3_Discards_i;
		FunctGroupArray[FPL_id].DiscardTracers[3] = Planktiv_L_Fish4_Discards_i;
		FunctGroupArray[FPL_id].DiscardTracers[4] = Planktiv_L_Fish5_Discards_i;
		FunctGroupArray[FPL_id].DiscardTracers[5] = Planktiv_L_Fish6_Discards_i;
		FunctGroupArray[FPL_id].DiscardTracers[6] = Planktiv_L_Fish7_Discards_i;
		FunctGroupArray[FPL_id].DiscardTracers[7] = Planktiv_L_Fish8_Discards_i;
		FunctGroupArray[FPL_id].DiscardTracers[8] = Planktiv_L_Fish9_Discards_i;
		FunctGroupArray[FPL_id].DiscardTracers[9] = Planktiv_L_Fish10_Discards_i;

		FunctGroupArray[FPS_id].CatchTracers[0] = Planktiv_S_Fish1_Catch_i ;
		FunctGroupArray[FPS_id].CatchTracers[1] = Planktiv_S_Fish2_Catch_i ;
		FunctGroupArray[FPS_id].CatchTracers[2] = Planktiv_S_Fish3_Catch_i ;
		FunctGroupArray[FPS_id].CatchTracers[3] = Planktiv_S_Fish4_Catch_i ;
		FunctGroupArray[FPS_id].CatchTracers[4] = Planktiv_S_Fish5_Catch_i ;
		FunctGroupArray[FPS_id].CatchTracers[5] = Planktiv_S_Fish6_Catch_i ;
		FunctGroupArray[FPS_id].CatchTracers[6] = Planktiv_S_Fish7_Catch_i ;
		FunctGroupArray[FPS_id].CatchTracers[7] = Planktiv_S_Fish8_Catch_i ;
		FunctGroupArray[FPS_id].CatchTracers[8] = Planktiv_S_Fish9_Catch_i ;
		FunctGroupArray[FPS_id].CatchTracers[9] = Planktiv_S_Fish10_Catch_i ;
		FunctGroupArray[FPS_id].DiscardTracers[0] = Planktiv_S_Fish1_Discards_i;
		FunctGroupArray[FPS_id].DiscardTracers[1] = Planktiv_S_Fish2_Discards_i;
		FunctGroupArray[FPS_id].DiscardTracers[2] = Planktiv_S_Fish3_Discards_i;
		FunctGroupArray[FPS_id].DiscardTracers[3] = Planktiv_S_Fish4_Discards_i;
		FunctGroupArray[FPS_id].DiscardTracers[4] = Planktiv_S_Fish5_Discards_i;
		FunctGroupArray[FPS_id].DiscardTracers[5] = Planktiv_S_Fish6_Discards_i;
		FunctGroupArray[FPS_id].DiscardTracers[6] = Planktiv_S_Fish7_Discards_i;
		FunctGroupArray[FPS_id].DiscardTracers[7] = Planktiv_S_Fish8_Discards_i;
		FunctGroupArray[FPS_id].DiscardTracers[8] = Planktiv_S_Fish9_Discards_i;
		FunctGroupArray[FPS_id].DiscardTracers[9] = Planktiv_S_Fish10_Discards_i;

		FunctGroupArray[FPO_id].CatchTracers[0] = Planktiv_O_Fish1_Catch_i ;
		FunctGroupArray[FPO_id].CatchTracers[1] = Planktiv_O_Fish2_Catch_i ;
		FunctGroupArray[FPO_id].CatchTracers[2] = Planktiv_O_Fish3_Catch_i ;
		FunctGroupArray[FPO_id].CatchTracers[3] = Planktiv_O_Fish4_Catch_i ;
		FunctGroupArray[FPO_id].CatchTracers[4] = Planktiv_O_Fish5_Catch_i ;
		FunctGroupArray[FPO_id].CatchTracers[5] = Planktiv_O_Fish6_Catch_i ;
		FunctGroupArray[FPO_id].CatchTracers[6] = Planktiv_O_Fish7_Catch_i ;
		FunctGroupArray[FPO_id].CatchTracers[7] = Planktiv_O_Fish8_Catch_i ;
		FunctGroupArray[FPO_id].CatchTracers[8] = Planktiv_O_Fish9_Catch_i ;
		FunctGroupArray[FPO_id].CatchTracers[9] = Planktiv_O_Fish10_Catch_i ;
		FunctGroupArray[FPO_id].DiscardTracers[0] = Planktiv_O_Fish1_Discards_i;
		FunctGroupArray[FPO_id].DiscardTracers[1] = Planktiv_O_Fish2_Discards_i;
		FunctGroupArray[FPO_id].DiscardTracers[2] = Planktiv_O_Fish3_Discards_i;
		FunctGroupArray[FPO_id].DiscardTracers[3] = Planktiv_O_Fish4_Discards_i;
		FunctGroupArray[FPO_id].DiscardTracers[4] = Planktiv_O_Fish5_Discards_i;
		FunctGroupArray[FPO_id].DiscardTracers[5] = Planktiv_O_Fish6_Discards_i;
		FunctGroupArray[FPO_id].DiscardTracers[6] = Planktiv_O_Fish7_Discards_i;
		FunctGroupArray[FPO_id].DiscardTracers[7] = Planktiv_O_Fish8_Discards_i;
		FunctGroupArray[FPO_id].DiscardTracers[8] = Planktiv_O_Fish9_Discards_i;
		FunctGroupArray[FPO_id].DiscardTracers[9] = Planktiv_O_Fish10_Discards_i;

		FunctGroupArray[FVD_id].CatchTracers[0] = Pisciv_D_Fish1_Catch_i ;
		FunctGroupArray[FVD_id].CatchTracers[1] = Pisciv_D_Fish2_Catch_i ;
		FunctGroupArray[FVD_id].CatchTracers[2] = Pisciv_D_Fish3_Catch_i ;
		FunctGroupArray[FVD_id].CatchTracers[3] = Pisciv_D_Fish4_Catch_i ;
		FunctGroupArray[FVD_id].CatchTracers[4] = Pisciv_D_Fish5_Catch_i ;
		FunctGroupArray[FVD_id].CatchTracers[5] = Pisciv_D_Fish6_Catch_i ;
		FunctGroupArray[FVD_id].CatchTracers[6] = Pisciv_D_Fish7_Catch_i ;
		FunctGroupArray[FVD_id].CatchTracers[7] = Pisciv_D_Fish8_Catch_i ;
		FunctGroupArray[FVD_id].CatchTracers[8] = Pisciv_D_Fish9_Catch_i ;
		FunctGroupArray[FVD_id].CatchTracers[9] = Pisciv_D_Fish10_Catch_i ;
		FunctGroupArray[FVD_id].DiscardTracers[0] = Pisciv_D_Fish1_Discards_i;
		FunctGroupArray[FVD_id].DiscardTracers[1] = Pisciv_D_Fish2_Discards_i;
		FunctGroupArray[FVD_id].DiscardTracers[2] = Pisciv_D_Fish3_Discards_i;
		FunctGroupArray[FVD_id].DiscardTracers[3] = Pisciv_D_Fish4_Discards_i;
		FunctGroupArray[FVD_id].DiscardTracers[4] = Pisciv_D_Fish5_Discards_i;
		FunctGroupArray[FVD_id].DiscardTracers[5] = Pisciv_D_Fish6_Discards_i;
		FunctGroupArray[FVD_id].DiscardTracers[6] = Pisciv_D_Fish7_Discards_i;
		FunctGroupArray[FVD_id].DiscardTracers[7] = Pisciv_D_Fish8_Discards_i;
		FunctGroupArray[FVD_id].DiscardTracers[8] = Pisciv_D_Fish9_Discards_i;
		FunctGroupArray[FVD_id].DiscardTracers[9] = Pisciv_D_Fish10_Discards_i;

		FunctGroupArray[FVV_id].CatchTracers[0] = Pisciv_V_Fish1_Catch_i ;
		FunctGroupArray[FVV_id].CatchTracers[1] = Pisciv_V_Fish2_Catch_i ;
		FunctGroupArray[FVV_id].CatchTracers[2] = Pisciv_V_Fish3_Catch_i ;
		FunctGroupArray[FVV_id].CatchTracers[3] = Pisciv_V_Fish4_Catch_i ;
		FunctGroupArray[FVV_id].CatchTracers[4] = Pisciv_V_Fish5_Catch_i ;
		FunctGroupArray[FVV_id].CatchTracers[5] = Pisciv_V_Fish6_Catch_i ;
		FunctGroupArray[FVV_id].CatchTracers[6] = Pisciv_V_Fish7_Catch_i ;
		FunctGroupArray[FVV_id].CatchTracers[7] = Pisciv_V_Fish8_Catch_i ;
		FunctGroupArray[FVV_id].CatchTracers[8] = Pisciv_V_Fish9_Catch_i ;
		FunctGroupArray[FVV_id].CatchTracers[9] = Pisciv_V_Fish10_Catch_i ;
		FunctGroupArray[FVV_id].DiscardTracers[0] = Pisciv_V_Fish1_Discards_i;
		FunctGroupArray[FVV_id].DiscardTracers[1] = Pisciv_V_Fish2_Discards_i;
		FunctGroupArray[FVV_id].DiscardTracers[2] = Pisciv_V_Fish3_Discards_i;
		FunctGroupArray[FVV_id].DiscardTracers[3] = Pisciv_V_Fish4_Discards_i;
		FunctGroupArray[FVV_id].DiscardTracers[4] = Pisciv_V_Fish5_Discards_i;
		FunctGroupArray[FVV_id].DiscardTracers[5] = Pisciv_V_Fish6_Discards_i;
		FunctGroupArray[FVV_id].DiscardTracers[6] = Pisciv_V_Fish7_Discards_i;
		FunctGroupArray[FVV_id].DiscardTracers[7] = Pisciv_V_Fish8_Discards_i;
		FunctGroupArray[FVV_id].DiscardTracers[8] = Pisciv_V_Fish9_Discards_i;
		FunctGroupArray[FVV_id].DiscardTracers[9] = Pisciv_V_Fish10_Discards_i;

		FunctGroupArray[FVS_id].CatchTracers[0] = Pisciv_S_Fish1_Catch_i ;
		FunctGroupArray[FVS_id].CatchTracers[1] = Pisciv_S_Fish2_Catch_i ;
		FunctGroupArray[FVS_id].CatchTracers[2] = Pisciv_S_Fish3_Catch_i ;
		FunctGroupArray[FVS_id].CatchTracers[3] = Pisciv_S_Fish4_Catch_i ;
		FunctGroupArray[FVS_id].CatchTracers[4] = Pisciv_S_Fish5_Catch_i ;
		FunctGroupArray[FVS_id].CatchTracers[5] = Pisciv_S_Fish6_Catch_i ;
		FunctGroupArray[FVS_id].CatchTracers[6] = Pisciv_S_Fish7_Catch_i ;
		FunctGroupArray[FVS_id].CatchTracers[7] = Pisciv_S_Fish8_Catch_i ;
		FunctGroupArray[FVS_id].CatchTracers[8] = Pisciv_S_Fish9_Catch_i ;
		FunctGroupArray[FVS_id].CatchTracers[9] = Pisciv_S_Fish10_Catch_i ;
		FunctGroupArray[FVS_id].DiscardTracers[0] = Pisciv_S_Fish1_Discards_i;
		FunctGroupArray[FVS_id].DiscardTracers[1] = Pisciv_S_Fish2_Discards_i;
		FunctGroupArray[FVS_id].DiscardTracers[2] = Pisciv_S_Fish3_Discards_i;
		FunctGroupArray[FVS_id].DiscardTracers[3] = Pisciv_S_Fish4_Discards_i;
		FunctGroupArray[FVS_id].DiscardTracers[4] = Pisciv_S_Fish5_Discards_i;
		FunctGroupArray[FVS_id].DiscardTracers[5] = Pisciv_S_Fish6_Discards_i;
		FunctGroupArray[FVS_id].DiscardTracers[6] = Pisciv_S_Fish7_Discards_i;
		FunctGroupArray[FVS_id].DiscardTracers[7] = Pisciv_S_Fish8_Discards_i;
		FunctGroupArray[FVS_id].DiscardTracers[8] = Pisciv_S_Fish9_Discards_i;
		FunctGroupArray[FVS_id].DiscardTracers[9] = Pisciv_S_Fish10_Discards_i;

		FunctGroupArray[FVT_id].CatchTracers[0] = Pisciv_T_Fish1_Catch_i ;
		FunctGroupArray[FVT_id].CatchTracers[1] = Pisciv_T_Fish2_Catch_i ;
		FunctGroupArray[FVT_id].CatchTracers[2] = Pisciv_T_Fish3_Catch_i ;
		FunctGroupArray[FVT_id].CatchTracers[3] = Pisciv_T_Fish4_Catch_i ;
		FunctGroupArray[FVT_id].CatchTracers[4] = Pisciv_T_Fish5_Catch_i ;
		FunctGroupArray[FVT_id].CatchTracers[5] = Pisciv_T_Fish6_Catch_i ;
		FunctGroupArray[FVT_id].CatchTracers[6] = Pisciv_T_Fish7_Catch_i ;
		FunctGroupArray[FVT_id].CatchTracers[7] = Pisciv_T_Fish8_Catch_i ;
		FunctGroupArray[FVT_id].CatchTracers[8] = Pisciv_T_Fish9_Catch_i ;
		FunctGroupArray[FVT_id].CatchTracers[9] = Pisciv_T_Fish10_Catch_i ;
		FunctGroupArray[FVT_id].DiscardTracers[0] = Pisciv_T_Fish1_Discards_i;
		FunctGroupArray[FVT_id].DiscardTracers[1] = Pisciv_T_Fish2_Discards_i;
		FunctGroupArray[FVT_id].DiscardTracers[2] = Pisciv_T_Fish3_Discards_i;
		FunctGroupArray[FVT_id].DiscardTracers[3] = Pisciv_T_Fish4_Discards_i;
		FunctGroupArray[FVT_id].DiscardTracers[4] = Pisciv_T_Fish5_Discards_i;
		FunctGroupArray[FVT_id].DiscardTracers[5] = Pisciv_T_Fish6_Discards_i;
		FunctGroupArray[FVT_id].DiscardTracers[6] = Pisciv_T_Fish7_Discards_i;
		FunctGroupArray[FVT_id].DiscardTracers[7] = Pisciv_T_Fish8_Discards_i;
		FunctGroupArray[FVT_id].DiscardTracers[8] = Pisciv_T_Fish9_Discards_i;
		FunctGroupArray[FVT_id].DiscardTracers[9] = Pisciv_T_Fish10_Discards_i;

		FunctGroupArray[FVO_id].CatchTracers[0] = Pisciv_O_Fish1_Catch_i ;
		FunctGroupArray[FVO_id].CatchTracers[1] = Pisciv_O_Fish2_Catch_i ;
		FunctGroupArray[FVO_id].CatchTracers[2] = Pisciv_O_Fish3_Catch_i ;
		FunctGroupArray[FVO_id].CatchTracers[3] = Pisciv_O_Fish4_Catch_i ;
		FunctGroupArray[FVO_id].CatchTracers[4] = Pisciv_O_Fish5_Catch_i ;
		FunctGroupArray[FVO_id].CatchTracers[5] = Pisciv_O_Fish6_Catch_i ;
		FunctGroupArray[FVO_id].CatchTracers[6] = Pisciv_O_Fish7_Catch_i ;
		FunctGroupArray[FVO_id].CatchTracers[7] = Pisciv_O_Fish8_Catch_i ;
		FunctGroupArray[FVO_id].CatchTracers[8] = Pisciv_O_Fish9_Catch_i ;
		FunctGroupArray[FVO_id].CatchTracers[9] = Pisciv_O_Fish10_Catch_i ;
		FunctGroupArray[FVO_id].DiscardTracers[0] = Pisciv_O_Fish1_Discards_i;
		FunctGroupArray[FVO_id].DiscardTracers[1] = Pisciv_O_Fish2_Discards_i;
		FunctGroupArray[FVO_id].DiscardTracers[2] = Pisciv_O_Fish3_Discards_i;
		FunctGroupArray[FVO_id].DiscardTracers[3] = Pisciv_O_Fish4_Discards_i;
		FunctGroupArray[FVO_id].DiscardTracers[4] = Pisciv_O_Fish5_Discards_i;
		FunctGroupArray[FVO_id].DiscardTracers[5] = Pisciv_O_Fish6_Discards_i;
		FunctGroupArray[FVO_id].DiscardTracers[6] = Pisciv_O_Fish7_Discards_i;
		FunctGroupArray[FVO_id].DiscardTracers[7] = Pisciv_O_Fish8_Discards_i;
		FunctGroupArray[FVO_id].DiscardTracers[8] = Pisciv_O_Fish9_Discards_i;
		FunctGroupArray[FVO_id].DiscardTracers[9] = Pisciv_O_Fish10_Discards_i;

		FunctGroupArray[FVB_id].CatchTracers[0] = Pisciv_B_Fish1_Catch_i ;
		FunctGroupArray[FVB_id].CatchTracers[1] = Pisciv_B_Fish2_Catch_i ;
		FunctGroupArray[FVB_id].CatchTracers[2] = Pisciv_B_Fish3_Catch_i ;
		FunctGroupArray[FVB_id].CatchTracers[3] = Pisciv_B_Fish4_Catch_i ;
		FunctGroupArray[FVB_id].CatchTracers[4] = Pisciv_B_Fish5_Catch_i ;
		FunctGroupArray[FVB_id].CatchTracers[5] = Pisciv_B_Fish6_Catch_i ;
		FunctGroupArray[FVB_id].CatchTracers[6] = Pisciv_B_Fish7_Catch_i ;
		FunctGroupArray[FVB_id].CatchTracers[7] = Pisciv_B_Fish8_Catch_i ;
		FunctGroupArray[FVB_id].CatchTracers[8] = Pisciv_B_Fish9_Catch_i ;
		FunctGroupArray[FVB_id].CatchTracers[9] = Pisciv_B_Fish10_Catch_i ;
		FunctGroupArray[FVB_id].DiscardTracers[0] = Pisciv_B_Fish1_Discards_i;
		FunctGroupArray[FVB_id].DiscardTracers[1] = Pisciv_B_Fish2_Discards_i;
		FunctGroupArray[FVB_id].DiscardTracers[2] = Pisciv_B_Fish3_Discards_i;
		FunctGroupArray[FVB_id].DiscardTracers[3] = Pisciv_B_Fish4_Discards_i;
		FunctGroupArray[FVB_id].DiscardTracers[4] = Pisciv_B_Fish5_Discards_i;
		FunctGroupArray[FVB_id].DiscardTracers[5] = Pisciv_B_Fish6_Discards_i;
		FunctGroupArray[FVB_id].DiscardTracers[6] = Pisciv_B_Fish7_Discards_i;
		FunctGroupArray[FVB_id].DiscardTracers[7] = Pisciv_B_Fish8_Discards_i;
		FunctGroupArray[FVB_id].DiscardTracers[8] = Pisciv_B_Fish9_Discards_i;
		FunctGroupArray[FVB_id].DiscardTracers[9] = Pisciv_B_Fish10_Discards_i;

		FunctGroupArray[FMM_id].CatchTracers[0] = Mesopel_M_Fish1_Catch_i ;
		FunctGroupArray[FMM_id].CatchTracers[1] = Mesopel_M_Fish2_Catch_i ;
		FunctGroupArray[FMM_id].CatchTracers[2] = Mesopel_M_Fish3_Catch_i ;
		FunctGroupArray[FMM_id].CatchTracers[3] = Mesopel_M_Fish4_Catch_i ;
		FunctGroupArray[FMM_id].CatchTracers[4] = Mesopel_M_Fish5_Catch_i ;
		FunctGroupArray[FMM_id].CatchTracers[5] = Mesopel_M_Fish6_Catch_i ;
		FunctGroupArray[FMM_id].CatchTracers[6] = Mesopel_M_Fish7_Catch_i ;
		FunctGroupArray[FMM_id].CatchTracers[7] = Mesopel_M_Fish8_Catch_i ;
		FunctGroupArray[FMM_id].CatchTracers[8] = Mesopel_M_Fish9_Catch_i ;
		FunctGroupArray[FMM_id].CatchTracers[9] = Mesopel_M_Fish10_Catch_i ;
		FunctGroupArray[FMM_id].DiscardTracers[0] = Mesopel_M_Fish1_Discards_i;
		FunctGroupArray[FMM_id].DiscardTracers[1] = Mesopel_M_Fish2_Discards_i;
		FunctGroupArray[FMM_id].DiscardTracers[2] = Mesopel_M_Fish3_Discards_i;
		FunctGroupArray[FMM_id].DiscardTracers[3] = Mesopel_M_Fish4_Discards_i;
		FunctGroupArray[FMM_id].DiscardTracers[4] = Mesopel_M_Fish5_Discards_i;
		FunctGroupArray[FMM_id].DiscardTracers[5] = Mesopel_M_Fish6_Discards_i;
		FunctGroupArray[FMM_id].DiscardTracers[6] = Mesopel_M_Fish7_Discards_i;
		FunctGroupArray[FMM_id].DiscardTracers[7] = Mesopel_M_Fish8_Discards_i;
		FunctGroupArray[FMM_id].DiscardTracers[8] = Mesopel_M_Fish9_Discards_i;
		FunctGroupArray[FMM_id].DiscardTracers[9] = Mesopel_M_Fish10_Discards_i;

		FunctGroupArray[FMN_id].CatchTracers[0] = Mesopel_N_Fish1_Catch_i ;
		FunctGroupArray[FMN_id].CatchTracers[1] = Mesopel_N_Fish2_Catch_i ;
		FunctGroupArray[FMN_id].CatchTracers[2] = Mesopel_N_Fish3_Catch_i ;
		FunctGroupArray[FMN_id].CatchTracers[3] = Mesopel_N_Fish4_Catch_i ;
		FunctGroupArray[FMN_id].CatchTracers[4] = Mesopel_N_Fish5_Catch_i ;
		FunctGroupArray[FMN_id].CatchTracers[5] = Mesopel_N_Fish6_Catch_i ;
		FunctGroupArray[FMN_id].CatchTracers[6] = Mesopel_N_Fish7_Catch_i ;
		FunctGroupArray[FMN_id].CatchTracers[7] = Mesopel_N_Fish8_Catch_i ;
		FunctGroupArray[FMN_id].CatchTracers[8] = Mesopel_N_Fish9_Catch_i ;
		FunctGroupArray[FMN_id].CatchTracers[9] = Mesopel_N_Fish10_Catch_i ;
		FunctGroupArray[FMN_id].DiscardTracers[0] = Mesopel_N_Fish1_Discards_i;
		FunctGroupArray[FMN_id].DiscardTracers[1] = Mesopel_N_Fish2_Discards_i;
		FunctGroupArray[FMN_id].DiscardTracers[2] = Mesopel_N_Fish3_Discards_i;
		FunctGroupArray[FMN_id].DiscardTracers[3] = Mesopel_N_Fish4_Discards_i;
		FunctGroupArray[FMN_id].DiscardTracers[4] = Mesopel_N_Fish5_Discards_i;
		FunctGroupArray[FMN_id].DiscardTracers[5] = Mesopel_N_Fish6_Discards_i;
		FunctGroupArray[FMN_id].DiscardTracers[6] = Mesopel_N_Fish7_Discards_i;
		FunctGroupArray[FMN_id].DiscardTracers[7] = Mesopel_N_Fish8_Discards_i;
		FunctGroupArray[FMN_id].DiscardTracers[8] = Mesopel_N_Fish9_Discards_i;
		FunctGroupArray[FMN_id].DiscardTracers[9] = Mesopel_N_Fish10_Discards_i;


		FunctGroupArray[FBP_id].CatchTracers[0] = Benthopel_Fish1_Catch_i ;
		FunctGroupArray[FBP_id].CatchTracers[1] = Benthopel_Fish2_Catch_i ;
		FunctGroupArray[FBP_id].CatchTracers[2] = Benthopel_Fish3_Catch_i ;
		FunctGroupArray[FBP_id].CatchTracers[3] = Benthopel_Fish4_Catch_i ;
		FunctGroupArray[FBP_id].CatchTracers[4] = Benthopel_Fish5_Catch_i ;
		FunctGroupArray[FBP_id].CatchTracers[5] = Benthopel_Fish6_Catch_i ;
		FunctGroupArray[FBP_id].CatchTracers[6] = Benthopel_Fish7_Catch_i ;
		FunctGroupArray[FBP_id].CatchTracers[7] = Benthopel_Fish8_Catch_i ;
		FunctGroupArray[FBP_id].CatchTracers[8] = Benthopel_Fish9_Catch_i ;
		FunctGroupArray[FBP_id].CatchTracers[9] = Benthopel_Fish10_Catch_i ;
		FunctGroupArray[FBP_id].DiscardTracers[0] = Benthopel_Fish1_Discards_i;
		FunctGroupArray[FBP_id].DiscardTracers[1] = Benthopel_Fish2_Discards_i;
		FunctGroupArray[FBP_id].DiscardTracers[2] = Benthopel_Fish3_Discards_i;
		FunctGroupArray[FBP_id].DiscardTracers[3] = Benthopel_Fish4_Discards_i;
		FunctGroupArray[FBP_id].DiscardTracers[4] = Benthopel_Fish5_Discards_i;
		FunctGroupArray[FBP_id].DiscardTracers[5] = Benthopel_Fish6_Discards_i;
		FunctGroupArray[FBP_id].DiscardTracers[6] = Benthopel_Fish7_Discards_i;
		FunctGroupArray[FBP_id].DiscardTracers[7] = Benthopel_Fish8_Discards_i;
		FunctGroupArray[FBP_id].DiscardTracers[8] = Benthopel_Fish9_Discards_i;
		FunctGroupArray[FBP_id].DiscardTracers[9] = Benthopel_Fish10_Discards_i;

		FunctGroupArray[FDD_id].CatchTracers[0] = Demersal_D_Fish1_Catch_i ;
		FunctGroupArray[FDD_id].CatchTracers[1] = Demersal_D_Fish2_Catch_i ;
		FunctGroupArray[FDD_id].CatchTracers[2] = Demersal_D_Fish3_Catch_i ;
		FunctGroupArray[FDD_id].CatchTracers[3] = Demersal_D_Fish4_Catch_i ;
		FunctGroupArray[FDD_id].CatchTracers[4] = Demersal_D_Fish5_Catch_i ;
		FunctGroupArray[FDD_id].CatchTracers[5] = Demersal_D_Fish6_Catch_i ;
		FunctGroupArray[FDD_id].CatchTracers[6] = Demersal_D_Fish7_Catch_i ;
		FunctGroupArray[FDD_id].CatchTracers[7] = Demersal_D_Fish8_Catch_i ;
		FunctGroupArray[FDD_id].CatchTracers[8] = Demersal_D_Fish9_Catch_i ;
		FunctGroupArray[FDD_id].CatchTracers[9] = Demersal_D_Fish10_Catch_i ;
		FunctGroupArray[FDD_id].DiscardTracers[0] = Demersal_D_Fish1_Discards_i;
		FunctGroupArray[FDD_id].DiscardTracers[1] = Demersal_D_Fish2_Discards_i;
		FunctGroupArray[FDD_id].DiscardTracers[2] = Demersal_D_Fish3_Discards_i;
		FunctGroupArray[FDD_id].DiscardTracers[3] = Demersal_D_Fish4_Discards_i;
		FunctGroupArray[FDD_id].DiscardTracers[4] = Demersal_D_Fish5_Discards_i;
		FunctGroupArray[FDD_id].DiscardTracers[5] = Demersal_D_Fish6_Discards_i;
		FunctGroupArray[FDD_id].DiscardTracers[6] = Demersal_D_Fish7_Discards_i;
		FunctGroupArray[FDD_id].DiscardTracers[7] = Demersal_D_Fish8_Discards_i;
		FunctGroupArray[FDD_id].DiscardTracers[8] = Demersal_D_Fish9_Discards_i;
		FunctGroupArray[FDD_id].DiscardTracers[9] = Demersal_D_Fish10_Discards_i;

		FunctGroupArray[FDS_id].CatchTracers[0] = Demersal_S_Fish1_Catch_i ;
		FunctGroupArray[FDS_id].CatchTracers[1] = Demersal_S_Fish2_Catch_i ;
		FunctGroupArray[FDS_id].CatchTracers[2] = Demersal_S_Fish3_Catch_i ;
		FunctGroupArray[FDS_id].CatchTracers[3] = Demersal_S_Fish4_Catch_i ;
		FunctGroupArray[FDS_id].CatchTracers[4] = Demersal_S_Fish5_Catch_i ;
		FunctGroupArray[FDS_id].CatchTracers[5] = Demersal_S_Fish6_Catch_i ;
		FunctGroupArray[FDS_id].CatchTracers[6] = Demersal_S_Fish7_Catch_i ;
		FunctGroupArray[FDS_id].CatchTracers[7] = Demersal_S_Fish8_Catch_i ;
		FunctGroupArray[FDS_id].CatchTracers[8] = Demersal_S_Fish9_Catch_i ;
		FunctGroupArray[FDS_id].CatchTracers[9] = Demersal_S_Fish10_Catch_i ;
		FunctGroupArray[FDS_id].DiscardTracers[0] = Demersal_S_Fish1_Discards_i;
		FunctGroupArray[FDS_id].DiscardTracers[1] = Demersal_S_Fish2_Discards_i;
		FunctGroupArray[FDS_id].DiscardTracers[2] = Demersal_S_Fish3_Discards_i;
		FunctGroupArray[FDS_id].DiscardTracers[3] = Demersal_S_Fish4_Discards_i;
		FunctGroupArray[FDS_id].DiscardTracers[4] = Demersal_S_Fish5_Discards_i;
		FunctGroupArray[FDS_id].DiscardTracers[5] = Demersal_S_Fish6_Discards_i;
		FunctGroupArray[FDS_id].DiscardTracers[6] = Demersal_S_Fish7_Discards_i;
		FunctGroupArray[FDS_id].DiscardTracers[7] = Demersal_S_Fish8_Discards_i;
		FunctGroupArray[FDS_id].DiscardTracers[8] = Demersal_S_Fish9_Discards_i;
		FunctGroupArray[FDS_id].DiscardTracers[9] = Demersal_S_Fish10_Discards_i;

		FunctGroupArray[FDB_id].CatchTracers[0] = Demersal_B_Fish1_Catch_i ;
		FunctGroupArray[FDB_id].CatchTracers[1] = Demersal_B_Fish2_Catch_i ;
		FunctGroupArray[FDB_id].CatchTracers[2] = Demersal_B_Fish3_Catch_i ;
		FunctGroupArray[FDB_id].CatchTracers[3] = Demersal_B_Fish4_Catch_i ;
		FunctGroupArray[FDB_id].CatchTracers[4] = Demersal_B_Fish5_Catch_i ;
		FunctGroupArray[FDB_id].CatchTracers[5] = Demersal_B_Fish6_Catch_i ;
		FunctGroupArray[FDB_id].CatchTracers[6] = Demersal_B_Fish7_Catch_i ;
		FunctGroupArray[FDB_id].CatchTracers[7] = Demersal_B_Fish8_Catch_i ;
		FunctGroupArray[FDB_id].CatchTracers[8] = Demersal_B_Fish9_Catch_i ;
		FunctGroupArray[FDB_id].CatchTracers[9] = Demersal_B_Fish10_Catch_i ;
		FunctGroupArray[FDB_id].DiscardTracers[0] = Demersal_B_Fish1_Discards_i;
		FunctGroupArray[FDB_id].DiscardTracers[1] = Demersal_B_Fish2_Discards_i;
		FunctGroupArray[FDB_id].DiscardTracers[2] = Demersal_B_Fish3_Discards_i;
		FunctGroupArray[FDB_id].DiscardTracers[3] = Demersal_B_Fish4_Discards_i;
		FunctGroupArray[FDB_id].DiscardTracers[4] = Demersal_B_Fish5_Discards_i;
		FunctGroupArray[FDB_id].DiscardTracers[5] = Demersal_B_Fish6_Discards_i;
		FunctGroupArray[FDB_id].DiscardTracers[6] = Demersal_B_Fish7_Discards_i;
		FunctGroupArray[FDB_id].DiscardTracers[7] = Demersal_B_Fish8_Discards_i;
		FunctGroupArray[FDB_id].DiscardTracers[8] = Demersal_B_Fish9_Discards_i;
		FunctGroupArray[FDB_id].DiscardTracers[9] = Demersal_B_Fish10_Discards_i;

		FunctGroupArray[FDC_id].CatchTracers[0] = Demersal_DC_Fish1_Catch_i ;
		FunctGroupArray[FDC_id].CatchTracers[1] = Demersal_DC_Fish2_Catch_i ;
		FunctGroupArray[FDC_id].CatchTracers[2] = Demersal_DC_Fish3_Catch_i ;
		FunctGroupArray[FDC_id].CatchTracers[3] = Demersal_DC_Fish4_Catch_i ;
		FunctGroupArray[FDC_id].CatchTracers[4] = Demersal_DC_Fish5_Catch_i ;
		FunctGroupArray[FDC_id].CatchTracers[5] = Demersal_DC_Fish6_Catch_i ;
		FunctGroupArray[FDC_id].CatchTracers[6] = Demersal_DC_Fish7_Catch_i ;
		FunctGroupArray[FDC_id].CatchTracers[7] = Demersal_DC_Fish8_Catch_i ;
		FunctGroupArray[FDC_id].CatchTracers[8] = Demersal_DC_Fish9_Catch_i ;
		FunctGroupArray[FDC_id].CatchTracers[9] = Demersal_DC_Fish10_Catch_i ;
		FunctGroupArray[FDC_id].DiscardTracers[0] = Demersal_DC_Fish1_Discards_i;
		FunctGroupArray[FDC_id].DiscardTracers[1] = Demersal_DC_Fish2_Discards_i;
		FunctGroupArray[FDC_id].DiscardTracers[2] = Demersal_DC_Fish3_Discards_i;
		FunctGroupArray[FDC_id].DiscardTracers[3] = Demersal_DC_Fish4_Discards_i;
		FunctGroupArray[FDC_id].DiscardTracers[4] = Demersal_DC_Fish5_Discards_i;
		FunctGroupArray[FDC_id].DiscardTracers[5] = Demersal_DC_Fish6_Discards_i;
		FunctGroupArray[FDC_id].DiscardTracers[6] = Demersal_DC_Fish7_Discards_i;
		FunctGroupArray[FDC_id].DiscardTracers[7] = Demersal_DC_Fish8_Discards_i;
		FunctGroupArray[FDC_id].DiscardTracers[8] = Demersal_DC_Fish9_Discards_i;
		FunctGroupArray[FDC_id].DiscardTracers[9] = Demersal_DC_Fish10_Discards_i;

		FunctGroupArray[FDO_id].CatchTracers[0] = Demersal_O_Fish1_Catch_i ;
		FunctGroupArray[FDO_id].CatchTracers[1] = Demersal_O_Fish2_Catch_i ;
		FunctGroupArray[FDO_id].CatchTracers[2] = Demersal_O_Fish3_Catch_i ;
		FunctGroupArray[FDO_id].CatchTracers[3] = Demersal_O_Fish4_Catch_i ;
		FunctGroupArray[FDO_id].CatchTracers[4] = Demersal_O_Fish5_Catch_i ;
		FunctGroupArray[FDO_id].CatchTracers[5] = Demersal_O_Fish6_Catch_i ;
		FunctGroupArray[FDO_id].CatchTracers[6] = Demersal_O_Fish7_Catch_i ;
		FunctGroupArray[FDO_id].CatchTracers[7] = Demersal_O_Fish8_Catch_i ;
		FunctGroupArray[FDO_id].CatchTracers[8] = Demersal_O_Fish9_Catch_i ;
		FunctGroupArray[FDO_id].CatchTracers[9] = Demersal_O_Fish10_Catch_i ;
		FunctGroupArray[FDO_id].DiscardTracers[0] = Demersal_O_Fish1_Discards_i;
		FunctGroupArray[FDO_id].DiscardTracers[1] = Demersal_O_Fish2_Discards_i;
		FunctGroupArray[FDO_id].DiscardTracers[2] = Demersal_O_Fish3_Discards_i;
		FunctGroupArray[FDO_id].DiscardTracers[3] = Demersal_O_Fish4_Discards_i;
		FunctGroupArray[FDO_id].DiscardTracers[4] = Demersal_O_Fish5_Discards_i;
		FunctGroupArray[FDO_id].DiscardTracers[5] = Demersal_O_Fish6_Discards_i;
		FunctGroupArray[FDO_id].DiscardTracers[6] = Demersal_O_Fish7_Discards_i;
		FunctGroupArray[FDO_id].DiscardTracers[7] = Demersal_O_Fish8_Discards_i;
		FunctGroupArray[FDO_id].DiscardTracers[8] = Demersal_O_Fish9_Discards_i;
		FunctGroupArray[FDO_id].DiscardTracers[9] = Demersal_O_Fish10_Discards_i;

		FunctGroupArray[FDF_id].CatchTracers[0] = Demersal_F_Fish1_Catch_i ;
		FunctGroupArray[FDF_id].CatchTracers[1] = Demersal_F_Fish2_Catch_i ;
		FunctGroupArray[FDF_id].CatchTracers[2] = Demersal_F_Fish3_Catch_i ;
		FunctGroupArray[FDF_id].CatchTracers[3] = Demersal_F_Fish4_Catch_i ;
		FunctGroupArray[FDF_id].CatchTracers[4] = Demersal_F_Fish5_Catch_i ;
		FunctGroupArray[FDF_id].CatchTracers[5] = Demersal_F_Fish6_Catch_i ;
		FunctGroupArray[FDF_id].CatchTracers[6] = Demersal_F_Fish7_Catch_i ;
		FunctGroupArray[FDF_id].CatchTracers[7] = Demersal_F_Fish8_Catch_i ;
		FunctGroupArray[FDF_id].CatchTracers[8] = Demersal_F_Fish9_Catch_i ;
		FunctGroupArray[FDF_id].CatchTracers[9] = Demersal_F_Fish10_Catch_i ;
		FunctGroupArray[FDF_id].DiscardTracers[0] = Demersal_F_Fish1_Discards_i;
		FunctGroupArray[FDF_id].DiscardTracers[1] = Demersal_F_Fish2_Discards_i;
		FunctGroupArray[FDF_id].DiscardTracers[2] = Demersal_F_Fish3_Discards_i;
		FunctGroupArray[FDF_id].DiscardTracers[3] = Demersal_F_Fish4_Discards_i;
		FunctGroupArray[FDF_id].DiscardTracers[4] = Demersal_F_Fish5_Discards_i;
		FunctGroupArray[FDF_id].DiscardTracers[5] = Demersal_F_Fish6_Discards_i;
		FunctGroupArray[FDF_id].DiscardTracers[6] = Demersal_F_Fish7_Discards_i;
		FunctGroupArray[FDF_id].DiscardTracers[7] = Demersal_F_Fish8_Discards_i;
		FunctGroupArray[FDF_id].DiscardTracers[8] = Demersal_F_Fish9_Discards_i;
		FunctGroupArray[FDF_id].DiscardTracers[9] = Demersal_F_Fish10_Discards_i;

		FunctGroupArray[FDE_id].CatchTracers[0] = Demersal_E_Fish1_Catch_i ;
		FunctGroupArray[FDE_id].CatchTracers[1] = Demersal_E_Fish2_Catch_i ;
		FunctGroupArray[FDE_id].CatchTracers[2] = Demersal_E_Fish3_Catch_i ;
		FunctGroupArray[FDE_id].CatchTracers[3] = Demersal_E_Fish4_Catch_i ;
		FunctGroupArray[FDE_id].CatchTracers[4] = Demersal_E_Fish5_Catch_i ;
		FunctGroupArray[FDE_id].CatchTracers[5] = Demersal_E_Fish6_Catch_i ;
		FunctGroupArray[FDE_id].CatchTracers[6] = Demersal_E_Fish7_Catch_i ;
		FunctGroupArray[FDE_id].CatchTracers[7] = Demersal_E_Fish8_Catch_i ;
		FunctGroupArray[FDE_id].CatchTracers[8] = Demersal_E_Fish9_Catch_i ;
		FunctGroupArray[FDE_id].CatchTracers[9] = Demersal_E_Fish10_Catch_i ;
		FunctGroupArray[FDE_id].DiscardTracers[0] = Demersal_E_Fish1_Discards_i;
		FunctGroupArray[FDE_id].DiscardTracers[1] = Demersal_E_Fish2_Discards_i;
		FunctGroupArray[FDE_id].DiscardTracers[2] = Demersal_E_Fish3_Discards_i;
		FunctGroupArray[FDE_id].DiscardTracers[3] = Demersal_E_Fish4_Discards_i;
		FunctGroupArray[FDE_id].DiscardTracers[4] = Demersal_E_Fish5_Discards_i;
		FunctGroupArray[FDE_id].DiscardTracers[5] = Demersal_E_Fish6_Discards_i;
		FunctGroupArray[FDE_id].DiscardTracers[6] = Demersal_E_Fish7_Discards_i;
		FunctGroupArray[FDE_id].DiscardTracers[7] = Demersal_E_Fish8_Discards_i;
		FunctGroupArray[FDE_id].DiscardTracers[8] = Demersal_E_Fish9_Discards_i;
		FunctGroupArray[FDE_id].DiscardTracers[9] = Demersal_E_Fish10_Discards_i;

		FunctGroupArray[FDM_id].CatchTracers[0] = Demersal_M_Fish1_Catch_i ;
		FunctGroupArray[FDM_id].CatchTracers[1] = Demersal_M_Fish2_Catch_i ;
		FunctGroupArray[FDM_id].CatchTracers[2] = Demersal_M_Fish3_Catch_i ;
		FunctGroupArray[FDM_id].CatchTracers[3] = Demersal_M_Fish4_Catch_i ;
		FunctGroupArray[FDM_id].CatchTracers[4] = Demersal_M_Fish5_Catch_i ;
		FunctGroupArray[FDM_id].CatchTracers[5] = Demersal_M_Fish6_Catch_i ;
		FunctGroupArray[FDM_id].CatchTracers[6] = Demersal_M_Fish7_Catch_i ;
		FunctGroupArray[FDM_id].CatchTracers[7] = Demersal_M_Fish8_Catch_i ;
		FunctGroupArray[FDM_id].CatchTracers[8] = Demersal_M_Fish9_Catch_i ;
		FunctGroupArray[FDM_id].CatchTracers[9] = Demersal_M_Fish10_Catch_i ;
		FunctGroupArray[FDM_id].DiscardTracers[0] = Demersal_M_Fish1_Discards_i;
		FunctGroupArray[FDM_id].DiscardTracers[1] = Demersal_M_Fish2_Discards_i;
		FunctGroupArray[FDM_id].DiscardTracers[2] = Demersal_M_Fish3_Discards_i;
		FunctGroupArray[FDM_id].DiscardTracers[3] = Demersal_M_Fish4_Discards_i;
		FunctGroupArray[FDM_id].DiscardTracers[4] = Demersal_M_Fish5_Discards_i;
		FunctGroupArray[FDM_id].DiscardTracers[5] = Demersal_M_Fish6_Discards_i;
		FunctGroupArray[FDM_id].DiscardTracers[6] = Demersal_M_Fish7_Discards_i;
		FunctGroupArray[FDM_id].DiscardTracers[7] = Demersal_M_Fish8_Discards_i;
		FunctGroupArray[FDM_id].DiscardTracers[8] = Demersal_M_Fish9_Discards_i;
		FunctGroupArray[FDM_id].DiscardTracers[9] = Demersal_M_Fish10_Discards_i;

		FunctGroupArray[FDP_id].CatchTracers[0] = Demersal_P_Fish1_Catch_i ;
		FunctGroupArray[FDP_id].CatchTracers[1] = Demersal_P_Fish2_Catch_i ;
		FunctGroupArray[FDP_id].CatchTracers[2] = Demersal_P_Fish3_Catch_i ;
		FunctGroupArray[FDP_id].CatchTracers[3] = Demersal_P_Fish4_Catch_i ;
		FunctGroupArray[FDP_id].CatchTracers[4] = Demersal_P_Fish5_Catch_i ;
		FunctGroupArray[FDP_id].CatchTracers[5] = Demersal_P_Fish6_Catch_i ;
		FunctGroupArray[FDP_id].CatchTracers[6] = Demersal_P_Fish7_Catch_i ;
		FunctGroupArray[FDP_id].CatchTracers[7] = Demersal_P_Fish8_Catch_i ;
		FunctGroupArray[FDP_id].CatchTracers[8] = Demersal_P_Fish9_Catch_i ;
		FunctGroupArray[FDP_id].CatchTracers[9] = Demersal_P_Fish10_Catch_i ;
		FunctGroupArray[FDP_id].DiscardTracers[0] = Demersal_P_Fish1_Discards_i;
		FunctGroupArray[FDP_id].DiscardTracers[1] = Demersal_P_Fish2_Discards_i;
		FunctGroupArray[FDP_id].DiscardTracers[2] = Demersal_P_Fish3_Discards_i;
		FunctGroupArray[FDP_id].DiscardTracers[3] = Demersal_P_Fish4_Discards_i;
		FunctGroupArray[FDP_id].DiscardTracers[4] = Demersal_P_Fish5_Discards_i;
		FunctGroupArray[FDP_id].DiscardTracers[5] = Demersal_P_Fish6_Discards_i;
		FunctGroupArray[FDP_id].DiscardTracers[6] = Demersal_P_Fish7_Discards_i;
		FunctGroupArray[FDP_id].DiscardTracers[7] = Demersal_P_Fish8_Discards_i;
		FunctGroupArray[FDP_id].DiscardTracers[8] = Demersal_P_Fish9_Discards_i;
		FunctGroupArray[FDP_id].DiscardTracers[9] = Demersal_P_Fish10_Discards_i;

		FunctGroupArray[SHB_id].CatchTracers[0] = Shark_B1_Catch_i ;
		FunctGroupArray[SHB_id].CatchTracers[1] = Shark_B2_Catch_i ;
		FunctGroupArray[SHB_id].CatchTracers[2] = Shark_B3_Catch_i ;
		FunctGroupArray[SHB_id].CatchTracers[3] = Shark_B4_Catch_i ;
		FunctGroupArray[SHB_id].CatchTracers[4] = Shark_B5_Catch_i ;
		FunctGroupArray[SHB_id].CatchTracers[5] = Shark_B6_Catch_i ;
		FunctGroupArray[SHB_id].CatchTracers[6] = Shark_B7_Catch_i ;
		FunctGroupArray[SHB_id].CatchTracers[7] = Shark_B8_Catch_i ;
		FunctGroupArray[SHB_id].CatchTracers[8] = Shark_B9_Catch_i ;
		FunctGroupArray[SHB_id].CatchTracers[9] = Shark_B10_Catch_i ;
		FunctGroupArray[SHB_id].DiscardTracers[0] = Shark_B1_Discards_i;
		FunctGroupArray[SHB_id].DiscardTracers[1] = Shark_B2_Discards_i;
		FunctGroupArray[SHB_id].DiscardTracers[2] = Shark_B3_Discards_i;
		FunctGroupArray[SHB_id].DiscardTracers[3] = Shark_B4_Discards_i;
		FunctGroupArray[SHB_id].DiscardTracers[4] = Shark_B5_Discards_i;
		FunctGroupArray[SHB_id].DiscardTracers[5] = Shark_B6_Discards_i;
		FunctGroupArray[SHB_id].DiscardTracers[6] = Shark_B7_Discards_i;
		FunctGroupArray[SHB_id].DiscardTracers[7] = Shark_B8_Discards_i;
		FunctGroupArray[SHB_id].DiscardTracers[8] = Shark_B9_Discards_i;
		FunctGroupArray[SHB_id].DiscardTracers[9] = Shark_B10_Discards_i;

		FunctGroupArray[SHD_id].CatchTracers[0] = Shark_D1_Catch_i ;
		FunctGroupArray[SHD_id].CatchTracers[1] = Shark_D2_Catch_i ;
		FunctGroupArray[SHD_id].CatchTracers[2] = Shark_D3_Catch_i ;
		FunctGroupArray[SHD_id].CatchTracers[3] = Shark_D4_Catch_i ;
		FunctGroupArray[SHD_id].CatchTracers[4] = Shark_D5_Catch_i ;
		FunctGroupArray[SHD_id].CatchTracers[5] = Shark_D6_Catch_i ;
		FunctGroupArray[SHD_id].CatchTracers[6] = Shark_D7_Catch_i ;
		FunctGroupArray[SHD_id].CatchTracers[7] = Shark_D8_Catch_i ;
		FunctGroupArray[SHD_id].CatchTracers[8] = Shark_D9_Catch_i ;
		FunctGroupArray[SHD_id].CatchTracers[9] = Shark_D10_Catch_i ;
		FunctGroupArray[SHD_id].DiscardTracers[0] = Shark_D1_Discards_i;
		FunctGroupArray[SHD_id].DiscardTracers[1] = Shark_D2_Discards_i;
		FunctGroupArray[SHD_id].DiscardTracers[2] = Shark_D3_Discards_i;
		FunctGroupArray[SHD_id].DiscardTracers[3] = Shark_D4_Discards_i;
		FunctGroupArray[SHD_id].DiscardTracers[4] = Shark_D5_Discards_i;
		FunctGroupArray[SHD_id].DiscardTracers[5] = Shark_D6_Discards_i;
		FunctGroupArray[SHD_id].DiscardTracers[6] = Shark_D7_Discards_i;
		FunctGroupArray[SHD_id].DiscardTracers[7] = Shark_D8_Discards_i;
		FunctGroupArray[SHD_id].DiscardTracers[8] = Shark_D9_Discards_i;
		FunctGroupArray[SHD_id].DiscardTracers[9] = Shark_D10_Discards_i;

		FunctGroupArray[SHC_id].CatchTracers[0] = Shark_C1_Catch_i ;
		FunctGroupArray[SHC_id].CatchTracers[1] = Shark_C2_Catch_i ;
		FunctGroupArray[SHC_id].CatchTracers[2] = Shark_C3_Catch_i ;
		FunctGroupArray[SHC_id].CatchTracers[3] = Shark_C4_Catch_i ;
		FunctGroupArray[SHC_id].CatchTracers[4] = Shark_C5_Catch_i ;
		FunctGroupArray[SHC_id].CatchTracers[5] = Shark_C6_Catch_i ;
		FunctGroupArray[SHC_id].CatchTracers[6] = Shark_C7_Catch_i ;
		FunctGroupArray[SHC_id].CatchTracers[7] = Shark_C8_Catch_i ;
		FunctGroupArray[SHC_id].CatchTracers[8] = Shark_C9_Catch_i ;
		FunctGroupArray[SHC_id].CatchTracers[9] = Shark_C10_Catch_i ;
		FunctGroupArray[SHC_id].DiscardTracers[0] = Shark_C1_Discards_i;
		FunctGroupArray[SHC_id].DiscardTracers[1] = Shark_C2_Discards_i;
		FunctGroupArray[SHC_id].DiscardTracers[2] = Shark_C3_Discards_i;
		FunctGroupArray[SHC_id].DiscardTracers[3] = Shark_C4_Discards_i;
		FunctGroupArray[SHC_id].DiscardTracers[4] = Shark_C5_Discards_i;
		FunctGroupArray[SHC_id].DiscardTracers[5] = Shark_C6_Discards_i;
		FunctGroupArray[SHC_id].DiscardTracers[6] = Shark_C7_Discards_i;
		FunctGroupArray[SHC_id].DiscardTracers[7] = Shark_C8_Discards_i;
		FunctGroupArray[SHC_id].DiscardTracers[8] = Shark_C9_Discards_i;
		FunctGroupArray[SHC_id].DiscardTracers[9] = Shark_C10_Discards_i;

		FunctGroupArray[SHP_id].CatchTracers[0] = Shark_P1_Catch_i ;
		FunctGroupArray[SHP_id].CatchTracers[1] = Shark_P2_Catch_i ;
		FunctGroupArray[SHP_id].CatchTracers[2] = Shark_P3_Catch_i ;
		FunctGroupArray[SHP_id].CatchTracers[3] = Shark_P4_Catch_i ;
		FunctGroupArray[SHP_id].CatchTracers[4] = Shark_P5_Catch_i ;
		FunctGroupArray[SHP_id].CatchTracers[5] = Shark_P6_Catch_i ;
		FunctGroupArray[SHP_id].CatchTracers[6] = Shark_P7_Catch_i ;
		FunctGroupArray[SHP_id].CatchTracers[7] = Shark_P8_Catch_i ;
		FunctGroupArray[SHP_id].CatchTracers[8] = Shark_P9_Catch_i ;
		FunctGroupArray[SHP_id].CatchTracers[9] = Shark_P10_Catch_i ;
		FunctGroupArray[SHP_id].DiscardTracers[0] = Shark_P1_Discards_i;
		FunctGroupArray[SHP_id].DiscardTracers[1] = Shark_P2_Discards_i;
		FunctGroupArray[SHP_id].DiscardTracers[2] = Shark_P3_Discards_i;
		FunctGroupArray[SHP_id].DiscardTracers[3] = Shark_P4_Discards_i;
		FunctGroupArray[SHP_id].DiscardTracers[4] = Shark_P5_Discards_i;
		FunctGroupArray[SHP_id].DiscardTracers[5] = Shark_P6_Discards_i;
		FunctGroupArray[SHP_id].DiscardTracers[6] = Shark_P7_Discards_i;
		FunctGroupArray[SHP_id].DiscardTracers[7] = Shark_P8_Discards_i;
		FunctGroupArray[SHP_id].DiscardTracers[8] = Shark_P9_Discards_i;
		FunctGroupArray[SHP_id].DiscardTracers[9] = Shark_P10_Discards_i;

		FunctGroupArray[SHR_id].CatchTracers[0] = Shark_R1_Catch_i ;
		FunctGroupArray[SHR_id].CatchTracers[1] = Shark_R2_Catch_i ;
		FunctGroupArray[SHR_id].CatchTracers[2] = Shark_R3_Catch_i ;
		FunctGroupArray[SHR_id].CatchTracers[3] = Shark_R4_Catch_i ;
		FunctGroupArray[SHR_id].CatchTracers[4] = Shark_R5_Catch_i ;
		FunctGroupArray[SHR_id].CatchTracers[5] = Shark_R6_Catch_i ;
		FunctGroupArray[SHR_id].CatchTracers[6] = Shark_R7_Catch_i ;
		FunctGroupArray[SHR_id].CatchTracers[7] = Shark_R8_Catch_i ;
		FunctGroupArray[SHR_id].CatchTracers[8] = Shark_R9_Catch_i ;
		FunctGroupArray[SHR_id].CatchTracers[9] = Shark_R10_Catch_i ;
		FunctGroupArray[SHR_id].DiscardTracers[0] = Shark_R1_Discards_i;
		FunctGroupArray[SHR_id].DiscardTracers[1] = Shark_R2_Discards_i;
		FunctGroupArray[SHR_id].DiscardTracers[2] = Shark_R3_Discards_i;
		FunctGroupArray[SHR_id].DiscardTracers[3] = Shark_R4_Discards_i;
		FunctGroupArray[SHR_id].DiscardTracers[4] = Shark_R5_Discards_i;
		FunctGroupArray[SHR_id].DiscardTracers[5] = Shark_R6_Discards_i;
		FunctGroupArray[SHR_id].DiscardTracers[6] = Shark_R7_Discards_i;
		FunctGroupArray[SHR_id].DiscardTracers[7] = Shark_R8_Discards_i;
		FunctGroupArray[SHR_id].DiscardTracers[8] = Shark_R9_Discards_i;
		FunctGroupArray[SHR_id].DiscardTracers[9] = Shark_R10_Discards_i;

		FunctGroupArray[SSK_id].CatchTracers[0] = SkateRay1_Catch_i ;
		FunctGroupArray[SSK_id].CatchTracers[1] = SkateRay2_Catch_i ;
		FunctGroupArray[SSK_id].CatchTracers[2] = SkateRay3_Catch_i ;
		FunctGroupArray[SSK_id].CatchTracers[3] = SkateRay4_Catch_i ;
		FunctGroupArray[SSK_id].CatchTracers[4] = SkateRay5_Catch_i ;
		FunctGroupArray[SSK_id].CatchTracers[5] = SkateRay6_Catch_i ;
		FunctGroupArray[SSK_id].CatchTracers[6] = SkateRay7_Catch_i ;
		FunctGroupArray[SSK_id].CatchTracers[7] = SkateRay8_Catch_i ;
		FunctGroupArray[SSK_id].CatchTracers[8] = SkateRay9_Catch_i ;
		FunctGroupArray[SSK_id].CatchTracers[9] = SkateRay10_Catch_i ;
		FunctGroupArray[SSK_id].DiscardTracers[0] = SkateRay1_Discards_i;
		FunctGroupArray[SSK_id].DiscardTracers[1] = SkateRay2_Discards_i;
		FunctGroupArray[SSK_id].DiscardTracers[2] = SkateRay3_Discards_i;
		FunctGroupArray[SSK_id].DiscardTracers[3] = SkateRay4_Discards_i;
		FunctGroupArray[SSK_id].DiscardTracers[4] = SkateRay5_Discards_i;
		FunctGroupArray[SSK_id].DiscardTracers[5] = SkateRay6_Discards_i;
		FunctGroupArray[SSK_id].DiscardTracers[6] = SkateRay7_Discards_i;
		FunctGroupArray[SSK_id].DiscardTracers[7] = SkateRay8_Discards_i;
		FunctGroupArray[SSK_id].DiscardTracers[8] = SkateRay9_Discards_i;
		FunctGroupArray[SSK_id].DiscardTracers[9] = SkateRay10_Discards_i;

		FunctGroupArray[SB_id].CatchTracers[0] = Seabird1_Catch_i ;
		FunctGroupArray[SB_id].CatchTracers[1] = Seabird2_Catch_i ;
		FunctGroupArray[SB_id].CatchTracers[2] = Seabird3_Catch_i ;
		FunctGroupArray[SB_id].CatchTracers[3] = Seabird4_Catch_i ;
		FunctGroupArray[SB_id].CatchTracers[4] = Seabird5_Catch_i ;
		FunctGroupArray[SB_id].CatchTracers[5] = Seabird6_Catch_i ;
		FunctGroupArray[SB_id].CatchTracers[6] = Seabird7_Catch_i ;
		FunctGroupArray[SB_id].CatchTracers[7] = Seabird8_Catch_i ;
		FunctGroupArray[SB_id].CatchTracers[8] = Seabird9_Catch_i ;
		FunctGroupArray[SB_id].CatchTracers[9] = Seabird10_Catch_i ;
		FunctGroupArray[SB_id].DiscardTracers[0] = Seabird1_Discards_i;
		FunctGroupArray[SB_id].DiscardTracers[1] = Seabird2_Discards_i;
		FunctGroupArray[SB_id].DiscardTracers[2] = Seabird3_Discards_i;
		FunctGroupArray[SB_id].DiscardTracers[3] = Seabird4_Discards_i;
		FunctGroupArray[SB_id].DiscardTracers[4] = Seabird5_Discards_i;
		FunctGroupArray[SB_id].DiscardTracers[5] = Seabird6_Discards_i;
		FunctGroupArray[SB_id].DiscardTracers[6] = Seabird7_Discards_i;
		FunctGroupArray[SB_id].DiscardTracers[7] = Seabird8_Discards_i;
		FunctGroupArray[SB_id].DiscardTracers[8] = Seabird9_Discards_i;
		FunctGroupArray[SB_id].DiscardTracers[9] = Seabird10_Discards_i;

		FunctGroupArray[SP_id].CatchTracers[0] = Penguin1_Catch_i ;
		FunctGroupArray[SP_id].CatchTracers[1] = Penguin2_Catch_i ;
		FunctGroupArray[SP_id].CatchTracers[2] = Penguin3_Catch_i ;
		FunctGroupArray[SP_id].CatchTracers[3] = Penguin4_Catch_i ;
		FunctGroupArray[SP_id].CatchTracers[4] = Penguin5_Catch_i ;
		FunctGroupArray[SP_id].CatchTracers[5] = Penguin6_Catch_i ;
		FunctGroupArray[SP_id].CatchTracers[6] = Penguin7_Catch_i ;
		FunctGroupArray[SP_id].CatchTracers[7] = Penguin8_Catch_i ;
		FunctGroupArray[SP_id].CatchTracers[8] = Penguin9_Catch_i ;
		FunctGroupArray[SP_id].CatchTracers[9] = Penguin10_Catch_i ;
		FunctGroupArray[SP_id].DiscardTracers[0] = Penguin1_Discards_i;
		FunctGroupArray[SP_id].DiscardTracers[1] = Penguin2_Discards_i;
		FunctGroupArray[SP_id].DiscardTracers[2] = Penguin3_Discards_i;
		FunctGroupArray[SP_id].DiscardTracers[3] = Penguin4_Discards_i;
		FunctGroupArray[SP_id].DiscardTracers[4] = Penguin5_Discards_i;
		FunctGroupArray[SP_id].DiscardTracers[5] = Penguin6_Discards_i;
		FunctGroupArray[SP_id].DiscardTracers[6] = Penguin7_Discards_i;
		FunctGroupArray[SP_id].DiscardTracers[7] = Penguin8_Discards_i;
		FunctGroupArray[SP_id].DiscardTracers[8] = Penguin9_Discards_i;
		FunctGroupArray[SP_id].DiscardTracers[9] = Penguin10_Discards_i;

		FunctGroupArray[PIN_id].CatchTracers[0] = Pinniped1_Catch_i ;
		FunctGroupArray[PIN_id].CatchTracers[1] = Pinniped2_Catch_i ;
		FunctGroupArray[PIN_id].CatchTracers[2] = Pinniped3_Catch_i ;
		FunctGroupArray[PIN_id].CatchTracers[3] = Pinniped4_Catch_i ;
		FunctGroupArray[PIN_id].CatchTracers[4] = Pinniped5_Catch_i ;
		FunctGroupArray[PIN_id].CatchTracers[5] = Pinniped6_Catch_i ;
		FunctGroupArray[PIN_id].CatchTracers[6] = Pinniped7_Catch_i ;
		FunctGroupArray[PIN_id].CatchTracers[7] = Pinniped8_Catch_i ;
		FunctGroupArray[PIN_id].CatchTracers[8] = Pinniped9_Catch_i ;
		FunctGroupArray[PIN_id].CatchTracers[9] = Pinniped10_Catch_i ;
		FunctGroupArray[PIN_id].DiscardTracers[0] = Pinniped1_Discards_i;
		FunctGroupArray[PIN_id].DiscardTracers[1] = Pinniped2_Discards_i;
		FunctGroupArray[PIN_id].DiscardTracers[2] = Pinniped3_Discards_i;
		FunctGroupArray[PIN_id].DiscardTracers[3] = Pinniped4_Discards_i;
		FunctGroupArray[PIN_id].DiscardTracers[4] = Pinniped5_Discards_i;
		FunctGroupArray[PIN_id].DiscardTracers[5] = Pinniped6_Discards_i;
		FunctGroupArray[PIN_id].DiscardTracers[6] = Pinniped7_Discards_i;
		FunctGroupArray[PIN_id].DiscardTracers[7] = Pinniped8_Discards_i;
		FunctGroupArray[PIN_id].DiscardTracers[8] = Pinniped9_Discards_i;
		FunctGroupArray[PIN_id].DiscardTracers[9] = Pinniped10_Discards_i;

		FunctGroupArray[WDG_id].CatchTracers[0] = Dugong1_Catch_i ;
		FunctGroupArray[WDG_id].CatchTracers[1] = Dugong2_Catch_i ;
		FunctGroupArray[WDG_id].CatchTracers[2] = Dugong3_Catch_i ;
		FunctGroupArray[WDG_id].CatchTracers[3] = Dugong4_Catch_i ;
		FunctGroupArray[WDG_id].CatchTracers[4] = Dugong5_Catch_i ;
		FunctGroupArray[WDG_id].CatchTracers[5] = Dugong6_Catch_i ;
		FunctGroupArray[WDG_id].CatchTracers[6] = Dugong7_Catch_i ;
		FunctGroupArray[WDG_id].CatchTracers[7] = Dugong8_Catch_i ;
		FunctGroupArray[WDG_id].CatchTracers[8] = Dugong9_Catch_i ;
		FunctGroupArray[WDG_id].CatchTracers[9] = Dugong10_Catch_i ;
		FunctGroupArray[WDG_id].DiscardTracers[0] = Dugong1_Discards_i;
		FunctGroupArray[WDG_id].DiscardTracers[1] = Dugong2_Discards_i;
		FunctGroupArray[WDG_id].DiscardTracers[2] = Dugong3_Discards_i;
		FunctGroupArray[WDG_id].DiscardTracers[3] = Dugong4_Discards_i;
		FunctGroupArray[WDG_id].DiscardTracers[4] = Dugong5_Discards_i;
		FunctGroupArray[WDG_id].DiscardTracers[5] = Dugong6_Discards_i;
		FunctGroupArray[WDG_id].DiscardTracers[6] = Dugong7_Discards_i;
		FunctGroupArray[WDG_id].DiscardTracers[7] = Dugong8_Discards_i;
		FunctGroupArray[WDG_id].DiscardTracers[8] = Dugong9_Discards_i;
		FunctGroupArray[WDG_id].DiscardTracers[9] = Dugong10_Discards_i;

		FunctGroupArray[REP_id].CatchTracers[0] = Reptile1_Catch_i ;
		FunctGroupArray[REP_id].CatchTracers[1] = Reptile2_Catch_i ;
		FunctGroupArray[REP_id].CatchTracers[2] = Reptile3_Catch_i ;
		FunctGroupArray[REP_id].CatchTracers[3] = Reptile4_Catch_i ;
		FunctGroupArray[REP_id].CatchTracers[4] = Reptile5_Catch_i ;
		FunctGroupArray[REP_id].CatchTracers[5] = Reptile6_Catch_i ;
		FunctGroupArray[REP_id].CatchTracers[6] = Reptile7_Catch_i ;
		FunctGroupArray[REP_id].CatchTracers[7] = Reptile8_Catch_i ;
		FunctGroupArray[REP_id].CatchTracers[8] = Reptile9_Catch_i ;
		FunctGroupArray[REP_id].CatchTracers[9] = Reptile10_Catch_i ;
		FunctGroupArray[REP_id].DiscardTracers[0] = Reptile1_Discards_i;
		FunctGroupArray[REP_id].DiscardTracers[1] = Reptile2_Discards_i;
		FunctGroupArray[REP_id].DiscardTracers[2] = Reptile3_Discards_i;
		FunctGroupArray[REP_id].DiscardTracers[3] = Reptile4_Discards_i;
		FunctGroupArray[REP_id].DiscardTracers[4] = Reptile5_Discards_i;
		FunctGroupArray[REP_id].DiscardTracers[5] = Reptile6_Discards_i;
		FunctGroupArray[REP_id].DiscardTracers[6] = Reptile7_Discards_i;
		FunctGroupArray[REP_id].DiscardTracers[7] = Reptile8_Discards_i;
		FunctGroupArray[REP_id].DiscardTracers[8] = Reptile9_Discards_i;
		FunctGroupArray[REP_id].DiscardTracers[9] = Reptile10_Discards_i;

		FunctGroupArray[WHB_id].CatchTracers[0] = Whale_Baleen1_Catch_i ;
		FunctGroupArray[WHB_id].CatchTracers[1] = Whale_Baleen2_Catch_i ;
		FunctGroupArray[WHB_id].CatchTracers[2] = Whale_Baleen3_Catch_i ;
		FunctGroupArray[WHB_id].CatchTracers[3] = Whale_Baleen4_Catch_i ;
		FunctGroupArray[WHB_id].CatchTracers[4] = Whale_Baleen5_Catch_i ;
		FunctGroupArray[WHB_id].CatchTracers[5] = Whale_Baleen6_Catch_i ;
		FunctGroupArray[WHB_id].CatchTracers[6] = Whale_Baleen7_Catch_i ;
		FunctGroupArray[WHB_id].CatchTracers[7] = Whale_Baleen8_Catch_i ;
		FunctGroupArray[WHB_id].CatchTracers[8] = Whale_Baleen9_Catch_i ;
		FunctGroupArray[WHB_id].CatchTracers[9] = Whale_Baleen10_Catch_i ;
		FunctGroupArray[WHB_id].DiscardTracers[0] = Whale_Baleen1_Discards_i;
		FunctGroupArray[WHB_id].DiscardTracers[1] = Whale_Baleen2_Discards_i;
		FunctGroupArray[WHB_id].DiscardTracers[2] = Whale_Baleen3_Discards_i;
		FunctGroupArray[WHB_id].DiscardTracers[3] = Whale_Baleen4_Discards_i;
		FunctGroupArray[WHB_id].DiscardTracers[4] = Whale_Baleen5_Discards_i;
		FunctGroupArray[WHB_id].DiscardTracers[5] = Whale_Baleen6_Discards_i;
		FunctGroupArray[WHB_id].DiscardTracers[6] = Whale_Baleen7_Discards_i;
		FunctGroupArray[WHB_id].DiscardTracers[7] = Whale_Baleen8_Discards_i;
		FunctGroupArray[WHB_id].DiscardTracers[8] = Whale_Baleen9_Discards_i;
		FunctGroupArray[WHB_id].DiscardTracers[9] = Whale_Baleen10_Discards_i;

		FunctGroupArray[WHT_id].CatchTracers[0] = Whale_Tooth1_Catch_i ;
		FunctGroupArray[WHT_id].CatchTracers[1] = Whale_Tooth2_Catch_i ;
		FunctGroupArray[WHT_id].CatchTracers[2] = Whale_Tooth3_Catch_i ;
		FunctGroupArray[WHT_id].CatchTracers[3] = Whale_Tooth4_Catch_i ;
		FunctGroupArray[WHT_id].CatchTracers[4] = Whale_Tooth5_Catch_i ;
		FunctGroupArray[WHT_id].CatchTracers[5] = Whale_Tooth6_Catch_i ;
		FunctGroupArray[WHT_id].CatchTracers[6] = Whale_Tooth7_Catch_i ;
		FunctGroupArray[WHT_id].CatchTracers[7] = Whale_Tooth8_Catch_i ;
		FunctGroupArray[WHT_id].CatchTracers[8] = Whale_Tooth9_Catch_i ;
		FunctGroupArray[WHT_id].CatchTracers[9] = Whale_Tooth10_Catch_i ;
		FunctGroupArray[WHT_id].DiscardTracers[0] = Whale_Tooth1_Discards_i;
		FunctGroupArray[WHT_id].DiscardTracers[1] = Whale_Tooth2_Discards_i;
		FunctGroupArray[WHT_id].DiscardTracers[2] = Whale_Tooth3_Discards_i;
		FunctGroupArray[WHT_id].DiscardTracers[3] = Whale_Tooth4_Discards_i;
		FunctGroupArray[WHT_id].DiscardTracers[4] = Whale_Tooth5_Discards_i;
		FunctGroupArray[WHT_id].DiscardTracers[5] = Whale_Tooth6_Discards_i;
		FunctGroupArray[WHT_id].DiscardTracers[6] = Whale_Tooth7_Discards_i;
		FunctGroupArray[WHT_id].DiscardTracers[7] = Whale_Tooth8_Discards_i;
		FunctGroupArray[WHT_id].DiscardTracers[8] = Whale_Tooth9_Discards_i;
		FunctGroupArray[WHT_id].DiscardTracers[9] = Whale_Tooth10_Discards_i;

		FunctGroupArray[WHS_id].CatchTracers[0] = Whale_Small1_Catch_i ;
		FunctGroupArray[WHS_id].CatchTracers[1] = Whale_Small2_Catch_i ;
		FunctGroupArray[WHS_id].CatchTracers[2] = Whale_Small3_Catch_i ;
		FunctGroupArray[WHS_id].CatchTracers[3] = Whale_Small4_Catch_i ;
		FunctGroupArray[WHS_id].CatchTracers[4] = Whale_Small5_Catch_i ;
		FunctGroupArray[WHS_id].CatchTracers[5] = Whale_Small6_Catch_i ;
		FunctGroupArray[WHS_id].CatchTracers[6] = Whale_Small7_Catch_i ;
		FunctGroupArray[WHS_id].CatchTracers[7] = Whale_Small8_Catch_i ;
		FunctGroupArray[WHS_id].CatchTracers[8] = Whale_Small9_Catch_i ;
		FunctGroupArray[WHS_id].CatchTracers[9] = Whale_Small10_Catch_i ;
		FunctGroupArray[WHS_id].DiscardTracers[0] = Whale_Small1_Discards_i;
		FunctGroupArray[WHS_id].DiscardTracers[1] = Whale_Small2_Discards_i;
		FunctGroupArray[WHS_id].DiscardTracers[2] = Whale_Small3_Discards_i;
		FunctGroupArray[WHS_id].DiscardTracers[3] = Whale_Small4_Discards_i;
		FunctGroupArray[WHS_id].DiscardTracers[4] = Whale_Small5_Discards_i;
		FunctGroupArray[WHS_id].DiscardTracers[5] = Whale_Small6_Discards_i;
		FunctGroupArray[WHS_id].DiscardTracers[6] = Whale_Small7_Discards_i;
		FunctGroupArray[WHS_id].DiscardTracers[7] = Whale_Small8_Discards_i;
		FunctGroupArray[WHS_id].DiscardTracers[8] = Whale_Small9_Discards_i;
		FunctGroupArray[WHS_id].DiscardTracers[9] = Whale_Small10_Discards_i;
}



void outputTracerArrays(MSEBoxModel *bm, FILE *fp)
{
    int i, cohort;

    for(i = 0; i < bm->K_num_tot_sp; i++)
    {
        if(FunctGroupArray[i].isVertebrate == TRUE)
        {
            for(cohort = 0; cohort < bm->K_num_cohorts; cohort++)
                fprintf(fp, "FunctGroupArray[%d].totNTracers = %d\n", i, FunctGroupArray[i].totNTracers[cohort]);

            for(cohort = 0; cohort < bm->K_num_cohorts; cohort++)
                fprintf(fp, "FunctGroupArray[%d].structNTracers = %d\n", i, FunctGroupArray[i].structNTracers[cohort]);

            for(cohort = 0; cohort < bm->K_num_cohorts; cohort++)
                fprintf(fp, "FunctGroupArray[%d].resNTracers = %d\n", i, FunctGroupArray[i].resNTracers[cohort]);

            for(cohort = 0; cohort < bm->K_num_cohorts; cohort++)
                fprintf(fp, "FunctGroupArray[%d].NumsTracers = %d\n", i, FunctGroupArray[i].NumsTracers[cohort]);

            for(cohort = 0; cohort < bm->K_num_cohorts; cohort++)
                fprintf(fp, "FunctGroupArray[%d].GrowthTracers = %d\n", i, FunctGroupArray[i].GrowthTracers[cohort]);

            for(cohort = 0; cohort < bm->K_num_cohorts; cohort++)
                fprintf(fp, "FunctGroupArray[%d].EatTracers = %d\n", i, FunctGroupArray[i].EatTracers[cohort]);

            for(cohort = 0; cohort < bm->K_num_cohorts; cohort++)
                fprintf(fp, "FunctGroupArray[%d].CatchTracers = %d\n", i, FunctGroupArray[i].CatchTracers[cohort]);

            for(cohort = 0; cohort < bm->K_num_cohorts; cohort++)
                fprintf(fp, "FunctGroupArray[%d].DiscardTracers = %d\n", i, FunctGroupArray[i].DiscardTracers[cohort]);
        }
        else
        {
            for(cohort = 0; cohort < FunctGroupArray[i].numCohorts; cohort++){
                fprintf(fp, "FunctGroupArray[%d].totNTracers = %d\n", i, FunctGroupArray[i].totNTracers[cohort]);
            }

            for(cohort = 0; cohort < FunctGroupArray[i].numCohorts; cohort++){
                fprintf(fp, "FunctGroupArray[%d].prodnTracers = %d\n", i, FunctGroupArray[i].prodnTracers[cohort]);
            }

            for(cohort = 0; cohort < FunctGroupArray[i].numCohorts; cohort++){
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
void outputFunctionalGroupLoadState(MSEBoxModel *bm, FILE *llogfp)
{
   outputTracerArrays(bm, llogfp);
}

