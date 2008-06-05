/************************************************************************//**
 *	\file 
 *	\brief This file contains function associated with loading the functional group information.
 * 
 * Revisions:
 * 
 * 			28-05-2008 Bec Gorton
 * 			Fixed a bug in the code that sets the Growth and Eat tracer arrays. The 
 * 			Demersal_M_fish was being allocated to FDE and Demeral_P_Fish was being 
 * 			allocated to FDF. Changed these to be set correctly.
 * 
 *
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
#include "hash.h"
#include "regex.h"
#include "regExUtil.h"
#include "atlantisutil.h"
#ifdef _WIN32
#ifdef _DEBUG
   #include <crtdbg.h>
#endif
#endif

int numInvertTypes = 13;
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
	{PHYTOBEN, "PHYTOBEN"}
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
/** 
 * /brief This function reads in the functional group definition input file.
 *
 *	The data from the functional group def file is read in the FunctGroupArray array.
 *	This is an array of bm->K_num_tot_sp length of FunctionalGroupStruct structures.
 *
 *
 *
 */
int readFunctionalGroupInput(MSEBoxModel *bm, char *fileName)
{
	int		buflen = 500, i;
    char	ch,  buf[500], seps[] = " ,\t\n";
    char	*varStr;
	FILE *inputFP;
	int j;

	printf("fileName = %s\n", fileName);
	FunctGroupArray = (FunctionalGroupStruct *)malloc(sizeof(FunctionalGroupStruct) * bm->K_num_tot_sp);

	// Open the file.
	if ((inputFP = fopen(fileName, "rt")) == NULL)
	{
	  fprintf(stderr, "Cannot open functional group input file. \n");
	  return FALSE;
	}

	printf("bm->K_num_tot_sp = %d\n", bm->K_num_tot_sp);
    /* Loop for all lines */
    fseek ( inputFP, 0L, 0 );

	i = 0;

    while ( fgets ( buf, buflen, inputFP ) != NULL )
    {

		if(strstr(buf, "Code") != NULL)
			continue;

		ch = buf[0];

		if(ch != ' ' && ch != '\n' && ch != '#')
		{
			// Get the group code.
			// Get the first token in the line.
			varStr = strtok ( buf, seps );
			printf("varStr = '%s'\n", varStr);

			strcpy(FunctGroupArray[i].groupCode, varStr);
			
			// Get the index.
			varStr = strtok ( NULL, seps );

			FunctGroupArray[i].index = atoi(varStr);
			//printf("FunctGroupArray[%d].index = %d\n", i, FunctGroupArray[i].index);

			// Check that this value is within the expected range.
			checkFGValue(FunctGroupArray[i].groupCode, FunctGroupArray[i].index, 0, bm->K_num_tot_sp);
			

			//printf("varStr = '%s'\n", varStr);

			// Get the name
			varStr = strtok ( NULL, seps );
			if(strcmp(varStr, "-1")==0)
				strcpy(FunctGroupArray[i].name, "");
			else
				strcpy(FunctGroupArray[i].name, varStr);

			printf("FunctGroupArray[i].name = %s\n", FunctGroupArray[i].name);


			
			// Get the isVertebrate value.
			varStr = strtok ( NULL, seps );
			//printf("varStr = '%s'\n", varStr);
			FunctGroupArray[i].isVertebrate = atoi(varStr);

			// Get the number of cohorts
			varStr = strtok ( NULL, seps );
			//printf("varStr = '%s'\n", varStr);
			FunctGroupArray[i].numCohorts = atoi(varStr);

			// get the isVerticalMigrator value.
			varStr = strtok ( NULL, seps );
			//printf("varStr = '%s'\n", varStr);
			FunctGroupArray[i].isVerticalMigrator = atoi(varStr);

			// get the sp_geo_move value.
			varStr = strtok ( NULL, seps );
			FunctGroupArray[i].sp_geo_move = atoi(varStr);

			// Get the move_id
			varStr = strtok ( NULL, seps );
			//printf("varStr = '%s'\n", varStr);
			FunctGroupArray[i].moveID = atoi(varStr);

			// Get the habitat type
			varStr = strtok ( NULL, seps );
			FunctGroupArray[i].habitat_type = atoi(varStr);

			//isHarvested 
			varStr = strtok ( NULL, seps );
			FunctGroupArray[i].isHarvested = atoi(varStr);

			//invert type

			varStr = strtok ( NULL, seps );
			if(FunctGroupArray[i].isVertebrate == FALSE)
			{
				for(j = 0; j < numInvertTypes; j++)
				{
					if(strcmp(varStr, invertTypes[j].str))
					{
						FunctGroupArray[i].invert_type = invertTypes[j].invert_type;
						break;
					}
				}
			}
	
			// Check that these values are binary.
			/*checkFGValue(FunctGroupArray[i].groupCode, FunctGroupArray[i].isVertebrate, 0, 1);
			checkFGValue(FunctGroupArray[i].groupCode, FunctGroupArray[i].isVerticalMigrator, 0, 1);

			if(FunctGroupArray[i].isVertebrate == TRUE)
				checkFGValue(FunctGroupArray[i].groupCode, FunctGroupArray[i].numCohorts, 1, bm->K_num_cohorts);
			else
				checkFGValue(FunctGroupArray[i].groupCode, FunctGroupArray[i].numCohorts, 1, bm->K_num_invcohorts);*/
			i++;
		}
	}

/*	for(i = 0; i < bm->K_num_tot_sp; i++)
	{
		printf("index = %d\n", i);
		printf(
			"%s %d %d\n",
			FunctGroupArray[i].groupCode,
			FunctGroupArray[i].index,
			FunctGroupArray[i].isVertebrate);
	}
	*/
	

	// Allocate the tracer array memory for each functional group.

	for(i = 0; i < bm->K_num_tot_sp; i++)
	{
		if(FunctGroupArray[i].isVertebrate == TRUE)
		{
			FunctGroupArray[i].structNTracers = AllocInit1DArrayInt(bm->K_num_cohorts, 0);
			FunctGroupArray[i].resNTracers = AllocInit1DArrayInt(bm->K_num_cohorts, 0);
			FunctGroupArray[i].NumsTracers = AllocInit1DArrayInt(bm->K_num_cohorts, 0);
			FunctGroupArray[i].GrowthTracers = AllocInit1DArrayInt(bm->K_num_cohorts, 0);
			FunctGroupArray[i].EatTracers = AllocInit1DArrayInt(bm->K_num_cohorts, 0);
			FunctGroupArray[i].CatchTracers = AllocInit1DArrayInt(bm->K_num_cohorts, 0);
			FunctGroupArray[i].DiscardsTracers = AllocInit1DArrayInt(bm->K_num_cohorts, 0);
			FunctGroupArray[i].totNTracers = AllocInit1DArrayInt(bm->K_num_cohorts, 0);
		}
		else
		{
			FunctGroupArray[i].totNTracers = AllocInit1DArrayInt(bm->K_num_cohorts, 0);
			FunctGroupArray[i].prodnTracers = AllocInit1DArrayInt(bm->K_num_cohorts, 0);
			FunctGroupArray[i].GrazingTracers = AllocInit1DArrayInt(bm->K_num_cohorts, 0);
		}
	}


#ifdef _WIN32 
#ifdef _DEBUG
	_ASSERTE( _CrtCheckMemory( ) );
#endif
#endif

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
			i_free1d(FunctGroupArray[i].DiscardsTracers);
		}
		else{
			i_free1d(FunctGroupArray[i].totNTracers);
			i_free1d(FunctGroupArray[i].prodnTracers);
			i_free1d(FunctGroupArray[i].GrazingTracers);
		}
	}

	free(FunctGroupArray);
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
				fprintf(fp, "FunctGroupArray[%d].DiscardTracers = %d\n", i, FunctGroupArray[i].DiscardsTracers[cohort]);

			
		}
		else
		{
			for(cohort = 0; cohort < bm->K_num_cohorts; cohort++)
				fprintf(fp, "FunctGroupArray[%d].totNTracers = %d\n", i, FunctGroupArray[i].totNTracers[cohort]);

			for(cohort = 0; cohort < bm->K_num_cohorts; cohort++)
				fprintf(fp, "FunctGroupArray[%d].prodnTracers = %d\n", i, FunctGroupArray[i].prodnTracers[cohort]);

			for(cohort = 0; cohort < bm->K_num_cohorts; cohort++)
				fprintf(fp, "FunctGroupArray[%d].GrazingTracers = %d\n", i, FunctGroupArray[i].GrazingTracers[cohort]);

		}
	}
}

/** 
 *\brief Assign the tracer values to each functional group tracer array.
 *
 *
 */
