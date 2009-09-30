/**************************************************************************//**
\file
\brief Functions used to output the economic data arrays to given output files
\ingroup ateconomic



******************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <time.h>
#include <math.h>
#include <string.h>
#include <sjwlib.h>
#include <netcdf.h>


#include <ateconomic.h>
#include <regex.h>
#include <hash.h>
#include <regExUtil.h>
#include <atlantisutil.h>
//
//void outputEconomicData(MSEBoxModel *bm, FILE *fp)
//{
//
//		//bm->SUBFLEET_ECONprms = (double ***)d_alloc3d(K_sub_fleet_params, bm->K_num_subfleet, bm->K_num_fisheries);
//		output3DArray( fp, bm->SUBFLEET_ECONprms, K_sub_fleet_params, bm->K_num_subfleet, bm->K_num_fisheries, "bm->SUBFLEET_ECONprms");
//
//		//bm->SP_FISHERYprms = (double ***)d_alloc3d(tot_sp_specif_fishing_prms,bm->K_num_fisheries,bm->K_num_tot_sp);
//		output3DArray( fp, bm->SP_FISHERYprms, tot_sp_specif_fishing_prms,bm->K_num_fisheries,bm->K_num_tot_sp, "bm->SP_FISHERYprms");
//
//		//bm->ECON_INDprms = (double ***)d_alloc3d(K_num_entry_indabc, K_ecolharvest_indicators, K_econ_indicators);
//		output3DArray( fp, bm->ECON_INDprms, K_num_entry_indabc, K_ecolharvest_indicators, K_econ_indicators, "bm->ECON_INDprms");
//
//		//bm->QuotaAlloc = (double ****)d_alloc4d(K_num_sp_econ_prms, bm->K_num_fished_sp, bm->K_num_subfleet, bm->K_num_fisheries);
//		output4DArray( fp, bm->QuotaAlloc, K_num_sp_econ_prms, bm->K_num_impacted_sp, bm->K_num_subfleet, bm->K_num_fisheries, "bm->QuotaAlloc");
//
//		/*bm->BlackBook = (double *****)d_alloc5d
//		(3, 12, bm->K_num_fished_sp, bm->K_num_subfleet, bm->K_num_fisheries); Now updated to 4, 12.... as inclduing bycatch not just expect/current/hist etc
//		*/
//		output5DArray( fp, bm->BlackBook, K_num_BBook_prms, 12, bm->K_num_fished_sp, bm->K_num_subfleet, bm->K_num_fisheries, "bm->BlackBook");
//
//		//bm->SpatialBlackBook = (double *****)d_alloc5d
//		//	(3, bm->nbox, 12, bm->K_num_subfleet, bm->K_num_fisheries);
//		output5DArray( fp, bm->SpatialBlackBook , K_num_BBook_prms, bm->nbox, 12, bm->K_num_subfleet, bm->K_num_fisheries, "bm->SpatialBlackBook");
//
//		//bm->SpatialCPUE = (double ****)d_alloc4d
//		//	(bm->nbox, 12, bm->K_num_subfleet, bm->K_num_fisheries);
//		output4DArray( fp, bm->SpatialCPUE, bm->nbox, 12, bm->K_num_subfleet, bm->K_num_fisheries, "bm->SpatialCPUE");
//
//		//bm->SpatialDisPUE = (double ****)d_alloc4d
//		//	(bm->nbox, 12, bm->K_num_subfleet, bm->K_num_fisheries);
//		output4DArray( fp, bm->SpatialDisPUE, bm->nbox, 12, bm->K_num_subfleet, bm->K_num_fisheries, "bm->SpatialDisPUE");
//
//		//prop_tow_time = (double ***)d_alloc3d(bm->nbox, bm->K_num_subfleet, bm->K_num_fisheries);
//		output3DArray( fp, prop_tow_time, bm->nbox, bm->K_num_subfleet, bm->K_num_fisheries, "prop_tow_time");
//
//		//bm->ECONexprice = (double *****)d_alloc5d(3, bm->nbox, bm->K_num_fished_sp, bm->K_num_subfleet, bm->K_num_fisheries);
//		output5DArray( fp, bm->ECONexprice, 3, bm->nbox, bm->K_num_fished_sp, bm->K_num_subfleet, bm->K_num_fisheries, "bm->ECONexprice");
//
//		//bm->BoxAlloc = (double ****)d_alloc4d(3, 12, bm->K_num_subfleet, bm->K_num_fisheries);
//		output4DArray( fp, bm->BoxAlloc, 3, 12, bm->K_num_subfleet, bm->K_num_fisheries, "bm->BoxAlloce");
//
//		//bm->EffortSchedule = (double ****)d_alloc4d(4, 12, bm->K_num_subfleet, bm->K_num_fisheries);
//		output4DArray( fp, bm->EffortSchedule, 4, 12, bm->K_num_subfleet, bm->K_num_fisheries, "bm->EffortSchedule");
//
//		//bm->MARKETprms = (double ***)d_alloc3d(K_num_market_prm,bm->K_num_fished_sp,bm->K_num_markets);
//		output3DArray( fp, bm->MARKETprms, K_num_market_prm,bm->K_num_fished_sp,bm->K_num_markets, "bm->MARKETprms");
//
//		//bm->MARKETmonth = (double ***)d_alloc3d(12,bm->K_num_fished_sp,bm->K_num_markets);
//		output3DArray( fp, bm->MARKETmonth, 12,bm->K_num_fished_sp,bm->K_num_markets, "bm->MARKETmonth");
//
//		//bm->FUELmonth = (double *)d_alloc1d(12);
//		output1DArray( fp, bm->FUELmonth, 12, "bm->FUELmonth");
//
//		//bm->MargProfit = (double ****)d_alloc4d(12, bm->K_num_fished_sp, bm->K_num_subfleet, bm->K_num_fisheries);
//		output4DArray( fp, bm->MargProfit, 12, bm->K_num_fished_sp, bm->K_num_subfleet, bm->K_num_fisheries, "bm->MargProfit");
//
//		//bm->MargRent = (double ****)d_alloc4d(12, bm->K_num_fished_sp, bm->K_num_subfleet, bm->K_num_fisheries);
//		output4DArray( fp, bm->MargRent, 12, bm->K_num_fished_sp, bm->K_num_subfleet, bm->K_num_fisheries, "bm->MargRent");
//
//		//portweight = (double *)d_alloc1d(bm->K_num_ports);
//		output1DArray( fp, portweight, bm->K_num_ports, "portweight");
//
//		//bm->Port_info = (double **)d_alloc2d(K_num_port_prm, bm->K_num_ports);
//		output2DArray( fp, bm->Port_info, K_num_port_prm, bm->K_num_ports, "bm->Port_info");
//}
