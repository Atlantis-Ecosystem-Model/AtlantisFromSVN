
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <signal.h>
#include <math.h>
#include <time.h>
#include <sjwlib.h>
#include <netcdf.h>
#include "atbiology.h"
#include "regex.h"
#include "hash.h"
#include "regExUtil.h"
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

/*
	//int    n;                   /**< tracer number */
	///**@name
	// * These values are read and written by readBMEpiInfo() and
 //    * writeBMEpiInfo()
 //    */
	///*@{*/
 //   char   name[BMSLEN];     /**< Name of tracer netCDF variable */
 //   char   units[BMSLEN];    /**< Units for tracer */
 //   char   long_name[BMSLEN]; /**< Descriptive name for tracer */
	//int  dtype;				 /**< flag to indicate whether fisheries or general data type */
	//int  sumtype;		     /**< flag to indicate whether summary data type */
 //   int  inwc;	             /**< flag => exists in water, in water column */
 //   int  insed;	             /**< flag => exists in sediments, in sediment layer */
 //   double decay;	     /**< Decay rate */
 //   int  dissol;	     /**< flag => dissolved */
 //   int  partic;	     /**< flag => particulate */
	//int  flagid;		 /**< flag indicating whether sensitive group is active */
	///*@}*/

 //   /**@name
	// * The following values are only applicable to particulate
 //    * tracers (those which have the partic flag set)
 //    */
	///*@{*/
 //   int  passive;		 /**< flag indicating whether group is active or passive with
	//						regard to advection and movement with currents
	//						(1=passively advected, 2=actively move without advection) */
	//double svel;	     /**< Settling velocity */
 //   double xvel;	     /**< Extra "settling" velocity due to migration or
	//						nutrient limitation (from ERSEM formulations) */
 //   double psize;            /**< Particle size */
 //   double b_dens;           /**< Particle bulk density */
 //   double i_conc;           /**< Initial deposit concentration */
 //   double f_conc;           /**< Compacted deposit concentration */

void printTracer(MSEBoxModel *bm, FILE *fp, int index)
{
	fprintf(fp, "bm->tinfo[%d].n = %d\n", index, bm->tinfo[index].n);
	fprintf(fp, "bm->tinfo[%d].name = %s\n", index, bm->tinfo[index].name);
	fprintf(fp, "bm->tinfo[%d].units = %s\n", index, bm->tinfo[index].units);
	fprintf(fp, "bm->tinfo[%d].long_name = %s\n", index, bm->tinfo[index].long_name);
	fprintf(fp, "bm->tinfo[%d].dtype = %d\n", index, bm->tinfo[index].dtype);
	fprintf(fp, "bm->tinfo[%d].sumtype = %d\n", index, bm->tinfo[index].sumtype);
	fprintf(fp, "bm->tinfo[%d].inwc = %d\n", index, bm->tinfo[index].inwc);
	fprintf(fp, "bm->tinfo[%d].insed = %d\n", index, bm->tinfo[index].insed);
	fprintf(fp, "bm->tinfo[%d].decay = %f\n", index, bm->tinfo[index].decay);
	fprintf(fp, "bm->tinfo[%d].dissol = %d\n", index, bm->tinfo[index].dissol);
	fprintf(fp, "bm->tinfo[%d].partic = %d\n", index, bm->tinfo[index].partic);
	fprintf(fp, "bm->tinfo[%d].flagid = %d\n", index, bm->tinfo[index].flagid);
	fprintf(fp, "bm->tinfo[%d].passive = %d\n", index, bm->tinfo[index].passive);

	fprintf(fp, "bm->tinfo[%d].svel = %f\n", index, bm->tinfo[index].svel);
	fprintf(fp, "bm->tinfo[%d].xvel = %f\n", index, bm->tinfo[index].xvel);
	fprintf(fp, "bm->tinfo[%d].psize = %f\n", index, bm->tinfo[index].psize);
	fprintf(fp, "bm->tinfo[%d].b_dens = %f\n", index, bm->tinfo[index].b_dens);
	fprintf(fp, "bm->tinfo[%d].i_conc = %f\n", index, bm->tinfo[index].i_conc);
	fprintf(fp, "bm->tinfo[%d].f_conc = %f\n", index, bm->tinfo[index].f_conc);
}

