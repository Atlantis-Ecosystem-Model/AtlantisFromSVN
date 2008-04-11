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
#include "regex.h"
#include "regExUtil.h"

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
		output3DArray( fp, bm->SUBFLEET_ECONprms, K_sub_fleet_params, bm->K_num_subfleet, bm->K_num_fisheries, "bm->SUBFLEET_ECONprms");

		//bm->SP_FISHERYprms = (double ***)d_alloc3d(tot_sp_specif_fishing_prms,bm->K_num_fisheries,bm->K_num_tot_sp);
		output3DArray( fp, bm->SP_FISHERYprms, tot_sp_specif_fishing_prms,bm->K_num_fisheries,bm->K_num_tot_sp, "bm->SP_FISHERYprms");

		//bm->ECON_INDprms = (double ***)d_alloc3d(K_num_entry_indabc, K_ecolharvest_indicators, K_econ_indicators);
		output3DArray( fp, bm->ECON_INDprms, K_num_entry_indabc, K_ecolharvest_indicators, K_econ_indicators, "bm->ECON_INDprms");

		//bm->QuotaAlloc = (double ****)d_alloc4d(K_num_sp_econ_prms, bm->K_num_fished_sp, bm->K_num_subfleet, bm->K_num_fisheries);
		output4DArray( fp, bm->QuotaAlloc, K_num_sp_econ_prms, bm->K_num_fished_sp, bm->K_num_subfleet, bm->K_num_fisheries, "bm->QuotaAlloc");

		/*bm->BlackBook = (double *****)d_alloc5d
		(3, 12, bm->K_num_fished_sp, bm->K_num_subfleet, bm->K_num_fisheries);
		*/
		output5DArray( fp, bm->BlackBook,3, 12, bm->K_num_fished_sp, bm->K_num_subfleet, bm->K_num_fisheries, "bm->BlackBook");

		//bm->SpatialBlackBook = (double *****)d_alloc5d
		//	(3, bm->nbox, 12, bm->K_num_subfleet, bm->K_num_fisheries);
		output5DArray( fp, bm->SpatialBlackBook ,3, bm->nbox, 12, bm->K_num_subfleet, bm->K_num_fisheries, "bm->SpatialBlackBook");

		//bm->SpatialCPUE = (double ****)d_alloc4d
		//	(bm->nbox, 12, bm->K_num_subfleet, bm->K_num_fisheries);
		output4DArray( fp, bm->SpatialCPUE, bm->nbox, 12, bm->K_num_subfleet, bm->K_num_fisheries, "bm->SpatialCPUE");

		//prop_tow_time = (double ***)d_alloc3d(bm->nbox, bm->K_num_subfleet, bm->K_num_fisheries);
		output3DArray( fp, prop_tow_time, bm->nbox, bm->K_num_subfleet, bm->K_num_fisheries, "prop_tow_time");

		//bm->ECONexprice = (double *****)d_alloc5d(3, bm->nbox, bm->K_num_fished_sp, bm->K_num_subfleet, bm->K_num_fisheries);
		output5DArray( fp, bm->ECONexprice, 3, bm->nbox, bm->K_num_fished_sp, bm->K_num_subfleet, bm->K_num_fisheries, "bm->ECONexprice");

		//bm->BoxAlloc = (double ****)d_alloc4d(3, 12, bm->K_num_subfleet, bm->K_num_fisheries);
		output4DArray( fp, bm->BoxAlloc, 3, 12, bm->K_num_subfleet, bm->K_num_fisheries, "bm->BoxAlloce");

		//bm->EffortSchedule = (double ****)d_alloc4d(4, 12, bm->K_num_subfleet, bm->K_num_fisheries);
		output4DArray( fp, bm->EffortSchedule, 4, 12, bm->K_num_subfleet, bm->K_num_fisheries, "bm->EffortSchedule");

		//bm->MARKETprms = (double ***)d_alloc3d(K_num_market_prm,bm->K_num_fished_sp,bm->K_num_markets);
		output3DArray( fp, bm->MARKETprms, K_num_market_prm,bm->K_num_fished_sp,bm->K_num_markets, "bm->MARKETprms");

		//bm->MARKETmonth = (double ***)d_alloc3d(12,bm->K_num_fished_sp,bm->K_num_markets);
		output3DArray( fp, bm->MARKETmonth, 12,bm->K_num_fished_sp,bm->K_num_markets, "bm->MARKETmonth");

		//bm->FUELmonth = (double *)d_alloc1d(12);
		output1DArray( fp, bm->FUELmonth, 12, "bm->FUELmonth");

		//bm->MargProfit = (double ****)d_alloc4d(12, bm->K_num_fished_sp, bm->K_num_subfleet, bm->K_num_fisheries);
		output4DArray( fp, bm->MargProfit, 12, bm->K_num_fished_sp, bm->K_num_subfleet, bm->K_num_fisheries, "bm->MargProfit");

		//bm->MargRent = (double ****)d_alloc4d(12, bm->K_num_fished_sp, bm->K_num_subfleet, bm->K_num_fisheries);
		output4DArray( fp, bm->MargRent, 12, bm->K_num_fished_sp, bm->K_num_subfleet, bm->K_num_fisheries, "bm->MargRent");

		//portweight = (double *)d_alloc1d(bm->K_num_ports);
		output1DArray( fp, portweight, bm->K_num_ports, "portweight");	

		//bm->Port_info = (double **)d_alloc2d(K_num_port_prm, bm->K_num_ports);
		output2DArray( fp, bm->Port_info, K_num_port_prm, bm->K_num_ports, "bm->Port_info");

		fclose(fp);

		// Check that this file is the same as the orginal file.
		CU_ASSERT(fileCompare(fileName, originalFileName) == 0);

	}
}