void assignTracerArrays(MSEBoxModel *bm)
{

	printf("PicoPhytopl_N_i = %d\n", PicoPhytopl_N_i);
	

	/* Invertebrates. */
	/*FunctGroupArray[PLguild_id].totNTracers[0] = Diatom_N_i;
	FunctGroupArray[PSguild_id].totNTracers[0] = PicoPhytopl_N_i;
	FunctGroupArray[DFguild_id].totNTracers[0] = DinoFlag_N_i;
	FunctGroupArray[ZSguild_id].totNTracers[0] = MicroZoo_N_i;
	FunctGroupArray[ZMguild_id].totNTracers[0] = Zoo_N_i;
	FunctGroupArray[ZGguild_id].totNTracers[0] = Gelat_Zoo_N_i;
	FunctGroupArray[PBguild_id].totNTracers[0] = Pelag_Bact_N_i;
	FunctGroupArray[DLguild_id].totNTracers[0] = Lab_Det_N_i;
	FunctGroupArray[DRguild_id].totNTracers[0] = Ref_Det_N_i;
	FunctGroupArray[DCguild_id].totNTracers[0] = Carrion_N_i;

	FunctGroupArray[ZLguild_id].totNTracers[0] = Carniv_Zoo_N_i;
	FunctGroupArray[CEPguild_id].totNTracers[0] = Cephalopod_N1_i;
	FunctGroupArray[CEPguild_id].totNTracers[1] = Cephalopod_N2_i;
	FunctGroupArray[PWNguild_id].totNTracers[0] = Prawn_N1_i;
	FunctGroupArray[PWNguild_id].totNTracers[1] = Prawn_N2_i;


	FunctGroupArray[BBguild_id].totNTracers[0] = Sed_Bact_N_i;
	FunctGroupArray[BOguild_id].totNTracers[0] = Meiobenth_N_i;
	FunctGroupArray[BDguild_id].totNTracers[0] = Deposit_Feeder_N_i;
	FunctGroupArray[BCguild_id].totNTracers[0] = Benthic_Carniv_N_i;
	FunctGroupArray[MBguild_id].totNTracers[0] = MicroPB_N_i;
	FunctGroupArray[MAguild_id].totNTracers[0] = Macroalgae_N_i;
	FunctGroupArray[SGguild_id].totNTracers[0] = Seagrass_N_i;


	FunctGroupArray[BFSguild_id].totNTracers[0] = Filter_Shallow_N_i;
	FunctGroupArray[BFFguild_id].totNTracers[0] = Filter_Other_N_i;
	FunctGroupArray[BFDguild_id].totNTracers[0] = Filter_Deep_N_i;
	FunctGroupArray[BGguild_id].totNTracers[0] = Benthic_grazer_N_i;
	FunctGroupArray[BMSguild_id].totNTracers[0] = Macrobenth_Shallow_N_i;
	FunctGroupArray[BMLguild_id].totNTracers[0] = Megazoobenthos_N_i;
	FunctGroupArray[BMDguild_id].totNTracers[0] = Macrobenth_Deep_N_i;

	FunctGroupArray[FPS_id].totNTracers[0] = Planktiv_S_Fish_N_i;
	FunctGroupArray[FPL_id].totNTracers[0] = Planktiv_L_Fish_N_i;
	FunctGroupArray[FPO_id].totNTracers[0] = Planktiv_O_Fish_N_i;
	FunctGroupArray[FVD_id].totNTracers[0] = Pisciv_D_Fish_N_i;
	FunctGroupArray[FVV_id].totNTracers[0] = Pisciv_V_Fish_N_i;
	FunctGroupArray[FVS_id].totNTracers[0] = Pisciv_S_Fish_N_i;
	FunctGroupArray[FVT_id].totNTracers[0] = Pisciv_T_Fish_N_i;
	FunctGroupArray[FVO_id].totNTracers[0] = Pisciv_O_Fish_N_i;
	FunctGroupArray[FVB_id].totNTracers[0] = Pisciv_B_Fish_N_i;
	FunctGroupArray[FMM_id].totNTracers[0] = Mesopel_M_Fish_N_i;
	FunctGroupArray[FMN_id].totNTracers[0] = Mesopel_N_Fish_N_i;
	FunctGroupArray[FBP_id].totNTracers[0] = Benthopel_Fish_N_i;
	FunctGroupArray[FDS_id].totNTracers[0] = Demersal_S_Fish_N_i;
	FunctGroupArray[FDD_id].totNTracers[0] = Demersal_D_Fish_N_i;
	FunctGroupArray[FDB_id].totNTracers[0] = Demersal_B_Fish_N_i;
	FunctGroupArray[FDC_id].totNTracers[0] = Demersal_DC_Fish_N_i;
	FunctGroupArray[FDO_id].totNTracers[0] = Demersal_O_Fish_N_i;
	FunctGroupArray[FDE_id].totNTracers[0] = Demersal_E_Fish_N_i;
	FunctGroupArray[FDF_id].totNTracers[0] = Demersal_F_Fish_N_i;
	FunctGroupArray[FDM_id].totNTracers[0] = Demersal_M_Fish_N_i;
	FunctGroupArray[FDF_id].totNTracers[0] = Demersal_P_Fish_N_i;
	FunctGroupArray[SHB_id].totNTracers[0] = Shark_B_N_i;
	FunctGroupArray[SHD_id].totNTracers[0] = Shark_D_N_i;
	FunctGroupArray[SHC_id].totNTracers[0] = Shark_C_N_i;
	FunctGroupArray[SHP_id].totNTracers[0] = Shark_P_N_i;
	FunctGroupArray[SHR_id].totNTracers[0] = Shark_R_N_i;
	FunctGroupArray[SSK_id].totNTracers[0] = SkateRay_N_i;
	FunctGroupArray[SB_id].totNTracers[0] = Seabird_N_i;
	FunctGroupArray[SP_id].totNTracers[0] = Penguin_N_i;
	FunctGroupArray[REP_id].totNTracers[0] = Reptile_N_i;
	FunctGroupArray[PIN_id].totNTracers[0] = Pinniped_N_i;
	FunctGroupArray[WDG_id].totNTracers[0] = Dugong_N_i;
	FunctGroupArray[WHB_id].totNTracers[0] = Whale_Baleen_N_i;
	FunctGroupArray[WHT_id].totNTracers[0] = Whale_Tooth_N_i;
	FunctGroupArray[WHS_id].totNTracers[0] = Whale_Small_N_i;*/

	/* guildertebrates */
	FunctGroupArray[PLguild_id].prodnTracers[0] = DiatomProd_i;
	FunctGroupArray[PSguild_id].prodnTracers[0] = PicoPhyPProd_i;
	FunctGroupArray[DFguild_id].prodnTracers[0] = DinoProd_i;
	FunctGroupArray[ZSguild_id].prodnTracers[0] = MicroZooProdn_i;
	FunctGroupArray[ZMguild_id].prodnTracers[0] = ZooProdn_i;
	FunctGroupArray[ZLguild_id].prodnTracers[0] = CarnivZooProdn_i;
	FunctGroupArray[ZGguild_id].prodnTracers[0] = GelatZooProdn_i;
	FunctGroupArray[CEPguild_id].prodnTracers[0] = CephalProdn_i;
	FunctGroupArray[PWNguild_id].prodnTracers[0] = PrawnProdn_i;
	FunctGroupArray[PBguild_id].prodnTracers[0] = PelagBactProdn_i;

	
	FunctGroupArray[BBguild_id].prodnTracers[0] = SedBactProdn_i;
	FunctGroupArray[BOguild_id].prodnTracers[0] = MeiobenProdn_i;
	FunctGroupArray[BDguild_id].prodnTracers[0] = DepositFeedProdn_i;
	FunctGroupArray[BCguild_id].prodnTracers[0] = BenCarnivProdn_i;
	FunctGroupArray[SGguild_id].prodnTracers[0] = SeagrassProd_i;
	FunctGroupArray[MAguild_id].prodnTracers[0] = MacroAlgaProd_i;
	FunctGroupArray[BGguild_id].prodnTracers[0] = BenGrazerProdn_i;
	FunctGroupArray[BMSguild_id].prodnTracers[0] = MacroZooShallowProdn_i;
	FunctGroupArray[BMDguild_id].prodnTracers[0] = MacroZooDeepProdn_i;
	FunctGroupArray[BMLguild_id].prodnTracers[0] = MegaZooProdn_i;
	FunctGroupArray[BFSguild_id].prodnTracers[0] = FilterShallowProdn_i;
	FunctGroupArray[BFFguild_id].prodnTracers[0] = FilterOtherProdn_i;
	FunctGroupArray[BFDguild_id].prodnTracers[0] = FilterDeepProdn_i;
	FunctGroupArray[MBguild_id].prodnTracers[0] = MicroPBProd_i;

	FunctGroupArray[PBguild_id].prodnTracers[0] = PelagBactGrazing_i;
	FunctGroupArray[ZSguild_id].prodnTracers[0] = MicroZooGrazing_i;
	FunctGroupArray[ZMguild_id].prodnTracers[0] = ZooGrazing_i;
	FunctGroupArray[ZLguild_id].prodnTracers[0] = CarnivZooGrazing_i;
	FunctGroupArray[ZGguild_id].prodnTracers[0] = GelatZooGrazing_i;
	FunctGroupArray[CEPguild_id].prodnTracers[0] = CephalGrazing_i;
	FunctGroupArray[PWNguild_id].prodnTracers[0] = PrawnGrazing_i;

	FunctGroupArray[BBguild_id].prodnTracers[0] = SedBactGrazing_i;
	FunctGroupArray[BOguild_id].prodnTracers[0] = MeiobenGrazing_i;
	FunctGroupArray[BDguild_id].prodnTracers[0] = DepositFeedGrazing_i;
	FunctGroupArray[BCguild_id].prodnTracers[0] = BenCarnivGrazing_i;
	FunctGroupArray[BGguild_id].prodnTracers[0] = BenGrazerGrazing_i;
	FunctGroupArray[BMSguild_id].prodnTracers[0] = MacroZooShallowGrazing_i;
	FunctGroupArray[BMDguild_id].prodnTracers[0] = MacroZooDeepGrazing_i;
	FunctGroupArray[BMLguild_id].prodnTracers[0] = MegaZooGrazing_i;
	FunctGroupArray[BFSguild_id].prodnTracers[0] = FilterShallowGrazing_i;
	FunctGroupArray[BFFguild_id].prodnTracers[0] = FilterOtherGrazing_i;
	FunctGroupArray[BFDguild_id].prodnTracers[0] = FilterDeepGrazing_i;


	/* Vertebrates */
	/* Large planktivores */
	//FunctGroupArray[FPL_id].structNTracers[0] = Planktiv_L_Fish1_StructN_i;
	//FunctGroupArray[FPL_id].structNTracers[1] = Planktiv_L_Fish2_StructN_i;
	//FunctGroupArray[FPL_id].structNTracers[2] = Planktiv_L_Fish3_StructN_i;
	//FunctGroupArray[FPL_id].structNTracers[3] = Planktiv_L_Fish4_StructN_i;
	//FunctGroupArray[FPL_id].structNTracers[4] = Planktiv_L_Fish5_StructN_i;
	//FunctGroupArray[FPL_id].structNTracers[5] = Planktiv_L_Fish6_StructN_i;
	//FunctGroupArray[FPL_id].structNTracers[6] = Planktiv_L_Fish7_StructN_i;
	//FunctGroupArray[FPL_id].structNTracers[7] = Planktiv_L_Fish8_StructN_i;
	//FunctGroupArray[FPL_id].structNTracers[8] = Planktiv_L_Fish9_StructN_i;
	//FunctGroupArray[FPL_id].structNTracers[9] = Planktiv_L_Fish10_StructN_i;
	//FunctGroupArray[FPL_id].resNTracers[0] = Planktiv_L_Fish1_ResN_i;
	//FunctGroupArray[FPL_id].resNTracers[1] = Planktiv_L_Fish2_ResN_i;
	//FunctGroupArray[FPL_id].resNTracers[2] = Planktiv_L_Fish3_ResN_i;
	//FunctGroupArray[FPL_id].resNTracers[3] = Planktiv_L_Fish4_ResN_i;
	//FunctGroupArray[FPL_id].resNTracers[4] = Planktiv_L_Fish5_ResN_i;
	//FunctGroupArray[FPL_id].resNTracers[5] = Planktiv_L_Fish6_ResN_i;
	//FunctGroupArray[FPL_id].resNTracers[6] = Planktiv_L_Fish7_ResN_i;
	//FunctGroupArray[FPL_id].resNTracers[7] = Planktiv_L_Fish8_ResN_i;
	//FunctGroupArray[FPL_id].resNTracers[8] = Planktiv_L_Fish9_ResN_i;
	//FunctGroupArray[FPL_id].resNTracers[9] = Planktiv_L_Fish10_ResN_i;
	//FunctGroupArray[FPL_id].NumsTracers[0] = Planktiv_L_Fish1_Nums_i;
	//FunctGroupArray[FPL_id].NumsTracers[1] = Planktiv_L_Fish2_Nums_i;
	//FunctGroupArray[FPL_id].NumsTracers[2] = Planktiv_L_Fish3_Nums_i;
	//FunctGroupArray[FPL_id].NumsTracers[3] = Planktiv_L_Fish4_Nums_i;
	//FunctGroupArray[FPL_id].NumsTracers[4] = Planktiv_L_Fish5_Nums_i;
	//FunctGroupArray[FPL_id].NumsTracers[5] = Planktiv_L_Fish6_Nums_i;
	//FunctGroupArray[FPL_id].NumsTracers[6] = Planktiv_L_Fish7_Nums_i;
	//FunctGroupArray[FPL_id].NumsTracers[7] = Planktiv_L_Fish8_Nums_i;
	//FunctGroupArray[FPL_id].NumsTracers[8] = Planktiv_L_Fish9_Nums_i;
	//FunctGroupArray[FPL_id].NumsTracers[9] = Planktiv_L_Fish10_Nums_i;

	//
	///* Small planktivores */
	//FunctGroupArray[FPS_id].structNTracers[0] = Planktiv_S_Fish1_StructN_i;
	//FunctGroupArray[FPS_id].structNTracers[1] = Planktiv_S_Fish2_StructN_i;
	//FunctGroupArray[FPS_id].structNTracers[2] = Planktiv_S_Fish3_StructN_i;
	//FunctGroupArray[FPS_id].structNTracers[3] = Planktiv_S_Fish4_StructN_i;
	//FunctGroupArray[FPS_id].structNTracers[4] = Planktiv_S_Fish5_StructN_i;
	//FunctGroupArray[FPS_id].structNTracers[5] = Planktiv_S_Fish6_StructN_i;
	//FunctGroupArray[FPS_id].structNTracers[6] = Planktiv_S_Fish7_StructN_i;
	//FunctGroupArray[FPS_id].structNTracers[7] = Planktiv_S_Fish8_StructN_i;
	//FunctGroupArray[FPS_id].structNTracers[8] = Planktiv_S_Fish9_StructN_i;
	//FunctGroupArray[FPS_id].structNTracers[9] = Planktiv_S_Fish10_StructN_i;
	//FunctGroupArray[FPS_id].resNTracers[0] = Planktiv_S_Fish1_ResN_i;
	//FunctGroupArray[FPS_id].resNTracers[1] = Planktiv_S_Fish2_ResN_i;
	//FunctGroupArray[FPS_id].resNTracers[2] = Planktiv_S_Fish3_ResN_i;
	//FunctGroupArray[FPS_id].resNTracers[3] = Planktiv_S_Fish4_ResN_i;
	//FunctGroupArray[FPS_id].resNTracers[4] = Planktiv_S_Fish5_ResN_i;
	//FunctGroupArray[FPS_id].resNTracers[5] = Planktiv_S_Fish6_ResN_i;
	//FunctGroupArray[FPS_id].resNTracers[6] = Planktiv_S_Fish7_ResN_i;
	//FunctGroupArray[FPS_id].resNTracers[7] = Planktiv_S_Fish8_ResN_i;
	//FunctGroupArray[FPS_id].resNTracers[8] = Planktiv_S_Fish9_ResN_i;
	//FunctGroupArray[FPS_id].resNTracers[9] = Planktiv_S_Fish10_ResN_i;
	//FunctGroupArray[FPS_id].NumsTracers[0] = Planktiv_S_Fish1_Nums_i;
	//FunctGroupArray[FPS_id].NumsTracers[1] = Planktiv_S_Fish2_Nums_i;
	//FunctGroupArray[FPS_id].NumsTracers[2] = Planktiv_S_Fish3_Nums_i;
	//FunctGroupArray[FPS_id].NumsTracers[3] = Planktiv_S_Fish4_Nums_i;
	//FunctGroupArray[FPS_id].NumsTracers[4] = Planktiv_S_Fish5_Nums_i;
	//FunctGroupArray[FPS_id].NumsTracers[5] = Planktiv_S_Fish6_Nums_i;
	//FunctGroupArray[FPS_id].NumsTracers[6] = Planktiv_S_Fish7_Nums_i;
	//FunctGroupArray[FPS_id].NumsTracers[7] = Planktiv_S_Fish8_Nums_i;
	//FunctGroupArray[FPS_id].NumsTracers[8] = Planktiv_S_Fish9_Nums_i;
	//FunctGroupArray[FPS_id].NumsTracers[9] = Planktiv_S_Fish10_Nums_i;

	///* Other planktivores */
	//FunctGroupArray[FPO_id].structNTracers[0] = Planktiv_O_Fish1_StructN_i;
	//FunctGroupArray[FPO_id].structNTracers[1] = Planktiv_O_Fish2_StructN_i;
	//FunctGroupArray[FPO_id].structNTracers[2] = Planktiv_O_Fish3_StructN_i;
	//FunctGroupArray[FPO_id].structNTracers[3] = Planktiv_O_Fish4_StructN_i;
	//FunctGroupArray[FPO_id].structNTracers[4] = Planktiv_O_Fish5_StructN_i;
	//FunctGroupArray[FPO_id].structNTracers[5] = Planktiv_O_Fish6_StructN_i;
	//FunctGroupArray[FPO_id].structNTracers[6] = Planktiv_O_Fish7_StructN_i;
	//FunctGroupArray[FPO_id].structNTracers[7] = Planktiv_O_Fish8_StructN_i;
	//FunctGroupArray[FPO_id].structNTracers[8] = Planktiv_O_Fish9_StructN_i;
	//FunctGroupArray[FPO_id].structNTracers[9] = Planktiv_O_Fish10_StructN_i;
	//FunctGroupArray[FPO_id].resNTracers[0] = Planktiv_O_Fish1_ResN_i;
	//FunctGroupArray[FPO_id].resNTracers[1] = Planktiv_O_Fish2_ResN_i;
	//FunctGroupArray[FPO_id].resNTracers[2] = Planktiv_O_Fish3_ResN_i;
	//FunctGroupArray[FPO_id].resNTracers[3] = Planktiv_O_Fish4_ResN_i;
	//FunctGroupArray[FPO_id].resNTracers[4] = Planktiv_O_Fish5_ResN_i;
	//FunctGroupArray[FPO_id].resNTracers[5] = Planktiv_O_Fish6_ResN_i;
	//FunctGroupArray[FPO_id].resNTracers[6] = Planktiv_O_Fish7_ResN_i;
	//FunctGroupArray[FPO_id].resNTracers[7] = Planktiv_O_Fish8_ResN_i;
	//FunctGroupArray[FPO_id].resNTracers[8] = Planktiv_O_Fish9_ResN_i;
	//FunctGroupArray[FPO_id].resNTracers[9] = Planktiv_O_Fish10_ResN_i;
	//FunctGroupArray[FPO_id].NumsTracers[0] = Planktiv_O_Fish1_Nums_i;
	//FunctGroupArray[FPO_id].NumsTracers[1] = Planktiv_O_Fish2_Nums_i;
	//FunctGroupArray[FPO_id].NumsTracers[2] = Planktiv_O_Fish3_Nums_i;
	//FunctGroupArray[FPO_id].NumsTracers[3] = Planktiv_O_Fish4_Nums_i;
	//FunctGroupArray[FPO_id].NumsTracers[4] = Planktiv_O_Fish5_Nums_i;
	//FunctGroupArray[FPO_id].NumsTracers[5] = Planktiv_O_Fish6_Nums_i;
	//FunctGroupArray[FPO_id].NumsTracers[6] = Planktiv_O_Fish7_Nums_i;
	//FunctGroupArray[FPO_id].NumsTracers[7] = Planktiv_O_Fish8_Nums_i;
	//FunctGroupArray[FPO_id].NumsTracers[8] = Planktiv_O_Fish9_Nums_i;
	//FunctGroupArray[FPO_id].NumsTracers[9] = Planktiv_O_Fish10_Nums_i;

	///* Deep piscivores */
	//FunctGroupArray[FVD_id].structNTracers[0] = Pisciv_D_Fish1_StructN_i;
	//FunctGroupArray[FVD_id].structNTracers[1] = Pisciv_D_Fish2_StructN_i;
	//FunctGroupArray[FVD_id].structNTracers[2] = Pisciv_D_Fish3_StructN_i;
	//FunctGroupArray[FVD_id].structNTracers[3] = Pisciv_D_Fish4_StructN_i;
	//FunctGroupArray[FVD_id].structNTracers[4] = Pisciv_D_Fish5_StructN_i;
	//FunctGroupArray[FVD_id].structNTracers[5] = Pisciv_D_Fish6_StructN_i;
	//FunctGroupArray[FVD_id].structNTracers[6] = Pisciv_D_Fish7_StructN_i;
	//FunctGroupArray[FVD_id].structNTracers[7] = Pisciv_D_Fish8_StructN_i;
	//FunctGroupArray[FVD_id].structNTracers[8] = Pisciv_D_Fish9_StructN_i;
	//FunctGroupArray[FVD_id].structNTracers[9] = Pisciv_D_Fish10_StructN_i;
	//FunctGroupArray[FVD_id].resNTracers[0] = Pisciv_D_Fish1_ResN_i;
	//FunctGroupArray[FVD_id].resNTracers[1] = Pisciv_D_Fish2_ResN_i;
	//FunctGroupArray[FVD_id].resNTracers[2] = Pisciv_D_Fish3_ResN_i;
	//FunctGroupArray[FVD_id].resNTracers[3] = Pisciv_D_Fish4_ResN_i;
	//FunctGroupArray[FVD_id].resNTracers[4] = Pisciv_D_Fish5_ResN_i;
	//FunctGroupArray[FVD_id].resNTracers[5] = Pisciv_D_Fish6_ResN_i;
	//FunctGroupArray[FVD_id].resNTracers[6] = Pisciv_D_Fish7_ResN_i;
	//FunctGroupArray[FVD_id].resNTracers[7] = Pisciv_D_Fish8_ResN_i;
	//FunctGroupArray[FVD_id].resNTracers[8] = Pisciv_D_Fish9_ResN_i;
	//FunctGroupArray[FVD_id].resNTracers[9] = Pisciv_D_Fish10_ResN_i;
	//FunctGroupArray[FVD_id].NumsTracers[0] = Pisciv_D_Fish1_Nums_i;
	//FunctGroupArray[FVD_id].NumsTracers[1] = Pisciv_D_Fish2_Nums_i;
	//FunctGroupArray[FVD_id].NumsTracers[2] = Pisciv_D_Fish3_Nums_i;
	//FunctGroupArray[FVD_id].NumsTracers[3] = Pisciv_D_Fish4_Nums_i;
	//FunctGroupArray[FVD_id].NumsTracers[4] = Pisciv_D_Fish5_Nums_i;
	//FunctGroupArray[FVD_id].NumsTracers[5] = Pisciv_D_Fish6_Nums_i;
	//FunctGroupArray[FVD_id].NumsTracers[6] = Pisciv_D_Fish7_Nums_i;
	//FunctGroupArray[FVD_id].NumsTracers[7] = Pisciv_D_Fish8_Nums_i;
	//FunctGroupArray[FVD_id].NumsTracers[8] = Pisciv_D_Fish9_Nums_i;
	//FunctGroupArray[FVD_id].NumsTracers[9] = Pisciv_D_Fish10_Nums_i;

	///* Vulnerable piscivores */
	//FunctGroupArray[FVV_id].structNTracers[0] = Pisciv_V_Fish1_StructN_i;
	//FunctGroupArray[FVV_id].structNTracers[1] = Pisciv_V_Fish2_StructN_i;
	//FunctGroupArray[FVV_id].structNTracers[2] = Pisciv_V_Fish3_StructN_i;
	//FunctGroupArray[FVV_id].structNTracers[3] = Pisciv_V_Fish4_StructN_i;
	//FunctGroupArray[FVV_id].structNTracers[4] = Pisciv_V_Fish5_StructN_i;
	//FunctGroupArray[FVV_id].structNTracers[5] = Pisciv_V_Fish6_StructN_i;
	//FunctGroupArray[FVV_id].structNTracers[6] = Pisciv_V_Fish7_StructN_i;
	//FunctGroupArray[FVV_id].structNTracers[7] = Pisciv_V_Fish8_StructN_i;
	//FunctGroupArray[FVV_id].structNTracers[8] = Pisciv_V_Fish9_StructN_i;
	//FunctGroupArray[FVV_id].structNTracers[9] = Pisciv_V_Fish10_StructN_i;
	//FunctGroupArray[FVV_id].resNTracers[0] = Pisciv_V_Fish1_ResN_i;
	//FunctGroupArray[FVV_id].resNTracers[1] = Pisciv_V_Fish2_ResN_i;
	//FunctGroupArray[FVV_id].resNTracers[2] = Pisciv_V_Fish3_ResN_i;
	//FunctGroupArray[FVV_id].resNTracers[3] = Pisciv_V_Fish4_ResN_i;
	//FunctGroupArray[FVV_id].resNTracers[4] = Pisciv_V_Fish5_ResN_i;
	//FunctGroupArray[FVV_id].resNTracers[5] = Pisciv_V_Fish6_ResN_i;
	//FunctGroupArray[FVV_id].resNTracers[6] = Pisciv_V_Fish7_ResN_i;
	//FunctGroupArray[FVV_id].resNTracers[7] = Pisciv_V_Fish8_ResN_i;
	//FunctGroupArray[FVV_id].resNTracers[8] = Pisciv_V_Fish9_ResN_i;
	//FunctGroupArray[FVV_id].resNTracers[9] = Pisciv_V_Fish10_ResN_i;
	//FunctGroupArray[FVV_id].NumsTracers[0] = Pisciv_V_Fish1_Nums_i;
	//FunctGroupArray[FVV_id].NumsTracers[1] = Pisciv_V_Fish2_Nums_i;
	//FunctGroupArray[FVV_id].NumsTracers[2] = Pisciv_V_Fish3_Nums_i;
	//FunctGroupArray[FVV_id].NumsTracers[3] = Pisciv_V_Fish4_Nums_i;
	//FunctGroupArray[FVV_id].NumsTracers[4] = Pisciv_V_Fish5_Nums_i;
	//FunctGroupArray[FVV_id].NumsTracers[5] = Pisciv_V_Fish6_Nums_i;
	//FunctGroupArray[FVV_id].NumsTracers[6] = Pisciv_V_Fish7_Nums_i;
	//FunctGroupArray[FVV_id].NumsTracers[7] = Pisciv_V_Fish8_Nums_i;
	//FunctGroupArray[FVV_id].NumsTracers[8] = Pisciv_V_Fish9_Nums_i;
	//FunctGroupArray[FVV_id].NumsTracers[9] = Pisciv_V_Fish10_Nums_i;

	///* Shallow piscivores */
	//FunctGroupArray[FVS_id].structNTracers[0] = Pisciv_S_Fish1_StructN_i;
	//FunctGroupArray[FVS_id].structNTracers[1] = Pisciv_S_Fish2_StructN_i;
	//FunctGroupArray[FVS_id].structNTracers[2] = Pisciv_S_Fish3_StructN_i;
	//FunctGroupArray[FVS_id].structNTracers[3] = Pisciv_S_Fish4_StructN_i;
	//FunctGroupArray[FVS_id].structNTracers[4] = Pisciv_S_Fish5_StructN_i;
	//FunctGroupArray[FVS_id].structNTracers[5] = Pisciv_S_Fish6_StructN_i;
	//FunctGroupArray[FVS_id].structNTracers[6] = Pisciv_S_Fish7_StructN_i;
	//FunctGroupArray[FVS_id].structNTracers[7] = Pisciv_S_Fish8_StructN_i;
	//FunctGroupArray[FVS_id].structNTracers[8] = Pisciv_S_Fish9_StructN_i;
	//FunctGroupArray[FVS_id].structNTracers[9] = Pisciv_S_Fish10_StructN_i;
	//FunctGroupArray[FVS_id].resNTracers[0] = Pisciv_S_Fish1_ResN_i;
	//FunctGroupArray[FVS_id].resNTracers[1] = Pisciv_S_Fish2_ResN_i;
	//FunctGroupArray[FVS_id].resNTracers[2] = Pisciv_S_Fish3_ResN_i;
	//FunctGroupArray[FVS_id].resNTracers[3] = Pisciv_S_Fish4_ResN_i;
	//FunctGroupArray[FVS_id].resNTracers[4] = Pisciv_S_Fish5_ResN_i;
	//FunctGroupArray[FVS_id].resNTracers[5] = Pisciv_S_Fish6_ResN_i;
	//FunctGroupArray[FVS_id].resNTracers[6] = Pisciv_S_Fish7_ResN_i;
	//FunctGroupArray[FVS_id].resNTracers[7] = Pisciv_S_Fish8_ResN_i;
	//FunctGroupArray[FVS_id].resNTracers[8] = Pisciv_S_Fish9_ResN_i;
	//FunctGroupArray[FVS_id].resNTracers[9] = Pisciv_S_Fish10_ResN_i;
	//FunctGroupArray[FVS_id].NumsTracers[0] = Pisciv_S_Fish1_Nums_i;
	//FunctGroupArray[FVS_id].NumsTracers[1] = Pisciv_S_Fish2_Nums_i;
	//FunctGroupArray[FVS_id].NumsTracers[2] = Pisciv_S_Fish3_Nums_i;
	//FunctGroupArray[FVS_id].NumsTracers[3] = Pisciv_S_Fish4_Nums_i;
	//FunctGroupArray[FVS_id].NumsTracers[4] = Pisciv_S_Fish5_Nums_i;
	//FunctGroupArray[FVS_id].NumsTracers[5] = Pisciv_S_Fish6_Nums_i;
	//FunctGroupArray[FVS_id].NumsTracers[6] = Pisciv_S_Fish7_Nums_i;
	//FunctGroupArray[FVS_id].NumsTracers[7] = Pisciv_S_Fish8_Nums_i;
	//FunctGroupArray[FVS_id].NumsTracers[8] = Pisciv_S_Fish9_Nums_i;
	//FunctGroupArray[FVS_id].NumsTracers[9] = Pisciv_S_Fish10_Nums_i;

	///* Large piscivores */
	//FunctGroupArray[FVT_id].structNTracers[0] = Pisciv_T_Fish1_StructN_i;
	//FunctGroupArray[FVT_id].structNTracers[1] = Pisciv_T_Fish2_StructN_i;
	//FunctGroupArray[FVT_id].structNTracers[2] = Pisciv_T_Fish3_StructN_i;
	//FunctGroupArray[FVT_id].structNTracers[3] = Pisciv_T_Fish4_StructN_i;
	//FunctGroupArray[FVT_id].structNTracers[4] = Pisciv_T_Fish5_StructN_i;
	//FunctGroupArray[FVT_id].structNTracers[5] = Pisciv_T_Fish6_StructN_i;
	//FunctGroupArray[FVT_id].structNTracers[6] = Pisciv_T_Fish7_StructN_i;
	//FunctGroupArray[FVT_id].structNTracers[7] = Pisciv_T_Fish8_StructN_i;
	//FunctGroupArray[FVT_id].structNTracers[8] = Pisciv_T_Fish9_StructN_i;
	//FunctGroupArray[FVT_id].structNTracers[9] = Pisciv_T_Fish10_StructN_i;
	//FunctGroupArray[FVT_id].resNTracers[0] = Pisciv_T_Fish1_ResN_i;
	//FunctGroupArray[FVT_id].resNTracers[1] = Pisciv_T_Fish2_ResN_i;
	//FunctGroupArray[FVT_id].resNTracers[2] = Pisciv_T_Fish3_ResN_i;
	//FunctGroupArray[FVT_id].resNTracers[3] = Pisciv_T_Fish4_ResN_i;
	//FunctGroupArray[FVT_id].resNTracers[4] = Pisciv_T_Fish5_ResN_i;
	//FunctGroupArray[FVT_id].resNTracers[5] = Pisciv_T_Fish6_ResN_i;
	//FunctGroupArray[FVT_id].resNTracers[6] = Pisciv_T_Fish7_ResN_i;
	//FunctGroupArray[FVT_id].resNTracers[7] = Pisciv_T_Fish8_ResN_i;
	//FunctGroupArray[FVT_id].resNTracers[8] = Pisciv_T_Fish9_ResN_i;
	//FunctGroupArray[FVT_id].resNTracers[9] = Pisciv_T_Fish10_ResN_i;
	//FunctGroupArray[FVT_id].NumsTracers[0] = Pisciv_T_Fish1_Nums_i;
	//FunctGroupArray[FVT_id].NumsTracers[1] = Pisciv_T_Fish2_Nums_i;
	//FunctGroupArray[FVT_id].NumsTracers[2] = Pisciv_T_Fish3_Nums_i;
	//FunctGroupArray[FVT_id].NumsTracers[3] = Pisciv_T_Fish4_Nums_i;
	//FunctGroupArray[FVT_id].NumsTracers[4] = Pisciv_T_Fish5_Nums_i;
	//FunctGroupArray[FVT_id].NumsTracers[5] = Pisciv_T_Fish6_Nums_i;
	//FunctGroupArray[FVT_id].NumsTracers[6] = Pisciv_T_Fish7_Nums_i;
	//FunctGroupArray[FVT_id].NumsTracers[7] = Pisciv_T_Fish8_Nums_i;
	//FunctGroupArray[FVT_id].NumsTracers[8] = Pisciv_T_Fish9_Nums_i;
	//FunctGroupArray[FVT_id].NumsTracers[9] = Pisciv_T_Fish10_Nums_i;

	///* Other tuna */
	//FunctGroupArray[FVO_id].structNTracers[0] = Pisciv_O_Fish1_StructN_i;
	//FunctGroupArray[FVO_id].structNTracers[1] = Pisciv_O_Fish2_StructN_i;
	//FunctGroupArray[FVO_id].structNTracers[2] = Pisciv_O_Fish3_StructN_i;
	//FunctGroupArray[FVO_id].structNTracers[3] = Pisciv_O_Fish4_StructN_i;
	//FunctGroupArray[FVO_id].structNTracers[4] = Pisciv_O_Fish5_StructN_i;
	//FunctGroupArray[FVO_id].structNTracers[5] = Pisciv_O_Fish6_StructN_i;
	//FunctGroupArray[FVO_id].structNTracers[6] = Pisciv_O_Fish7_StructN_i;
	//FunctGroupArray[FVO_id].structNTracers[7] = Pisciv_O_Fish8_StructN_i;
	//FunctGroupArray[FVO_id].structNTracers[8] = Pisciv_O_Fish9_StructN_i;
	//FunctGroupArray[FVO_id].structNTracers[9] = Pisciv_O_Fish10_StructN_i;
	//FunctGroupArray[FVO_id].resNTracers[0] = Pisciv_O_Fish1_ResN_i;
	//FunctGroupArray[FVO_id].resNTracers[1] = Pisciv_O_Fish2_ResN_i;
	//FunctGroupArray[FVO_id].resNTracers[2] = Pisciv_O_Fish3_ResN_i;
	//FunctGroupArray[FVO_id].resNTracers[3] = Pisciv_O_Fish4_ResN_i;
	//FunctGroupArray[FVO_id].resNTracers[4] = Pisciv_O_Fish5_ResN_i;
	//FunctGroupArray[FVO_id].resNTracers[5] = Pisciv_O_Fish6_ResN_i;
	//FunctGroupArray[FVO_id].resNTracers[6] = Pisciv_O_Fish7_ResN_i;
	//FunctGroupArray[FVO_id].resNTracers[7] = Pisciv_O_Fish8_ResN_i;
	//FunctGroupArray[FVO_id].resNTracers[8] = Pisciv_O_Fish9_ResN_i;
	//FunctGroupArray[FVO_id].resNTracers[9] = Pisciv_O_Fish10_ResN_i;
	//FunctGroupArray[FVO_id].NumsTracers[0] = Pisciv_O_Fish1_Nums_i;
	//FunctGroupArray[FVO_id].NumsTracers[1] = Pisciv_O_Fish2_Nums_i;
	//FunctGroupArray[FVO_id].NumsTracers[2] = Pisciv_O_Fish3_Nums_i;
	//FunctGroupArray[FVO_id].NumsTracers[3] = Pisciv_O_Fish4_Nums_i;
	//FunctGroupArray[FVO_id].NumsTracers[4] = Pisciv_O_Fish5_Nums_i;
	//FunctGroupArray[FVO_id].NumsTracers[5] = Pisciv_O_Fish6_Nums_i;
	//FunctGroupArray[FVO_id].NumsTracers[6] = Pisciv_O_Fish7_Nums_i;
	//FunctGroupArray[FVO_id].NumsTracers[7] = Pisciv_O_Fish8_Nums_i;
	//FunctGroupArray[FVO_id].NumsTracers[8] = Pisciv_O_Fish9_Nums_i;
	//FunctGroupArray[FVO_id].NumsTracers[9] = Pisciv_O_Fish10_Nums_i;

	///* Other piscivores */
	//FunctGroupArray[FVB_id].structNTracers[0] = Pisciv_B_Fish1_StructN_i;
	//FunctGroupArray[FVB_id].structNTracers[1] = Pisciv_B_Fish2_StructN_i;
	//FunctGroupArray[FVB_id].structNTracers[2] = Pisciv_B_Fish3_StructN_i;
	//FunctGroupArray[FVB_id].structNTracers[3] = Pisciv_B_Fish4_StructN_i;
	//FunctGroupArray[FVB_id].structNTracers[4] = Pisciv_B_Fish5_StructN_i;
	//FunctGroupArray[FVB_id].structNTracers[5] = Pisciv_B_Fish6_StructN_i;
	//FunctGroupArray[FVB_id].structNTracers[6] = Pisciv_B_Fish7_StructN_i;
	//FunctGroupArray[FVB_id].structNTracers[7] = Pisciv_B_Fish8_StructN_i;
	//FunctGroupArray[FVB_id].structNTracers[8] = Pisciv_B_Fish9_StructN_i;
	//FunctGroupArray[FVB_id].structNTracers[9] = Pisciv_B_Fish10_StructN_i;
	//FunctGroupArray[FVB_id].resNTracers[0] = Pisciv_B_Fish1_ResN_i;
	//FunctGroupArray[FVB_id].resNTracers[1] = Pisciv_B_Fish2_ResN_i;
	//FunctGroupArray[FVB_id].resNTracers[2] = Pisciv_B_Fish3_ResN_i;
	//FunctGroupArray[FVB_id].resNTracers[3] = Pisciv_B_Fish4_ResN_i;
	//FunctGroupArray[FVB_id].resNTracers[4] = Pisciv_B_Fish5_ResN_i;
	//FunctGroupArray[FVB_id].resNTracers[5] = Pisciv_B_Fish6_ResN_i;
	//FunctGroupArray[FVB_id].resNTracers[6] = Pisciv_B_Fish7_ResN_i;
	//FunctGroupArray[FVB_id].resNTracers[7] = Pisciv_B_Fish8_ResN_i;
	//FunctGroupArray[FVB_id].resNTracers[8] = Pisciv_B_Fish9_ResN_i;
	//FunctGroupArray[FVB_id].resNTracers[9] = Pisciv_B_Fish10_ResN_i;
	//FunctGroupArray[FVB_id].NumsTracers[0] = Pisciv_B_Fish1_Nums_i;
	//FunctGroupArray[FVB_id].NumsTracers[1] = Pisciv_B_Fish2_Nums_i;
	//FunctGroupArray[FVB_id].NumsTracers[2] = Pisciv_B_Fish3_Nums_i;
	//FunctGroupArray[FVB_id].NumsTracers[3] = Pisciv_B_Fish4_Nums_i;
	//FunctGroupArray[FVB_id].NumsTracers[4] = Pisciv_B_Fish5_Nums_i;
	//FunctGroupArray[FVB_id].NumsTracers[5] = Pisciv_B_Fish6_Nums_i;
	//FunctGroupArray[FVB_id].NumsTracers[6] = Pisciv_B_Fish7_Nums_i;
	//FunctGroupArray[FVB_id].NumsTracers[7] = Pisciv_B_Fish8_Nums_i;
	//FunctGroupArray[FVB_id].NumsTracers[8] = Pisciv_B_Fish9_Nums_i;
	//FunctGroupArray[FVB_id].NumsTracers[9] = Pisciv_B_Fish10_Nums_i;

	///* Benthopelagics */
	//FunctGroupArray[FBP_id].structNTracers[0] = Benthopel_Fish1_StructN_i;
	//FunctGroupArray[FBP_id].structNTracers[1] = Benthopel_Fish2_StructN_i;
	//FunctGroupArray[FBP_id].structNTracers[2] = Benthopel_Fish3_StructN_i;
	//FunctGroupArray[FBP_id].structNTracers[3] = Benthopel_Fish4_StructN_i;
	//FunctGroupArray[FBP_id].structNTracers[4] = Benthopel_Fish5_StructN_i;
	//FunctGroupArray[FBP_id].structNTracers[5] = Benthopel_Fish6_StructN_i;
	//FunctGroupArray[FBP_id].structNTracers[6] = Benthopel_Fish7_StructN_i;
	//FunctGroupArray[FBP_id].structNTracers[7] = Benthopel_Fish8_StructN_i;
	//FunctGroupArray[FBP_id].structNTracers[8] = Benthopel_Fish9_StructN_i;
	//FunctGroupArray[FBP_id].structNTracers[9] = Benthopel_Fish10_StructN_i;
	//FunctGroupArray[FBP_id].resNTracers[0] = Benthopel_Fish1_ResN_i;
	//FunctGroupArray[FBP_id].resNTracers[1] = Benthopel_Fish2_ResN_i;
	//FunctGroupArray[FBP_id].resNTracers[2] = Benthopel_Fish3_ResN_i;
	//FunctGroupArray[FBP_id].resNTracers[3] = Benthopel_Fish4_ResN_i;
	//FunctGroupArray[FBP_id].resNTracers[4] = Benthopel_Fish5_ResN_i;
	//FunctGroupArray[FBP_id].resNTracers[5] = Benthopel_Fish6_ResN_i;
	//FunctGroupArray[FBP_id].resNTracers[6] = Benthopel_Fish7_ResN_i;
	//FunctGroupArray[FBP_id].resNTracers[7] = Benthopel_Fish8_ResN_i;
	//FunctGroupArray[FBP_id].resNTracers[8] = Benthopel_Fish9_ResN_i;
	//FunctGroupArray[FBP_id].resNTracers[9] = Benthopel_Fish10_ResN_i;
	//FunctGroupArray[FBP_id].NumsTracers[0] = Benthopel_Fish1_Nums_i;
	//FunctGroupArray[FBP_id].NumsTracers[1] = Benthopel_Fish2_Nums_i;
	//FunctGroupArray[FBP_id].NumsTracers[2] = Benthopel_Fish3_Nums_i;
	//FunctGroupArray[FBP_id].NumsTracers[3] = Benthopel_Fish4_Nums_i;
	//FunctGroupArray[FBP_id].NumsTracers[4] = Benthopel_Fish5_Nums_i;
	//FunctGroupArray[FBP_id].NumsTracers[5] = Benthopel_Fish6_Nums_i;
	//FunctGroupArray[FBP_id].NumsTracers[6] = Benthopel_Fish7_Nums_i;
	//FunctGroupArray[FBP_id].NumsTracers[7] = Benthopel_Fish8_Nums_i;
	//FunctGroupArray[FBP_id].NumsTracers[8] = Benthopel_Fish9_Nums_i;
	//FunctGroupArray[FBP_id].NumsTracers[9] = Benthopel_Fish10_Nums_i;

	///* Migratory mesopelagics */
	//FunctGroupArray[FMM_id].structNTracers[0] = Mesopel_M_Fish1_StructN_i;
	//FunctGroupArray[FMM_id].structNTracers[1] = Mesopel_M_Fish2_StructN_i;
	//FunctGroupArray[FMM_id].structNTracers[2] = Mesopel_M_Fish3_StructN_i;
	//FunctGroupArray[FMM_id].structNTracers[3] = Mesopel_M_Fish4_StructN_i;
	//FunctGroupArray[FMM_id].structNTracers[4] = Mesopel_M_Fish5_StructN_i;
	//FunctGroupArray[FMM_id].structNTracers[5] = Mesopel_M_Fish6_StructN_i;
	//FunctGroupArray[FMM_id].structNTracers[6] = Mesopel_M_Fish7_StructN_i;
	//FunctGroupArray[FMM_id].structNTracers[7] = Mesopel_M_Fish8_StructN_i;
	//FunctGroupArray[FMM_id].structNTracers[8] = Mesopel_M_Fish9_StructN_i;
	//FunctGroupArray[FMM_id].structNTracers[9] = Mesopel_M_Fish10_StructN_i;
	//FunctGroupArray[FMM_id].resNTracers[0] = Mesopel_M_Fish1_ResN_i;
	//FunctGroupArray[FMM_id].resNTracers[1] = Mesopel_M_Fish2_ResN_i;
	//FunctGroupArray[FMM_id].resNTracers[2] = Mesopel_M_Fish3_ResN_i;
	//FunctGroupArray[FMM_id].resNTracers[3] = Mesopel_M_Fish4_ResN_i;
	//FunctGroupArray[FMM_id].resNTracers[4] = Mesopel_M_Fish5_ResN_i;
	//FunctGroupArray[FMM_id].resNTracers[5] = Mesopel_M_Fish6_ResN_i;
	//FunctGroupArray[FMM_id].resNTracers[6] = Mesopel_M_Fish7_ResN_i;
	//FunctGroupArray[FMM_id].resNTracers[7] = Mesopel_M_Fish8_ResN_i;
	//FunctGroupArray[FMM_id].resNTracers[8] = Mesopel_M_Fish9_ResN_i;
	//FunctGroupArray[FMM_id].resNTracers[9] = Mesopel_M_Fish10_ResN_i;
	//FunctGroupArray[FMM_id].NumsTracers[0] = Mesopel_M_Fish1_Nums_i;
	//FunctGroupArray[FMM_id].NumsTracers[1] = Mesopel_M_Fish2_Nums_i;
	//FunctGroupArray[FMM_id].NumsTracers[2] = Mesopel_M_Fish3_Nums_i;
	//FunctGroupArray[FMM_id].NumsTracers[3] = Mesopel_M_Fish4_Nums_i;
	//FunctGroupArray[FMM_id].NumsTracers[4] = Mesopel_M_Fish5_Nums_i;
	//FunctGroupArray[FMM_id].NumsTracers[5] = Mesopel_M_Fish6_Nums_i;
	//FunctGroupArray[FMM_id].NumsTracers[6] = Mesopel_M_Fish7_Nums_i;
	//FunctGroupArray[FMM_id].NumsTracers[7] = Mesopel_M_Fish8_Nums_i;
	//FunctGroupArray[FMM_id].NumsTracers[8] = Mesopel_M_Fish9_Nums_i;
	//FunctGroupArray[FMM_id].NumsTracers[9] = Mesopel_M_Fish10_Nums_i;
	//FunctGroupArray[FMN_id].structNTracers[0] = Mesopel_N_Fish1_StructN_i;
	//FunctGroupArray[FMN_id].structNTracers[1] = Mesopel_N_Fish2_StructN_i;
	//FunctGroupArray[FMN_id].structNTracers[2] = Mesopel_N_Fish3_StructN_i;
	//FunctGroupArray[FMN_id].structNTracers[3] = Mesopel_N_Fish4_StructN_i;
	//FunctGroupArray[FMN_id].structNTracers[4] = Mesopel_N_Fish5_StructN_i;
	//FunctGroupArray[FMN_id].structNTracers[5] = Mesopel_N_Fish6_StructN_i;
	//FunctGroupArray[FMN_id].structNTracers[6] = Mesopel_N_Fish7_StructN_i;
	//FunctGroupArray[FMN_id].structNTracers[7] = Mesopel_N_Fish8_StructN_i;
	//FunctGroupArray[FMN_id].structNTracers[8] = Mesopel_N_Fish9_StructN_i;
	//FunctGroupArray[FMN_id].structNTracers[9] = Mesopel_N_Fish10_StructN_i;
	//FunctGroupArray[FMN_id].resNTracers[0] = Mesopel_N_Fish1_ResN_i;
	//FunctGroupArray[FMN_id].resNTracers[1] = Mesopel_N_Fish2_ResN_i;
	//FunctGroupArray[FMN_id].resNTracers[2] = Mesopel_N_Fish3_ResN_i;
	//FunctGroupArray[FMN_id].resNTracers[3] = Mesopel_N_Fish4_ResN_i;
	//FunctGroupArray[FMN_id].resNTracers[4] = Mesopel_N_Fish5_ResN_i;
	//FunctGroupArray[FMN_id].resNTracers[5] = Mesopel_N_Fish6_ResN_i;
	//FunctGroupArray[FMN_id].resNTracers[6] = Mesopel_N_Fish7_ResN_i;
	//FunctGroupArray[FMN_id].resNTracers[7] = Mesopel_N_Fish8_ResN_i;
	//FunctGroupArray[FMN_id].resNTracers[8] = Mesopel_N_Fish9_ResN_i;
	//FunctGroupArray[FMN_id].resNTracers[9] = Mesopel_N_Fish10_ResN_i;
	//FunctGroupArray[FMN_id].NumsTracers[0] = Mesopel_N_Fish1_Nums_i;
	//FunctGroupArray[FMN_id].NumsTracers[1] = Mesopel_N_Fish2_Nums_i;
	//FunctGroupArray[FMN_id].NumsTracers[2] = Mesopel_N_Fish3_Nums_i;
	//FunctGroupArray[FMN_id].NumsTracers[3] = Mesopel_N_Fish4_Nums_i;
	//FunctGroupArray[FMN_id].NumsTracers[4] = Mesopel_N_Fish5_Nums_i;
	//FunctGroupArray[FMN_id].NumsTracers[5] = Mesopel_N_Fish6_Nums_i;
	//FunctGroupArray[FMN_id].NumsTracers[6] = Mesopel_N_Fish7_Nums_i;
	//FunctGroupArray[FMN_id].NumsTracers[7] = Mesopel_N_Fish8_Nums_i;
	//FunctGroupArray[FMN_id].NumsTracers[8] = Mesopel_N_Fish9_Nums_i;
	//FunctGroupArray[FMN_id].NumsTracers[9] = Mesopel_N_Fish10_Nums_i;
	//FunctGroupArray[FDD_id].structNTracers[0] = Demersal_D_Fish1_StructN_i;
	//FunctGroupArray[FDD_id].structNTracers[1] = Demersal_D_Fish2_StructN_i;
	//FunctGroupArray[FDD_id].structNTracers[2] = Demersal_D_Fish3_StructN_i;
	//FunctGroupArray[FDD_id].structNTracers[3] = Demersal_D_Fish4_StructN_i;
	//FunctGroupArray[FDD_id].structNTracers[4] = Demersal_D_Fish5_StructN_i;
	//FunctGroupArray[FDD_id].structNTracers[5] = Demersal_D_Fish6_StructN_i;
	//FunctGroupArray[FDD_id].structNTracers[6] = Demersal_D_Fish7_StructN_i;
	//FunctGroupArray[FDD_id].structNTracers[7] = Demersal_D_Fish8_StructN_i;
	//FunctGroupArray[FDD_id].structNTracers[8] = Demersal_D_Fish9_StructN_i;
	//FunctGroupArray[FDD_id].structNTracers[9] = Demersal_D_Fish10_StructN_i;
	//FunctGroupArray[FDD_id].resNTracers[0] = Demersal_D_Fish1_ResN_i;
	//FunctGroupArray[FDD_id].resNTracers[1] = Demersal_D_Fish2_ResN_i;
	//FunctGroupArray[FDD_id].resNTracers[2] = Demersal_D_Fish3_ResN_i;
	//FunctGroupArray[FDD_id].resNTracers[3] = Demersal_D_Fish4_ResN_i;
	//FunctGroupArray[FDD_id].resNTracers[4] = Demersal_D_Fish5_ResN_i;
	//FunctGroupArray[FDD_id].resNTracers[5] = Demersal_D_Fish6_ResN_i;
	//FunctGroupArray[FDD_id].resNTracers[6] = Demersal_D_Fish7_ResN_i;
	//FunctGroupArray[FDD_id].resNTracers[7] = Demersal_D_Fish8_ResN_i;
	//FunctGroupArray[FDD_id].resNTracers[8] = Demersal_D_Fish9_ResN_i;
	//FunctGroupArray[FDD_id].resNTracers[9] = Demersal_D_Fish10_ResN_i;
	//FunctGroupArray[FDD_id].NumsTracers[0] = Demersal_D_Fish1_Nums_i;
	//FunctGroupArray[FDD_id].NumsTracers[1] = Demersal_D_Fish2_Nums_i;
	//FunctGroupArray[FDD_id].NumsTracers[2] = Demersal_D_Fish3_Nums_i;
	//FunctGroupArray[FDD_id].NumsTracers[3] = Demersal_D_Fish4_Nums_i;
	//FunctGroupArray[FDD_id].NumsTracers[4] = Demersal_D_Fish5_Nums_i;
	//FunctGroupArray[FDD_id].NumsTracers[5] = Demersal_D_Fish6_Nums_i;
	//FunctGroupArray[FDD_id].NumsTracers[6] = Demersal_D_Fish7_Nums_i;
	//FunctGroupArray[FDD_id].NumsTracers[7] = Demersal_D_Fish8_Nums_i;
	//FunctGroupArray[FDD_id].NumsTracers[8] = Demersal_D_Fish9_Nums_i;
	//FunctGroupArray[FDD_id].NumsTracers[9] = Demersal_D_Fish10_Nums_i;
	//FunctGroupArray[FDS_id].structNTracers[0] = Demersal_S_Fish1_StructN_i;
	//FunctGroupArray[FDS_id].structNTracers[1] = Demersal_S_Fish2_StructN_i;
	//FunctGroupArray[FDS_id].structNTracers[2] = Demersal_S_Fish3_StructN_i;
	//FunctGroupArray[FDS_id].structNTracers[3] = Demersal_S_Fish4_StructN_i;
	//FunctGroupArray[FDS_id].structNTracers[4] = Demersal_S_Fish5_StructN_i;
	//FunctGroupArray[FDS_id].structNTracers[5] = Demersal_S_Fish6_StructN_i;
	//FunctGroupArray[FDS_id].structNTracers[6] = Demersal_S_Fish7_StructN_i;
	//FunctGroupArray[FDS_id].structNTracers[7] = Demersal_S_Fish8_StructN_i;
	//FunctGroupArray[FDS_id].structNTracers[8] = Demersal_S_Fish9_StructN_i;
	//FunctGroupArray[FDS_id].structNTracers[9] = Demersal_S_Fish10_StructN_i;
	//FunctGroupArray[FDS_id].resNTracers[0] = Demersal_S_Fish1_ResN_i;
	//FunctGroupArray[FDS_id].resNTracers[1] = Demersal_S_Fish2_ResN_i;
	//FunctGroupArray[FDS_id].resNTracers[2] = Demersal_S_Fish3_ResN_i;
	//FunctGroupArray[FDS_id].resNTracers[3] = Demersal_S_Fish4_ResN_i;
	//FunctGroupArray[FDS_id].resNTracers[4] = Demersal_S_Fish5_ResN_i;
	//FunctGroupArray[FDS_id].resNTracers[5] = Demersal_S_Fish6_ResN_i;
	//FunctGroupArray[FDS_id].resNTracers[6] = Demersal_S_Fish7_ResN_i;
	//FunctGroupArray[FDS_id].resNTracers[7] = Demersal_S_Fish8_ResN_i;
	//FunctGroupArray[FDS_id].resNTracers[8] = Demersal_S_Fish9_ResN_i;
	//FunctGroupArray[FDS_id].resNTracers[9] = Demersal_S_Fish10_ResN_i;
	//FunctGroupArray[FDS_id].NumsTracers[0] = Demersal_S_Fish1_Nums_i;
	//FunctGroupArray[FDS_id].NumsTracers[1] = Demersal_S_Fish2_Nums_i;
	//FunctGroupArray[FDS_id].NumsTracers[2] = Demersal_S_Fish3_Nums_i;
	//FunctGroupArray[FDS_id].NumsTracers[3] = Demersal_S_Fish4_Nums_i;
	//FunctGroupArray[FDS_id].NumsTracers[4] = Demersal_S_Fish5_Nums_i;
	//FunctGroupArray[FDS_id].NumsTracers[5] = Demersal_S_Fish6_Nums_i;
	//FunctGroupArray[FDS_id].NumsTracers[6] = Demersal_S_Fish7_Nums_i;
	//FunctGroupArray[FDS_id].NumsTracers[7] = Demersal_S_Fish8_Nums_i;
	//FunctGroupArray[FDS_id].NumsTracers[8] = Demersal_S_Fish9_Nums_i;
	//FunctGroupArray[FDS_id].NumsTracers[9] = Demersal_S_Fish10_Nums_i;
	//FunctGroupArray[FDB_id].structNTracers[0] = Demersal_B_Fish1_StructN_i;
	//FunctGroupArray[FDB_id].structNTracers[1] = Demersal_B_Fish2_StructN_i;
	//FunctGroupArray[FDB_id].structNTracers[2] = Demersal_B_Fish3_StructN_i;
	//FunctGroupArray[FDB_id].structNTracers[3] = Demersal_B_Fish4_StructN_i;
	//FunctGroupArray[FDB_id].structNTracers[4] = Demersal_B_Fish5_StructN_i;
	//FunctGroupArray[FDB_id].structNTracers[5] = Demersal_B_Fish6_StructN_i;
	//FunctGroupArray[FDB_id].structNTracers[6] = Demersal_B_Fish7_StructN_i;
	//FunctGroupArray[FDB_id].structNTracers[7] = Demersal_B_Fish8_StructN_i;
	//FunctGroupArray[FDB_id].structNTracers[8] = Demersal_B_Fish9_StructN_i;
	//FunctGroupArray[FDB_id].structNTracers[9] = Demersal_B_Fish10_StructN_i;
	//FunctGroupArray[FDB_id].resNTracers[0] = Demersal_B_Fish1_ResN_i;
	//FunctGroupArray[FDB_id].resNTracers[1] = Demersal_B_Fish2_ResN_i;
	//FunctGroupArray[FDB_id].resNTracers[2] = Demersal_B_Fish3_ResN_i;
	//FunctGroupArray[FDB_id].resNTracers[3] = Demersal_B_Fish4_ResN_i;
	//FunctGroupArray[FDB_id].resNTracers[4] = Demersal_B_Fish5_ResN_i;
	//FunctGroupArray[FDB_id].resNTracers[5] = Demersal_B_Fish6_ResN_i;
	//FunctGroupArray[FDB_id].resNTracers[6] = Demersal_B_Fish7_ResN_i;
	//FunctGroupArray[FDB_id].resNTracers[7] = Demersal_B_Fish8_ResN_i;
	//FunctGroupArray[FDB_id].resNTracers[8] = Demersal_B_Fish9_ResN_i;
	//FunctGroupArray[FDB_id].resNTracers[9] = Demersal_B_Fish10_ResN_i;
	//FunctGroupArray[FDB_id].NumsTracers[0] = Demersal_B_Fish1_Nums_i;
	//FunctGroupArray[FDB_id].NumsTracers[1] = Demersal_B_Fish2_Nums_i;
	//FunctGroupArray[FDB_id].NumsTracers[2] = Demersal_B_Fish3_Nums_i;
	//FunctGroupArray[FDB_id].NumsTracers[3] = Demersal_B_Fish4_Nums_i;
	//FunctGroupArray[FDB_id].NumsTracers[4] = Demersal_B_Fish5_Nums_i;
	//FunctGroupArray[FDB_id].NumsTracers[5] = Demersal_B_Fish6_Nums_i;
	//FunctGroupArray[FDB_id].NumsTracers[6] = Demersal_B_Fish7_Nums_i;
	//FunctGroupArray[FDB_id].NumsTracers[7] = Demersal_B_Fish8_Nums_i;
	//FunctGroupArray[FDB_id].NumsTracers[8] = Demersal_B_Fish9_Nums_i;
	//FunctGroupArray[FDB_id].NumsTracers[9] = Demersal_B_Fish10_Nums_i;
	//FunctGroupArray[FDC_id].structNTracers[0] = Demersal_DC_Fish1_StructN_i;
	//FunctGroupArray[FDC_id].structNTracers[1] = Demersal_DC_Fish2_StructN_i;
	//FunctGroupArray[FDC_id].structNTracers[2] = Demersal_DC_Fish3_StructN_i;
	//FunctGroupArray[FDC_id].structNTracers[3] = Demersal_DC_Fish4_StructN_i;
	//FunctGroupArray[FDC_id].structNTracers[4] = Demersal_DC_Fish5_StructN_i;
	//FunctGroupArray[FDC_id].structNTracers[5] = Demersal_DC_Fish6_StructN_i;
	//FunctGroupArray[FDC_id].structNTracers[6] = Demersal_DC_Fish7_StructN_i;
	//FunctGroupArray[FDC_id].structNTracers[7] = Demersal_DC_Fish8_StructN_i;
	//FunctGroupArray[FDC_id].structNTracers[8] = Demersal_DC_Fish9_StructN_i;
	//FunctGroupArray[FDC_id].structNTracers[9] = Demersal_DC_Fish10_StructN_i;
	//FunctGroupArray[FDC_id].resNTracers[0] = Demersal_DC_Fish1_ResN_i;
	//FunctGroupArray[FDC_id].resNTracers[1] = Demersal_DC_Fish2_ResN_i;
	//FunctGroupArray[FDC_id].resNTracers[2] = Demersal_DC_Fish3_ResN_i;
	//FunctGroupArray[FDC_id].resNTracers[3] = Demersal_DC_Fish4_ResN_i;
	//FunctGroupArray[FDC_id].resNTracers[4] = Demersal_DC_Fish5_ResN_i;
	//FunctGroupArray[FDC_id].resNTracers[5] = Demersal_DC_Fish6_ResN_i;
	//FunctGroupArray[FDC_id].resNTracers[6] = Demersal_DC_Fish7_ResN_i;
	//FunctGroupArray[FDC_id].resNTracers[7] = Demersal_DC_Fish8_ResN_i;
	//FunctGroupArray[FDC_id].resNTracers[8] = Demersal_DC_Fish9_ResN_i;
	//FunctGroupArray[FDC_id].resNTracers[9] = Demersal_DC_Fish10_ResN_i;
	//FunctGroupArray[FDC_id].NumsTracers[0] = Demersal_DC_Fish1_Nums_i;
	//FunctGroupArray[FDC_id].NumsTracers[1] = Demersal_DC_Fish2_Nums_i;
	//FunctGroupArray[FDC_id].NumsTracers[2] = Demersal_DC_Fish3_Nums_i;
	//FunctGroupArray[FDC_id].NumsTracers[3] = Demersal_DC_Fish4_Nums_i;
	//FunctGroupArray[FDC_id].NumsTracers[4] = Demersal_DC_Fish5_Nums_i;
	//FunctGroupArray[FDC_id].NumsTracers[5] = Demersal_DC_Fish6_Nums_i;
	//FunctGroupArray[FDC_id].NumsTracers[6] = Demersal_DC_Fish7_Nums_i;
	//FunctGroupArray[FDC_id].NumsTracers[7] = Demersal_DC_Fish8_Nums_i;
	//FunctGroupArray[FDC_id].NumsTracers[8] = Demersal_DC_Fish9_Nums_i;
	//FunctGroupArray[FDC_id].NumsTracers[9] = Demersal_DC_Fish10_Nums_i;
	//FunctGroupArray[FDO_id].structNTracers[0] = Demersal_O_Fish1_StructN_i;
	//FunctGroupArray[FDO_id].structNTracers[1] = Demersal_O_Fish2_StructN_i;
	//FunctGroupArray[FDO_id].structNTracers[2] = Demersal_O_Fish3_StructN_i;
	//FunctGroupArray[FDO_id].structNTracers[3] = Demersal_O_Fish4_StructN_i;
	//FunctGroupArray[FDO_id].structNTracers[4] = Demersal_O_Fish5_StructN_i;
	//FunctGroupArray[FDO_id].structNTracers[5] = Demersal_O_Fish6_StructN_i;
	//FunctGroupArray[FDO_id].structNTracers[6] = Demersal_O_Fish7_StructN_i;
	//FunctGroupArray[FDO_id].structNTracers[7] = Demersal_O_Fish8_StructN_i;
	//FunctGroupArray[FDO_id].structNTracers[8] = Demersal_O_Fish9_StructN_i;
	//FunctGroupArray[FDO_id].structNTracers[9] = Demersal_O_Fish10_StructN_i;
	//FunctGroupArray[FDO_id].resNTracers[0] = Demersal_O_Fish1_ResN_i;
	//FunctGroupArray[FDO_id].resNTracers[1] = Demersal_O_Fish2_ResN_i;
	//FunctGroupArray[FDO_id].resNTracers[2] = Demersal_O_Fish3_ResN_i;
	//FunctGroupArray[FDO_id].resNTracers[3] = Demersal_O_Fish4_ResN_i;
	//FunctGroupArray[FDO_id].resNTracers[4] = Demersal_O_Fish5_ResN_i;
	//FunctGroupArray[FDO_id].resNTracers[5] = Demersal_O_Fish6_ResN_i;
	//FunctGroupArray[FDO_id].resNTracers[6] = Demersal_O_Fish7_ResN_i;
	//FunctGroupArray[FDO_id].resNTracers[7] = Demersal_O_Fish8_ResN_i;
	//FunctGroupArray[FDO_id].resNTracers[8] = Demersal_O_Fish9_ResN_i;
	//FunctGroupArray[FDO_id].resNTracers[9] = Demersal_O_Fish10_ResN_i;
	//FunctGroupArray[FDO_id].NumsTracers[0] = Demersal_O_Fish1_Nums_i;
	//FunctGroupArray[FDO_id].NumsTracers[1] = Demersal_O_Fish2_Nums_i;
	//FunctGroupArray[FDO_id].NumsTracers[2] = Demersal_O_Fish3_Nums_i;
	//FunctGroupArray[FDO_id].NumsTracers[3] = Demersal_O_Fish4_Nums_i;
	//FunctGroupArray[FDO_id].NumsTracers[4] = Demersal_O_Fish5_Nums_i;
	//FunctGroupArray[FDO_id].NumsTracers[5] = Demersal_O_Fish6_Nums_i;
	//FunctGroupArray[FDO_id].NumsTracers[6] = Demersal_O_Fish7_Nums_i;
	//FunctGroupArray[FDO_id].NumsTracers[7] = Demersal_O_Fish8_Nums_i;
	//FunctGroupArray[FDO_id].NumsTracers[8] = Demersal_O_Fish9_Nums_i;
	//FunctGroupArray[FDO_id].NumsTracers[9] = Demersal_O_Fish10_Nums_i;
	//FunctGroupArray[FDE_id].structNTracers[0] = Demersal_E_Fish1_StructN_i;
	//FunctGroupArray[FDE_id].structNTracers[1] = Demersal_E_Fish2_StructN_i;
	//FunctGroupArray[FDE_id].structNTracers[2] = Demersal_E_Fish3_StructN_i;
	//FunctGroupArray[FDE_id].structNTracers[3] = Demersal_E_Fish4_StructN_i;
	//FunctGroupArray[FDE_id].structNTracers[4] = Demersal_E_Fish5_StructN_i;
	//FunctGroupArray[FDE_id].structNTracers[5] = Demersal_E_Fish6_StructN_i;
	//FunctGroupArray[FDE_id].structNTracers[6] = Demersal_E_Fish7_StructN_i;
	//FunctGroupArray[FDE_id].structNTracers[7] = Demersal_E_Fish8_StructN_i;
	//FunctGroupArray[FDE_id].structNTracers[8] = Demersal_E_Fish9_StructN_i;
	//FunctGroupArray[FDE_id].structNTracers[9] = Demersal_E_Fish10_StructN_i;
	//FunctGroupArray[FDE_id].resNTracers[0] = Demersal_E_Fish1_ResN_i;
	//FunctGroupArray[FDE_id].resNTracers[1] = Demersal_E_Fish2_ResN_i;
	//FunctGroupArray[FDE_id].resNTracers[2] = Demersal_E_Fish3_ResN_i;
	//FunctGroupArray[FDE_id].resNTracers[3] = Demersal_E_Fish4_ResN_i;
	//FunctGroupArray[FDE_id].resNTracers[4] = Demersal_E_Fish5_ResN_i;
	//FunctGroupArray[FDE_id].resNTracers[5] = Demersal_E_Fish6_ResN_i;
	//FunctGroupArray[FDE_id].resNTracers[6] = Demersal_E_Fish7_ResN_i;
	//FunctGroupArray[FDE_id].resNTracers[7] = Demersal_E_Fish8_ResN_i;
	//FunctGroupArray[FDE_id].resNTracers[8] = Demersal_E_Fish9_ResN_i;
	//FunctGroupArray[FDE_id].resNTracers[9] = Demersal_E_Fish10_ResN_i;
	//FunctGroupArray[FDE_id].NumsTracers[0] = Demersal_E_Fish1_Nums_i;
	//FunctGroupArray[FDE_id].NumsTracers[1] = Demersal_E_Fish2_Nums_i;
	//FunctGroupArray[FDE_id].NumsTracers[2] = Demersal_E_Fish3_Nums_i;
	//FunctGroupArray[FDE_id].NumsTracers[3] = Demersal_E_Fish4_Nums_i;
	//FunctGroupArray[FDE_id].NumsTracers[4] = Demersal_E_Fish5_Nums_i;
	//FunctGroupArray[FDE_id].NumsTracers[5] = Demersal_E_Fish6_Nums_i;
	//FunctGroupArray[FDE_id].NumsTracers[6] = Demersal_E_Fish7_Nums_i;
	//FunctGroupArray[FDE_id].NumsTracers[7] = Demersal_E_Fish8_Nums_i;
	//FunctGroupArray[FDE_id].NumsTracers[8] = Demersal_E_Fish9_Nums_i;
	//FunctGroupArray[FDE_id].NumsTracers[9] = Demersal_E_Fish10_Nums_i;
	//FunctGroupArray[FDF_id].structNTracers[0] = Demersal_F_Fish1_StructN_i;
	//FunctGroupArray[FDF_id].structNTracers[1] = Demersal_F_Fish2_StructN_i;
	//FunctGroupArray[FDF_id].structNTracers[2] = Demersal_F_Fish3_StructN_i;
	//FunctGroupArray[FDF_id].structNTracers[3] = Demersal_F_Fish4_StructN_i;
	//FunctGroupArray[FDF_id].structNTracers[4] = Demersal_F_Fish5_StructN_i;
	//FunctGroupArray[FDF_id].structNTracers[5] = Demersal_F_Fish6_StructN_i;
	//FunctGroupArray[FDF_id].structNTracers[6] = Demersal_F_Fish7_StructN_i;
	//FunctGroupArray[FDF_id].structNTracers[7] = Demersal_F_Fish8_StructN_i;
	//FunctGroupArray[FDF_id].structNTracers[8] = Demersal_F_Fish9_StructN_i;
	//FunctGroupArray[FDF_id].structNTracers[9] = Demersal_F_Fish10_StructN_i;
	//FunctGroupArray[FDF_id].resNTracers[0] = Demersal_F_Fish1_ResN_i;
	//FunctGroupArray[FDF_id].resNTracers[1] = Demersal_F_Fish2_ResN_i;
	//FunctGroupArray[FDF_id].resNTracers[2] = Demersal_F_Fish3_ResN_i;
	//FunctGroupArray[FDF_id].resNTracers[3] = Demersal_F_Fish4_ResN_i;
	//FunctGroupArray[FDF_id].resNTracers[4] = Demersal_F_Fish5_ResN_i;
	//FunctGroupArray[FDF_id].resNTracers[5] = Demersal_F_Fish6_ResN_i;
	//FunctGroupArray[FDF_id].resNTracers[6] = Demersal_F_Fish7_ResN_i;
	//FunctGroupArray[FDF_id].resNTracers[7] = Demersal_F_Fish8_ResN_i;
	//FunctGroupArray[FDF_id].resNTracers[8] = Demersal_F_Fish9_ResN_i;
	//FunctGroupArray[FDF_id].resNTracers[9] = Demersal_F_Fish10_ResN_i;
	//FunctGroupArray[FDF_id].NumsTracers[0] = Demersal_F_Fish1_Nums_i;
	//FunctGroupArray[FDF_id].NumsTracers[1] = Demersal_F_Fish2_Nums_i;
	//FunctGroupArray[FDF_id].NumsTracers[2] = Demersal_F_Fish3_Nums_i;
	//FunctGroupArray[FDF_id].NumsTracers[3] = Demersal_F_Fish4_Nums_i;
	//FunctGroupArray[FDF_id].NumsTracers[4] = Demersal_F_Fish5_Nums_i;
	//FunctGroupArray[FDF_id].NumsTracers[5] = Demersal_F_Fish6_Nums_i;
	//FunctGroupArray[FDF_id].NumsTracers[6] = Demersal_F_Fish7_Nums_i;
	//FunctGroupArray[FDF_id].NumsTracers[7] = Demersal_F_Fish8_Nums_i;
	//FunctGroupArray[FDF_id].NumsTracers[8] = Demersal_F_Fish9_Nums_i;
	//FunctGroupArray[FDF_id].NumsTracers[9] = Demersal_F_Fish10_Nums_i;
	//FunctGroupArray[FDP_id].structNTracers[0] = Demersal_P_Fish1_StructN_i;
	//FunctGroupArray[FDP_id].structNTracers[1] = Demersal_P_Fish2_StructN_i;
	//FunctGroupArray[FDP_id].structNTracers[2] = Demersal_P_Fish3_StructN_i;
	//FunctGroupArray[FDP_id].structNTracers[3] = Demersal_P_Fish4_StructN_i;
	//FunctGroupArray[FDP_id].structNTracers[4] = Demersal_P_Fish5_StructN_i;
	//FunctGroupArray[FDP_id].structNTracers[5] = Demersal_P_Fish6_StructN_i;
	//FunctGroupArray[FDP_id].structNTracers[6] = Demersal_P_Fish7_StructN_i;
	//FunctGroupArray[FDP_id].structNTracers[7] = Demersal_P_Fish8_StructN_i;
	//FunctGroupArray[FDP_id].structNTracers[8] = Demersal_P_Fish9_StructN_i;
	//FunctGroupArray[FDP_id].structNTracers[9] = Demersal_P_Fish10_StructN_i;
	//FunctGroupArray[FDP_id].resNTracers[0] = Demersal_P_Fish1_ResN_i;
	//FunctGroupArray[FDP_id].resNTracers[1] = Demersal_P_Fish2_ResN_i;
	//FunctGroupArray[FDP_id].resNTracers[2] = Demersal_P_Fish3_ResN_i;
	//FunctGroupArray[FDP_id].resNTracers[3] = Demersal_P_Fish4_ResN_i;
	//FunctGroupArray[FDP_id].resNTracers[4] = Demersal_P_Fish5_ResN_i;
	//FunctGroupArray[FDP_id].resNTracers[5] = Demersal_P_Fish6_ResN_i;
	//FunctGroupArray[FDP_id].resNTracers[6] = Demersal_P_Fish7_ResN_i;
	//FunctGroupArray[FDP_id].resNTracers[7] = Demersal_P_Fish8_ResN_i;
	//FunctGroupArray[FDP_id].resNTracers[8] = Demersal_P_Fish9_ResN_i;
	//FunctGroupArray[FDP_id].resNTracers[9] = Demersal_P_Fish10_ResN_i;
	//FunctGroupArray[FDP_id].NumsTracers[0] = Demersal_P_Fish1_Nums_i;
	//FunctGroupArray[FDP_id].NumsTracers[1] = Demersal_P_Fish2_Nums_i;
	//FunctGroupArray[FDP_id].NumsTracers[2] = Demersal_P_Fish3_Nums_i;
	//FunctGroupArray[FDP_id].NumsTracers[3] = Demersal_P_Fish4_Nums_i;
	//FunctGroupArray[FDP_id].NumsTracers[4] = Demersal_P_Fish5_Nums_i;
	//FunctGroupArray[FDP_id].NumsTracers[5] = Demersal_P_Fish6_Nums_i;
	//FunctGroupArray[FDP_id].NumsTracers[6] = Demersal_P_Fish7_Nums_i;
	//FunctGroupArray[FDP_id].NumsTracers[7] = Demersal_P_Fish8_Nums_i;
	//FunctGroupArray[FDP_id].NumsTracers[8] = Demersal_P_Fish9_Nums_i;
	//FunctGroupArray[FDP_id].NumsTracers[9] = Demersal_P_Fish10_Nums_i;
	//FunctGroupArray[FDM_id].structNTracers[0] = Demersal_M_Fish1_StructN_i;
	//FunctGroupArray[FDM_id].structNTracers[1] = Demersal_M_Fish2_StructN_i;
	//FunctGroupArray[FDM_id].structNTracers[2] = Demersal_M_Fish3_StructN_i;
	//FunctGroupArray[FDM_id].structNTracers[3] = Demersal_M_Fish4_StructN_i;
	//FunctGroupArray[FDM_id].structNTracers[4] = Demersal_M_Fish5_StructN_i;
	//FunctGroupArray[FDM_id].structNTracers[5] = Demersal_M_Fish6_StructN_i;
	//FunctGroupArray[FDM_id].structNTracers[6] = Demersal_M_Fish7_StructN_i;
	//FunctGroupArray[FDM_id].structNTracers[7] = Demersal_M_Fish8_StructN_i;
	//FunctGroupArray[FDM_id].structNTracers[8] = Demersal_M_Fish9_StructN_i;
	//FunctGroupArray[FDM_id].structNTracers[9] = Demersal_M_Fish10_StructN_i;
	//FunctGroupArray[FDM_id].resNTracers[0] = Demersal_M_Fish1_ResN_i;
	//FunctGroupArray[FDM_id].resNTracers[1] = Demersal_M_Fish2_ResN_i;
	//FunctGroupArray[FDM_id].resNTracers[2] = Demersal_M_Fish3_ResN_i;
	//FunctGroupArray[FDM_id].resNTracers[3] = Demersal_M_Fish4_ResN_i;
	//FunctGroupArray[FDM_id].resNTracers[4] = Demersal_M_Fish5_ResN_i;
	//FunctGroupArray[FDM_id].resNTracers[5] = Demersal_M_Fish6_ResN_i;
	//FunctGroupArray[FDM_id].resNTracers[6] = Demersal_M_Fish7_ResN_i;
	//FunctGroupArray[FDM_id].resNTracers[7] = Demersal_M_Fish8_ResN_i;
	//FunctGroupArray[FDM_id].resNTracers[8] = Demersal_M_Fish9_ResN_i;
	//FunctGroupArray[FDM_id].resNTracers[9] = Demersal_M_Fish10_ResN_i;
	//FunctGroupArray[FDM_id].NumsTracers[0] = Demersal_M_Fish1_Nums_i;
	//FunctGroupArray[FDM_id].NumsTracers[1] = Demersal_M_Fish2_Nums_i;
	//FunctGroupArray[FDM_id].NumsTracers[2] = Demersal_M_Fish3_Nums_i;
	//FunctGroupArray[FDM_id].NumsTracers[3] = Demersal_M_Fish4_Nums_i;
	//FunctGroupArray[FDM_id].NumsTracers[4] = Demersal_M_Fish5_Nums_i;
	//FunctGroupArray[FDM_id].NumsTracers[5] = Demersal_M_Fish6_Nums_i;
	//FunctGroupArray[FDM_id].NumsTracers[6] = Demersal_M_Fish7_Nums_i;
	//FunctGroupArray[FDM_id].NumsTracers[7] = Demersal_M_Fish8_Nums_i;
	//FunctGroupArray[FDM_id].NumsTracers[8] = Demersal_M_Fish9_Nums_i;
	//FunctGroupArray[FDM_id].NumsTracers[9] = Demersal_M_Fish10_Nums_i;
	//FunctGroupArray[SHB_id].structNTracers[0] = Shark_B1_StructN_i;
	//FunctGroupArray[SHB_id].structNTracers[1] = Shark_B2_StructN_i;
	//FunctGroupArray[SHB_id].structNTracers[2] = Shark_B3_StructN_i;
	//FunctGroupArray[SHB_id].structNTracers[3] = Shark_B4_StructN_i;
	//FunctGroupArray[SHB_id].structNTracers[4] = Shark_B5_StructN_i;
	//FunctGroupArray[SHB_id].structNTracers[5] = Shark_B6_StructN_i;
	//FunctGroupArray[SHB_id].structNTracers[6] = Shark_B7_StructN_i;
	//FunctGroupArray[SHB_id].structNTracers[7] = Shark_B8_StructN_i;
	//FunctGroupArray[SHB_id].structNTracers[8] = Shark_B9_StructN_i;
	//FunctGroupArray[SHB_id].structNTracers[9] = Shark_B10_StructN_i;
	//FunctGroupArray[SHB_id].resNTracers[0] = Shark_B1_ResN_i;
	//FunctGroupArray[SHB_id].resNTracers[1] = Shark_B2_ResN_i;
	//FunctGroupArray[SHB_id].resNTracers[2] = Shark_B3_ResN_i;
	//FunctGroupArray[SHB_id].resNTracers[3] = Shark_B4_ResN_i;
	//FunctGroupArray[SHB_id].resNTracers[4] = Shark_B5_ResN_i;
	//FunctGroupArray[SHB_id].resNTracers[5] = Shark_B6_ResN_i;
	//FunctGroupArray[SHB_id].resNTracers[6] = Shark_B7_ResN_i;
	//FunctGroupArray[SHB_id].resNTracers[7] = Shark_B8_ResN_i;
	//FunctGroupArray[SHB_id].resNTracers[8] = Shark_B9_ResN_i;
	//FunctGroupArray[SHB_id].resNTracers[9] = Shark_B10_ResN_i;
	//FunctGroupArray[SHB_id].NumsTracers[0] = Shark_B1_Nums_i;
	//FunctGroupArray[SHB_id].NumsTracers[1] = Shark_B2_Nums_i;
	//FunctGroupArray[SHB_id].NumsTracers[2] = Shark_B3_Nums_i;
	//FunctGroupArray[SHB_id].NumsTracers[3] = Shark_B4_Nums_i;
	//FunctGroupArray[SHB_id].NumsTracers[4] = Shark_B5_Nums_i;
	//FunctGroupArray[SHB_id].NumsTracers[5] = Shark_B6_Nums_i;
	//FunctGroupArray[SHB_id].NumsTracers[6] = Shark_B7_Nums_i;
	//FunctGroupArray[SHB_id].NumsTracers[7] = Shark_B8_Nums_i;
	//FunctGroupArray[SHB_id].NumsTracers[8] = Shark_B9_Nums_i;
	//FunctGroupArray[SHB_id].NumsTracers[9] = Shark_B10_Nums_i;
	//FunctGroupArray[SHD_id].structNTracers[0] = Shark_D1_StructN_i;
	//FunctGroupArray[SHD_id].structNTracers[1] = Shark_D2_StructN_i;
	//FunctGroupArray[SHD_id].structNTracers[2] = Shark_D3_StructN_i;
	//FunctGroupArray[SHD_id].structNTracers[3] = Shark_D4_StructN_i;
	//FunctGroupArray[SHD_id].structNTracers[4] = Shark_D5_StructN_i;
	//FunctGroupArray[SHD_id].structNTracers[5] = Shark_D6_StructN_i;
	//FunctGroupArray[SHD_id].structNTracers[6] = Shark_D7_StructN_i;
	//FunctGroupArray[SHD_id].structNTracers[7] = Shark_D8_StructN_i;
	//FunctGroupArray[SHD_id].structNTracers[8] = Shark_D9_StructN_i;
	//FunctGroupArray[SHD_id].structNTracers[9] = Shark_D10_StructN_i;
	//FunctGroupArray[SHD_id].resNTracers[0] = Shark_D1_ResN_i;
	//FunctGroupArray[SHD_id].resNTracers[1] = Shark_D2_ResN_i;
	//FunctGroupArray[SHD_id].resNTracers[2] = Shark_D3_ResN_i;
	//FunctGroupArray[SHD_id].resNTracers[3] = Shark_D4_ResN_i;
	//FunctGroupArray[SHD_id].resNTracers[4] = Shark_D5_ResN_i;
	//FunctGroupArray[SHD_id].resNTracers[5] = Shark_D6_ResN_i;
	//FunctGroupArray[SHD_id].resNTracers[6] = Shark_D7_ResN_i;
	//FunctGroupArray[SHD_id].resNTracers[7] = Shark_D8_ResN_i;
	//FunctGroupArray[SHD_id].resNTracers[8] = Shark_D9_ResN_i;
	//FunctGroupArray[SHD_id].resNTracers[9] = Shark_D10_ResN_i;
	//FunctGroupArray[SHD_id].NumsTracers[0] = Shark_D1_Nums_i;
	//FunctGroupArray[SHD_id].NumsTracers[1] = Shark_D2_Nums_i;
	//FunctGroupArray[SHD_id].NumsTracers[2] = Shark_D3_Nums_i;
	//FunctGroupArray[SHD_id].NumsTracers[3] = Shark_D4_Nums_i;
	//FunctGroupArray[SHD_id].NumsTracers[4] = Shark_D5_Nums_i;
	//FunctGroupArray[SHD_id].NumsTracers[5] = Shark_D6_Nums_i;
	//FunctGroupArray[SHD_id].NumsTracers[6] = Shark_D7_Nums_i;
	//FunctGroupArray[SHD_id].NumsTracers[7] = Shark_D8_Nums_i;
	//FunctGroupArray[SHD_id].NumsTracers[8] = Shark_D9_Nums_i;
	//FunctGroupArray[SHD_id].NumsTracers[9] = Shark_D10_Nums_i;
	//FunctGroupArray[SHC_id].structNTracers[0] = Shark_C1_StructN_i;
	//FunctGroupArray[SHC_id].structNTracers[1] = Shark_C2_StructN_i;
	//FunctGroupArray[SHC_id].structNTracers[2] = Shark_C3_StructN_i;
	//FunctGroupArray[SHC_id].structNTracers[3] = Shark_C4_StructN_i;
	//FunctGroupArray[SHC_id].structNTracers[4] = Shark_C5_StructN_i;
	//FunctGroupArray[SHC_id].structNTracers[5] = Shark_C6_StructN_i;
	//FunctGroupArray[SHC_id].structNTracers[6] = Shark_C7_StructN_i;
	//FunctGroupArray[SHC_id].structNTracers[7] = Shark_C8_StructN_i;
	//FunctGroupArray[SHC_id].structNTracers[8] = Shark_C9_StructN_i;
	//FunctGroupArray[SHC_id].structNTracers[9] = Shark_C10_StructN_i;
	//FunctGroupArray[SHC_id].resNTracers[0] = Shark_C1_ResN_i;
	//FunctGroupArray[SHC_id].resNTracers[1] = Shark_C2_ResN_i;
	//FunctGroupArray[SHC_id].resNTracers[2] = Shark_C3_ResN_i;
	//FunctGroupArray[SHC_id].resNTracers[3] = Shark_C4_ResN_i;
	//FunctGroupArray[SHC_id].resNTracers[4] = Shark_C5_ResN_i;
	//FunctGroupArray[SHC_id].resNTracers[5] = Shark_C6_ResN_i;
	//FunctGroupArray[SHC_id].resNTracers[6] = Shark_C7_ResN_i;
	//FunctGroupArray[SHC_id].resNTracers[7] = Shark_C8_ResN_i;
	//FunctGroupArray[SHC_id].resNTracers[8] = Shark_C9_ResN_i;
	//FunctGroupArray[SHC_id].resNTracers[9] = Shark_C10_ResN_i;
	//FunctGroupArray[SHC_id].NumsTracers[0] = Shark_C1_Nums_i;
	//FunctGroupArray[SHC_id].NumsTracers[1] = Shark_C2_Nums_i;
	//FunctGroupArray[SHC_id].NumsTracers[2] = Shark_C3_Nums_i;
	//FunctGroupArray[SHC_id].NumsTracers[3] = Shark_C4_Nums_i;
	//FunctGroupArray[SHC_id].NumsTracers[4] = Shark_C5_Nums_i;
	//FunctGroupArray[SHC_id].NumsTracers[5] = Shark_C6_Nums_i;
	//FunctGroupArray[SHC_id].NumsTracers[6] = Shark_C7_Nums_i;
	//FunctGroupArray[SHC_id].NumsTracers[7] = Shark_C8_Nums_i;
	//FunctGroupArray[SHC_id].NumsTracers[8] = Shark_C9_Nums_i;
	//FunctGroupArray[SHC_id].NumsTracers[9] = Shark_C10_Nums_i;
	//FunctGroupArray[SHP_id].structNTracers[0] = Shark_P1_StructN_i;
	//FunctGroupArray[SHP_id].structNTracers[1] = Shark_P2_StructN_i;
	//FunctGroupArray[SHP_id].structNTracers[2] = Shark_P3_StructN_i;
	//FunctGroupArray[SHP_id].structNTracers[3] = Shark_P4_StructN_i;
	//FunctGroupArray[SHP_id].structNTracers[4] = Shark_P5_StructN_i;
	//FunctGroupArray[SHP_id].structNTracers[5] = Shark_P6_StructN_i;
	//FunctGroupArray[SHP_id].structNTracers[6] = Shark_P7_StructN_i;
	//FunctGroupArray[SHP_id].structNTracers[7] = Shark_P8_StructN_i;
	//FunctGroupArray[SHP_id].structNTracers[8] = Shark_P9_StructN_i;
	//FunctGroupArray[SHP_id].structNTracers[9] = Shark_P10_StructN_i;
	//FunctGroupArray[SHP_id].resNTracers[0] = Shark_P1_ResN_i;
	//FunctGroupArray[SHP_id].resNTracers[1] = Shark_P2_ResN_i;
	//FunctGroupArray[SHP_id].resNTracers[2] = Shark_P3_ResN_i;
	//FunctGroupArray[SHP_id].resNTracers[3] = Shark_P4_ResN_i;
	//FunctGroupArray[SHP_id].resNTracers[4] = Shark_P5_ResN_i;
	//FunctGroupArray[SHP_id].resNTracers[5] = Shark_P6_ResN_i;
	//FunctGroupArray[SHP_id].resNTracers[6] = Shark_P7_ResN_i;
	//FunctGroupArray[SHP_id].resNTracers[7] = Shark_P8_ResN_i;
	//FunctGroupArray[SHP_id].resNTracers[8] = Shark_P9_ResN_i;
	//FunctGroupArray[SHP_id].resNTracers[9] = Shark_P10_ResN_i;
	//FunctGroupArray[SHP_id].NumsTracers[0] = Shark_P1_Nums_i;
	//FunctGroupArray[SHP_id].NumsTracers[1] = Shark_P2_Nums_i;
	//FunctGroupArray[SHP_id].NumsTracers[2] = Shark_P3_Nums_i;
	//FunctGroupArray[SHP_id].NumsTracers[3] = Shark_P4_Nums_i;
	//FunctGroupArray[SHP_id].NumsTracers[4] = Shark_P5_Nums_i;
	//FunctGroupArray[SHP_id].NumsTracers[5] = Shark_P6_Nums_i;
	//FunctGroupArray[SHP_id].NumsTracers[6] = Shark_P7_Nums_i;
	//FunctGroupArray[SHP_id].NumsTracers[7] = Shark_P8_Nums_i;
	//FunctGroupArray[SHP_id].NumsTracers[8] = Shark_P9_Nums_i;
	//FunctGroupArray[SHP_id].NumsTracers[9] = Shark_P10_Nums_i;
	//FunctGroupArray[SHR_id].structNTracers[0] = Shark_R1_StructN_i;
	//FunctGroupArray[SHR_id].structNTracers[1] = Shark_R2_StructN_i;
	//FunctGroupArray[SHR_id].structNTracers[2] = Shark_R3_StructN_i;
	//FunctGroupArray[SHR_id].structNTracers[3] = Shark_R4_StructN_i;
	//FunctGroupArray[SHR_id].structNTracers[4] = Shark_R5_StructN_i;
	//FunctGroupArray[SHR_id].structNTracers[5] = Shark_R6_StructN_i;
	//FunctGroupArray[SHR_id].structNTracers[6] = Shark_R7_StructN_i;
	//FunctGroupArray[SHR_id].structNTracers[7] = Shark_R8_StructN_i;
	//FunctGroupArray[SHR_id].structNTracers[8] = Shark_R9_StructN_i;
	//FunctGroupArray[SHR_id].structNTracers[9] = Shark_R10_StructN_i;
	//FunctGroupArray[SHR_id].resNTracers[0] = Shark_R1_ResN_i;
	//FunctGroupArray[SHR_id].resNTracers[1] = Shark_R2_ResN_i;
	//FunctGroupArray[SHR_id].resNTracers[2] = Shark_R3_ResN_i;
	//FunctGroupArray[SHR_id].resNTracers[3] = Shark_R4_ResN_i;
	//FunctGroupArray[SHR_id].resNTracers[4] = Shark_R5_ResN_i;
	//FunctGroupArray[SHR_id].resNTracers[5] = Shark_R6_ResN_i;
	//FunctGroupArray[SHR_id].resNTracers[6] = Shark_R7_ResN_i;
	//FunctGroupArray[SHR_id].resNTracers[7] = Shark_R8_ResN_i;
	//FunctGroupArray[SHR_id].resNTracers[8] = Shark_R9_ResN_i;
	//FunctGroupArray[SHR_id].resNTracers[9] = Shark_R10_ResN_i;
	//FunctGroupArray[SHR_id].NumsTracers[0] = Shark_R1_Nums_i;
	//FunctGroupArray[SHR_id].NumsTracers[1] = Shark_R2_Nums_i;
	//FunctGroupArray[SHR_id].NumsTracers[2] = Shark_R3_Nums_i;
	//FunctGroupArray[SHR_id].NumsTracers[3] = Shark_R4_Nums_i;
	//FunctGroupArray[SHR_id].NumsTracers[4] = Shark_R5_Nums_i;
	//FunctGroupArray[SHR_id].NumsTracers[5] = Shark_R6_Nums_i;
	//FunctGroupArray[SHR_id].NumsTracers[6] = Shark_R7_Nums_i;
	//FunctGroupArray[SHR_id].NumsTracers[7] = Shark_R8_Nums_i;
	//FunctGroupArray[SHR_id].NumsTracers[8] = Shark_R9_Nums_i;
	//FunctGroupArray[SHR_id].NumsTracers[9] = Shark_R10_Nums_i;
	//FunctGroupArray[SSK_id].structNTracers[0] = SkateRay1_StructN_i;
	//FunctGroupArray[SSK_id].structNTracers[1] = SkateRay2_StructN_i;
	//FunctGroupArray[SSK_id].structNTracers[2] = SkateRay3_StructN_i;
	//FunctGroupArray[SSK_id].structNTracers[3] = SkateRay4_StructN_i;
	//FunctGroupArray[SSK_id].structNTracers[4] = SkateRay5_StructN_i;
	//FunctGroupArray[SSK_id].structNTracers[5] = SkateRay6_StructN_i;
	//FunctGroupArray[SSK_id].structNTracers[6] = SkateRay7_StructN_i;
	//FunctGroupArray[SSK_id].structNTracers[7] = SkateRay8_StructN_i;
	//FunctGroupArray[SSK_id].structNTracers[8] = SkateRay9_StructN_i;
	//FunctGroupArray[SSK_id].structNTracers[9] = SkateRay10_StructN_i;
	//FunctGroupArray[SSK_id].resNTracers[0] = SkateRay1_ResN_i;
	//FunctGroupArray[SSK_id].resNTracers[1] = SkateRay2_ResN_i;
	//FunctGroupArray[SSK_id].resNTracers[2] = SkateRay3_ResN_i;
	//FunctGroupArray[SSK_id].resNTracers[3] = SkateRay4_ResN_i;
	//FunctGroupArray[SSK_id].resNTracers[4] = SkateRay5_ResN_i;
	//FunctGroupArray[SSK_id].resNTracers[5] = SkateRay6_ResN_i;
	//FunctGroupArray[SSK_id].resNTracers[6] = SkateRay7_ResN_i;
	//FunctGroupArray[SSK_id].resNTracers[7] = SkateRay8_ResN_i;
	//FunctGroupArray[SSK_id].resNTracers[8] = SkateRay9_ResN_i;
	//FunctGroupArray[SSK_id].resNTracers[9] = SkateRay10_ResN_i;
	//FunctGroupArray[SSK_id].NumsTracers[0] = SkateRay1_Nums_i;
	//FunctGroupArray[SSK_id].NumsTracers[1] = SkateRay2_Nums_i;
	//FunctGroupArray[SSK_id].NumsTracers[2] = SkateRay3_Nums_i;
	//FunctGroupArray[SSK_id].NumsTracers[3] = SkateRay4_Nums_i;
	//FunctGroupArray[SSK_id].NumsTracers[4] = SkateRay5_Nums_i;
	//FunctGroupArray[SSK_id].NumsTracers[5] = SkateRay6_Nums_i;
	//FunctGroupArray[SSK_id].NumsTracers[6] = SkateRay7_Nums_i;
	//FunctGroupArray[SSK_id].NumsTracers[7] = SkateRay8_Nums_i;
	//FunctGroupArray[SSK_id].NumsTracers[8] = SkateRay9_Nums_i;
	//FunctGroupArray[SSK_id].NumsTracers[9] = SkateRay10_Nums_i;
	//FunctGroupArray[SB_id].structNTracers[0] = Seabird1_StructN_i;
	//FunctGroupArray[SB_id].structNTracers[1] = Seabird2_StructN_i;
	//FunctGroupArray[SB_id].structNTracers[2] = Seabird3_StructN_i;
	//FunctGroupArray[SB_id].structNTracers[3] = Seabird4_StructN_i;
	//FunctGroupArray[SB_id].structNTracers[4] = Seabird5_StructN_i;
	//FunctGroupArray[SB_id].structNTracers[5] = Seabird6_StructN_i;
	//FunctGroupArray[SB_id].structNTracers[6] = Seabird7_StructN_i;
	//FunctGroupArray[SB_id].structNTracers[7] = Seabird8_StructN_i;
	//FunctGroupArray[SB_id].structNTracers[8] = Seabird9_StructN_i;
	//FunctGroupArray[SB_id].structNTracers[9] = Seabird10_StructN_i;
	//FunctGroupArray[SB_id].resNTracers[0] = Seabird1_ResN_i;
	//FunctGroupArray[SB_id].resNTracers[1] = Seabird2_ResN_i;
	//FunctGroupArray[SB_id].resNTracers[2] = Seabird3_ResN_i;
	//FunctGroupArray[SB_id].resNTracers[3] = Seabird4_ResN_i;
	//FunctGroupArray[SB_id].resNTracers[4] = Seabird5_ResN_i;
	//FunctGroupArray[SB_id].resNTracers[5] = Seabird6_ResN_i;
	//FunctGroupArray[SB_id].resNTracers[6] = Seabird7_ResN_i;
	//FunctGroupArray[SB_id].resNTracers[7] = Seabird8_ResN_i;
	//FunctGroupArray[SB_id].resNTracers[8] = Seabird9_ResN_i;
	//FunctGroupArray[SB_id].resNTracers[9] = Seabird10_ResN_i;
	//FunctGroupArray[SB_id].NumsTracers[0] = Seabird1_Nums_i;
	//FunctGroupArray[SB_id].NumsTracers[1] = Seabird2_Nums_i;
	//FunctGroupArray[SB_id].NumsTracers[2] = Seabird3_Nums_i;
	//FunctGroupArray[SB_id].NumsTracers[3] = Seabird4_Nums_i;
	//FunctGroupArray[SB_id].NumsTracers[4] = Seabird5_Nums_i;
	//FunctGroupArray[SB_id].NumsTracers[5] = Seabird6_Nums_i;
	//FunctGroupArray[SB_id].NumsTracers[6] = Seabird7_Nums_i;
	//FunctGroupArray[SB_id].NumsTracers[7] = Seabird8_Nums_i;
	//FunctGroupArray[SB_id].NumsTracers[8] = Seabird9_Nums_i;
	//FunctGroupArray[SB_id].NumsTracers[9] = Seabird10_Nums_i;
	//FunctGroupArray[SP_id].structNTracers[0] = Penguin1_StructN_i;
	//FunctGroupArray[SP_id].structNTracers[1] = Penguin2_StructN_i;
	//FunctGroupArray[SP_id].structNTracers[2] = Penguin3_StructN_i;
	//FunctGroupArray[SP_id].structNTracers[3] = Penguin4_StructN_i;
	//FunctGroupArray[SP_id].structNTracers[4] = Penguin5_StructN_i;
	//FunctGroupArray[SP_id].structNTracers[5] = Penguin6_StructN_i;
	//FunctGroupArray[SP_id].structNTracers[6] = Penguin7_StructN_i;
	//FunctGroupArray[SP_id].structNTracers[7] = Penguin8_StructN_i;
	//FunctGroupArray[SP_id].structNTracers[8] = Penguin9_StructN_i;
	//FunctGroupArray[SP_id].structNTracers[9] = Penguin10_StructN_i;
	//FunctGroupArray[SP_id].resNTracers[0] = Penguin1_ResN_i;
	//FunctGroupArray[SP_id].resNTracers[1] = Penguin2_ResN_i;
	//FunctGroupArray[SP_id].resNTracers[2] = Penguin3_ResN_i;
	//FunctGroupArray[SP_id].resNTracers[3] = Penguin4_ResN_i;
	//FunctGroupArray[SP_id].resNTracers[4] = Penguin5_ResN_i;
	//FunctGroupArray[SP_id].resNTracers[5] = Penguin6_ResN_i;
	//FunctGroupArray[SP_id].resNTracers[6] = Penguin7_ResN_i;
	//FunctGroupArray[SP_id].resNTracers[7] = Penguin8_ResN_i;
	//FunctGroupArray[SP_id].resNTracers[8] = Penguin9_ResN_i;
	//FunctGroupArray[SP_id].resNTracers[9] = Penguin10_ResN_i;
	//FunctGroupArray[SP_id].NumsTracers[0] = Penguin1_Nums_i;
	//FunctGroupArray[SP_id].NumsTracers[1] = Penguin2_Nums_i;
	//FunctGroupArray[SP_id].NumsTracers[2] = Penguin3_Nums_i;
	//FunctGroupArray[SP_id].NumsTracers[3] = Penguin4_Nums_i;
	//FunctGroupArray[SP_id].NumsTracers[4] = Penguin5_Nums_i;
	//FunctGroupArray[SP_id].NumsTracers[5] = Penguin6_Nums_i;
	//FunctGroupArray[SP_id].NumsTracers[6] = Penguin7_Nums_i;
	//FunctGroupArray[SP_id].NumsTracers[7] = Penguin8_Nums_i;
	//FunctGroupArray[SP_id].NumsTracers[8] = Penguin9_Nums_i;
	//FunctGroupArray[SP_id].NumsTracers[9] = Penguin10_Nums_i;
	//FunctGroupArray[REP_id].structNTracers[0] = Reptile1_StructN_i;
	//FunctGroupArray[REP_id].structNTracers[1] = Reptile2_StructN_i;
	//FunctGroupArray[REP_id].structNTracers[2] = Reptile3_StructN_i;
	//FunctGroupArray[REP_id].structNTracers[3] = Reptile4_StructN_i;
	//FunctGroupArray[REP_id].structNTracers[4] = Reptile5_StructN_i;
	//FunctGroupArray[REP_id].structNTracers[5] = Reptile6_StructN_i;
	//FunctGroupArray[REP_id].structNTracers[6] = Reptile7_StructN_i;
	//FunctGroupArray[REP_id].structNTracers[7] = Reptile8_StructN_i;
	//FunctGroupArray[REP_id].structNTracers[8] = Reptile9_StructN_i;
	//FunctGroupArray[REP_id].structNTracers[9] = Reptile10_StructN_i;
	//FunctGroupArray[REP_id].resNTracers[0] = Reptile1_ResN_i;
	//FunctGroupArray[REP_id].resNTracers[1] = Reptile2_ResN_i;
	//FunctGroupArray[REP_id].resNTracers[2] = Reptile3_ResN_i;
	//FunctGroupArray[REP_id].resNTracers[3] = Reptile4_ResN_i;
	//FunctGroupArray[REP_id].resNTracers[4] = Reptile5_ResN_i;
	//FunctGroupArray[REP_id].resNTracers[5] = Reptile6_ResN_i;
	//FunctGroupArray[REP_id].resNTracers[6] = Reptile7_ResN_i;
	//FunctGroupArray[REP_id].resNTracers[7] = Reptile8_ResN_i;
	//FunctGroupArray[REP_id].resNTracers[8] = Reptile9_ResN_i;
	//FunctGroupArray[REP_id].resNTracers[9] = Reptile10_ResN_i;
	//FunctGroupArray[REP_id].NumsTracers[0] = Reptile1_Nums_i;
	//FunctGroupArray[REP_id].NumsTracers[1] = Reptile2_Nums_i;
	//FunctGroupArray[REP_id].NumsTracers[2] = Reptile3_Nums_i;
	//FunctGroupArray[REP_id].NumsTracers[3] = Reptile4_Nums_i;
	//FunctGroupArray[REP_id].NumsTracers[4] = Reptile5_Nums_i;
	//FunctGroupArray[REP_id].NumsTracers[5] = Reptile6_Nums_i;
	//FunctGroupArray[REP_id].NumsTracers[6] = Reptile7_Nums_i;
	//FunctGroupArray[REP_id].NumsTracers[7] = Reptile8_Nums_i;
	//FunctGroupArray[REP_id].NumsTracers[8] = Reptile9_Nums_i;
	//FunctGroupArray[REP_id].NumsTracers[9] = Reptile10_Nums_i;
	//FunctGroupArray[PIN_id].structNTracers[0] = Pinniped1_StructN_i;
	//FunctGroupArray[PIN_id].structNTracers[1] = Pinniped2_StructN_i;
	//FunctGroupArray[PIN_id].structNTracers[2] = Pinniped3_StructN_i;
	//FunctGroupArray[PIN_id].structNTracers[3] = Pinniped4_StructN_i;
	//FunctGroupArray[PIN_id].structNTracers[4] = Pinniped5_StructN_i;
	//FunctGroupArray[PIN_id].structNTracers[5] = Pinniped6_StructN_i;
	//FunctGroupArray[PIN_id].structNTracers[6] = Pinniped7_StructN_i;
	//FunctGroupArray[PIN_id].structNTracers[7] = Pinniped8_StructN_i;
	//FunctGroupArray[PIN_id].structNTracers[8] = Pinniped9_StructN_i;
	//FunctGroupArray[PIN_id].structNTracers[9] = Pinniped10_StructN_i;
	//FunctGroupArray[PIN_id].resNTracers[0] = Pinniped1_ResN_i;
	//FunctGroupArray[PIN_id].resNTracers[1] = Pinniped2_ResN_i;
	//FunctGroupArray[PIN_id].resNTracers[2] = Pinniped3_ResN_i;
	//FunctGroupArray[PIN_id].resNTracers[3] = Pinniped4_ResN_i;
	//FunctGroupArray[PIN_id].resNTracers[4] = Pinniped5_ResN_i;
	//FunctGroupArray[PIN_id].resNTracers[5] = Pinniped6_ResN_i;
	//FunctGroupArray[PIN_id].resNTracers[6] = Pinniped7_ResN_i;
	//FunctGroupArray[PIN_id].resNTracers[7] = Pinniped8_ResN_i;
	//FunctGroupArray[PIN_id].resNTracers[8] = Pinniped9_ResN_i;
	//FunctGroupArray[PIN_id].resNTracers[9] = Pinniped10_ResN_i;
	//FunctGroupArray[PIN_id].NumsTracers[0] = Pinniped1_Nums_i;
	//FunctGroupArray[PIN_id].NumsTracers[1] = Pinniped2_Nums_i;
	//FunctGroupArray[PIN_id].NumsTracers[2] = Pinniped3_Nums_i;
	//FunctGroupArray[PIN_id].NumsTracers[3] = Pinniped4_Nums_i;
	//FunctGroupArray[PIN_id].NumsTracers[4] = Pinniped5_Nums_i;
	//FunctGroupArray[PIN_id].NumsTracers[5] = Pinniped6_Nums_i;
	//FunctGroupArray[PIN_id].NumsTracers[6] = Pinniped7_Nums_i;
	//FunctGroupArray[PIN_id].NumsTracers[7] = Pinniped8_Nums_i;
	//FunctGroupArray[PIN_id].NumsTracers[8] = Pinniped9_Nums_i;
	//FunctGroupArray[PIN_id].NumsTracers[9] = Pinniped10_Nums_i;
	//FunctGroupArray[WDG_id].structNTracers[0] = Dugong1_StructN_i;
	//FunctGroupArray[WDG_id].structNTracers[1] = Dugong2_StructN_i;
	//FunctGroupArray[WDG_id].structNTracers[2] = Dugong3_StructN_i;
	//FunctGroupArray[WDG_id].structNTracers[3] = Dugong4_StructN_i;
	//FunctGroupArray[WDG_id].structNTracers[4] = Dugong5_StructN_i;
	//FunctGroupArray[WDG_id].structNTracers[5] = Dugong6_StructN_i;
	//FunctGroupArray[WDG_id].structNTracers[6] = Dugong7_StructN_i;
	//FunctGroupArray[WDG_id].structNTracers[7] = Dugong8_StructN_i;
	//FunctGroupArray[WDG_id].structNTracers[8] = Dugong9_StructN_i;
	//FunctGroupArray[WDG_id].structNTracers[9] = Dugong10_StructN_i;
	//FunctGroupArray[WDG_id].resNTracers[0] = Dugong1_ResN_i;
	//FunctGroupArray[WDG_id].resNTracers[1] = Dugong2_ResN_i;
	//FunctGroupArray[WDG_id].resNTracers[2] = Dugong3_ResN_i;
	//FunctGroupArray[WDG_id].resNTracers[3] = Dugong4_ResN_i;
	//FunctGroupArray[WDG_id].resNTracers[4] = Dugong5_ResN_i;
	//FunctGroupArray[WDG_id].resNTracers[5] = Dugong6_ResN_i;
	//FunctGroupArray[WDG_id].resNTracers[6] = Dugong7_ResN_i;
	//FunctGroupArray[WDG_id].resNTracers[7] = Dugong8_ResN_i;
	//FunctGroupArray[WDG_id].resNTracers[8] = Dugong9_ResN_i;
	//FunctGroupArray[WDG_id].resNTracers[9] = Dugong10_ResN_i;
	//FunctGroupArray[WDG_id].NumsTracers[0] = Dugong1_Nums_i;
	//FunctGroupArray[WDG_id].NumsTracers[1] = Dugong2_Nums_i;
	//FunctGroupArray[WDG_id].NumsTracers[2] = Dugong3_Nums_i;
	//FunctGroupArray[WDG_id].NumsTracers[3] = Dugong4_Nums_i;
	//FunctGroupArray[WDG_id].NumsTracers[4] = Dugong5_Nums_i;
	//FunctGroupArray[WDG_id].NumsTracers[5] = Dugong6_Nums_i;
	//FunctGroupArray[WDG_id].NumsTracers[6] = Dugong7_Nums_i;
	//FunctGroupArray[WDG_id].NumsTracers[7] = Dugong8_Nums_i;
	//FunctGroupArray[WDG_id].NumsTracers[8] = Dugong9_Nums_i;
	//FunctGroupArray[WDG_id].NumsTracers[9] = Dugong10_Nums_i;
	//FunctGroupArray[WHB_id].structNTracers[0] = Whale_Baleen1_StructN_i;
	//FunctGroupArray[WHB_id].structNTracers[1] = Whale_Baleen2_StructN_i;
	//FunctGroupArray[WHB_id].structNTracers[2] = Whale_Baleen3_StructN_i;
	//FunctGroupArray[WHB_id].structNTracers[3] = Whale_Baleen4_StructN_i;
	//FunctGroupArray[WHB_id].structNTracers[4] = Whale_Baleen5_StructN_i;
	//FunctGroupArray[WHB_id].structNTracers[5] = Whale_Baleen6_StructN_i;
	//FunctGroupArray[WHB_id].structNTracers[6] = Whale_Baleen7_StructN_i;
	//FunctGroupArray[WHB_id].structNTracers[7] = Whale_Baleen8_StructN_i;
	//FunctGroupArray[WHB_id].structNTracers[8] = Whale_Baleen9_StructN_i;
	//FunctGroupArray[WHB_id].structNTracers[9] = Whale_Baleen10_StructN_i;
	//FunctGroupArray[WHB_id].resNTracers[0] = Whale_Baleen1_ResN_i;
	//FunctGroupArray[WHB_id].resNTracers[1] = Whale_Baleen2_ResN_i;
	//FunctGroupArray[WHB_id].resNTracers[2] = Whale_Baleen3_ResN_i;
	//FunctGroupArray[WHB_id].resNTracers[3] = Whale_Baleen4_ResN_i;
	//FunctGroupArray[WHB_id].resNTracers[4] = Whale_Baleen5_ResN_i;
	//FunctGroupArray[WHB_id].resNTracers[5] = Whale_Baleen6_ResN_i;
	//FunctGroupArray[WHB_id].resNTracers[6] = Whale_Baleen7_ResN_i;
	//FunctGroupArray[WHB_id].resNTracers[7] = Whale_Baleen8_ResN_i;
	//FunctGroupArray[WHB_id].resNTracers[8] = Whale_Baleen9_ResN_i;
	//FunctGroupArray[WHB_id].resNTracers[9] = Whale_Baleen10_ResN_i;
	//FunctGroupArray[WHB_id].NumsTracers[0] = Whale_Baleen1_Nums_i;
	//FunctGroupArray[WHB_id].NumsTracers[1] = Whale_Baleen2_Nums_i;
	//FunctGroupArray[WHB_id].NumsTracers[2] = Whale_Baleen3_Nums_i;
	//FunctGroupArray[WHB_id].NumsTracers[3] = Whale_Baleen4_Nums_i;
	//FunctGroupArray[WHB_id].NumsTracers[4] = Whale_Baleen5_Nums_i;
	//FunctGroupArray[WHB_id].NumsTracers[5] = Whale_Baleen6_Nums_i;
	//FunctGroupArray[WHB_id].NumsTracers[6] = Whale_Baleen7_Nums_i;
	//FunctGroupArray[WHB_id].NumsTracers[7] = Whale_Baleen8_Nums_i;
	//FunctGroupArray[WHB_id].NumsTracers[8] = Whale_Baleen9_Nums_i;
	//FunctGroupArray[WHB_id].NumsTracers[9] = Whale_Baleen10_Nums_i;
	//FunctGroupArray[WHT_id].structNTracers[0] = Whale_Tooth1_StructN_i;
	//FunctGroupArray[WHT_id].structNTracers[1] = Whale_Tooth2_StructN_i;
	//FunctGroupArray[WHT_id].structNTracers[2] = Whale_Tooth3_StructN_i;
	//FunctGroupArray[WHT_id].structNTracers[3] = Whale_Tooth4_StructN_i;
	//FunctGroupArray[WHT_id].structNTracers[4] = Whale_Tooth5_StructN_i;
	//FunctGroupArray[WHT_id].structNTracers[5] = Whale_Tooth6_StructN_i;
	//FunctGroupArray[WHT_id].structNTracers[6] = Whale_Tooth7_StructN_i;
	//FunctGroupArray[WHT_id].structNTracers[7] = Whale_Tooth8_StructN_i;
	//FunctGroupArray[WHT_id].structNTracers[8] = Whale_Tooth9_StructN_i;
	//FunctGroupArray[WHT_id].structNTracers[9] = Whale_Tooth10_StructN_i;
	//FunctGroupArray[WHT_id].resNTracers[0] = Whale_Tooth1_ResN_i;
	//FunctGroupArray[WHT_id].resNTracers[1] = Whale_Tooth2_ResN_i;
	//FunctGroupArray[WHT_id].resNTracers[2] = Whale_Tooth3_ResN_i;
	//FunctGroupArray[WHT_id].resNTracers[3] = Whale_Tooth4_ResN_i;
	//FunctGroupArray[WHT_id].resNTracers[4] = Whale_Tooth5_ResN_i;
	//FunctGroupArray[WHT_id].resNTracers[5] = Whale_Tooth6_ResN_i;
	//FunctGroupArray[WHT_id].resNTracers[6] = Whale_Tooth7_ResN_i;
	//FunctGroupArray[WHT_id].resNTracers[7] = Whale_Tooth8_ResN_i;
	//FunctGroupArray[WHT_id].resNTracers[8] = Whale_Tooth9_ResN_i;
	//FunctGroupArray[WHT_id].resNTracers[9] = Whale_Tooth10_ResN_i;
	//FunctGroupArray[WHT_id].NumsTracers[0] = Whale_Tooth1_Nums_i;
	//FunctGroupArray[WHT_id].NumsTracers[1] = Whale_Tooth2_Nums_i;
	//FunctGroupArray[WHT_id].NumsTracers[2] = Whale_Tooth3_Nums_i;
	//FunctGroupArray[WHT_id].NumsTracers[3] = Whale_Tooth4_Nums_i;
	//FunctGroupArray[WHT_id].NumsTracers[4] = Whale_Tooth5_Nums_i;
	//FunctGroupArray[WHT_id].NumsTracers[5] = Whale_Tooth6_Nums_i;
	//FunctGroupArray[WHT_id].NumsTracers[6] = Whale_Tooth7_Nums_i;
	//FunctGroupArray[WHT_id].NumsTracers[7] = Whale_Tooth8_Nums_i;
	//FunctGroupArray[WHT_id].NumsTracers[8] = Whale_Tooth9_Nums_i;
	//FunctGroupArray[WHT_id].NumsTracers[9] = Whale_Tooth10_Nums_i;
	//FunctGroupArray[WHS_id].structNTracers[0] = Whale_Small1_StructN_i;
	//FunctGroupArray[WHS_id].structNTracers[1] = Whale_Small2_StructN_i;
	//FunctGroupArray[WHS_id].structNTracers[2] = Whale_Small3_StructN_i;
	//FunctGroupArray[WHS_id].structNTracers[3] = Whale_Small4_StructN_i;
	//FunctGroupArray[WHS_id].structNTracers[4] = Whale_Small5_StructN_i;
	//FunctGroupArray[WHS_id].structNTracers[5] = Whale_Small6_StructN_i;
	//FunctGroupArray[WHS_id].structNTracers[6] = Whale_Small7_StructN_i;
	//FunctGroupArray[WHS_id].structNTracers[7] = Whale_Small8_StructN_i;
	//FunctGroupArray[WHS_id].structNTracers[8] = Whale_Small9_StructN_i;
	//FunctGroupArray[WHS_id].structNTracers[9] = Whale_Small10_StructN_i;
	//FunctGroupArray[WHS_id].resNTracers[0] = Whale_Small1_ResN_i;
	//FunctGroupArray[WHS_id].resNTracers[1] = Whale_Small2_ResN_i;
	//FunctGroupArray[WHS_id].resNTracers[2] = Whale_Small3_ResN_i;
	//FunctGroupArray[WHS_id].resNTracers[3] = Whale_Small4_ResN_i;
	//FunctGroupArray[WHS_id].resNTracers[4] = Whale_Small5_ResN_i;
	//FunctGroupArray[WHS_id].resNTracers[5] = Whale_Small6_ResN_i;
	//FunctGroupArray[WHS_id].resNTracers[6] = Whale_Small7_ResN_i;
	//FunctGroupArray[WHS_id].resNTracers[7] = Whale_Small8_ResN_i;
	//FunctGroupArray[WHS_id].resNTracers[8] = Whale_Small9_ResN_i;
	//FunctGroupArray[WHS_id].resNTracers[9] = Whale_Small10_ResN_i;
	//FunctGroupArray[WHS_id].NumsTracers[0] = Whale_Small1_Nums_i;
	//FunctGroupArray[WHS_id].NumsTracers[1] = Whale_Small2_Nums_i;
	//FunctGroupArray[WHS_id].NumsTracers[2] = Whale_Small3_Nums_i;
	//FunctGroupArray[WHS_id].NumsTracers[3] = Whale_Small4_Nums_i;
	//FunctGroupArray[WHS_id].NumsTracers[4] = Whale_Small5_Nums_i;
	//FunctGroupArray[WHS_id].NumsTracers[5] = Whale_Small6_Nums_i;
	//FunctGroupArray[WHS_id].NumsTracers[6] = Whale_Small7_Nums_i;
	//FunctGroupArray[WHS_id].NumsTracers[7] = Whale_Small8_Nums_i;
	//FunctGroupArray[WHS_id].NumsTracers[8] = Whale_Small9_Nums_i;
	//FunctGroupArray[WHS_id].NumsTracers[9] = Whale_Small10_Nums_i;
	FunctGroupArray[FPL_id].GrowthTracers[0] = Planktiv_L_Fish1_Growth_i;
	FunctGroupArray[FPL_id].GrowthTracers[1] = Planktiv_L_Fish2_Growth_i;
	FunctGroupArray[FPL_id].GrowthTracers[2] = Planktiv_L_Fish3_Growth_i;
	FunctGroupArray[FPL_id].GrowthTracers[3] = Planktiv_L_Fish4_Growth_i;
	FunctGroupArray[FPL_id].GrowthTracers[4] = Planktiv_L_Fish5_Growth_i;
	FunctGroupArray[FPL_id].GrowthTracers[5] = Planktiv_L_Fish6_Growth_i;
	FunctGroupArray[FPL_id].GrowthTracers[6] = Planktiv_L_Fish7_Growth_i;
	FunctGroupArray[FPL_id].GrowthTracers[7] = Planktiv_L_Fish8_Growth_i;
	FunctGroupArray[FPL_id].GrowthTracers[8] = Planktiv_L_Fish9_Growth_i;
	FunctGroupArray[FPL_id].GrowthTracers[9] = Planktiv_L_Fish10_Growth_i;
	FunctGroupArray[FPL_id].EatTracers[0] = Planktiv_L_Fish1_Eat_i;
	FunctGroupArray[FPL_id].EatTracers[1] = Planktiv_L_Fish2_Eat_i;
	FunctGroupArray[FPL_id].EatTracers[2] = Planktiv_L_Fish3_Eat_i;
	FunctGroupArray[FPL_id].EatTracers[3] = Planktiv_L_Fish4_Eat_i;
	FunctGroupArray[FPL_id].EatTracers[4] = Planktiv_L_Fish5_Eat_i;
	FunctGroupArray[FPL_id].EatTracers[5] = Planktiv_L_Fish6_Eat_i;
	FunctGroupArray[FPL_id].EatTracers[6] = Planktiv_L_Fish7_Eat_i;
	FunctGroupArray[FPL_id].EatTracers[7] = Planktiv_L_Fish8_Eat_i;
	FunctGroupArray[FPL_id].EatTracers[8] = Planktiv_L_Fish9_Eat_i;
	FunctGroupArray[FPL_id].EatTracers[9] = Planktiv_L_Fish10_Eat_i;
	FunctGroupArray[FPO_id].GrowthTracers[0] = Planktiv_O_Fish1_Growth_i;
	FunctGroupArray[FPO_id].GrowthTracers[1] = Planktiv_O_Fish2_Growth_i;
	FunctGroupArray[FPO_id].GrowthTracers[2] = Planktiv_O_Fish3_Growth_i;
	FunctGroupArray[FPO_id].GrowthTracers[3] = Planktiv_O_Fish4_Growth_i;
	FunctGroupArray[FPO_id].GrowthTracers[4] = Planktiv_O_Fish5_Growth_i;
	FunctGroupArray[FPO_id].GrowthTracers[5] = Planktiv_O_Fish6_Growth_i;
	FunctGroupArray[FPO_id].GrowthTracers[6] = Planktiv_O_Fish7_Growth_i;
	FunctGroupArray[FPO_id].GrowthTracers[7] = Planktiv_O_Fish8_Growth_i;
	FunctGroupArray[FPO_id].GrowthTracers[8] = Planktiv_O_Fish9_Growth_i;
	FunctGroupArray[FPO_id].GrowthTracers[9] = Planktiv_O_Fish10_Growth_i;
	FunctGroupArray[FPO_id].EatTracers[0] = Planktiv_O_Fish1_Eat_i;
	FunctGroupArray[FPO_id].EatTracers[1] = Planktiv_O_Fish2_Eat_i;
	FunctGroupArray[FPO_id].EatTracers[2] = Planktiv_O_Fish3_Eat_i;
	FunctGroupArray[FPO_id].EatTracers[3] = Planktiv_O_Fish4_Eat_i;
	FunctGroupArray[FPO_id].EatTracers[4] = Planktiv_O_Fish5_Eat_i;
	FunctGroupArray[FPO_id].EatTracers[5] = Planktiv_O_Fish6_Eat_i;
	FunctGroupArray[FPO_id].EatTracers[6] = Planktiv_O_Fish7_Eat_i;
	FunctGroupArray[FPO_id].EatTracers[7] = Planktiv_O_Fish8_Eat_i;
	FunctGroupArray[FPO_id].EatTracers[8] = Planktiv_O_Fish9_Eat_i;
	FunctGroupArray[FPO_id].EatTracers[9] = Planktiv_O_Fish10_Eat_i;
	FunctGroupArray[FPS_id].GrowthTracers[0] = Planktiv_S_Fish1_Growth_i;
	FunctGroupArray[FPS_id].GrowthTracers[1] = Planktiv_S_Fish2_Growth_i;
	FunctGroupArray[FPS_id].GrowthTracers[2] = Planktiv_S_Fish3_Growth_i;
	FunctGroupArray[FPS_id].GrowthTracers[3] = Planktiv_S_Fish4_Growth_i;
	FunctGroupArray[FPS_id].GrowthTracers[4] = Planktiv_S_Fish5_Growth_i;
	FunctGroupArray[FPS_id].GrowthTracers[5] = Planktiv_S_Fish6_Growth_i;
	FunctGroupArray[FPS_id].GrowthTracers[6] = Planktiv_S_Fish7_Growth_i;
	FunctGroupArray[FPS_id].GrowthTracers[7] = Planktiv_S_Fish8_Growth_i;
	FunctGroupArray[FPS_id].GrowthTracers[8] = Planktiv_S_Fish9_Growth_i;
	FunctGroupArray[FPS_id].GrowthTracers[9] = Planktiv_S_Fish10_Growth_i;
	FunctGroupArray[FPS_id].EatTracers[0] = Planktiv_S_Fish1_Eat_i;
	FunctGroupArray[FPS_id].EatTracers[1] = Planktiv_S_Fish2_Eat_i;
	FunctGroupArray[FPS_id].EatTracers[2] = Planktiv_S_Fish3_Eat_i;
	FunctGroupArray[FPS_id].EatTracers[3] = Planktiv_S_Fish4_Eat_i;
	FunctGroupArray[FPS_id].EatTracers[4] = Planktiv_S_Fish5_Eat_i;
	FunctGroupArray[FPS_id].EatTracers[5] = Planktiv_S_Fish6_Eat_i;
	FunctGroupArray[FPS_id].EatTracers[6] = Planktiv_S_Fish7_Eat_i;
	FunctGroupArray[FPS_id].EatTracers[7] = Planktiv_S_Fish8_Eat_i;
	FunctGroupArray[FPS_id].EatTracers[8] = Planktiv_S_Fish9_Eat_i;
	FunctGroupArray[FPS_id].EatTracers[9] = Planktiv_S_Fish10_Eat_i;
	FunctGroupArray[FVD_id].GrowthTracers[0] = Pisciv_D_Fish1_Growth_i;
	FunctGroupArray[FVD_id].GrowthTracers[1] = Pisciv_D_Fish2_Growth_i;
	FunctGroupArray[FVD_id].GrowthTracers[2] = Pisciv_D_Fish3_Growth_i;
	FunctGroupArray[FVD_id].GrowthTracers[3] = Pisciv_D_Fish4_Growth_i;
	FunctGroupArray[FVD_id].GrowthTracers[4] = Pisciv_D_Fish5_Growth_i;
	FunctGroupArray[FVD_id].GrowthTracers[5] = Pisciv_D_Fish6_Growth_i;
	FunctGroupArray[FVD_id].GrowthTracers[6] = Pisciv_D_Fish7_Growth_i;
	FunctGroupArray[FVD_id].GrowthTracers[7] = Pisciv_D_Fish8_Growth_i;
	FunctGroupArray[FVD_id].GrowthTracers[8] = Pisciv_D_Fish9_Growth_i;
	FunctGroupArray[FVD_id].GrowthTracers[9] = Pisciv_D_Fish10_Growth_i;
	FunctGroupArray[FVD_id].EatTracers[0] = Pisciv_D_Fish1_Eat_i;
	FunctGroupArray[FVD_id].EatTracers[1] = Pisciv_D_Fish2_Eat_i;
	FunctGroupArray[FVD_id].EatTracers[2] = Pisciv_D_Fish3_Eat_i;
	FunctGroupArray[FVD_id].EatTracers[3] = Pisciv_D_Fish4_Eat_i;
	FunctGroupArray[FVD_id].EatTracers[4] = Pisciv_D_Fish5_Eat_i;
	FunctGroupArray[FVD_id].EatTracers[5] = Pisciv_D_Fish6_Eat_i;
	FunctGroupArray[FVD_id].EatTracers[6] = Pisciv_D_Fish7_Eat_i;
	FunctGroupArray[FVD_id].EatTracers[7] = Pisciv_D_Fish8_Eat_i;
	FunctGroupArray[FVD_id].EatTracers[8] = Pisciv_D_Fish9_Eat_i;
	FunctGroupArray[FVD_id].EatTracers[9] = Pisciv_D_Fish10_Eat_i;
	FunctGroupArray[FVV_id].GrowthTracers[0] = Pisciv_V_Fish1_Growth_i;
	FunctGroupArray[FVV_id].GrowthTracers[1] = Pisciv_V_Fish2_Growth_i;
	FunctGroupArray[FVV_id].GrowthTracers[2] = Pisciv_V_Fish3_Growth_i;
	FunctGroupArray[FVV_id].GrowthTracers[3] = Pisciv_V_Fish4_Growth_i;
	FunctGroupArray[FVV_id].GrowthTracers[4] = Pisciv_V_Fish5_Growth_i;
	FunctGroupArray[FVV_id].GrowthTracers[5] = Pisciv_V_Fish6_Growth_i;
	FunctGroupArray[FVV_id].GrowthTracers[6] = Pisciv_V_Fish7_Growth_i;
	FunctGroupArray[FVV_id].GrowthTracers[7] = Pisciv_V_Fish8_Growth_i;
	FunctGroupArray[FVV_id].GrowthTracers[8] = Pisciv_V_Fish9_Growth_i;
	FunctGroupArray[FVV_id].GrowthTracers[9] = Pisciv_V_Fish10_Growth_i;
	FunctGroupArray[FVV_id].EatTracers[0] = Pisciv_V_Fish1_Eat_i;
	FunctGroupArray[FVV_id].EatTracers[1] = Pisciv_V_Fish2_Eat_i;
	FunctGroupArray[FVV_id].EatTracers[2] = Pisciv_V_Fish3_Eat_i;
	FunctGroupArray[FVV_id].EatTracers[3] = Pisciv_V_Fish4_Eat_i;
	FunctGroupArray[FVV_id].EatTracers[4] = Pisciv_V_Fish5_Eat_i;
	FunctGroupArray[FVV_id].EatTracers[5] = Pisciv_V_Fish6_Eat_i;
	FunctGroupArray[FVV_id].EatTracers[6] = Pisciv_V_Fish7_Eat_i;
	FunctGroupArray[FVV_id].EatTracers[7] = Pisciv_V_Fish8_Eat_i;
	FunctGroupArray[FVV_id].EatTracers[8] = Pisciv_V_Fish9_Eat_i;
	FunctGroupArray[FVV_id].EatTracers[9] = Pisciv_V_Fish10_Eat_i;
	FunctGroupArray[FVS_id].GrowthTracers[0] = Pisciv_S_Fish1_Growth_i;
	FunctGroupArray[FVS_id].GrowthTracers[1] = Pisciv_S_Fish2_Growth_i;
	FunctGroupArray[FVS_id].GrowthTracers[2] = Pisciv_S_Fish3_Growth_i;
	FunctGroupArray[FVS_id].GrowthTracers[3] = Pisciv_S_Fish4_Growth_i;
	FunctGroupArray[FVS_id].GrowthTracers[4] = Pisciv_S_Fish5_Growth_i;
	FunctGroupArray[FVS_id].GrowthTracers[5] = Pisciv_S_Fish6_Growth_i;
	FunctGroupArray[FVS_id].GrowthTracers[6] = Pisciv_S_Fish7_Growth_i;
	FunctGroupArray[FVS_id].GrowthTracers[7] = Pisciv_S_Fish8_Growth_i;
	FunctGroupArray[FVS_id].GrowthTracers[8] = Pisciv_S_Fish9_Growth_i;
	FunctGroupArray[FVS_id].GrowthTracers[9] = Pisciv_S_Fish10_Growth_i;
	FunctGroupArray[FVS_id].EatTracers[0] = Pisciv_S_Fish1_Eat_i;
	FunctGroupArray[FVS_id].EatTracers[1] = Pisciv_S_Fish2_Eat_i;
	FunctGroupArray[FVS_id].EatTracers[2] = Pisciv_S_Fish3_Eat_i;
	FunctGroupArray[FVS_id].EatTracers[3] = Pisciv_S_Fish4_Eat_i;
	FunctGroupArray[FVS_id].EatTracers[4] = Pisciv_S_Fish5_Eat_i;
	FunctGroupArray[FVS_id].EatTracers[5] = Pisciv_S_Fish6_Eat_i;
	FunctGroupArray[FVS_id].EatTracers[6] = Pisciv_S_Fish7_Eat_i;
	FunctGroupArray[FVS_id].EatTracers[7] = Pisciv_S_Fish8_Eat_i;
	FunctGroupArray[FVS_id].EatTracers[8] = Pisciv_S_Fish9_Eat_i;
	FunctGroupArray[FVS_id].EatTracers[9] = Pisciv_S_Fish10_Eat_i;
	FunctGroupArray[FVT_id].GrowthTracers[0] = Pisciv_T_Fish1_Growth_i;
	FunctGroupArray[FVT_id].GrowthTracers[1] = Pisciv_T_Fish2_Growth_i;
	FunctGroupArray[FVT_id].GrowthTracers[2] = Pisciv_T_Fish3_Growth_i;
	FunctGroupArray[FVT_id].GrowthTracers[3] = Pisciv_T_Fish4_Growth_i;
	FunctGroupArray[FVT_id].GrowthTracers[4] = Pisciv_T_Fish5_Growth_i;
	FunctGroupArray[FVT_id].GrowthTracers[5] = Pisciv_T_Fish6_Growth_i;
	FunctGroupArray[FVT_id].GrowthTracers[6] = Pisciv_T_Fish7_Growth_i;
	FunctGroupArray[FVT_id].GrowthTracers[7] = Pisciv_T_Fish8_Growth_i;
	FunctGroupArray[FVT_id].GrowthTracers[8] = Pisciv_T_Fish9_Growth_i;
	FunctGroupArray[FVT_id].GrowthTracers[9] = Pisciv_T_Fish10_Growth_i;
	FunctGroupArray[FVT_id].EatTracers[0] = Pisciv_T_Fish1_Eat_i;
	FunctGroupArray[FVT_id].EatTracers[1] = Pisciv_T_Fish2_Eat_i;
	FunctGroupArray[FVT_id].EatTracers[2] = Pisciv_T_Fish3_Eat_i;
	FunctGroupArray[FVT_id].EatTracers[3] = Pisciv_T_Fish4_Eat_i;
	FunctGroupArray[FVT_id].EatTracers[4] = Pisciv_T_Fish5_Eat_i;
	FunctGroupArray[FVT_id].EatTracers[5] = Pisciv_T_Fish6_Eat_i;
	FunctGroupArray[FVT_id].EatTracers[6] = Pisciv_T_Fish7_Eat_i;
	FunctGroupArray[FVT_id].EatTracers[7] = Pisciv_T_Fish8_Eat_i;
	FunctGroupArray[FVT_id].EatTracers[8] = Pisciv_T_Fish9_Eat_i;
	FunctGroupArray[FVT_id].EatTracers[9] = Pisciv_T_Fish10_Eat_i;
	FunctGroupArray[FVB_id].GrowthTracers[0] = Pisciv_B_Fish1_Growth_i;
	FunctGroupArray[FVB_id].GrowthTracers[1] = Pisciv_B_Fish2_Growth_i;
	FunctGroupArray[FVB_id].GrowthTracers[2] = Pisciv_B_Fish3_Growth_i;
	FunctGroupArray[FVB_id].GrowthTracers[3] = Pisciv_B_Fish4_Growth_i;
	FunctGroupArray[FVB_id].GrowthTracers[4] = Pisciv_B_Fish5_Growth_i;
	FunctGroupArray[FVB_id].GrowthTracers[5] = Pisciv_B_Fish6_Growth_i;
	FunctGroupArray[FVB_id].GrowthTracers[6] = Pisciv_B_Fish7_Growth_i;
	FunctGroupArray[FVB_id].GrowthTracers[7] = Pisciv_B_Fish8_Growth_i;
	FunctGroupArray[FVB_id].GrowthTracers[8] = Pisciv_B_Fish9_Growth_i;
	FunctGroupArray[FVB_id].GrowthTracers[9] = Pisciv_B_Fish10_Growth_i;
	FunctGroupArray[FVB_id].EatTracers[0] = Pisciv_B_Fish1_Eat_i;
	FunctGroupArray[FVB_id].EatTracers[1] = Pisciv_B_Fish2_Eat_i;
	FunctGroupArray[FVB_id].EatTracers[2] = Pisciv_B_Fish3_Eat_i;
	FunctGroupArray[FVB_id].EatTracers[3] = Pisciv_B_Fish4_Eat_i;
	FunctGroupArray[FVB_id].EatTracers[4] = Pisciv_B_Fish5_Eat_i;
	FunctGroupArray[FVB_id].EatTracers[5] = Pisciv_B_Fish6_Eat_i;
	FunctGroupArray[FVB_id].EatTracers[6] = Pisciv_B_Fish7_Eat_i;
	FunctGroupArray[FVB_id].EatTracers[7] = Pisciv_B_Fish8_Eat_i;
	FunctGroupArray[FVB_id].EatTracers[8] = Pisciv_B_Fish9_Eat_i;
	FunctGroupArray[FVB_id].EatTracers[9] = Pisciv_B_Fish10_Eat_i;
	FunctGroupArray[FVO_id].GrowthTracers[0] = Pisciv_O_Fish1_Growth_i;
	FunctGroupArray[FVO_id].GrowthTracers[1] = Pisciv_O_Fish2_Growth_i;
	FunctGroupArray[FVO_id].GrowthTracers[2] = Pisciv_O_Fish3_Growth_i;
	FunctGroupArray[FVO_id].GrowthTracers[3] = Pisciv_O_Fish4_Growth_i;
	FunctGroupArray[FVO_id].GrowthTracers[4] = Pisciv_O_Fish5_Growth_i;
	FunctGroupArray[FVO_id].GrowthTracers[5] = Pisciv_O_Fish6_Growth_i;
	FunctGroupArray[FVO_id].GrowthTracers[6] = Pisciv_O_Fish7_Growth_i;
	FunctGroupArray[FVO_id].GrowthTracers[7] = Pisciv_O_Fish8_Growth_i;
	FunctGroupArray[FVO_id].GrowthTracers[8] = Pisciv_O_Fish9_Growth_i;
	FunctGroupArray[FVO_id].GrowthTracers[9] = Pisciv_O_Fish10_Growth_i;
	FunctGroupArray[FVO_id].EatTracers[0] = Pisciv_O_Fish1_Eat_i;
	FunctGroupArray[FVO_id].EatTracers[1] = Pisciv_O_Fish2_Eat_i;
	FunctGroupArray[FVO_id].EatTracers[2] = Pisciv_O_Fish3_Eat_i;
	FunctGroupArray[FVO_id].EatTracers[3] = Pisciv_O_Fish4_Eat_i;
	FunctGroupArray[FVO_id].EatTracers[4] = Pisciv_O_Fish5_Eat_i;
	FunctGroupArray[FVO_id].EatTracers[5] = Pisciv_O_Fish6_Eat_i;
	FunctGroupArray[FVO_id].EatTracers[6] = Pisciv_O_Fish7_Eat_i;
	FunctGroupArray[FVO_id].EatTracers[7] = Pisciv_O_Fish8_Eat_i;
	FunctGroupArray[FVO_id].EatTracers[8] = Pisciv_O_Fish9_Eat_i;
	FunctGroupArray[FVO_id].EatTracers[9] = Pisciv_O_Fish10_Eat_i;
	FunctGroupArray[FBP_id].GrowthTracers[0] = Benthopel_Fish1_Growth_i;
	FunctGroupArray[FBP_id].GrowthTracers[1] = Benthopel_Fish2_Growth_i;
	FunctGroupArray[FBP_id].GrowthTracers[2] = Benthopel_Fish3_Growth_i;
	FunctGroupArray[FBP_id].GrowthTracers[3] = Benthopel_Fish4_Growth_i;
	FunctGroupArray[FBP_id].GrowthTracers[4] = Benthopel_Fish5_Growth_i;
	FunctGroupArray[FBP_id].GrowthTracers[5] = Benthopel_Fish6_Growth_i;
	FunctGroupArray[FBP_id].GrowthTracers[6] = Benthopel_Fish7_Growth_i;
	FunctGroupArray[FBP_id].GrowthTracers[7] = Benthopel_Fish8_Growth_i;
	FunctGroupArray[FBP_id].GrowthTracers[8] = Benthopel_Fish9_Growth_i;
	FunctGroupArray[FBP_id].GrowthTracers[9] = Benthopel_Fish10_Growth_i;
	FunctGroupArray[FBP_id].EatTracers[0] = Benthopel_Fish1_Eat_i;
	FunctGroupArray[FBP_id].EatTracers[1] = Benthopel_Fish2_Eat_i;
	FunctGroupArray[FBP_id].EatTracers[2] = Benthopel_Fish3_Eat_i;
	FunctGroupArray[FBP_id].EatTracers[3] = Benthopel_Fish4_Eat_i;
	FunctGroupArray[FBP_id].EatTracers[4] = Benthopel_Fish5_Eat_i;
	FunctGroupArray[FBP_id].EatTracers[5] = Benthopel_Fish6_Eat_i;
	FunctGroupArray[FBP_id].EatTracers[6] = Benthopel_Fish7_Eat_i;
	FunctGroupArray[FBP_id].EatTracers[7] = Benthopel_Fish8_Eat_i;
	FunctGroupArray[FBP_id].EatTracers[8] = Benthopel_Fish9_Eat_i;
	FunctGroupArray[FBP_id].EatTracers[9] = Benthopel_Fish10_Eat_i;
	FunctGroupArray[FMM_id].GrowthTracers[0] = Mesopel_M_Fish1_Growth_i;
	FunctGroupArray[FMM_id].GrowthTracers[1] = Mesopel_M_Fish2_Growth_i;
	FunctGroupArray[FMM_id].GrowthTracers[2] = Mesopel_M_Fish3_Growth_i;
	FunctGroupArray[FMM_id].GrowthTracers[3] = Mesopel_M_Fish4_Growth_i;
	FunctGroupArray[FMM_id].GrowthTracers[4] = Mesopel_M_Fish5_Growth_i;
	FunctGroupArray[FMM_id].GrowthTracers[5] = Mesopel_M_Fish6_Growth_i;
	FunctGroupArray[FMM_id].GrowthTracers[6] = Mesopel_M_Fish7_Growth_i;
	FunctGroupArray[FMM_id].GrowthTracers[7] = Mesopel_M_Fish8_Growth_i;
	FunctGroupArray[FMM_id].GrowthTracers[8] = Mesopel_M_Fish9_Growth_i;
	FunctGroupArray[FMM_id].GrowthTracers[9] = Mesopel_M_Fish10_Growth_i;
	FunctGroupArray[FMM_id].EatTracers[0] = Mesopel_M_Fish1_Eat_i;
	FunctGroupArray[FMM_id].EatTracers[1] = Mesopel_M_Fish2_Eat_i;
	FunctGroupArray[FMM_id].EatTracers[2] = Mesopel_M_Fish3_Eat_i;
	FunctGroupArray[FMM_id].EatTracers[3] = Mesopel_M_Fish4_Eat_i;
	FunctGroupArray[FMM_id].EatTracers[4] = Mesopel_M_Fish5_Eat_i;
	FunctGroupArray[FMM_id].EatTracers[5] = Mesopel_M_Fish6_Eat_i;
	FunctGroupArray[FMM_id].EatTracers[6] = Mesopel_M_Fish7_Eat_i;
	FunctGroupArray[FMM_id].EatTracers[7] = Mesopel_M_Fish8_Eat_i;
	FunctGroupArray[FMM_id].EatTracers[8] = Mesopel_M_Fish9_Eat_i;
	FunctGroupArray[FMM_id].EatTracers[9] = Mesopel_M_Fish10_Eat_i;
	FunctGroupArray[FMN_id].GrowthTracers[0] = Mesopel_N_Fish1_Growth_i;
	FunctGroupArray[FMN_id].GrowthTracers[1] = Mesopel_N_Fish2_Growth_i;
	FunctGroupArray[FMN_id].GrowthTracers[2] = Mesopel_N_Fish3_Growth_i;
	FunctGroupArray[FMN_id].GrowthTracers[3] = Mesopel_N_Fish4_Growth_i;
	FunctGroupArray[FMN_id].GrowthTracers[4] = Mesopel_N_Fish5_Growth_i;
	FunctGroupArray[FMN_id].GrowthTracers[5] = Mesopel_N_Fish6_Growth_i;
	FunctGroupArray[FMN_id].GrowthTracers[6] = Mesopel_N_Fish7_Growth_i;
	FunctGroupArray[FMN_id].GrowthTracers[7] = Mesopel_N_Fish8_Growth_i;
	FunctGroupArray[FMN_id].GrowthTracers[8] = Mesopel_N_Fish9_Growth_i;
	FunctGroupArray[FMN_id].GrowthTracers[9] = Mesopel_N_Fish10_Growth_i;
	FunctGroupArray[FMN_id].EatTracers[0] = Mesopel_N_Fish1_Eat_i;
	FunctGroupArray[FMN_id].EatTracers[1] = Mesopel_N_Fish2_Eat_i;
	FunctGroupArray[FMN_id].EatTracers[2] = Mesopel_N_Fish3_Eat_i;
	FunctGroupArray[FMN_id].EatTracers[3] = Mesopel_N_Fish4_Eat_i;
	FunctGroupArray[FMN_id].EatTracers[4] = Mesopel_N_Fish5_Eat_i;
	FunctGroupArray[FMN_id].EatTracers[5] = Mesopel_N_Fish6_Eat_i;
	FunctGroupArray[FMN_id].EatTracers[6] = Mesopel_N_Fish7_Eat_i;
	FunctGroupArray[FMN_id].EatTracers[7] = Mesopel_N_Fish8_Eat_i;
	FunctGroupArray[FMN_id].EatTracers[8] = Mesopel_N_Fish9_Eat_i;
	FunctGroupArray[FMN_id].EatTracers[9] = Mesopel_N_Fish10_Eat_i;
	FunctGroupArray[FDD_id].GrowthTracers[0] = Demersal_D_Fish1_Growth_i;
	FunctGroupArray[FDD_id].GrowthTracers[1] = Demersal_D_Fish2_Growth_i;
	FunctGroupArray[FDD_id].GrowthTracers[2] = Demersal_D_Fish3_Growth_i;
	FunctGroupArray[FDD_id].GrowthTracers[3] = Demersal_D_Fish4_Growth_i;
	FunctGroupArray[FDD_id].GrowthTracers[4] = Demersal_D_Fish5_Growth_i;
	FunctGroupArray[FDD_id].GrowthTracers[5] = Demersal_D_Fish6_Growth_i;
	FunctGroupArray[FDD_id].GrowthTracers[6] = Demersal_D_Fish7_Growth_i;
	FunctGroupArray[FDD_id].GrowthTracers[7] = Demersal_D_Fish8_Growth_i;
	FunctGroupArray[FDD_id].GrowthTracers[8] = Demersal_D_Fish9_Growth_i;
	FunctGroupArray[FDD_id].GrowthTracers[9] = Demersal_D_Fish10_Growth_i;
	FunctGroupArray[FDD_id].EatTracers[0] = Demersal_D_Fish1_Eat_i;
	FunctGroupArray[FDD_id].EatTracers[1] = Demersal_D_Fish2_Eat_i;
	FunctGroupArray[FDD_id].EatTracers[2] = Demersal_D_Fish3_Eat_i;
	FunctGroupArray[FDD_id].EatTracers[3] = Demersal_D_Fish4_Eat_i;
	FunctGroupArray[FDD_id].EatTracers[4] = Demersal_D_Fish5_Eat_i;
	FunctGroupArray[FDD_id].EatTracers[5] = Demersal_D_Fish6_Eat_i;
	FunctGroupArray[FDD_id].EatTracers[6] = Demersal_D_Fish7_Eat_i;
	FunctGroupArray[FDD_id].EatTracers[7] = Demersal_D_Fish8_Eat_i;
	FunctGroupArray[FDD_id].EatTracers[8] = Demersal_D_Fish9_Eat_i;
	FunctGroupArray[FDD_id].EatTracers[9] = Demersal_D_Fish10_Eat_i;
	FunctGroupArray[FDS_id].GrowthTracers[0] = Demersal_S_Fish1_Growth_i;
	FunctGroupArray[FDS_id].GrowthTracers[1] = Demersal_S_Fish2_Growth_i;
	FunctGroupArray[FDS_id].GrowthTracers[2] = Demersal_S_Fish3_Growth_i;
	FunctGroupArray[FDS_id].GrowthTracers[3] = Demersal_S_Fish4_Growth_i;
	FunctGroupArray[FDS_id].GrowthTracers[4] = Demersal_S_Fish5_Growth_i;
	FunctGroupArray[FDS_id].GrowthTracers[5] = Demersal_S_Fish6_Growth_i;
	FunctGroupArray[FDS_id].GrowthTracers[6] = Demersal_S_Fish7_Growth_i;
	FunctGroupArray[FDS_id].GrowthTracers[7] = Demersal_S_Fish8_Growth_i;
	FunctGroupArray[FDS_id].GrowthTracers[8] = Demersal_S_Fish9_Growth_i;
	FunctGroupArray[FDS_id].GrowthTracers[9] = Demersal_S_Fish10_Growth_i;
	FunctGroupArray[FDS_id].EatTracers[0] = Demersal_S_Fish1_Eat_i;
	FunctGroupArray[FDS_id].EatTracers[1] = Demersal_S_Fish2_Eat_i;
	FunctGroupArray[FDS_id].EatTracers[2] = Demersal_S_Fish3_Eat_i;
	FunctGroupArray[FDS_id].EatTracers[3] = Demersal_S_Fish4_Eat_i;
	FunctGroupArray[FDS_id].EatTracers[4] = Demersal_S_Fish5_Eat_i;
	FunctGroupArray[FDS_id].EatTracers[5] = Demersal_S_Fish6_Eat_i;
	FunctGroupArray[FDS_id].EatTracers[6] = Demersal_S_Fish7_Eat_i;
	FunctGroupArray[FDS_id].EatTracers[7] = Demersal_S_Fish8_Eat_i;
	FunctGroupArray[FDS_id].EatTracers[8] = Demersal_S_Fish9_Eat_i;
	FunctGroupArray[FDS_id].EatTracers[9] = Demersal_S_Fish10_Eat_i;
	FunctGroupArray[FDB_id].GrowthTracers[0] = Demersal_B_Fish1_Growth_i;
	FunctGroupArray[FDB_id].GrowthTracers[1] = Demersal_B_Fish2_Growth_i;
	FunctGroupArray[FDB_id].GrowthTracers[2] = Demersal_B_Fish3_Growth_i;
	FunctGroupArray[FDB_id].GrowthTracers[3] = Demersal_B_Fish4_Growth_i;
	FunctGroupArray[FDB_id].GrowthTracers[4] = Demersal_B_Fish5_Growth_i;
	FunctGroupArray[FDB_id].GrowthTracers[5] = Demersal_B_Fish6_Growth_i;
	FunctGroupArray[FDB_id].GrowthTracers[6] = Demersal_B_Fish7_Growth_i;
	FunctGroupArray[FDB_id].GrowthTracers[7] = Demersal_B_Fish8_Growth_i;
	FunctGroupArray[FDB_id].GrowthTracers[8] = Demersal_B_Fish9_Growth_i;
	FunctGroupArray[FDB_id].GrowthTracers[9] = Demersal_B_Fish10_Growth_i;
	FunctGroupArray[FDB_id].EatTracers[0] = Demersal_B_Fish1_Eat_i;
	FunctGroupArray[FDB_id].EatTracers[1] = Demersal_B_Fish2_Eat_i;
	FunctGroupArray[FDB_id].EatTracers[2] = Demersal_B_Fish3_Eat_i;
	FunctGroupArray[FDB_id].EatTracers[3] = Demersal_B_Fish4_Eat_i;
	FunctGroupArray[FDB_id].EatTracers[4] = Demersal_B_Fish5_Eat_i;
	FunctGroupArray[FDB_id].EatTracers[5] = Demersal_B_Fish6_Eat_i;
	FunctGroupArray[FDB_id].EatTracers[6] = Demersal_B_Fish7_Eat_i;
	FunctGroupArray[FDB_id].EatTracers[7] = Demersal_B_Fish8_Eat_i;
	FunctGroupArray[FDB_id].EatTracers[8] = Demersal_B_Fish9_Eat_i;
	FunctGroupArray[FDB_id].EatTracers[9] = Demersal_B_Fish10_Eat_i;
	FunctGroupArray[FDC_id].GrowthTracers[0] = Demersal_DC_Fish1_Growth_i;
	FunctGroupArray[FDC_id].GrowthTracers[1] = Demersal_DC_Fish2_Growth_i;
	FunctGroupArray[FDC_id].GrowthTracers[2] = Demersal_DC_Fish3_Growth_i;
	FunctGroupArray[FDC_id].GrowthTracers[3] = Demersal_DC_Fish4_Growth_i;
	FunctGroupArray[FDC_id].GrowthTracers[4] = Demersal_DC_Fish5_Growth_i;
	FunctGroupArray[FDC_id].GrowthTracers[5] = Demersal_DC_Fish6_Growth_i;
	FunctGroupArray[FDC_id].GrowthTracers[6] = Demersal_DC_Fish7_Growth_i;
	FunctGroupArray[FDC_id].GrowthTracers[7] = Demersal_DC_Fish8_Growth_i;
	FunctGroupArray[FDC_id].GrowthTracers[8] = Demersal_DC_Fish9_Growth_i;
	FunctGroupArray[FDC_id].GrowthTracers[9] = Demersal_DC_Fish10_Growth_i;
	FunctGroupArray[FDC_id].EatTracers[0] = Demersal_DC_Fish1_Eat_i;
	FunctGroupArray[FDC_id].EatTracers[1] = Demersal_DC_Fish2_Eat_i;
	FunctGroupArray[FDC_id].EatTracers[2] = Demersal_DC_Fish3_Eat_i;
	FunctGroupArray[FDC_id].EatTracers[3] = Demersal_DC_Fish4_Eat_i;
	FunctGroupArray[FDC_id].EatTracers[4] = Demersal_DC_Fish5_Eat_i;
	FunctGroupArray[FDC_id].EatTracers[5] = Demersal_DC_Fish6_Eat_i;
	FunctGroupArray[FDC_id].EatTracers[6] = Demersal_DC_Fish7_Eat_i;
	FunctGroupArray[FDC_id].EatTracers[7] = Demersal_DC_Fish8_Eat_i;
	FunctGroupArray[FDC_id].EatTracers[8] = Demersal_DC_Fish9_Eat_i;
	FunctGroupArray[FDC_id].EatTracers[9] = Demersal_DC_Fish10_Eat_i;
	FunctGroupArray[FDO_id].GrowthTracers[0] = Demersal_O_Fish1_Growth_i;
	FunctGroupArray[FDO_id].GrowthTracers[1] = Demersal_O_Fish2_Growth_i;
	FunctGroupArray[FDO_id].GrowthTracers[2] = Demersal_O_Fish3_Growth_i;
	FunctGroupArray[FDO_id].GrowthTracers[3] = Demersal_O_Fish4_Growth_i;
	FunctGroupArray[FDO_id].GrowthTracers[4] = Demersal_O_Fish5_Growth_i;
	FunctGroupArray[FDO_id].GrowthTracers[5] = Demersal_O_Fish6_Growth_i;
	FunctGroupArray[FDO_id].GrowthTracers[6] = Demersal_O_Fish7_Growth_i;
	FunctGroupArray[FDO_id].GrowthTracers[7] = Demersal_O_Fish8_Growth_i;
	FunctGroupArray[FDO_id].GrowthTracers[8] = Demersal_O_Fish9_Growth_i;
	FunctGroupArray[FDO_id].GrowthTracers[9] = Demersal_O_Fish10_Growth_i;
	FunctGroupArray[FDO_id].EatTracers[0] = Demersal_O_Fish1_Eat_i;
	FunctGroupArray[FDO_id].EatTracers[1] = Demersal_O_Fish2_Eat_i;
	FunctGroupArray[FDO_id].EatTracers[2] = Demersal_O_Fish3_Eat_i;
	FunctGroupArray[FDO_id].EatTracers[3] = Demersal_O_Fish4_Eat_i;
	FunctGroupArray[FDO_id].EatTracers[4] = Demersal_O_Fish5_Eat_i;
	FunctGroupArray[FDO_id].EatTracers[5] = Demersal_O_Fish6_Eat_i;
	FunctGroupArray[FDO_id].EatTracers[6] = Demersal_O_Fish7_Eat_i;
	FunctGroupArray[FDO_id].EatTracers[7] = Demersal_O_Fish8_Eat_i;
	FunctGroupArray[FDO_id].EatTracers[8] = Demersal_O_Fish9_Eat_i;
	FunctGroupArray[FDO_id].EatTracers[9] = Demersal_O_Fish10_Eat_i;
	FunctGroupArray[FDF_id].GrowthTracers[0] = Demersal_F_Fish1_Growth_i;
	FunctGroupArray[FDF_id].GrowthTracers[1] = Demersal_F_Fish2_Growth_i;
	FunctGroupArray[FDF_id].GrowthTracers[2] = Demersal_F_Fish3_Growth_i;
	FunctGroupArray[FDF_id].GrowthTracers[3] = Demersal_F_Fish4_Growth_i;
	FunctGroupArray[FDF_id].GrowthTracers[4] = Demersal_F_Fish5_Growth_i;
	FunctGroupArray[FDF_id].GrowthTracers[5] = Demersal_F_Fish6_Growth_i;
	FunctGroupArray[FDF_id].GrowthTracers[6] = Demersal_F_Fish7_Growth_i;
	FunctGroupArray[FDF_id].GrowthTracers[7] = Demersal_F_Fish8_Growth_i;
	FunctGroupArray[FDF_id].GrowthTracers[8] = Demersal_F_Fish9_Growth_i;
	FunctGroupArray[FDF_id].GrowthTracers[9] = Demersal_F_Fish10_Growth_i;
	FunctGroupArray[FDF_id].EatTracers[0] = Demersal_F_Fish1_Eat_i;
	FunctGroupArray[FDF_id].EatTracers[1] = Demersal_F_Fish2_Eat_i;
	FunctGroupArray[FDF_id].EatTracers[2] = Demersal_F_Fish3_Eat_i;
	FunctGroupArray[FDF_id].EatTracers[3] = Demersal_F_Fish4_Eat_i;
	FunctGroupArray[FDF_id].EatTracers[4] = Demersal_F_Fish5_Eat_i;
	FunctGroupArray[FDF_id].EatTracers[5] = Demersal_F_Fish6_Eat_i;
	FunctGroupArray[FDF_id].EatTracers[6] = Demersal_F_Fish7_Eat_i;
	FunctGroupArray[FDF_id].EatTracers[7] = Demersal_F_Fish8_Eat_i;
	FunctGroupArray[FDF_id].EatTracers[8] = Demersal_F_Fish9_Eat_i;
	FunctGroupArray[FDF_id].EatTracers[9] = Demersal_F_Fish10_Eat_i;
	FunctGroupArray[FDE_id].GrowthTracers[0] = Demersal_E_Fish1_Growth_i;
	FunctGroupArray[FDE_id].GrowthTracers[1] = Demersal_E_Fish2_Growth_i;
	FunctGroupArray[FDE_id].GrowthTracers[2] = Demersal_E_Fish3_Growth_i;
	FunctGroupArray[FDE_id].GrowthTracers[3] = Demersal_E_Fish4_Growth_i;
	FunctGroupArray[FDE_id].GrowthTracers[4] = Demersal_E_Fish5_Growth_i;
	FunctGroupArray[FDE_id].GrowthTracers[5] = Demersal_E_Fish6_Growth_i;
	FunctGroupArray[FDE_id].GrowthTracers[6] = Demersal_E_Fish7_Growth_i;
	FunctGroupArray[FDE_id].GrowthTracers[7] = Demersal_E_Fish8_Growth_i;
	FunctGroupArray[FDE_id].GrowthTracers[8] = Demersal_E_Fish9_Growth_i;
	FunctGroupArray[FDE_id].GrowthTracers[9] = Demersal_E_Fish10_Growth_i;
	FunctGroupArray[FDE_id].EatTracers[0] = Demersal_E_Fish1_Eat_i;
	FunctGroupArray[FDE_id].EatTracers[1] = Demersal_E_Fish2_Eat_i;
	FunctGroupArray[FDE_id].EatTracers[2] = Demersal_E_Fish3_Eat_i;
	FunctGroupArray[FDE_id].EatTracers[3] = Demersal_E_Fish4_Eat_i;
	FunctGroupArray[FDE_id].EatTracers[4] = Demersal_E_Fish5_Eat_i;
	FunctGroupArray[FDE_id].EatTracers[5] = Demersal_E_Fish6_Eat_i;
	FunctGroupArray[FDE_id].EatTracers[6] = Demersal_E_Fish7_Eat_i;
	FunctGroupArray[FDE_id].EatTracers[7] = Demersal_E_Fish8_Eat_i;
	FunctGroupArray[FDE_id].EatTracers[8] = Demersal_E_Fish9_Eat_i;
	FunctGroupArray[FDE_id].EatTracers[9] = Demersal_E_Fish10_Eat_i;
	FunctGroupArray[FDP_id].GrowthTracers[0] = Demersal_P_Fish1_Growth_i;
	FunctGroupArray[FDP_id].GrowthTracers[1] = Demersal_P_Fish2_Growth_i;
	FunctGroupArray[FDP_id].GrowthTracers[2] = Demersal_P_Fish3_Growth_i;
	FunctGroupArray[FDP_id].GrowthTracers[3] = Demersal_P_Fish4_Growth_i;
	FunctGroupArray[FDP_id].GrowthTracers[4] = Demersal_P_Fish5_Growth_i;
	FunctGroupArray[FDP_id].GrowthTracers[5] = Demersal_P_Fish6_Growth_i;
	FunctGroupArray[FDP_id].GrowthTracers[6] = Demersal_P_Fish7_Growth_i;
	FunctGroupArray[FDP_id].GrowthTracers[7] = Demersal_P_Fish8_Growth_i;
	FunctGroupArray[FDP_id].GrowthTracers[8] = Demersal_P_Fish9_Growth_i;
	FunctGroupArray[FDP_id].GrowthTracers[9] = Demersal_P_Fish10_Growth_i;
	FunctGroupArray[FDP_id].EatTracers[0] = Demersal_P_Fish1_Eat_i;
	FunctGroupArray[FDP_id].EatTracers[1] = Demersal_P_Fish2_Eat_i;
	FunctGroupArray[FDP_id].EatTracers[2] = Demersal_P_Fish3_Eat_i;
	FunctGroupArray[FDP_id].EatTracers[3] = Demersal_P_Fish4_Eat_i;
	FunctGroupArray[FDP_id].EatTracers[4] = Demersal_P_Fish5_Eat_i;
	FunctGroupArray[FDP_id].EatTracers[5] = Demersal_P_Fish6_Eat_i;
	FunctGroupArray[FDP_id].EatTracers[6] = Demersal_P_Fish7_Eat_i;
	FunctGroupArray[FDP_id].EatTracers[7] = Demersal_P_Fish8_Eat_i;
	FunctGroupArray[FDP_id].EatTracers[8] = Demersal_P_Fish9_Eat_i;
	FunctGroupArray[FDP_id].EatTracers[9] = Demersal_P_Fish10_Eat_i;
	FunctGroupArray[FDM_id].GrowthTracers[0] = Demersal_M_Fish1_Growth_i;
	FunctGroupArray[FDM_id].GrowthTracers[1] = Demersal_M_Fish2_Growth_i;
	FunctGroupArray[FDM_id].GrowthTracers[2] = Demersal_M_Fish3_Growth_i;
	FunctGroupArray[FDM_id].GrowthTracers[3] = Demersal_M_Fish4_Growth_i;
	FunctGroupArray[FDM_id].GrowthTracers[4] = Demersal_M_Fish5_Growth_i;
	FunctGroupArray[FDM_id].GrowthTracers[5] = Demersal_M_Fish6_Growth_i;
	FunctGroupArray[FDM_id].GrowthTracers[6] = Demersal_M_Fish7_Growth_i;
	FunctGroupArray[FDM_id].GrowthTracers[7] = Demersal_M_Fish8_Growth_i;
	FunctGroupArray[FDM_id].GrowthTracers[8] = Demersal_M_Fish9_Growth_i;
	FunctGroupArray[FDM_id].GrowthTracers[9] = Demersal_M_Fish10_Growth_i;
	FunctGroupArray[FDM_id].EatTracers[0] = Demersal_M_Fish1_Eat_i;
	FunctGroupArray[FDM_id].EatTracers[1] = Demersal_M_Fish2_Eat_i;
	FunctGroupArray[FDM_id].EatTracers[2] = Demersal_M_Fish3_Eat_i;
	FunctGroupArray[FDM_id].EatTracers[3] = Demersal_M_Fish4_Eat_i;
	FunctGroupArray[FDM_id].EatTracers[4] = Demersal_M_Fish5_Eat_i;
	FunctGroupArray[FDM_id].EatTracers[5] = Demersal_M_Fish6_Eat_i;
	FunctGroupArray[FDM_id].EatTracers[6] = Demersal_M_Fish7_Eat_i;
	FunctGroupArray[FDM_id].EatTracers[7] = Demersal_M_Fish8_Eat_i;
	FunctGroupArray[FDM_id].EatTracers[8] = Demersal_M_Fish9_Eat_i;
	FunctGroupArray[FDM_id].EatTracers[9] = Demersal_M_Fish10_Eat_i;
	FunctGroupArray[SHB_id].GrowthTracers[0] = Shark_B1_Growth_i;
	FunctGroupArray[SHB_id].GrowthTracers[1] = Shark_B2_Growth_i;
	FunctGroupArray[SHB_id].GrowthTracers[2] = Shark_B3_Growth_i;
	FunctGroupArray[SHB_id].GrowthTracers[3] = Shark_B4_Growth_i;
	FunctGroupArray[SHB_id].GrowthTracers[4] = Shark_B5_Growth_i;
	FunctGroupArray[SHB_id].GrowthTracers[5] = Shark_B6_Growth_i;
	FunctGroupArray[SHB_id].GrowthTracers[6] = Shark_B7_Growth_i;
	FunctGroupArray[SHB_id].GrowthTracers[7] = Shark_B8_Growth_i;
	FunctGroupArray[SHB_id].GrowthTracers[8] = Shark_B9_Growth_i;
	FunctGroupArray[SHB_id].GrowthTracers[9] = Shark_B10_Growth_i;
	FunctGroupArray[SHB_id].EatTracers[0] = Shark_B1_Eat_i;
	FunctGroupArray[SHB_id].EatTracers[1] = Shark_B2_Eat_i;
	FunctGroupArray[SHB_id].EatTracers[2] = Shark_B3_Eat_i;
	FunctGroupArray[SHB_id].EatTracers[3] = Shark_B4_Eat_i;
	FunctGroupArray[SHB_id].EatTracers[4] = Shark_B5_Eat_i;
	FunctGroupArray[SHB_id].EatTracers[5] = Shark_B6_Eat_i;
	FunctGroupArray[SHB_id].EatTracers[6] = Shark_B7_Eat_i;
	FunctGroupArray[SHB_id].EatTracers[7] = Shark_B8_Eat_i;
	FunctGroupArray[SHB_id].EatTracers[8] = Shark_B9_Eat_i;
	FunctGroupArray[SHB_id].EatTracers[9] = Shark_B10_Eat_i;
	FunctGroupArray[SHR_id].GrowthTracers[0] = Shark_R1_Growth_i;
	FunctGroupArray[SHR_id].GrowthTracers[1] = Shark_R2_Growth_i;
	FunctGroupArray[SHR_id].GrowthTracers[2] = Shark_R3_Growth_i;
	FunctGroupArray[SHR_id].GrowthTracers[3] = Shark_R4_Growth_i;
	FunctGroupArray[SHR_id].GrowthTracers[4] = Shark_R5_Growth_i;
	FunctGroupArray[SHR_id].GrowthTracers[5] = Shark_R6_Growth_i;
	FunctGroupArray[SHR_id].GrowthTracers[6] = Shark_R7_Growth_i;
	FunctGroupArray[SHR_id].GrowthTracers[7] = Shark_R8_Growth_i;
	FunctGroupArray[SHR_id].GrowthTracers[8] = Shark_R9_Growth_i;
	FunctGroupArray[SHR_id].GrowthTracers[9] = Shark_R10_Growth_i;
	FunctGroupArray[SHR_id].EatTracers[0] = Shark_R1_Eat_i;
	FunctGroupArray[SHR_id].EatTracers[1] = Shark_R2_Eat_i;
	FunctGroupArray[SHR_id].EatTracers[2] = Shark_R3_Eat_i;
	FunctGroupArray[SHR_id].EatTracers[3] = Shark_R4_Eat_i;
	FunctGroupArray[SHR_id].EatTracers[4] = Shark_R5_Eat_i;
	FunctGroupArray[SHR_id].EatTracers[5] = Shark_R6_Eat_i;
	FunctGroupArray[SHR_id].EatTracers[6] = Shark_R7_Eat_i;
	FunctGroupArray[SHR_id].EatTracers[7] = Shark_R8_Eat_i;
	FunctGroupArray[SHR_id].EatTracers[8] = Shark_R9_Eat_i;
	FunctGroupArray[SHR_id].EatTracers[9] = Shark_R10_Eat_i;
	FunctGroupArray[SHD_id].GrowthTracers[0] = Shark_D1_Growth_i;
	FunctGroupArray[SHD_id].GrowthTracers[1] = Shark_D2_Growth_i;
	FunctGroupArray[SHD_id].GrowthTracers[2] = Shark_D3_Growth_i;
	FunctGroupArray[SHD_id].GrowthTracers[3] = Shark_D4_Growth_i;
	FunctGroupArray[SHD_id].GrowthTracers[4] = Shark_D5_Growth_i;
	FunctGroupArray[SHD_id].GrowthTracers[5] = Shark_D6_Growth_i;
	FunctGroupArray[SHD_id].GrowthTracers[6] = Shark_D7_Growth_i;
	FunctGroupArray[SHD_id].GrowthTracers[7] = Shark_D8_Growth_i;
	FunctGroupArray[SHD_id].GrowthTracers[8] = Shark_D9_Growth_i;
	FunctGroupArray[SHD_id].GrowthTracers[9] = Shark_D10_Growth_i;
	FunctGroupArray[SHD_id].EatTracers[0] = Shark_D1_Eat_i;
	FunctGroupArray[SHD_id].EatTracers[1] = Shark_D2_Eat_i;
	FunctGroupArray[SHD_id].EatTracers[2] = Shark_D3_Eat_i;
	FunctGroupArray[SHD_id].EatTracers[3] = Shark_D4_Eat_i;
	FunctGroupArray[SHD_id].EatTracers[4] = Shark_D5_Eat_i;
	FunctGroupArray[SHD_id].EatTracers[5] = Shark_D6_Eat_i;
	FunctGroupArray[SHD_id].EatTracers[6] = Shark_D7_Eat_i;
	FunctGroupArray[SHD_id].EatTracers[7] = Shark_D8_Eat_i;
	FunctGroupArray[SHD_id].EatTracers[8] = Shark_D9_Eat_i;
	FunctGroupArray[SHD_id].EatTracers[9] = Shark_D10_Eat_i;
	FunctGroupArray[SHC_id].GrowthTracers[0] = Shark_C1_Growth_i;
	FunctGroupArray[SHC_id].GrowthTracers[1] = Shark_C2_Growth_i;
	FunctGroupArray[SHC_id].GrowthTracers[2] = Shark_C3_Growth_i;
	FunctGroupArray[SHC_id].GrowthTracers[3] = Shark_C4_Growth_i;
	FunctGroupArray[SHC_id].GrowthTracers[4] = Shark_C5_Growth_i;
	FunctGroupArray[SHC_id].GrowthTracers[5] = Shark_C6_Growth_i;
	FunctGroupArray[SHC_id].GrowthTracers[6] = Shark_C7_Growth_i;
	FunctGroupArray[SHC_id].GrowthTracers[7] = Shark_C8_Growth_i;
	FunctGroupArray[SHC_id].GrowthTracers[8] = Shark_C9_Growth_i;
	FunctGroupArray[SHC_id].GrowthTracers[9] = Shark_C10_Growth_i;
	FunctGroupArray[SHC_id].EatTracers[0] = Shark_C1_Eat_i;
	FunctGroupArray[SHC_id].EatTracers[1] = Shark_C2_Eat_i;
	FunctGroupArray[SHC_id].EatTracers[2] = Shark_C3_Eat_i;
	FunctGroupArray[SHC_id].EatTracers[3] = Shark_C4_Eat_i;
	FunctGroupArray[SHC_id].EatTracers[4] = Shark_C5_Eat_i;
	FunctGroupArray[SHC_id].EatTracers[5] = Shark_C6_Eat_i;
	FunctGroupArray[SHC_id].EatTracers[6] = Shark_C7_Eat_i;
	FunctGroupArray[SHC_id].EatTracers[7] = Shark_C8_Eat_i;
	FunctGroupArray[SHC_id].EatTracers[8] = Shark_C9_Eat_i;
	FunctGroupArray[SHC_id].EatTracers[9] = Shark_C10_Eat_i;
	FunctGroupArray[SHP_id].GrowthTracers[0] = Shark_P1_Growth_i;
	FunctGroupArray[SHP_id].GrowthTracers[1] = Shark_P2_Growth_i;
	FunctGroupArray[SHP_id].GrowthTracers[2] = Shark_P3_Growth_i;
	FunctGroupArray[SHP_id].GrowthTracers[3] = Shark_P4_Growth_i;
	FunctGroupArray[SHP_id].GrowthTracers[4] = Shark_P5_Growth_i;
	FunctGroupArray[SHP_id].GrowthTracers[5] = Shark_P6_Growth_i;
	FunctGroupArray[SHP_id].GrowthTracers[6] = Shark_P7_Growth_i;
	FunctGroupArray[SHP_id].GrowthTracers[7] = Shark_P8_Growth_i;
	FunctGroupArray[SHP_id].GrowthTracers[8] = Shark_P9_Growth_i;
	FunctGroupArray[SHP_id].GrowthTracers[9] = Shark_P10_Growth_i;
	FunctGroupArray[SHP_id].EatTracers[0] = Shark_P1_Eat_i;
	FunctGroupArray[SHP_id].EatTracers[1] = Shark_P2_Eat_i;
	FunctGroupArray[SHP_id].EatTracers[2] = Shark_P3_Eat_i;
	FunctGroupArray[SHP_id].EatTracers[3] = Shark_P4_Eat_i;
	FunctGroupArray[SHP_id].EatTracers[4] = Shark_P5_Eat_i;
	FunctGroupArray[SHP_id].EatTracers[5] = Shark_P6_Eat_i;
	FunctGroupArray[SHP_id].EatTracers[6] = Shark_P7_Eat_i;
	FunctGroupArray[SHP_id].EatTracers[7] = Shark_P8_Eat_i;
	FunctGroupArray[SHP_id].EatTracers[8] = Shark_P9_Eat_i;
	FunctGroupArray[SHP_id].EatTracers[9] = Shark_P10_Eat_i;
	FunctGroupArray[SSK_id].GrowthTracers[0] = SkateRay1_Growth_i;
	FunctGroupArray[SSK_id].GrowthTracers[1] = SkateRay2_Growth_i;
	FunctGroupArray[SSK_id].GrowthTracers[2] = SkateRay3_Growth_i;
	FunctGroupArray[SSK_id].GrowthTracers[3] = SkateRay4_Growth_i;
	FunctGroupArray[SSK_id].GrowthTracers[4] = SkateRay5_Growth_i;
	FunctGroupArray[SSK_id].GrowthTracers[5] = SkateRay6_Growth_i;
	FunctGroupArray[SSK_id].GrowthTracers[6] = SkateRay7_Growth_i;
	FunctGroupArray[SSK_id].GrowthTracers[7] = SkateRay8_Growth_i;
	FunctGroupArray[SSK_id].GrowthTracers[8] = SkateRay9_Growth_i;
	FunctGroupArray[SSK_id].GrowthTracers[9] = SkateRay10_Growth_i;
	FunctGroupArray[SSK_id].EatTracers[0] = SkateRay1_Eat_i;
	FunctGroupArray[SSK_id].EatTracers[1] = SkateRay2_Eat_i;
	FunctGroupArray[SSK_id].EatTracers[2] = SkateRay3_Eat_i;
	FunctGroupArray[SSK_id].EatTracers[3] = SkateRay4_Eat_i;
	FunctGroupArray[SSK_id].EatTracers[4] = SkateRay5_Eat_i;
	FunctGroupArray[SSK_id].EatTracers[5] = SkateRay6_Eat_i;
	FunctGroupArray[SSK_id].EatTracers[6] = SkateRay7_Eat_i;
	FunctGroupArray[SSK_id].EatTracers[7] = SkateRay8_Eat_i;
	FunctGroupArray[SSK_id].EatTracers[8] = SkateRay9_Eat_i;
	FunctGroupArray[SSK_id].EatTracers[9] = SkateRay10_Eat_i;
	FunctGroupArray[REP_id].GrowthTracers[0] = Reptile1_Growth_i;
	FunctGroupArray[REP_id].GrowthTracers[1] = Reptile2_Growth_i;
	FunctGroupArray[REP_id].GrowthTracers[2] = Reptile3_Growth_i;
	FunctGroupArray[REP_id].GrowthTracers[3] = Reptile4_Growth_i;
	FunctGroupArray[REP_id].GrowthTracers[4] = Reptile5_Growth_i;
	FunctGroupArray[REP_id].GrowthTracers[5] = Reptile6_Growth_i;
	FunctGroupArray[REP_id].GrowthTracers[6] = Reptile7_Growth_i;
	FunctGroupArray[REP_id].GrowthTracers[7] = Reptile8_Growth_i;
	FunctGroupArray[REP_id].GrowthTracers[8] = Reptile9_Growth_i;
	FunctGroupArray[REP_id].GrowthTracers[9] = Reptile10_Growth_i;
	FunctGroupArray[REP_id].EatTracers[0] = Reptile1_Eat_i;
	FunctGroupArray[REP_id].EatTracers[1] = Reptile2_Eat_i;
	FunctGroupArray[REP_id].EatTracers[2] = Reptile3_Eat_i;
	FunctGroupArray[REP_id].EatTracers[3] = Reptile4_Eat_i;
	FunctGroupArray[REP_id].EatTracers[4] = Reptile5_Eat_i;
	FunctGroupArray[REP_id].EatTracers[5] = Reptile6_Eat_i;
	FunctGroupArray[REP_id].EatTracers[6] = Reptile7_Eat_i;
	FunctGroupArray[REP_id].EatTracers[7] = Reptile8_Eat_i;
	FunctGroupArray[REP_id].EatTracers[8] = Reptile9_Eat_i;
	FunctGroupArray[REP_id].EatTracers[9] = Reptile10_Eat_i;
	FunctGroupArray[WDG_id].GrowthTracers[0] = Dugong1_Growth_i;
	FunctGroupArray[WDG_id].GrowthTracers[1] = Dugong2_Growth_i;
	FunctGroupArray[WDG_id].GrowthTracers[2] = Dugong3_Growth_i;
	FunctGroupArray[WDG_id].GrowthTracers[3] = Dugong4_Growth_i;
	FunctGroupArray[WDG_id].GrowthTracers[4] = Dugong5_Growth_i;
	FunctGroupArray[WDG_id].GrowthTracers[5] = Dugong6_Growth_i;
	FunctGroupArray[WDG_id].GrowthTracers[6] = Dugong7_Growth_i;
	FunctGroupArray[WDG_id].GrowthTracers[7] = Dugong8_Growth_i;
	FunctGroupArray[WDG_id].GrowthTracers[8] = Dugong9_Growth_i;
	FunctGroupArray[WDG_id].GrowthTracers[9] = Dugong10_Growth_i;
	FunctGroupArray[WDG_id].EatTracers[0] = Dugong1_Eat_i;
	FunctGroupArray[WDG_id].EatTracers[1] = Dugong2_Eat_i;
	FunctGroupArray[WDG_id].EatTracers[2] = Dugong3_Eat_i;
	FunctGroupArray[WDG_id].EatTracers[3] = Dugong4_Eat_i;
	FunctGroupArray[WDG_id].EatTracers[4] = Dugong5_Eat_i;
	FunctGroupArray[WDG_id].EatTracers[5] = Dugong6_Eat_i;
	FunctGroupArray[WDG_id].EatTracers[6] = Dugong7_Eat_i;
	FunctGroupArray[WDG_id].EatTracers[7] = Dugong8_Eat_i;
	FunctGroupArray[WDG_id].EatTracers[8] = Dugong9_Eat_i;
	FunctGroupArray[WDG_id].EatTracers[9] = Dugong10_Eat_i;
	FunctGroupArray[SB_id].GrowthTracers[0] = Seabird1_Growth_i;
	FunctGroupArray[SB_id].GrowthTracers[1] = Seabird2_Growth_i;
	FunctGroupArray[SB_id].GrowthTracers[2] = Seabird3_Growth_i;
	FunctGroupArray[SB_id].GrowthTracers[3] = Seabird4_Growth_i;
	FunctGroupArray[SB_id].GrowthTracers[4] = Seabird5_Growth_i;
	FunctGroupArray[SB_id].GrowthTracers[5] = Seabird6_Growth_i;
	FunctGroupArray[SB_id].GrowthTracers[6] = Seabird7_Growth_i;
	FunctGroupArray[SB_id].GrowthTracers[7] = Seabird8_Growth_i;
	FunctGroupArray[SB_id].GrowthTracers[8] = Seabird9_Growth_i;
	FunctGroupArray[SB_id].GrowthTracers[9] = Seabird10_Growth_i;
	FunctGroupArray[SB_id].EatTracers[0] = Seabird1_Eat_i;
	FunctGroupArray[SB_id].EatTracers[1] = Seabird2_Eat_i;
	FunctGroupArray[SB_id].EatTracers[2] = Seabird3_Eat_i;
	FunctGroupArray[SB_id].EatTracers[3] = Seabird4_Eat_i;
	FunctGroupArray[SB_id].EatTracers[4] = Seabird5_Eat_i;
	FunctGroupArray[SB_id].EatTracers[5] = Seabird6_Eat_i;
	FunctGroupArray[SB_id].EatTracers[6] = Seabird7_Eat_i;
	FunctGroupArray[SB_id].EatTracers[7] = Seabird8_Eat_i;
	FunctGroupArray[SB_id].EatTracers[8] = Seabird9_Eat_i;
	FunctGroupArray[SB_id].EatTracers[9] = Seabird10_Eat_i;
	FunctGroupArray[SP_id].GrowthTracers[0] = Penguin1_Growth_i;
	FunctGroupArray[SP_id].GrowthTracers[1] = Penguin2_Growth_i;
	FunctGroupArray[SP_id].GrowthTracers[2] = Penguin3_Growth_i;
	FunctGroupArray[SP_id].GrowthTracers[3] = Penguin4_Growth_i;
	FunctGroupArray[SP_id].GrowthTracers[4] = Penguin5_Growth_i;
	FunctGroupArray[SP_id].GrowthTracers[5] = Penguin6_Growth_i;
	FunctGroupArray[SP_id].GrowthTracers[6] = Penguin7_Growth_i;
	FunctGroupArray[SP_id].GrowthTracers[7] = Penguin8_Growth_i;
	FunctGroupArray[SP_id].GrowthTracers[8] = Penguin9_Growth_i;
	FunctGroupArray[SP_id].GrowthTracers[9] = Penguin10_Growth_i;
	FunctGroupArray[SP_id].EatTracers[0] = Penguin1_Eat_i;
	FunctGroupArray[SP_id].EatTracers[1] = Penguin2_Eat_i;
	FunctGroupArray[SP_id].EatTracers[2] = Penguin3_Eat_i;
	FunctGroupArray[SP_id].EatTracers[3] = Penguin4_Eat_i;
	FunctGroupArray[SP_id].EatTracers[4] = Penguin5_Eat_i;
	FunctGroupArray[SP_id].EatTracers[5] = Penguin6_Eat_i;
	FunctGroupArray[SP_id].EatTracers[6] = Penguin7_Eat_i;
	FunctGroupArray[SP_id].EatTracers[7] = Penguin8_Eat_i;
	FunctGroupArray[SP_id].EatTracers[8] = Penguin9_Eat_i;
	FunctGroupArray[SP_id].EatTracers[9] = Penguin10_Eat_i;
	FunctGroupArray[PIN_id].GrowthTracers[0] = Pinniped1_Growth_i;
	FunctGroupArray[PIN_id].GrowthTracers[1] = Pinniped2_Growth_i;
	FunctGroupArray[PIN_id].GrowthTracers[2] = Pinniped3_Growth_i;
	FunctGroupArray[PIN_id].GrowthTracers[3] = Pinniped4_Growth_i;
	FunctGroupArray[PIN_id].GrowthTracers[4] = Pinniped5_Growth_i;
	FunctGroupArray[PIN_id].GrowthTracers[5] = Pinniped6_Growth_i;
	FunctGroupArray[PIN_id].GrowthTracers[6] = Pinniped7_Growth_i;
	FunctGroupArray[PIN_id].GrowthTracers[7] = Pinniped8_Growth_i;
	FunctGroupArray[PIN_id].GrowthTracers[8] = Pinniped9_Growth_i;
	FunctGroupArray[PIN_id].GrowthTracers[9] = Pinniped10_Growth_i;
	FunctGroupArray[PIN_id].EatTracers[0] = Pinniped1_Eat_i;
	FunctGroupArray[PIN_id].EatTracers[1] = Pinniped2_Eat_i;
	FunctGroupArray[PIN_id].EatTracers[2] = Pinniped3_Eat_i;
	FunctGroupArray[PIN_id].EatTracers[3] = Pinniped4_Eat_i;
	FunctGroupArray[PIN_id].EatTracers[4] = Pinniped5_Eat_i;
	FunctGroupArray[PIN_id].EatTracers[5] = Pinniped6_Eat_i;
	FunctGroupArray[PIN_id].EatTracers[6] = Pinniped7_Eat_i;
	FunctGroupArray[PIN_id].EatTracers[7] = Pinniped8_Eat_i;
	FunctGroupArray[PIN_id].EatTracers[8] = Pinniped9_Eat_i;
	FunctGroupArray[PIN_id].EatTracers[9] = Pinniped10_Eat_i;
	FunctGroupArray[WHB_id].GrowthTracers[0] = Whale_Baleen1_Growth_i;
	FunctGroupArray[WHB_id].GrowthTracers[1] = Whale_Baleen2_Growth_i;
	FunctGroupArray[WHB_id].GrowthTracers[2] = Whale_Baleen3_Growth_i;
	FunctGroupArray[WHB_id].GrowthTracers[3] = Whale_Baleen4_Growth_i;
	FunctGroupArray[WHB_id].GrowthTracers[4] = Whale_Baleen5_Growth_i;
	FunctGroupArray[WHB_id].GrowthTracers[5] = Whale_Baleen6_Growth_i;
	FunctGroupArray[WHB_id].GrowthTracers[6] = Whale_Baleen7_Growth_i;
	FunctGroupArray[WHB_id].GrowthTracers[7] = Whale_Baleen8_Growth_i;
	FunctGroupArray[WHB_id].GrowthTracers[8] = Whale_Baleen9_Growth_i;
	FunctGroupArray[WHB_id].GrowthTracers[9] = Whale_Baleen10_Growth_i;
	FunctGroupArray[WHB_id].EatTracers[0] = Whale_Baleen1_Eat_i;
	FunctGroupArray[WHB_id].EatTracers[1] = Whale_Baleen2_Eat_i;
	FunctGroupArray[WHB_id].EatTracers[2] = Whale_Baleen3_Eat_i;
	FunctGroupArray[WHB_id].EatTracers[3] = Whale_Baleen4_Eat_i;
	FunctGroupArray[WHB_id].EatTracers[4] = Whale_Baleen5_Eat_i;
	FunctGroupArray[WHB_id].EatTracers[5] = Whale_Baleen6_Eat_i;
	FunctGroupArray[WHB_id].EatTracers[6] = Whale_Baleen7_Eat_i;
	FunctGroupArray[WHB_id].EatTracers[7] = Whale_Baleen8_Eat_i;
	FunctGroupArray[WHB_id].EatTracers[8] = Whale_Baleen9_Eat_i;
	FunctGroupArray[WHB_id].EatTracers[9] = Whale_Baleen10_Eat_i;
	FunctGroupArray[WHT_id].GrowthTracers[0] = Whale_Tooth1_Growth_i;
	FunctGroupArray[WHT_id].GrowthTracers[1] = Whale_Tooth2_Growth_i;
	FunctGroupArray[WHT_id].GrowthTracers[2] = Whale_Tooth3_Growth_i;
	FunctGroupArray[WHT_id].GrowthTracers[3] = Whale_Tooth4_Growth_i;
	FunctGroupArray[WHT_id].GrowthTracers[4] = Whale_Tooth5_Growth_i;
	FunctGroupArray[WHT_id].GrowthTracers[5] = Whale_Tooth6_Growth_i;
	FunctGroupArray[WHT_id].GrowthTracers[6] = Whale_Tooth7_Growth_i;
	FunctGroupArray[WHT_id].GrowthTracers[7] = Whale_Tooth8_Growth_i;
	FunctGroupArray[WHT_id].GrowthTracers[8] = Whale_Tooth9_Growth_i;
	FunctGroupArray[WHT_id].GrowthTracers[9] = Whale_Tooth10_Growth_i;
	FunctGroupArray[WHT_id].EatTracers[0] = Whale_Tooth1_Eat_i;
	FunctGroupArray[WHT_id].EatTracers[1] = Whale_Tooth2_Eat_i;
	FunctGroupArray[WHT_id].EatTracers[2] = Whale_Tooth3_Eat_i;
	FunctGroupArray[WHT_id].EatTracers[3] = Whale_Tooth4_Eat_i;
	FunctGroupArray[WHT_id].EatTracers[4] = Whale_Tooth5_Eat_i;
	FunctGroupArray[WHT_id].EatTracers[5] = Whale_Tooth6_Eat_i;
	FunctGroupArray[WHT_id].EatTracers[6] = Whale_Tooth7_Eat_i;
	FunctGroupArray[WHT_id].EatTracers[7] = Whale_Tooth8_Eat_i;
	FunctGroupArray[WHT_id].EatTracers[8] = Whale_Tooth9_Eat_i;
	FunctGroupArray[WHT_id].EatTracers[9] = Whale_Tooth10_Eat_i;
	FunctGroupArray[WHS_id].GrowthTracers[0] = Whale_Small1_Growth_i;
	FunctGroupArray[WHS_id].GrowthTracers[1] = Whale_Small2_Growth_i;
	FunctGroupArray[WHS_id].GrowthTracers[2] = Whale_Small3_Growth_i;
	FunctGroupArray[WHS_id].GrowthTracers[3] = Whale_Small4_Growth_i;
	FunctGroupArray[WHS_id].GrowthTracers[4] = Whale_Small5_Growth_i;
	FunctGroupArray[WHS_id].GrowthTracers[5] = Whale_Small6_Growth_i;
	FunctGroupArray[WHS_id].GrowthTracers[6] = Whale_Small7_Growth_i;
	FunctGroupArray[WHS_id].GrowthTracers[7] = Whale_Small8_Growth_i;
	FunctGroupArray[WHS_id].GrowthTracers[8] = Whale_Small9_Growth_i;
	FunctGroupArray[WHS_id].GrowthTracers[9] = Whale_Small10_Growth_i;
	FunctGroupArray[WHS_id].EatTracers[0] = Whale_Small1_Eat_i;
	FunctGroupArray[WHS_id].EatTracers[1] = Whale_Small2_Eat_i;
	FunctGroupArray[WHS_id].EatTracers[2] = Whale_Small3_Eat_i;
	FunctGroupArray[WHS_id].EatTracers[3] = Whale_Small4_Eat_i;
	FunctGroupArray[WHS_id].EatTracers[4] = Whale_Small5_Eat_i;
	FunctGroupArray[WHS_id].EatTracers[5] = Whale_Small6_Eat_i;
	FunctGroupArray[WHS_id].EatTracers[6] = Whale_Small7_Eat_i;
	FunctGroupArray[WHS_id].EatTracers[7] = Whale_Small8_Eat_i;
	FunctGroupArray[WHS_id].EatTracers[8] = Whale_Small9_Eat_i;
	FunctGroupArray[WHS_id].EatTracers[9] = Whale_Small10_Eat_i;
}
