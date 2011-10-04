#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sjwlib.h>
#include <netcdf.h>
#include "atmanage.h"
#include <regex.h>
#include <hash.h>
#include <regExUtil.h>
#include <atlantisutil.h>
#include "atlantisTest.h"
#include "Cunit/Basic.h"


void checkManageData(MSEBoxModel *bm)
{
	int ncells = bm->nbox;
	int nfleets = bm->K_num_fisheries;
	int nfishedsp = bm->K_num_fished_sp;
	int nfishedtacsp = bm->K_num_fishedtac_sp;
	int nimpactsp = bm->K_num_impacted_sp;
	int ncohorts = bm->K_num_cohorts;
	int nports = bm->K_num_ports;
	int nbasket = bm->K_num_basket;
	int recreateFiles = TRUE;
	int i;
	FILE *fp;
	int index, param;
	char fileName[] = "manageParams.txt";
	char originalFileName[] = "C:\\atlantisOutputFiles\\manageParams.txt";
	int nreg;
	int nyears = (int)(ceil((bm->tstop - bm->tstart)/(365.0 * 86400.0)));
	int nfished = bm->K_num_fished_sp;

	printf("output manage data \n");
	if(recreateFiles)
	{
		// Write out misc bm data.
		if ((fp = fopen(fileName, "w")) == NULL)
		{
			CU_FAIL( "Cannot open MiscBMFileName params output. \n");
			return;
		}

		//Pchange = (double ***)d_alloc3d(4, P_max_num_changes, nfleets);
		for(index = 0; index < bm->K_num_fisheries; index++){
			for(i=0; i<P_max_num_changes; i++){
				for(param = 0; param < 4; param++){
					fprintf(fp, "Pchange %d %s %d %d %f\n",
						index,
						bm->fisheryNAME[index],
						i,
						param,
				Pchange[index][i][param]);
				}
			}
		}

		/* Set up arrays for fisheries processes and parameters. */
		if(bm->K_num_reg > bm->K_num_stocks_per_sp)
			nreg = bm->K_num_reg;
		else
			nreg = bm->K_num_stocks_per_sp;


		//flagdropeffort = AllocInit1DArrayInt(nfleets, 0);
		output1DArrayInt(fp, flagdropeffort,  nfleets, "flagdropeffort");

		///SP_of_Concerni = ( int * ) i_alloc1d ( nimpactsp );
		//output1DArrayInt(fp, SP_of_Concerni, nimpactsp, "SP_of_Concerni");

		//BoxKeyMap = ( int ** ) i_alloc2d ( 2, ncells );
		output2DArrayInt(fp, BoxKeyMap, 2, ncells, "BoxKeyMap");

		//checkedbox = ( int * ) i_alloc1d ( bm->nbox );
		output1DArrayInt(fp, checkedbox,   bm->nbox, "checkedbox");

		//p_fishi = AllocInit3DArrayDouble( nfleets, 2, nimpactsp, 0.0 );
		output3DArray(fp, p_fishi, nfleets, 2, nimpactsp, "p_fishi");

		//FC_hdistrib = AllocInit2DArrayDouble ( nfleets, ncells, 0.0 );
		output2DArray(fp, FC_hdistrib, nfleets, ncells, "FC_hdistrib");

		//bm->sp_basket = (int **)i_alloc2d(nbasket,nimpactsp);
		output2DArrayInt(fp, bm->sp_basket, nbasket,nimpactsp, "bm->sp_basket");

		//p_fish_origi = AllocInit4DArrayDouble(nfleets, 2, nimpactsp, ncells, 0.0);
		output4DArray(fp, p_fish_origi, nfleets, 2, nimpactsp, ncells, "p_fish_origi");

		// SEASONAL = AllocInit2DArrayDouble(2, nfleets, 0.0 );
		output2DArray(fp, SEASONAL, 2, nfleets, "SEASONAL");

		//effort_scale = AllocInit2DArrayDouble( 4, nfleets, 0.0 );
		output2DArray(fp, effort_scale, 4, nfleets, "effort_scale");

		//CatchSum = AllocInit2DArrayDouble ( 3, nimpactsp , 0.0);
		output2DArray(fp, CatchSum, 3, nimpactsp, "CatchSum");
		output2DArray(fp, OldCatchSum, 3, nimpactsp, "OldCatchSum");

		//oldFishEndDay = AllocInit1DArrayDouble( nfleets, 0.0);
		output1DArray(fp, oldFishEndDay, nfleets, "oldFishEndDay");

		//scale_effort = AllocInit1DArrayDouble(nfleets, 0.0);
		output1DArray(fp, scale_effort, nfleets, "scale_effort");

		//prev_mult = AllocInit1DArrayDouble(nfleets, 1.0);
		output1DArray(fp, prev_mult, nfleets, "prev_mult");

		//bm->BiTAC_sp = (double ****)d_alloc4d(2, bm->K_num_impacted_sp, totalreg_id+1, 6);
		output4DArray(fp, bm->BiTAC_sp, 2, bm->K_num_impacted_sp, totalreg_id+1, 6, "bm->BiTAC_sp");

		//bm->BiTACamt = (double ****)d_alloc4d(6, 2, nfleets, nfishedtacsp);
		output4DArray(fp, bm->BiTACamt, 6, 2, nfleets, nfishedtacsp, "bm->BiTACamt");

		//bm->TACamt = (double ***)d_alloc3d(2, nfleets, nfishedtacsp);
		output3DArray(fp, bm->TACamt, 2, nfleets, nfishedtacsp, "bm->TACamt");

		//CAPchange = (double ***)d_alloc3d(4, CAP_max_num_changes, nfleets);
		output3DArray(fp, CAPchange, 4, CAP_max_num_changes, nfleets, "CAPchange");

		// catchind = (int **)i_alloc2d(nfleets, nfishedsp);
		output2DArrayInt( fp, catchind, nfleets, nfishedsp, "catchind");

		//DISCRDchange = (double ****)d_alloc4d(4, DISCRD_max_num_changes, nfleets, nimpactsp);
		output4DArray(fp, DISCRDchange, 4, DISCRD_max_num_changes, nfleets, nimpactsp, "DISCRDchange");

		//Effort_vdistrib = (double ***)d_alloc3d(nfleets, bm->wcnz, bm->nbox);
		output3DArray(fp, Effort_vdistrib, nfleets, bm->wcnz, bm->nbox, "Effort_vdistrib");

		//EFFORTchange = (double ***)d_alloc3d(4, Effort_max_num_changes, nfleets);
		output3DArray(fp, EFFORTchange, 4, Effort_max_num_changes, nfleets, "EFFORTchange");

		//k_cover = (double **)d_alloc2d(ncells, nfleets);
		output2DArray(fp, k_cover, ncells, nfleets, "k_cover");

		//FFCDR = (double ***)d_alloc3d(ncohorts, nfleets, nimpactsp);
		output3DArray(fp, FFCDR, ncohorts, nfleets, nimpactsp, "FFCDR");

		//mEff = (double **)d_alloc2d(4, nfleets);
		output2DArray(fp, mEff, 4, nfleets, "mEff");

		//FC_case = AllocInit2DArrayDouble ( bm->K_num_fisheries, bm->K_num_tot_sp, 0.0 );
		//output2DArray(fp, FC_case, bm->K_num_fisheries, bm->K_num_tot_sp, "FC_case");

		//mFCchange = (double ****)d_alloc4d(3, mFC_max_num_changes, nfleets, nimpactsp);
		output4DArray(fp, mFCchange, 3, mFC_max_num_changes, nfleets, nimpactsp, "mFCchange");

		//bm->POPchange = (double ***)d_alloc3d(3, POP_max_num_changes, nports);
		output3DArray(fp, bm->POPchange, 3, POP_max_num_changes, nports, "bm->POPchange");

		//Qchange = (double ****)d_alloc4d(3, Q_max_num_changes, nfleets, nimpactsp);
		output4DArray(fp, Qchange, 3, Q_max_num_changes, nfleets, nimpactsp, "Qchange");

		//SELchange = (double ***)d_alloc3d(4, SEL_max_num_changes, nfleets);
		output3DArray(fp, SELchange, 4, SEL_max_num_changes, nfleets, "SELchange");

		//selectivity = (double ***)d_alloc3d(2, nfleets, nimpactsp);
		output3DArray(fp, selectivity, 2, nfleets, nimpactsp, "selectivity");

		//SWEPTchange = (double ***)d_alloc3d(4, SWEPT_max_num_changes, nfleets);
		output3DArray(fp, SWEPTchange, 4, SWEPT_max_num_changes, nfleets, "SWEPTchange");

		//TACchange = (double ****)d_alloc4d(3, TAC_max_num_changes, nfleets, nimpactsp);
		output4DArray(fp, TACchange,3, TAC_max_num_changes, nfleets, nimpactsp,  "TACchange");

		//bm->SP_FISHERYprms = AllocInit3DArrayDouble(tot_sp_specif_fishing_prms,bm->K_num_fisheries,bm->K_num_tot_sp, 0.0);
		output3DArray(fp, bm->SP_FISHERYprms, tot_sp_specif_fishing_prms,bm->K_num_fisheries,bm->K_num_tot_sp, "bm->SP_FISHERYprms");

		//bm->FISHERYtarget = AllocInit2DArrayInt(bm->K_num_fished_sp, bm->K_num_fisheries, 0.0);
		output2DArrayInt(fp, bm->FISHERYtarget, bm->K_num_fished_sp, bm->K_num_fisheries, "bm->FISHERYtarget");

		//bm->Effort_hdistrib = AllocInit3DArrayDouble(K_num_effort_entries, bm->K_num_fisheries, bm->nbox, 0.0);
		output3DArray(fp, bm->Effort_hdistrib, K_num_effort_entries, bm->K_num_fisheries, bm->nbox, "bm->Effort_hdistrib");

		//bm->FC_HABITATlike = AllocInit2DArrayDouble(bm->K_num_cover_types, bm->K_num_fisheries, 0.0);
		output2DArrayInt(fp, bm->FC_HABITATlike, bm->K_num_cover_types, bm->K_num_fisheries, "bm->FC_HABITATlike");

		//bm->DiscardTS_agedistrib = AllocInit3DArrayDouble(bm->K_num_cohorts,bm->K_num_fished_sp,bm->K_num_fisheries, 0.0);
		output3DArray(fp, bm->DiscardTS_agedistrib, bm->K_num_cohorts,bm->K_num_fished_sp,bm->K_num_fisheries, "bm->DiscardTS_agedistrib");

		//bm->CatchTS_agedistrib = AllocInit3DArrayDouble(bm->K_num_cohorts,bm->K_num_fished_sp,bm->K_num_fisheries, 0.0);
		output3DArray(fp, bm->CatchTS_agedistrib, bm->K_num_cohorts,bm->K_num_fished_sp,bm->K_num_fisheries, "bm->CatchTS_agedistrib");

		//bm->RegionalData = AllocInit3DArrayDouble(2,nreg,bm->K_num_impacted_sp, 1.0);
		output3DArray(fp, bm->RegionalData, 2,nreg,bm->K_num_impacted_sp, "bm->RegionalData");

		//bm->Port_Fishery = AllocInit2DArrayInt(bm->K_num_ports, bm->K_num_fisheries, 0.0);
		output2DArrayInt(fp, bm->Port_Fishery, bm->K_num_ports, bm->K_num_fisheries, "bm->Port_Fishery");

		//bm->FCcocatch = AllocInit2DArrayDouble(bm->K_num_impacted_sp,bm->K_num_impacted_sp, 0.0);
		output2DArray(fp, bm->FCcocatch, bm->K_num_impacted_sp,bm->K_num_impacted_sp, "bm->FCcocatch");

		/* bm->inQuota = (int **)i_alloc2d(bm->K_num_impacted_sp, nfleets); */
		output2DArrayInt(fp, bm->inQuota, bm->K_num_impacted_sp, nfleets, "bm->inQuota");

		//bm->FISHERYprms = AllocInit2DArrayDouble(tot_fisheries_prms, bm->K_num_fisheries, 0.0);
		output2DArray(fp, bm->FISHERYprms, tot_fisheries_prms, bm->K_num_fisheries, "bm->FISHERYprms");

		//gear_conflict = (double **)d_alloc2d(nfleets, nfleets);
		output2DArray(fp, gear_conflict, nfleets, nfleets, "gear_conflict");

		//bm->MPA = (double **)d_alloc2d(nfleets, ncells);
		output2DArray(fp, bm->MPA, nfleets, ncells, "bm->MPA");

		//bm->MPAlist = (double ****)d_alloc4d(nfleets, ncells, 365, nyears);
		output4DArray(fp, bm->MPAlist ,nfleets, ncells, 365, nyears,  "bm->MPAlist");

		//bm->MPAendangeredlist = (double ***)d_alloc3d(nfleets, ncells, 365);
		output3DArray(fp, bm->MPAendangeredlist, nfleets, ncells, 365, "bm->MPAendangeredlist");

		//bm->MPAoverfishedlist = (double **)d_alloc2d(nfished, ncells);
		output2DArray(fp, bm->MPAoverfishedlist, nfished, ncells, "bm->MPAoverfishedlist");

		//MPAKeyMap = (int *)i_alloc1d(ncells);
		output1DArrayInt(fp, MPAKeyMap, ncells, "MPAKeyMap");

		// Check that this file is the same as the orginal file.
		fclose(fp);

		CU_ASSERT(fileCompare(fileName, originalFileName) == 0);
	}
}
