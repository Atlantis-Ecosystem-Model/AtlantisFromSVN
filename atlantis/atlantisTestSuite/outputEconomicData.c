
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <signal.h>
#include <math.h>
#include <time.h>
#include <sjwlib.h>
#include <netcdf.h>
#include "ateconomic.h"
#include "hash.h"
#include "regEx.h"

#include "atlantisutil.h"
#include "atlantisTest.h"

#include "Cunit/Basic.h"

/**
	bm->SUBFLEET_ECONprms
	bm->SP_FISHERYprms
	bm->ECON_INDprms
	bm->QuotaAlloc
	bm->BlackBook
	bm->SpatialBlackBook
	bm->SpatialCPUE
	prop_tow_time
	bm->ECONexprice
	bm->BoxAlloc
	bm->EffortSchedule
	bm->MARKETprms
	bm->MARKETmonth
	bm->FUELmonth
	bm->MargProfit
	bm->MargRent
	portweight
	bm->Port_info

*/
void checkEconomicData(MSEBoxModel *bm)
{
	int recreateFiles = TRUE;
	int i, j,k, l;
	FILE *fp;
	int index, param;

	char fileName[] = "economicParams.txt";
	char originalFileName[] = "C:\\atlantisOutputFiles\\economicParams.txt";

	if(recreateFiles)
	{
		// Write out misc bm data.
		if ((fp = fopen(fileName, "w")) == NULL)
		{ 
			CU_FAIL( "Cannot open MiscBMFileName params output. \n");
			return;
		}

		//bm->SUBFLEET_ECONprms = (double ***)d_alloc3d(K_sub_fleet_params, bm->K_num_subfleet, bm->K_num_fisheries);
		
		for(index = 0; index < bm->K_num_fisheries; index++)
		{
			for(i=0; i<bm->K_num_subfleet; i++)
			{
				for(param = 0; param < K_sub_fleet_params; param++)
				{
					fprintf(fp, "bm->SUBFLEET_ECONprms %d %s %d %d %f\n", 
						index,
						bm->fisheryNAME[index],
						i,
						param,
						bm->SUBFLEET_ECONprms[index][i][param]);
					//bm->SUBFLEET_ECONprms[midwcCEP_id][i][flag_econind_id]);
				}
			}
		}

		//bm->SP_FISHERYprms = (double ***)d_alloc3d(tot_sp_specif_fishing_prms,bm->K_num_fisheries,bm->K_num_tot_sp);

		for(index = 0; index < bm->K_num_tot_sp; index++)
		{
			for(i = 0; i < bm->K_num_fisheries; i++)
			{
				for(j = 0; j < tot_sp_specif_fishing_prms; j++)
				{
					fprintf(fp, "bm->SP_FISHERYprms %d %s %d %s %d %f\n", 
						index,
						bm->spNAME[index],
						i,
						bm->fisheryNAME[i],
						j,
						bm->SP_FISHERYprms[index][i][j]);
				}
			}
		}

		//bm->ECON_INDprms = (double ***)d_alloc3d(K_num_entry_indabc, K_ecolharvest_indicators, K_econ_indicators);

		for(index = 0; index < K_econ_indicators; index++)
		{
			for(i = 0; i < K_ecolharvest_indicators; i++)
			{
				for(j = 0; j < K_num_entry_indabc; j++)
				{
					fprintf(fp, "bm->ECON_INDprms %d %d %d %f\n", 
						index,
						i,
						j,
						bm->ECON_INDprms[index][i][j]);
				}
			}
		}

		//bm->QuotaAlloc = (double ****)d_alloc4d(K_num_sp_econ_prms, bm->K_num_fished_sp, bm->K_num_subfleet, bm->K_num_fisheries);

		for(index = 0; index < bm->K_num_fisheries; index++)
		{
			for(i = 0; i < bm->K_num_subfleet; i++)
			{
				for(j = 0; j < bm->K_num_fished_sp; j++)
				{
					for(k = 0; k < K_num_sp_econ_prms; k++)
					{
						fprintf(fp, "bm->QuotaAlloc %d %s %d %d %d %f\n", 
							index,
							bm->fisheryNAME[index],
							i,
							j,
							k,
							bm->QuotaAlloc[index][i][j][k]);
					}
				}
			}
		}

		/*bm->BlackBook = (double *****)d_alloc5d
		(3, 12, bm->K_num_fished_sp, bm->K_num_subfleet, bm->K_num_fisheries);
		*/
		for(index = 0; index < bm->K_num_fisheries; index++)
		{
			for(i = 0; i < bm->K_num_subfleet; i++)
			{
				for(j = 0; j < bm->K_num_fished_sp; j++)
				{
					for(k = 0; k < 12; k++)
					{
						for(l = 0; l < 3; l++)
						{
							fprintf(fp, "bm->BlackBook %d %s %d %d %d %d %f\n", 
								index,
								bm->fisheryNAME[index],
								i,
								j,
								k,
								l,
								bm->BlackBook[index][i][j][k][l]);
						}
					}
				}
			}
		}

		//bm->SpatialBlackBook = (double *****)d_alloc5d
		//	(3, bm->nbox, 12, bm->K_num_subfleet, bm->K_num_fisheries);

		for(index = 0; index < bm->K_num_fisheries; index++)
		{
			for(i = 0; i < bm->K_num_subfleet; i++)
			{
				for(j = 0; j < 12; j++)
				{
					for(k = 0; k < bm->nbox; k++)
					{
						for(l = 0; l < 3; l++)
						{
							fprintf(fp, "bm->SpatialBlackBook %d %s %d %d %d %f\n", 
								index,
								bm->fisheryNAME[index],
								i,
								j,
								k,
								l,
								bm->SpatialBlackBook[index][i][j][k][l]);
						}
					}
				}
			}
		}

		//bm->SpatialCPUE = (double ****)d_alloc4d
		//	(bm->nbox, 12, bm->K_num_subfleet, bm->K_num_fisheries);
		for(index = 0; index < bm->K_num_fisheries; index++)
		{
			for(i = 0; i < bm->K_num_subfleet; i++)
			{
				for(j = 0; j < 12; j++)
				{
					for(k = 0; k < bm->nbox; k++)
					{
						fprintf(fp, "bm->SpatialCPUE %d %s %d %d %d %f\n", 
							index,
							bm->fisheryNAME[index],
							i,
							j,
							k,
							bm->SpatialCPUE[index][i][j][k]);
					}
				}
			}
		}
		//prop_tow_time = (double ***)d_alloc3d(bm->nbox, bm->K_num_subfleet, bm->K_num_fisheries);
		for(index = 0; index < bm->K_num_fisheries; index++)
		{
			for(i = 0; i <  bm->K_num_subfleet; i++)
			{
				for(j = 0; j < bm->nbox; j++)
				{
					fprintf(fp, "prop_tow_time %d %s %d %d %f\n", 
						index,
						bm->fisheryNAME[index],
						i,
						j,
						prop_tow_time[index][i][j]);
				}
			}
		}

		//bm->ECONexprice = (double *****)d_alloc5d(3, bm->nbox, bm->K_num_fished_sp, bm->K_num_subfleet, bm->K_num_fisheries);
		for(index = 0; index < bm->K_num_fisheries; index++)
		{
			for(i = 0; i < bm->K_num_subfleet; i++)
			{
				for(j = 0; j < bm->K_num_fished_sp; j++)
				{
					for(k = 0; k < bm->nbox; k++)
					{
						for(l = 0; l < 3; l++)
						{
							fprintf(fp, "bm->ECONexprice%d %s %d %d %d %f\n", 
								index,
								bm->fisheryNAME[index],
								i,
								j,
								k,
								l,
								bm->ECONexprice[index][i][j][k][l]);
						}
					}
				}
			}
		}
		//bm->BoxAlloc = (double ****)d_alloc4d(3, 12, bm->K_num_subfleet, bm->K_num_fisheries);
		for(index = 0; index < bm->K_num_fisheries; index++)
		{
			for(i = 0; i < bm->K_num_subfleet; i++)
			{
				for(j = 0; j < 12; j++)
				{
					for(k = 0; k < 3; k++)
					{
						fprintf(fp, "bm->BoxAlloc %d %s %d %d %d %f\n", 
							index,
							bm->fisheryNAME[index],
							i,
							j,
							k,
							bm->BoxAlloc[index][i][j][k]);
					}
				}
			}
		}

		//bm->EffortSchedule = (double ****)d_alloc4d(4, 12, bm->K_num_subfleet, bm->K_num_fisheries);
		for(index = 0; index < bm->K_num_fisheries; index++)
		{
			for(i = 0; i < bm->K_num_subfleet; i++)
			{
				for(j = 0; j < 12; j++)
				{
					for(k = 0; k < 4; k++)
					{
						fprintf(fp, "bm->EffortSchedule %d %s %d %d %d %f\n", 
							index,
							bm->fisheryNAME[index],
							i,
							j,
							k,
							bm->EffortSchedule[index][i][j][k]);
					}
				}
			}
		}

		//bm->MARKETprms = (double ***)d_alloc3d(K_num_market_prm,bm->K_num_fished_sp,bm->K_num_markets);
		for(index = 0; index < bm->K_num_markets; index++)
		{
			for(i=0; i<bm->K_num_fished_sp; i++)
			{
				for(param = 0; param < K_num_market_prm; param++)
				{
					fprintf(fp, "bm->MARKETprms %d %d %d %f\n", 
						index,
						i,
						param,
						bm->MARKETprms[index][i][param]);
					
				}
			}
		}

		//bm->MARKETmonth = (double ***)d_alloc3d(12,bm->K_num_fished_sp,bm->K_num_markets);
		for(index = 0; index < bm->K_num_markets; index++)
		{
			for(i=0; i<bm->K_num_fished_sp; i++)
			{
				for(param = 0; param < 12; param++)
				{
					fprintf(fp, "bm->MARKETmonth %d %d %d %f\n", 
						index,
						i,
						param,
						bm->MARKETmonth[index][i][param]);
					
				}
			}
		}

		//bm->FUELmonth = (double *)d_alloc1d(12);
		for(param = 0; param < 12; param++)
		{
			fprintf(fp, "bm->FUELmonth %d %f\n", 
				param,
				bm->FUELmonth[param]);
			
		}

		//bm->MargProfit = (double ****)d_alloc4d(12, bm->K_num_fished_sp, bm->K_num_subfleet, bm->K_num_fisheries);
		for(index = 0; index < bm->K_num_fisheries; index++)
		{
			for(i = 0; i < bm->K_num_subfleet; i++)
			{
				for(j = 0; j < bm->K_num_fished_sp; j++)
				{
					for(k = 0; k < 12; k++)
					{
						fprintf(fp, "bm->MargProfit %d %s %d %d %d %f\n", 
							index,
							bm->fisheryNAME[index],
							i,
							j,
							k,
							bm->MargProfit[index][i][j][k]);
					}
				}
			}
		}

		//bm->MargRent = (double ****)d_alloc4d(12, bm->K_num_fished_sp, bm->K_num_subfleet, bm->K_num_fisheries);
		for(index = 0; index < bm->K_num_fisheries; index++)
		{
			for(i = 0; i < bm->K_num_subfleet; i++)
			{
				for(j = 0; j < bm->K_num_fished_sp; j++)
				{
					for(k = 0; k < 12; k++)
					{
						fprintf(fp, "bm->MargRent %d %s %d %d %d %f\n", 
							index,
							bm->fisheryNAME[index],
							i,
							j,
							k,
							bm->MargRent[index][i][j][k]);
					}
				}
			}
		}
		//portweight = (double *)d_alloc1d(bm->K_num_ports);
		for(param = 0; param < bm->K_num_ports; param++)
		{
			fprintf(fp, "portweight %d %f\n", 
				param,
				portweight[param]);
			
		}

		//bm->Port_info = (double **)d_alloc2d(K_num_port_prm, bm->K_num_ports);
		for(index = 0; index < bm->K_num_ports; index++)
		{
			for(i = 0; i < K_num_port_prm; i++)
			{
				fprintf(fp, "bm->MargRent %d %d %f\n", 
					index,
					i,
					bm->Port_info[index][i]);
			}
		}
		fclose(fp);

		// Check that this file is the same as the orginal file.
		CU_ASSERT(fileCompare(fileName, originalFileName) == 0);

	}
}