void checkEcologyData(MSEBoxModel *bm){

	int recreateFiles = TRUE;
	int b;
	int speciesIndex;
	int sp;
	int i, j,k;
	int ij;
	FILE *fp;
	int param;
	int species;
	int boxNumber;int prey;	int pred;
	int paramID;
	int execTime;
	char fileName[] = "speciesParams.txt";
	char originalFileName[] = "C:\\atlantisOutputFiles\\speciesParams.txt";

	char vertFileName[] = "distribVertParams.txt";
	char originalVertFileName[] = "C:\\atlantisOutputFiles\\distribVertParams.txt";

	char dietAvalFileName[] = "dietAvalParams.txt";
	char orignDietAvalFileName[] = "C:\\atlantisOutputFiles\\dietAvalParams.txt";

	char migrationFileName[] = "migrationParams.txt";
	char originalMigrationFileName[] = "C:\\atlantisOutputFiles\\migrationParams.txt";

	char distribVERT_VERTICALFileName[] = "distribVERT_VERTICAL.txt";
	char originalDistribVERT_VERTICALFileName[] = "C:\\atlantisOutputFiles\\distribVERT_VERTICAL.txt";

	char biolFileName[] = "biolParams.txt";
	char originalBiolFileName[] = "C:\\atlantisOutputFiles\\biolParams.txt";

	char MiscBMFileName[] = "MiscBMParams.txt";
	char originalMiscBMFileName[] = "C:\\atlantisOutputFiles\\MiscBMParams.txt";

	char TracerFileName[] = "TracerParams.txt";
	char originalTracerFileName[] = "C:\\atlantisOutputFiles\\TracerParams.txt";

	int nlayer = bm->wcnz;
	int ncells = bm->nbox;
	int ntotsp = bm->K_num_tot_sp;
	int nvertsp = bm->K_num_vert_sp;
	int ncohorts = bm->K_num_cohorts;
	int nstock = bm->K_num_stocks_per_sp;
	int ninvmig, ninvcohort, nummigsp, nprey;
	int totalNumberVars,  totalNumberDiagVars,  totalNumberDynVars;

	totalNumberVars = 2*numwcvar+numepivar+numdiagvar+numfstatvar;
	totalNumberDynVars = 2*numwcvar+numepivar;
	totalNumberDiagVars = numdiagvar+numfstatvar;

	ninvmig = bm->K_num_invmig;
	ninvcohort = bm->K_num_invcohorts;
	nummigsp = bm->K_num_vert_sp + K_num_migrating_inverts;
	nprey = nprey_id;   // Number of Invertebrate prey + detritus and availfish

	if(recreateFiles)
	{
		if ((fp = fopen(fileName, "w")) == NULL)
		{
		fprintf(stderr, "Cannot open species params output. \n");
		return;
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
		return;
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
		return;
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
		return;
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
		return ;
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

		//spMinMax = AllocInit2DArrayInt(4, nvertsp, 0.0);
		output2DArrayInt( fp, spMinMax, 4, nvertsp, "spMinMax");

		//recover_help = AllocInit2DArrayInt(2,nvertsp, 0.0);
		output2DArrayInt( fp, recover_help, 2,nvertsp, "recover_help");

		//COVERid = (int *)i_alloc1d(K_num_cover_sp);
		output1DArrayInt( fp, COVERid, K_num_cover_sp, "COVERid");


		//MIGRATEid = AllocInit1DArrayInt(nummigsp, 0.0);
		output1DArrayInt( fp, MIGRATEid, nummigsp, "MIGRATEid");

		//Fluxflag = (int *)i_alloc1d(totalNumberDynVars);
		output1DArrayInt( fp, Fluxflag, totalNumberDynVars, "Fluxflag");

		//Tolflag = (int *)i_alloc1d(totalNumberDynVars);
		output1DArrayInt( fp, Tolflag, totalNumberDynVars, "Tolflag");

		//Bioflag = (int *)i_alloc1d(totalNumberDynVars);
		output1DArrayInt( fp, Bioflag, totalNumberDynVars, "Bioflag");

		//Activeflag = (int *)i_alloc1d(totalNumberDynVars);
		output1DArrayInt( fp, Activeflag, totalNumberDynVars, "Activeflag");

		//DiagFluxflag = (int *)i_alloc1d(totalNumberDiagVars);
		output1DArrayInt( fp, DiagFluxflag, totalNumberDynVars, "DiagFluxflag");

		//DiagTolflag = (int *)i_alloc1d(totalNumberDiagVars);
		output1DArrayInt( fp, DiagTolflag, totalNumberDynVars, "DiagTolflag");

		//DiagBioflag = (int *)i_alloc1d(totalNumberDiagVars);
		output1DArrayInt( fp, DiagBioflag, totalNumberDynVars, "DiagBioflag");

		//DiagActiveflag = (int *)i_alloc1d(totalNumberDiagVars);
		output1DArrayInt( fp, DiagActiveflag, totalNumberDynVars, "DiagActiveflag");

		//Activeflag = (int *)i_alloc1d(totalNumberDynVars);
		output1DArrayInt( fp, Activeflag, totalNumberDynVars, "Activeflag");

		//BEDchange = (double ***)d_alloc3d(3, BEDchange_max_num, K_num_sed_type);
		output3DArray( fp, BEDchange, 3, BEDchange_max_num, K_num_sed_type, "BEDchange");

		//cover2guild = (int *)i_alloc1d(K_num_cover_sp);
		output1DArrayInt( fp, cover2guild, K_num_cover_sp, "cover2guild");

		//epiPREYid = AllocInit1DArrayInt(K_num_epi_prey, 0.0);
		output1DArrayInt( fp, epiPREYid, K_num_epi_prey, "epiPREYid");
		
		//epiSPnid2guild = epiSPnid2guild = (int *)i_alloc1d(K_num_epi_prey);
		output1DArrayInt( fp, epiSPnid2guild, K_num_epi_prey, "epiSPnid2guild");

		//init_stock_struct_prop = AllocInit3DArrayDouble(nstock, ncohorts, nvertsp, 0.0);
		output3DArray( fp, init_stock_struct_prop, nstock, ncohorts, nvertsp, "init_stock_struct_prop");

		//initVERTinfo = AllocInit3DArrayDouble(3, ncohorts, nvertsp, 0.0);
		output3DArray( fp, initVERTinfo, 3, ncohorts, nvertsp, "initVERTinfo");

		//INVpopratio = (double ***)d_alloc3d(2,ninvcohort,K_num_inv_aging);
		output3DArray( fp, INVpopratio, 2,ninvcohort,K_num_inv_aging, "INVpopratio");

		//MOVEid = AllocInit1DArrayInt(K_num_inv_move, 0.0);
		output1DArrayInt( fp, MOVEid, K_num_inv_move, "MOVEid");

		//Migration = AllocInit4DArrayDouble(3, ncohorts, 3, nummigsp, 0.0);
		output4DArray( fp, Migration, 3, ncohorts, 3, nummigsp, "Migration");

		//Schange = (double **)d_alloc2d(3, Schange_max_num);
		output2DArray( fp, Schange, 3, Schange_max_num, "Schange");

		//sizeMinMax = AllocInit1DArrayDouble(4, 0.0);
		output1DArray( fp, sizeMinMax, 4, "sizeMinMax");

		//spAGE_PREYid = (int *)i_alloc1d(nprey);
		output1DArrayInt( fp, spAGE_PREYid, nprey, "spAGE_PREYid");

		//spPREYid = (int *)i_alloc1d(nprey);
		output1DArrayInt( fp, spPREYid, nprey, "spPREYid");

		//Tchange = (double **)d_alloc2d(3, Tchange_max_num);
		output2DArray( fp, Tchange, 3, Tchange_max_num, "Tchange");

		//totden = AllocInit2DArrayDouble(ncohorts, nvertsp, 0.0);
		output2DArray( fp, totden, ncohorts, nvertsp, "totden");

		//tot_SSB = (double *)d_alloc1d(ntotsp+1);
		output1DArray( fp, tot_SSB, ntotsp+1, "tot_SSB");

		//tot_yoy = (double **)d_alloc2d(nstock, nvertsp);
		output2DArray( fp, tot_yoy, nstock, nvertsp, "tot_yoy");

		//Vchange = (double ***)d_alloc3d(2, bm->wcnz, Vchange_max_num);
		output3DArray( fp, Vchange, 2, bm->wcnz, Vchange_max_num, "Vchange");


		//bm->pSPFCeat = AllocInit4DArrayDouble(2,2,bm->K_num_tot_sp,bm->K_num_tot_sp, 0.0);
		output4DArray( fp, bm->pSPFCeat, 2,2,bm->K_num_tot_sp,bm->K_num_tot_sp, "bm->pSPFCeat");

		//readytospawn = AllocInit1DArrayInt(nvertsp, 0.0);
		output1DArrayInt( fp, readytospawn, nvertsp, "readytospawn");

		//bm->totinitpop = AllocInit1DArrayDouble(bm->K_num_tot_sp+1, 0.0);  // The +1 is for DIN
		output1DArray( fp, bm->totinitpop, bm->K_num_tot_sp+1, "bm->totinitpop");

		//VERTabund_check = AllocInit2DArrayDouble(ncohorts, nvertsp, 0.0);
		output2DArray( fp, VERTabund_check, ncohorts, nvertsp, "VERTabund_check");

		printf("bm->smallID = %d\n",bm->smallID);
		printf("bm->smallsize = %f\n", bm->smallsize);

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

		fprintf(fp, "%s %d\n", "flagtrecruitdistrib", flagtrecruitdistrib);
		fprintf(fp, "%s %d\n", "bm->flaghabdepend", bm->flaghabdepend);
		fprintf(fp, "%s %d\n", "bm->flagtempdepend", bm->flagtempdepend);

		fprintf(fp, "%s %d\n", "bm->K_num_migout" , bm->K_num_migout);


		fprintf(fp, "%s %f\n", "Enviro_turb", Enviro_turb);
		fprintf(fp, "%s %f\n", "K_TUR", K_TUR); 
		fprintf(fp, "%s %f\n", "KTUR_BC", KTUR_BC);
		fprintf(fp, "%s %f\n", "KTUR_BD", KTUR_BD); 
		fprintf(fp, "%s %f\n", "KTUR_BMS", KTUR_BMS ); 
		fprintf(fp, "%s %f\n", "KTUR_BML", KTUR_BML); 
		fprintf(fp, "%s %f\n", "KTUR_BMD", KTUR_BMD);
		fprintf(fp, "%s %f\n", "KTUR_BG", KTUR_BG);
		fprintf(fp, "%s %f\n", "K_TUR_DEP", K_TUR_DEP); 
		fprintf(fp, "%s %f\n", "K_MAX_TUR", K_MAX_TUR);


		fprintf(fp, "%s %f\n", "K_IRR", K_IRR);
		fprintf(fp, "%s %f\n", "KIRR_BC", KIRR_BC); 
		fprintf(fp, "%s %f\n", "KIRR_BD", KIRR_BD); 
		fprintf(fp, "%s %f\n", "KIRR_BO", KIRR_BO ); 
		fprintf(fp, "%s %f\n", "K_MAX_IRR", K_MAX_IRR); 
		fprintf(fp, "%s %f\n", "K_MIN_IRR", K_MIN_IRR);


		fprintf(fp, "%s %f\n", "r_DC_T15", r_DC_T15); 
		fprintf(fp, "%s %f\n", "r_DL_T15", r_DL_T15); 
		fprintf(fp, "%s %f\n", "r_DR_T15", r_DR_T15); 
		fprintf(fp, "%s %f\n", "r_DON_T15", r_DON_T15); 
		fprintf(fp, "%s %f\n", "r_DSi_T15", r_DSi_T15);

		fprintf(fp, "%s %f\n", "FDR_DC", FDR_DC);
		fprintf(fp, "%s %f\n", "FDR_DL", FDR_DL);
		fprintf(fp, "%s %f\n", "FDON_D", FDON_D);

		/* Nitrification and denitrification */
		fprintf(fp, "%s %f\n", "R_0_T15", R_0_T15);
		fprintf(fp, "%s %f\n", "R_D_T15", R_D_T15);

		fprintf(fp, "%s %f\n", "Dmax", Dmax);

		fprintf(fp, "%s %f\n", "K_nit_T15", K_nit_T15);
		fprintf(fp, "%s %f\n", "K_conc", K_conc);

		/* Adsorption */
		fprintf(fp, "%s %f\n", "p_NH_anad", p_NH_anad);

		/* Redfield */
		fprintf(fp, "%s %f\n", "X_ON", X_ON);
		fprintf(fp, "%s %f\n", "bm->X_CN", bm->X_CN);
		fprintf(fp, "%s %f\n", "X_CHLN", X_CHLN);
		fprintf(fp, "%s %f\n", "X_SiN", X_SiN);
		fprintf(fp, "%s %f\n", "X_FeN", X_FeN);

		fprintf(fp, "%s %f\n", "k_wetdry", k_wetdry);

		/* Light penetration through the water column. Note that the coastal-ocean split
		depth is multipled by -1 as depths must be negative and program reads in positives */
		fprintf(fp, "%s %f\n", "k_w_cdepth", k_w_cdepth);
		fprintf(fp, "%s %f\n", "k_w_depth", k_w_depth);
		fprintf(fp, "%s %f\n", "k_w_deep", k_w_deep);
		fprintf(fp, "%s %f\n", "k_w_shallow", k_w_shallow);
		fprintf(fp, "%s %f\n", "k_PN", k_PN);
		fprintf(fp, "%s %f\n", "k_DON", k_DON);
		fprintf(fp, "%s %f\n", "k_DL", k_DL);
		fprintf(fp, "%s %f\n", "k_IS", k_IS);
		fprintf(fp, "%s %f\n", "KIOP_min", KIOP_min);
		fprintf(fp, "%s %f\n", "KIOP_shift", KIOP_shift);
		fprintf(fp, "%s %f\n", "KI_avail", KI_avail);
		fprintf(fp, "%s %f\n", "K_addepth", K_addepth);

		/* Temperature effects */
		fprintf(fp, "%s %f\n", "Q10", Q10);

		fprintf(fp, "%s %d\n", "Tchange_max_num ", Tchange_max_num );
		fprintf(fp, "%s %d\n", "Schange_max_num ", Schange_max_num );
		
		fprintf(fp, "%s %f\n", "RelTol", RelTol);
		fprintf(fp, "%s %f\n", "Flux_tol", Flux_tol);
		fprintf(fp, "%s %f\n", "bm->min_pool", bm->min_pool);
		fprintf(fp, "%s %f\n", "bm->min_dens", bm->min_dens);

		fprintf(fp, "%s %f\n", "mum_PL_T15", mum_PL_T15);
		fprintf(fp, "%s %f\n", "mum_PS_T15", mum_PS_T15);
		fprintf(fp, "%s %f\n", "mum_DF_T15", mum_DF_T15);
		fprintf(fp, "%s %f\n", "mum_MA_T15", mum_MA_T15);
		fprintf(fp, "%s %f\n", "mum_SG_T15", mum_SG_T15);
		fprintf(fp, "%s %f\n", "mum_MB_T15", mum_MB_T15);

		fprintf(fp, "%s %f\n", "MB_wc", MB_wc);

		fprintf(fp, "%s %f\n", "KI_PL_T15", KI_PL_T15);
		fprintf(fp, "%s %f\n", "KI_PS_T15", KI_PS_T15);
		fprintf(fp, "%s %f\n", "KI_DF_T15", KI_DF_T15);
		fprintf(fp, "%s %f\n", "KI_MA_T15", KI_MA_T15);
		fprintf(fp, "%s %f\n", "KI_SG_T15", KI_SG_T15);
		fprintf(fp, "%s %f\n", "KI_MB_T15", KI_MB_T15);


		fprintf(fp, "%s %f\n", "bm->eddy_scale", bm->eddy_scale);
		
		/* Primary producer nutrient requirements */
		fprintf(fp, "%s %f\n", "KN_PL", KN_PL);
		fprintf(fp, "%s %f\n", "KN_PS", KN_PS);
		fprintf(fp, "%s %f\n", "KN_DF", KN_DF);
		fprintf(fp, "%s %f\n", "KN_MA", KN_MA);
		fprintf(fp, "%s %f\n", "KN_SG", KN_SG);
		fprintf(fp, "%s %f\n", "KN_MB", KN_MB);
		
	
		fprintf(fp, "%s %f\n", "KS_PL", KS_PL);
		fprintf(fp, "%s %f\n", "KS_PS", KS_PS);
		fprintf(fp, "%s %f\n", "KS_DF", KS_DF);
		fprintf(fp, "%s %f\n", "KS_MB", KS_MB);

		fprintf(fp, "%s %f\n", "KF_PL", KF_PL);
		fprintf(fp, "%s %f\n", "KF_PS", KF_PS);
		fprintf(fp, "%s %f\n", "KF_DF", KF_DF);
		fprintf(fp, "%s %f\n", "KF_MB", KF_MB);
	
		fprintf(fp, "%s %f\n", "KN_BB", KN_BB);
		
	/* Bacterial population parameters (how much bacterial biomass detritus can support) */
		fprintf(fp, "%s %f\n", "XPB_DL", XPB_DL);
		fprintf(fp, "%s %f\n", "XBB_DL", XBB_DL);

		fprintf(fp, "%s %f\n", "XPB_DR", XPB_DR);
		fprintf(fp, "%s %f\n", "XBB_DR", XBB_DR);

		fprintf(fp, "%s %f\n", "k_PB", k_PB);
		fprintf(fp, "%s %f\n", "k_BB", k_BB);

		fprintf(fp, "%s %f\n", "BBthresh", BBthresh);
		fprintf(fp, "%s %f\n", "BBdamp", BBdamp);

		fprintf(fp, "%s %f\n", "MAmax", MAmax);
		fprintf(fp, "%s %f\n", "SGmax", SGmax);
		fprintf(fp, "%s %f\n", "MBmax", MBmax);

		fprintf(fp, "%s %f\n", "BGmax", BGmax);
		fprintf(fp, "%s %f\n", "BDmax", BDmax);
		fprintf(fp, "%s %f\n", "BOmax", BOmax);

		fprintf(fp, "%s %f\n", "BFSmax", BFSmax);
		fprintf(fp, "%s %f\n", "BFFmax", BFFmax);
		fprintf(fp, "%s %f\n", "BFDmax", BFDmax);

		fprintf(fp, "%s %f\n", "BFS_low", BFS_low);
		fprintf(fp, "%s %f\n", "BFS_sat", BFS_sat);
		fprintf(fp, "%s %f\n", "BFSthresh", BFSthresh);

		fprintf(fp, "%s %f\n", "BFD_low", BFD_low);
		fprintf(fp, "%s %f\n", "BFD_sat", BFD_sat);
		fprintf(fp, "%s %f\n", "BFDthresh", BFDthresh);

		fprintf(fp, "%s %f\n", "BFF_low", BFF_low);
		fprintf(fp, "%s %f\n", "BFF_sat", BFF_sat);
		fprintf(fp, "%s %f\n", "BFFthresh", BFFthresh);


		fprintf(fp, "%s %f\n", "Bmindepth", Bmindepth);
		fprintf(fp, "%s %f\n", "Bmaxdepth", Bmaxdepth);

		fprintf(fp, "%s %f\n", "REEFchange_max_num", REEFchange_max_num);
		fprintf(fp, "%s %f\n", "FLATchange_max_num", FLATchange_max_num);
		fprintf(fp, "%s %f\n", "SOFTchange_max_num", SOFTchange_max_num);

		fprintf(fp, "%s %f\n", "roc_wgt", roc_wgt);
		fprintf(fp, "%s %f\n", "k_roc_food", k_roc_food);

		fprintf(fp, "%s %f\n", "k_migslow", k_migslow);

		fprintf(fp, "%s %f\n", "X_RS", X_RS);
		fprintf(fp, "%s %f\n", "Kthresh1", Kthresh1);
		fprintf(fp, "%s %f\n", "Kthresh2", Kthresh2);
		fprintf(fp, "%s %f\n", "KHTD", KHTD);
		fprintf(fp, "%s %f\n", "KHTI", KHTI);

		fprintf(fp, "%s %d\n", "bm->p_BFDsplit", bm->p_BFDsplit);
		fprintf(fp, "%s %d\n", "bm->p_BMDsplit", bm->p_BMDsplit);

	
		fprintf(fp, "%s %f\n", "p_linePIN", p_linePIN);
		fprintf(fp, "%s %f\n", "p_netPIN", p_netPIN);
		fprintf(fp, "%s %f\n", "p_trawlPIN", p_trawlPIN);
		fprintf(fp, "%s %f\n", "p_mtrawlPIN", p_mtrawlPIN);

		fprintf(fp, "%s %f\n", "p_lineWHT", p_lineWHT);
		fprintf(fp, "%s %f\n", "p_lineWHS", p_lineWHS);


		fprintf(fp, "%s %f\n", "p_BBfish", p_BBfish);
		fprintf(fp, "%s %f\n", "p_BBben", p_BBben);
		fprintf(fp, "%s %f\n", "p_PBwc", p_PBwc);
		fprintf(fp, "%s %f\n", "p_PBben", p_PBben);


		fprintf(fp, "%s %f\n", "KLP_fish", KLP_fish);
		fprintf(fp, "%s %f\n", "KLP_deepfish", KLP_deepfish);
		fprintf(fp, "%s %f\n", "KLP_otherfish", KLP_otherfish);
		fprintf(fp, "%s %f\n", "KLP_tuna", KLP_tuna);
		fprintf(fp, "%s %f\n", "KLP_shark", KLP_shark);
		fprintf(fp, "%s %f\n", "KLP_bird", KLP_bird);
		fprintf(fp, "%s %f\n", "KLP_baleen", KLP_baleen);
		fprintf(fp, "%s %f\n", "KLP_whale", KLP_whale);
		fprintf(fp, "%s %f\n", "KLP_mammal", KLP_mammal);
		fprintf(fp, "%s %f\n", "KLP_CEP", KLP_CEP);
		fprintf(fp, "%s %f\n", "KLP_ZG", KLP_ZG);

		fprintf(fp, "%s %f\n", "KUP_fish", KUP_fish);
		fprintf(fp, "%s %f\n", "KUP_deepfish", KUP_deepfish);
		fprintf(fp, "%s %f\n", "KUP_otherfish", KUP_otherfish);
		fprintf(fp, "%s %f\n", "KUP_shark", KUP_shark);
		fprintf(fp, "%s %f\n", "KUP_bird", KUP_bird);
		fprintf(fp, "%s %f\n", "KUP_baleen", KUP_baleen);
		fprintf(fp, "%s %f\n", "KUP_whale", KUP_whale);
		fprintf(fp, "%s %f\n", "KUP_mammal", KUP_mammal);
		fprintf(fp, "%s %f\n", "KUP_CEP", KUP_CEP);
		fprintf(fp, "%s %f\n", "KUP_ZG", KUP_ZG);

		fprintf(fp, "%s %f\n", "bm->CEP_sn", bm->CEP_sn);
		fprintf(fp, "%s %f\n", "bm->jCEP_sn", bm->jCEP_sn);
		fprintf(fp, "%s %f\n", "bm->ZG_sn", bm->ZG_sn);
		fprintf(fp, "%s %f\n", "bm->BML_sn", bm->BML_sn);
		fprintf(fp, "%s %f\n", "bm->BMS_sn", bm->BMS_sn);
		fprintf(fp, "%s %f\n", "bm->BMD_sn", bm->BMD_sn);
		fprintf(fp, "%s %f\n", "bm->PWN_sn", bm->PWN_sn);
		fprintf(fp, "%s %f\n", "bm->jPWN_sn", bm->jPWN_sn);


		fprintf(fp, "%s %f\n", "k_trans", k_trans);
		fprintf(fp, "%s %f\n", "k_refDL", k_refDL);
		fprintf(fp, "%s %f\n", "k_refDR", k_refDR);
		fprintf(fp, "%s %f\n", "k_refsDL", k_refsDL);


		fprintf(fp, "%s %f\n", "C_DF_T15", C_DF_T15);
		fprintf(fp, "%s %f\n", "C_ZG_T15", C_ZG_T15);
		fprintf(fp, "%s %f\n", "C_ZL_T15", C_ZL_T15);
		fprintf(fp, "%s %f\n", "C_ZM_T15", C_ZM_T15);
		fprintf(fp, "%s %f\n", "C_ZS_T15", C_ZS_T15);
		fprintf(fp, "%s %f\n", "C_BFS_T15", C_BFS_T15);
		fprintf(fp, "%s %f\n", "C_BFD_T15", C_BFD_T15);
		fprintf(fp, "%s %f\n", "C_BFF_T15", C_BFF_T15);
		fprintf(fp, "%s %f\n", "C_BD_T15", C_BD_T15);
		fprintf(fp, "%s %f\n", "C_BC_T15", C_BC_T15);
		fprintf(fp, "%s %f\n", "C_BG_T15", C_BG_T15);
		fprintf(fp, "%s %f\n", "C_BMS_T15", C_BMS_T15);
		fprintf(fp, "%s %f\n", "C_BML_T15", C_BML_T15);
		fprintf(fp, "%s %f\n", "C_BMD_T15", C_BMD_T15);
		fprintf(fp, "%s %f\n", "C_BO_T15", C_BO_T15);
		fprintf(fp, "%s %f\n", "C_CEP_T15", C_CEP_T15);
		fprintf(fp, "%s %f\n", "C_jCEP_T15", C_jCEP_T15);
		fprintf(fp, "%s %f\n", "C_PWN_T15", C_PWN_T15);
		fprintf(fp, "%s %f\n", "C_jPWN_T15", C_jPWN_T15);

		fprintf(fp, "%s %f\n", "mum_DF_T15", mum_DF_T15);
		fprintf(fp, "%s %f\n", "mum_ZG_T15", mum_ZG_T15);
		fprintf(fp, "%s %f\n", "mum_ZL_T15", mum_ZL_T15);
		fprintf(fp, "%s %f\n", "mum_ZM_T15", mum_ZM_T15);
		fprintf(fp, "%s %f\n", "mum_ZS_T15", mum_ZS_T15);
		fprintf(fp, "%s %f\n", "mum_BFS_T15", mum_BFS_T15);
		fprintf(fp, "%s %f\n", "mum_BFD_T15", mum_BFD_T15);
		fprintf(fp, "%s %f\n", "mum_BFF_T15", mum_BFF_T15);
		fprintf(fp, "%s %f\n", "mum_BD_T15", mum_BD_T15);
		fprintf(fp, "%s %f\n", "mum_BC_T15", mum_BC_T15);
		fprintf(fp, "%s %f\n", "mum_BG_T15", mum_BG_T15);
		fprintf(fp, "%s %f\n", "mum_BMS_T15", mum_BMS_T15);
		fprintf(fp, "%s %f\n", "mum_BML_T15", mum_BML_T15);
		fprintf(fp, "%s %f\n", "mum_BMD_T15", mum_BMD_T15);
		fprintf(fp, "%s %f\n", "mum_BO_T15", mum_BO_T15);
		fprintf(fp, "%s %f\n", "mum_CEP_T15", mum_CEP_T15);
		fprintf(fp, "%s %f\n", "mum_jCEP_T15", mum_jCEP_T15);
		fprintf(fp, "%s %f\n", "mum_PWN_T15", mum_PWN_T15);
		fprintf(fp, "%s %f\n", "mum_jPWN_T15", mum_jPWN_T15);
/*
		fprintf(fp, "%s %f\n", "KL_DF_T15", KL_DF_T15);
		fprintf(fp, "%s %f\n", "KL_ZG_T15", KL_ZG_T15);
		fprintf(fp, "%s %f\n", "KL_ZL_T15", KL_ZL_T15);
		fprintf(fp, "%s %f\n", "KL_ZM_T15", KL_ZM_T15);
		fprintf(fp, "%s %f\n", "KL_ZS_T15", KL_ZS_T15);
		fprintf(fp, "%s %f\n", "KL_BFS_T15", KL_BFS_T15);
		fprintf(fp, "%s %f\n", "KL_BFD_T15", KL_BFD_T15);
		fprintf(fp, "%s %f\n", "KL_BFF_T15", KL_BFF_T15);
		fprintf(fp, "%s %f\n", "KL_BD_T15", KL_BD_T15);
		fprintf(fp, "%s %f\n", "KL_BC_T15", KL_BC_T15);
		fprintf(fp, "%s %f\n", "KL_BG_T15", KL_BG_T15);
		fprintf(fp, "%s %f\n", "KL_BMS_T15", KL_BMS_T15);
		fprintf(fp, "%s %f\n", "KL_BML_T15", KL_BML_T15);
		fprintf(fp, "%s %f\n", "KL_BMD_T15", KL_BMD_T15);
		fprintf(fp, "%s %f\n", "KL_BO_T15", KL_BO_T15);
		fprintf(fp, "%s %f\n", "KL_CEP_T15", KL_CEP_T15);
		fprintf(fp, "%s %f\n", "KL_jCEP_T15", KL_jCEP_T15);
		fprintf(fp, "%s %f\n", "KL_PWN_T15", KL_PWN_T15);
		fprintf(fp, "%s %f\n", "KL_jPWN_T15", KL_jPWN_T15);

		fprintf(fp, "%s %f\n", "KU_DF_T15", KU_DF_T15);
		fprintf(fp, "%s %f\n", "KU_ZG_T15", KU_ZG_T15);
		fprintf(fp, "%s %f\n", "KU_ZL_T15", KU_ZL_T15);
		fprintf(fp, "%s %f\n", "KU_ZM_T15", KU_ZM_T15);
		fprintf(fp, "%s %f\n", "KU_ZS_T15", KU_ZS_T15);
		fprintf(fp, "%s %f\n", "KU_BFS_T15", KU_BFS_T15);
		fprintf(fp, "%s %f\n", "KU_BFD_T15", KU_BFD_T15);
		fprintf(fp, "%s %f\n", "KU_BFF_T15", KU_BFF_T15);
		fprintf(fp, "%s %f\n", "KU_BD_T15", KU_BD_T15);
		fprintf(fp, "%s %f\n", "KU_BC_T15", KU_BC_T15);
		fprintf(fp, "%s %f\n", "KU_BG_T15", KU_BG_T15);
		fprintf(fp, "%s %f\n", "KU_BMS_T15", KU_BMS_T15);
		fprintf(fp, "%s %f\n", "KU_BML_T15", KU_BML_T15);
		fprintf(fp, "%s %f\n", "KU_BMD_T15", KU_BMD_T15);
		fprintf(fp, "%s %f\n", "KU_BO_T15", KU_BO_T15);
		fprintf(fp, "%s %f\n", "KU_CEP_T15", KU_CEP_T15);
		fprintf(fp, "%s %f\n", "KU_jCEP_T15", KU_jCEP_T15);
		fprintf(fp, "%s %f\n", "KU_PWN_T15", KU_PWN_T15);
		fprintf(fp, "%s %f\n", "KU_jPWN_T15", KU_jPWN_T15);

		fprintf(fp, "%s %f\n", "vl_DF", vl_DF);
		fprintf(fp, "%s %f\n", "vl_ZG", vl_ZG);
		fprintf(fp, "%s %f\n", "vl_ZL", vl_ZL);
		fprintf(fp, "%s %f\n", "vl_ZM", vl_ZM);
		fprintf(fp, "%s %f\n", "vl_ZS", vl_ZS);
		fprintf(fp, "%s %f\n", "vl_BFS", vl_BFS);
		fprintf(fp, "%s %f\n", "vl_BFD", vl_BFD);
		fprintf(fp, "%s %f\n", "vl_BFF", vl_BFF);
		fprintf(fp, "%s %f\n", "vl_BD", vl_BD);
		fprintf(fp, "%s %f\n", "vl_BC", vl_BC);
		fprintf(fp, "%s %f\n", "vl_BG", vl_BG);
		fprintf(fp, "%s %f\n", "vl_BMS", vl_BMS);
		fprintf(fp, "%s %f\n", "vl_BML", vl_BML);
		fprintf(fp, "%s %f\n", "vl_BMD", vl_BMD);
		fprintf(fp, "%s %f\n", "vl_BO", vl_BO);
		fprintf(fp, "%s %f\n", "vl_CEP", vl_CEP);
		fprintf(fp, "%s %f\n", "vl_jCEP", vl_jCEP);
		fprintf(fp, "%s %f\n", "vl_PWN", vl_PWN);
		fprintf(fp, "%s %f\n", "vl_jPWN", vl_jPWN);

		fprintf(fp, "%s %f\n", "ht_DF", ht_DF);
		fprintf(fp, "%s %f\n", "ht_ZG", ht_ZG);
		fprintf(fp, "%s %f\n", "ht_ZL", ht_ZL);
		fprintf(fp, "%s %f\n", "ht_ZM", ht_ZM);
		fprintf(fp, "%s %f\n", "ht_ZS", ht_ZS);
		fprintf(fp, "%s %f\n", "ht_BFS", ht_BFS);
		fprintf(fp, "%s %f\n", "ht_BFD", ht_BFD);
		fprintf(fp, "%s %f\n", "ht_BFF", ht_BFF);
		fprintf(fp, "%s %f\n", "ht_BD", ht_BD);
		fprintf(fp, "%s %f\n", "ht_BC", ht_BC);
		fprintf(fp, "%s %f\n", "ht_BG", ht_BG);
		fprintf(fp, "%s %f\n", "ht_BMS", ht_BMS);
		fprintf(fp, "%s %f\n", "ht_BML", ht_BML);
		fprintf(fp, "%s %f\n", "ht_BMD", ht_BMD);
		fprintf(fp, "%s %f\n", "ht_BO", ht_BO);
		fprintf(fp, "%s %f\n", "ht_CEP", ht_CEP);
		fprintf(fp, "%s %f\n", "ht_jCEP", ht_jCEP);
		fprintf(fp, "%s %f\n", "ht_PWN", ht_PWN);
		fprintf(fp, "%s %f\n", "ht_jPWN", ht_jPWN);


		fprintf(fp, "%s %f\n", "KDEP_BFS", KDEP_BFS);
		fprintf(fp, "%s %f\n", "KDEP_BFF", KDEP_BFF);
		fprintf(fp, "%s %f\n", "KDEP_BFD", KDEP_BFD);
		fprintf(fp, "%s %f\n", "KDEP_BD", KDEP_BD);
		fprintf(fp, "%s %f\n", "KDEP_BC", KDEP_BC);

		fprintf(fp, "%s %f\n", "KDEP_BG", KDEP_BG);
		fprintf(fp, "%s %f\n", "KDEP_BMS", KDEP_BMS);
		fprintf(fp, "%s %f\n", "KDEP_BML", KDEP_BML);
		fprintf(fp, "%s %f\n", "KDEP_BMD", KDEP_BMD);
		fprintf(fp, "%s %f\n", "KDEP_BO", KDEP_BO);
		fprintf(fp, "%s %f\n", "KDEP_CEP", KDEP_CEP);
		fprintf(fp, "%s %f\n", "KDEP_PWN", KDEP_PWN);
		fprintf(fp, "%s %f\n", "KDEP_Demfish", KDEP_Demfish);
		fprintf(fp, "%s %f\n", "KDEP_Pelfish", KDEP_Pelfish);

		fprintf(fp, "%s %f\n", "E_DF", E_DF);
		fprintf(fp, "%s %f\n", "E_ZG", E_ZG);
		fprintf(fp, "%s %f\n", "E_ZL", E_ZL);
		fprintf(fp, "%s %f\n", "E_ZM", E_ZM);
		fprintf(fp, "%s %f\n", "E_ZS", E_ZS);
		fprintf(fp, "%s %f\n", "E_BFS", E_BFS);
		fprintf(fp, "%s %f\n", "E_BFD", E_BFD);
		fprintf(fp, "%s %f\n", "E_BFF", E_BFF);
		fprintf(fp, "%s %f\n", "E_BD", E_BD);
		fprintf(fp, "%s %f\n", "E_BC", E_BC);
		fprintf(fp, "%s %f\n", "E_BG", E_BG);
		fprintf(fp, "%s %f\n", "E_BMS", E_BMS);
		fprintf(fp, "%s %f\n", "E_BML", E_BML);
		fprintf(fp, "%s %f\n", "E_BMD", E_BMD);
		fprintf(fp, "%s %f\n", "E_BO", E_BO);
		fprintf(fp, "%s %f\n", "E_CEP", E_CEP);
		fprintf(fp, "%s %f\n", "E_jCEP", E_jCEP);
		fprintf(fp, "%s %f\n", "E_PWN", E_PWN);
		fprintf(fp, "%s %f\n", "E_jPWN", E_jPWN);

		*/



		fclose(fp);
	}
	// Check that this file is the same as the orginal file.
	CU_ASSERT(fileCompare(&biolFileName, &originalBiolFileName) == 0);

	// Output the tracer data.

	if ((fp = fopen(TracerFileName, "w")) == NULL)
	{
		fprintf(stderr, "Cannot open %s params output. \n", TracerFileName);
		return -1;
	}

	//bm->tinfo = bm->ntracer * TracerInfo
	for(i = 0; i < bm->ntracer; i++)
	{
		printTracer(bm, fp, i);
	}
	fclose(fp);
	// Check that this file is the same as the orginal file.
	CU_ASSERT(fileCompare(&TracerFileName, &originalTracerFileName) == 0);
}
