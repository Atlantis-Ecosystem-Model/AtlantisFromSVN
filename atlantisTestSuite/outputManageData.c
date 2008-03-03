
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <signal.h>
#include <math.h>
#include <time.h>
#include <sjwlib.h>
#include <netcdf.h>
#include "atmanage.h"

#include "atlantisutil.h"
#include "atlantisTest.h"
#include "Cunit/Basic.h"



void output1DArray(FILE *fp, double *array, int dim1, char *name)
{
	int i, param;

	
	for(param = 0; param < dim1; param++)
	{
		fprintf(fp, "%s %d %f\n", 
			name, 
			param,
			array[param]);
	}
}


void output2DArray(FILE *fp, double **array, int dim1, int dim2, char *name)
{
	int i, param;

	for(i=0; i<dim2; i++){
		for(param = 0; param < dim1; param++)
		{
			fprintf(fp, "%s %d %d %f\n", 
				name, 
				i,
				param,
				array[i][param]);
		}
	}
}

void output2DArrayInt(FILE *fp, int **array, int dim1, int dim2, char *name)
{
	int i, param;

	for(i=0; i<dim2; i++){
		for(param = 0; param < dim1; param++)
		{
			fprintf(fp, "%s %d %d %d\n", 
				name, 
				i,
				param,
				array[i][param]);
		}
	}
}


//bm->TACamt = (double ***)d_alloc3d(2, nfleets, nfishedtacsp);


void output3DArray(FILE *fp, double ***array, int dim1, int dim2, int dim3, char *name)
{
	int index, param, i;

	for(index = 0; index < dim3; index++){
		for(i=0; i<dim2; i++){
			for(param = 0; param < dim1; param++)
			{
				fprintf(fp, "%s %d %d %d %f\n", 
					name, 
					index,
					i,
					param,
					array[index][i][param]);
			}
		}
	}
}

void output4DArray(FILE *fp, double ****array, int dim1, int dim2, int dim3, int dim4, char *name)
{
	int index, param, i, j;

	for(j = 0; j < dim4; j++){
		for(index = 0; index < dim3; index++){
			for(i=0; i<dim2; i++){
				for(param = 0; param < dim1; param++)
				{
					fprintf(fp, "%s %d %d %d %d %f\n", 
						name, 
						index,
						i,
						param,
						j,
						array[j][index][i][param]);
				}
			}
		}
	}
}

/**
	
	bm->sp_basket = (int **)i_alloc2d(nbasket,nimpactsp);
	bm->BiTAC_sp = (double ****)d_alloc4d(2, bm->K_num_impacted_sp, totalreg_id+1, 6);
	bm->BiTACamt = (double ****)d_alloc4d(6, 2, nfleets, nfishedtacsp);
	bm->TACamt = (double ***)d_alloc3d(2, nfleets, nfishedtacsp);


	CAPchange = (double ***)d_alloc3d(4, CAP_max_num_changes, nfleets);
	catchind = (int **)i_alloc2d(nfleets, nfishedsp);

	DISCRDchange = (double ****)d_alloc4d(4, DISCRD_max_num_changes, nfleets, nimpactsp);	 
	Effort_vdistrib = (double ***)d_alloc3d(nfleets, bm->wcnz, bm->nbox);
	EFFORTchange = (double ***)d_alloc3d(4, Effort_max_num_changes, nfleets);	 

	FFCDR = (double ***)d_alloc3d(ncohorts, nfleets, nimpactsp);

	gear_conflict = (double **)d_alloc2d(nfleets, nfleets);

	k_cover = (double **)d_alloc2d(ncells, nfleets);

	mEff = (double **)d_alloc2d(4, nfleets); 
	mFCchange = (double ****)d_alloc4d(3, mFC_max_num_changes, nfleets, nimpactsp);	 


	Pchange = (double ***)d_alloc3d(4, P_max_num_changes, nfleets);	
	bm->POPchange = (double ***)d_alloc3d(3, POP_max_num_changes, nports);

	Qchange = (double ****)d_alloc4d(3, Q_max_num_changes, nfleets, nimpactsp);
	
	SELchange = (double ***)d_alloc3d(4, SEL_max_num_changes, nfleets);	 
	selectivity = (double ***)d_alloc3d(2, nfleets, nimpactsp);
	SWEPTchange = (double ***)d_alloc3d(4, SWEPT_max_num_changes, nfleets);	

	TACchange = (double ****)d_alloc4d(3, TAC_max_num_changes, nfleets, nimpactsp);	 


*/

void checkManageData(MSEBoxModel *bm)
{
	int nlayer = bm->wcnz;
	int ncells = bm->nbox;	
	int nfleets = bm->K_num_fisheries;
	int nfishedsp = bm->K_num_fished_sp;
	int nfishedtacsp = bm->K_num_fishedtac_sp;
	int nimpactsp = bm->K_num_impacted_sp;
	int ncohorts = bm->K_num_cohorts;
	int nports = bm->K_num_ports;
	int nbasket = bm->K_num_basket;
	int recreateFiles = TRUE;
	int i, j,k, l;
	FILE *fp;
	int index, param;
	char fileName[] = "manageParams.txt";
	char originalFileName[] = "C:\\Atlantis\\atlantis_original\\atlantis\\atlib\\AtlantisTestSuite\\Debug\\manageParams.txt";
	int nreg;


	printf("output manage data \n");

	if(recreateFiles)
	{
		// Write out misc bm data.
		if ((fp = fopen(fileName, "w")) == NULL)
		{ 
			fprintf(stderr, "Cannot open MiscBMFileName params output. \n");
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

		//bm->sp_basket = (int **)i_alloc2d(nbasket,nimpactsp);
		output2DArrayInt(fp, bm->sp_basket, nbasket,nimpactsp, "bm->sp_basket");
		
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

		//FFCDR = (double ***)d_alloc3d(ncohorts, nfleets, nimpactsp);
		output3DArray(fp, FFCDR, ncohorts, nfleets, nimpactsp, "FFCDR");

		//gear_conflict = (double **)d_alloc2d(nfleets, nfleets);
		output2DArray(fp, gear_conflict, nfleets, nfleets, "gear_conflict");

		//k_cover = (double **)d_alloc2d(ncells, nfleets);
		output2DArray(fp, k_cover, ncells, nfleets, "k_cover");

		//mEff = (double **)d_alloc2d(4, nfleets); 
		output2DArray(fp, mEff, 4, nfleets, "mEff");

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


		fclose(fp);
		// Check that this file is the same as the orginal file.
		//CU_ASSERT(fileCompare(&fileName, &originalFileName) == 0);

	}
}