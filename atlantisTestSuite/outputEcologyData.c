
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <signal.h>
#include <math.h>
#include <time.h>
#include <sjwlib.h>
#include <netcdf.h>
#include "atbiology.h"

#include "atlantisutil.h"
#include "Cunit/Basic.h"
#include "atlantisTest.h"


void outputMigrateIOData(MSEBoxModel *bm, FILE *fp, int speciesIndex)
{
	int b, i;
	int param;

	printf("speciesIndex = %d\n",speciesIndex);
	for(param = 0; param < num_mig_param; param++)
	{
		b = (int)(bm->SP_prms[speciesIndex][num_migrate_id]); 

		for(i=0; i<b; i++)
		{
			fprintf(fp, "%d %s %d %d %d %f\n", 
					speciesIndex, 
					bm->spNAME[speciesIndex], 
					param, 
					b,
					adult_id, 
					MigrateIO[speciesIndex][adult_id][i][param]);

			fprintf(fp, "%d %s %d %d %d %f\n", 
					speciesIndex, 
					bm->spNAME[speciesIndex], 
					param, 
					b,
					juv_id, 
					MigrateIO[speciesIndex][juv_id][i][param]);
		}
	}
}


void checkEcologyData(MSEBoxModel *bm)
{
	int recreateFiles = TRUE;
	int b;
	int speciesIndex;
	int sp;
	int i, j,k;
	int ij;
	FILE *fp;
	int param;
	int species;
	int boxNumber;
	int prey;
	int pred;
	int paramID;
	int execTime;
	char fileName[] = "speciesParams.txt";
	char originalFileName[] = "/home/gor171/atlantis_orig/atlantisTestSuite/debug/speciesParams.txt";

	char vertFileName[] = "distribVertParams.txt";
	char originalVertFileName[] = "/home/gor171/atlantis_orig/atlantisTestSuite/debug/distribVertParams.txt";

	char dietAvalFileName[] = "dietAvalParams.txt";
	char orignDietAvalFileName[] = "/home/gor171/atlantis_orig/atlantisTestSuite/debug/dietAvalParams.txt";

	char migrationFileName[] = "migrationParams.txt";
	char originalMigrationFileName[] = "/home/gor171/atlantis_orig/atlantisTestSuite/debug/migrationParams.txt";

	char distribVERT_VERTICALFileName[] = "distribVERT_VERTICAL.txt";
	char originalDistribVERT_VERTICALFileName[] = "/home/gor171/atlantis_orig/atlantisTestSuite/debug/distribVERT_VERTICAL.txt";

	char biolFileName[] = "biolParams.txt";
	char originalBiolFileName[] = "/home/gor171/atlantis_orig/atlantisTestSuite/debug/biolParams.txt";

	char MiscBMFileName[] = "MiscBMParams.txt";
	char originalMiscBMFileName[] = "/home/gor171/atlantis_orig/atlantisTestSuite/debug/MiscBMParams.txt";

	printf("*********************************************************************\n");
	execTime = clock()/CLOCKS_PER_SEC;

	printf("execTime = %d\n", execTime);
	
	if(recreateFiles)
	{
		if ((fp = fopen(fileName, "w")) == NULL)
		{ 
		fprintf(stderr, "Cannot open species params output. \n");
		return -1;
		}

		//write out the parameters bm->SP_prms values.
		for(param = 0; param < tot_prms; param++)
		{
			for(species = 0; species < bm->K_num_tot_sp; species++)
			{
				fprintf(fp, "%d %d %s %f\n", param, species, bm->spNAME[species], bm->SP_prms[species][param]);
			}
		}

		fclose(fp);
	}

	// Check that this file is the same as the orginal file.
	CU_ASSERT(fileCompare(&fileName, &originalFileName) == 0);

	// Write out the bm->distribVERT values.

	if(recreateFiles)
	{
		if ((fp = fopen(vertFileName, "w")) == NULL)
		{ 
		fprintf(stderr, "Cannot open vert distribution params output. \n");
		return -1;
		}

		for(species = 0; species < bm->K_num_vert_sp; species++)
		{
			for(boxNumber = 0; boxNumber < bm->nbox; boxNumber++)
			{
				for(i = 0; i < 2; i++)
				{
					for(j = 0; j < 4; j++)
					{
						fprintf(fp, "%d %s %d %d %d %f\n", species, bm->spNAME[species], boxNumber, i, j,  bm->distribVERT[boxNumber][j][i][species]);
					}
				}	
			}	
		}

		fclose(fp);
	}

	// Check that this file is the same as the orginal file.
	CU_ASSERT(fileCompare(&vertFileName, &originalVertFileName) == 0);

	if(recreateFiles)
	{

		// Write out the diet avalibility data.
		if ((fp = fopen(dietAvalFileName, "w")) == NULL)
		{ 
		fprintf(stderr, "Cannot open diet avail params output. \n");
		return -1;
		}

		//write out the parameters bm->SP_prms values.

		for(species = 0; species < bm->K_num_tot_sp; species++)
		{
			for(i = 0; i < 2; i++)
			{
				for(j = 0; j < 2; j++)
				{
					for(prey=0; prey<bm->K_num_tot_sp; prey++)
					{
						fprintf(fp, "%d %s %d %d %d %f\n", 
							species, 
							bm->spNAME[species], 
							i, 
							j,
							prey, 
							bm->pSPVERTeat[species][prey][i][j]);
					}
				}	
			}	
		}

		fclose(fp);
	}

	// Check that this file is the same as the orginal file.
	CU_ASSERT(fileCompare(&dietAvalFileName, &orignDietAvalFileName) == 0);

	if(recreateFiles)
	{
		// Write out the migration data.

		if ((fp = fopen(migrationFileName, "w")) == NULL)
		{ 
		fprintf(stderr, "Cannot open migration params output. \n");
		return -1;
		}

		for(speciesIndex = 0; speciesIndex < bm->K_num_vert_sp; speciesIndex++)
		{
			outputMigrateIOData(bm, fp, speciesIndex);
		}
		outputMigrateIOData(bm, fp, CEPmigrate_id);
		outputMigrateIOData(bm, fp, PWNmigrate_id);
		fclose(fp);
	}

	// Check that this file is the same as the orginal file.
	CU_ASSERT(fileCompare(&migrationFileName, &originalMigrationFileName) == 0);
	
	if(recreateFiles)
	{

		if ((fp = fopen(distribVERT_VERTICALFileName, "w")) == NULL)
		{ 
		fprintf(stderr, "Cannot open distribVERT_VERTICALFileName params output. \n");
		return -1;
		}

		for(species = 0; species < bm->K_num_tot_sp; species++)
		{
			for(i = 0; i < 2; i++)
			{
				for(j = 0; j < 2; j++)
				{
					for(b=0; b<bm->wcnz; b++) 
					{
						fprintf(fp, "%d %s %d %d %d %f\n", 
							species, 
							bm->spNAME[species], 
							i, 
							j,
							b, 
							distribVERT_VERTICAL[i][b][j][speciesIndex]);
					}
				}
			}
		}
		
		fclose(fp);
	}
	// Check that this file is the same as the orginal file.
	CU_ASSERT(fileCompare(&distribVERT_VERTICALFileName, &originalDistribVERT_VERTICALFileName) == 0);


	if(recreateFiles)
	{
		// Write out misc bm data.
		if ((fp = fopen(MiscBMFileName, "w")) == NULL)
		{ 
		fprintf(stderr, "Cannot open MiscBMFileName params output. \n");
		return -1;
		}

		for(species = 0; species < bm->K_num_tot_sp; species++)
		{
			for(b=0; b<bm->wcnz; b++) 
			{
				fprintf(fp, "bm->recruit_hdistrib %d %s %d %f\n", 
					species, 
					bm->spNAME[species], 
					b, 
					bm->recruit_hdistrib[b][speciesIndex]);
			}
		}

		for(species = 0; species < bm->K_num_tot_sp; species++)
		{
			for(b=0; b<bm->nbox; b++) 
			{
				fprintf(fp, "bm->stock_struct %d %s %d %f\n", 
					species, 
					bm->spNAME[species], 
					b, 
					bm->stock_struct[b][speciesIndex]);
			}
		}

		for(species = 0; species < bm->K_num_tot_sp; species++)
		{
			for(b=0; b<bm->wcnz; b++)  
			{
				fprintf(fp, "bm->v_stock_struct %d %s %d %f\n", 
					species, 
					bm->spNAME[species], 
					b, 
					bm->v_stock_struct[b][speciesIndex]);
			}
		}

		for(species = 0; species < bm->K_num_tot_sp; species++)
		{
			for(b=0; b<bm->wcnz; b++)  
			{
				fprintf(fp, "bm->v_stock_struct %d %s %d %f\n", 
					species, 
					bm->spNAME[species], 
					b, 
					bm->v_stock_struct[b][speciesIndex]);
			}
		}

		for(species = 0; species <= BMLmove_id; species++)
		{
			for(i = 0; i < 4; i++)
			{
				for(b=0; b<bm->wcnz; b++)  
				{
					fprintf(fp, "bm->distribINVERT %d %d %d %f\n", 
						species,  
						b, 
						i,
						bm->distribINVERT[b][i][species]);
				}
			}
		}

		for(species = 0; species < bm->K_num_vert_sp; species++)
		{
			for(prey = 0; prey < Not_age_specific_id; prey++)
			{
				for(b=0; b<bm->K_num_cohorts; b++)  
				{
					fprintf(fp, "bm->pSPageeat %d %s %d %d %f\n", 
						species,  
						bm->spNAME[species], 
						b, 
						prey,
						bm->pSPageeat[species][b][prey]);
				}
			}

		}

		for(species = 0; species < bm->K_num_vert_sp; species++)
		{
			for(b=0; b<bm->K_num_cohorts; b++) 
			{
				fprintf(fp, "bm->C_spVERT %d %s %d %f\n", 
						species,  
						bm->spNAME[species], 
						b, 
						bm->C_spVERT[species][b]);
			}
		}

		for(species = 0; species < bm->K_num_vert_sp; species++)
		{
			for(b=0; b<bm->K_num_cohorts; b++) 
			{
				fprintf(fp, "bm->mum_spVERT %d %s %d %f\n", 
						species,  
						bm->spNAME[species], 
						b, 
						bm->mum_spVERT[species][b]);

			}
		}

		for(species = 0; species < bm->K_num_vert_sp; species++)
		{
			for(b=0; b<bm->K_num_cohorts; b++) 
			{
				fprintf(fp, "bm->FSPB %d %s %d %f\n", 
						species,  
						bm->spNAME[species], 
						b, 
						bm->FSPB[species][b]);
			}
		}

		for(species = 0; species < bm->K_num_vert_sp; species++)
		{
			for(b=0; b<4; b++) 
			{
				for(i = 0; i < 2; i++)
				{

					fprintf(fp, "bm->mS %d %s %d %d %f\n", 
						species,  
						bm->spNAME[species], 
						b, 
						i,
						bm->mS[species][b][i]);
				}
			}
		}
		for(b=0; b<bm->nbox; b++){
			for(k=0; k<3; k++){
				for(i=0; i<2; i++){
					for(species=0; species<bm->K_num_migout; species++){

						fprintf(fp, "MigIOBox %d %s %d %d %d %f\n", 
							species,  
							bm->spNAME[species], 
							i,
							k, 
							b,
							MigIOBox[b][k][i][species]);
					}
				}
			}
		}

		//(double ****)d_alloc4d(num_mig_param, 3, 2, nummigsp);

		for(species = 0; species < bm->K_num_vert_sp; species++)
		{
			for(b=0; b<bm->wcnz; b++) 
			{
				fprintf(fp, "recruit_vdistrib %d %s %d %f\n", 
					species, 
					bm->spNAME[species], 
					b, 
					recruit_vdistrib[b][species]);
			}
		}
		for(species = 0; species < bm->K_num_invmig; species++)
		{
			for(b=0; b<bm->wcnz; b++) 
			{
				for(i = 0; i < 2; i++)
				{
					fprintf(fp, "distribINVERT_VERTICAL %d %d %d %f\n", 
						species, 
						b, 
						i,
						distribINVERT_VERTICAL[i][b][species]);
				}
			}
		}

		for(species = 0; species < bm->K_num_vert_sp; species++)
		{
			for(b=0; b<bm->K_num_cohorts; b++) 
			{
				for(paramID = 0; paramID <= DEN_id; paramID++)
				{
					fprintf(fp, "KMIGa_i %d %s %d %d %f\n", 
						species, 
						bm->spNAME[species], 
						b, 
						paramID,
						KMIGa_i[species][b][paramID]);
				}
			}
		}


		// readinpopratio = (double ****)d_alloc4d(maxspage,ncohorts,nvertsp,nstock);
	
		for(sp=0; sp<bm->K_num_vert_sp; sp++){
			for(b=0; b<bm->K_num_cohorts; b++){
				for(i=0; i<bm->SP_prms[sp][AgeClassSize_id]; i++){
					/* Population age distributions */
					for(ij=0; ij<bm->nbox; ij++){
						for(k=0; k<bm->wcnz; k++){
							fprintf(fp, "boxVERTpopratio %d %s %d %d %d %d %f\n", 
							sp, 
							bm->spNAME[sp], 
							b, 
							ij,
							k,
							i,
							boxVERTpopratio[ij][k][sp][b][i] );

						}
					}
				}
			}
		}
		for(sp=0; sp<bm->K_num_vert_sp; sp++){
			for(b=0; b<bm->K_num_cohorts; b++){
				for(i=0; i<bm->SP_prms[sp][AgeClassSize_id]; i++){
				
					for(ij=0; ij<bm->SP_prms[sp][numstock_id]; ij++){
						fprintf(fp, "bm->tempVERTpopratio[ij][sp][b][i] %d %s %d %d %d %f\n", 
							sp, 
							bm->spNAME[sp], 
							b, 
							ij,
							i,
							bm->tempVERTpopratio[ij][sp][b][i] );
					}
				}
			}
		}
		for(sp=0; sp<bm->K_num_vert_sp; sp++)
		{
			
			for(b=0; b<bm->SP_prms[sp][numstock_id]; b++) 
			{
				fprintf(fp, "KDENR %d %s %d %f\n", 
						sp, 
						bm->spNAME[sp], 
						b, 
						KDENR[sp][b] );
			}
		}

		for(sp=0; sp<bm->K_num_vert_sp; sp++)
		{
			for(b=0; b<bm->SP_prms[sp][numstock_id]; b++) 
			{
				for(i = 0; i < 2; i++)
				{
					fprintf(fp, "pSTOCK %d %s %d %d %f\n", 
							sp, 
							bm->spNAME[sp], 
							b, 
							i,
							pSTOCK[sp][b][i] );
				}
			}
		}

		for(sp=0; sp<bm->K_num_vert_sp; sp++)
		{
			for(b=0; b<bm->SP_prms[sp][numstock_id]; b++) 
			{
				fprintf(fp, "recSTOCK %d %s %d %f\n", 
							sp, 
							bm->spNAME[sp], 
							b, 
							recSTOCK[sp][b] );
			}
		}


		for(sp=0; sp<bm->K_num_tot_sp; sp++){
			for(pred=0; pred<2; pred++){
				for(b=0; b<bm->K_num_cover_types; b++){
					fprintf(fp, "bm->HABITATlike %d %s %d %d %d\n", 
								sp, 
								bm->spNAME[sp], 
								b, 
								pred,
								bm->HABITATlike[sp][pred][b] );
				}
			}
		}


		fclose(fp);
	}
	
	// Check that this file is the same as the orginal file.
	CU_ASSERT(fileCompare(&MiscBMFileName, &originalMiscBMFileName) == 0);

	if(recreateFiles)
	{
		if ((fp = fopen(biolFileName, "w")) == NULL)
		{ 
		fprintf(stderr, "Cannot open biolFileName params output. \n");
		return -1;
		}

		fprintf(fp, "%s %d\n", "ecotest", bm->ecotest);
		fprintf(fp, "%s %d\n", "availflag", bm->do_availflag);
		fprintf(fp, "%s %d\n", "flagrandom", bm->flagrandom);
		fprintf(fp, "%s %d\n", "readin_popratio", readin_popratio);
		fprintf(fp, "%s %d\n", "flagresp", flagresp);
		fprintf(fp, "%s %d\n", "flagavgmig", bm->flagavgmig);
		fprintf(fp, "%s %d\n", "flagkdrop", flagkdrop);
		fprintf(fp, "%s %d\n", "flagbactstim", flagbactstim);

		fprintf(fp, "%s %d\n", "flagBOlim", flagBOlim);
		fprintf(fp, "%s %d\n", "flagBDlim", flagBDlim);
		fprintf(fp, "%s %d\n", "flagBGlim", flagBGlim);
		fprintf(fp, "%s %d\n", "flagBFlim", flagBFlim);

		fprintf(fp, "%s %d\n",  "flagtrackpops",bm->flagtrackpops);
		fprintf(fp, "%s %d\n",  "flagseason",bm->flagseason);
		fprintf(fp, "%s %d\n",   "flaglight",bm->flaglight);

		fprintf(fp, "%s %d\n",  "flaglightopt",bm->flaglightopt);
		fprintf(fp, "%s %d\n",  "flagmodeltemp",bm->flagmodeltemp);

		fprintf(fp, "%s %d\n",  "flagq10",bm->flagq10);
		fprintf(fp, "%s %d\n",  "O2case",bm->O2case);
		fprintf(fp, "%s %d\n",  "flagnut",bm->flagnut);
		fprintf(fp, "%s %d\n",  "flagmicro",bm->flagmicro);
		fprintf(fp, "%s %d\n",  "flagtempchange",bm->flagtempchange);
		fprintf(fp, "%s %d\n",   "flagsaltchange",bm->flagsaltchange);

		fprintf(fp, "%s %d\n",   "flagstarve",bm->flagstarve);
		fprintf(fp, "%s %d\n",   "flagdegrade",bm->flagdegrade);
		fprintf(fp, "%s %d\n",  "flagroc",bm->flagroc);

		fprintf(fp, "%s %d\n",  "flaghomog_sp",bm->flaghomog_sp);
		fprintf(fp, "%s %d\n",  "flagagestruct",bm->flagagestruct);
		fprintf(fp, "%s %d\n",  "flagsenesce",bm->flagsenesce);
		fprintf(fp, "%s %d\n",  "flagtsforcerecruit",bm->flagtsforcerecruit);

		fclose(fp);
	}
	// Check that this file is the same as the orginal file.
	CU_ASSERT(fileCompare(&biolFileName, &originalBiolFileName) == 0);
	}