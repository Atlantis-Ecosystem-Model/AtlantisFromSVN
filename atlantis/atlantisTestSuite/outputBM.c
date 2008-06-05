#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sjwlib.h>
#include <netcdf.h>
#include "atmanage.h"
#include "regex.h"
#include "hash.h"
#include "regExUtil.h"
#include "atlantisutil.h"
#include "atlantisTest.h"
#include "Cunit/Basic.h"


void checkBMData(MSEBoxModel *bm)
{

	//int nlayer = bm->wcnz;
	//int ncells = bm->nbox;
	//int nfleets = bm->K_num_fisheries;
	//int nfishedsp = bm->K_num_fished_sp;
	//int nfishedtacsp = bm->K_num_fishedtac_sp;
	//int nimpactsp = bm->K_num_impacted_sp;
	int ncohorts = bm->K_num_cohorts;
	//int nports = bm->K_num_ports;
	//int nbasket = bm->K_num_basket;
	int recreateFiles = TRUE;
	int i;
	FILE *fp;
	char fileName[] = "BMmanageParams.txt";
	char originalFileName[] = "C:\\atlantisOutputFiles\\BMmanageParams.txt";
	int nreg;
	//int nyears = (int)(ceil((bm->tstop - bm->tstart)/(365.0 * 86400.0)));
	//int nfished = bm->K_num_fished_sp;
	int prey;
	
	int ntotsp = bm->K_num_tot_sp;
	int nvertsp = bm->K_num_vert_sp;
	
	int nstock = bm->K_num_stocks_per_sp;
	int  ninvmig, ninvcohort, nummigsp, nprey;

	/* Indices needed to define array size */
	i = 2*bm->K_num_vert_sp + K_num_prey;
	ninvmig = bm->K_num_invmig;
	ninvcohort = bm->K_num_invcohorts;
	nummigsp = bm->K_num_vert_sp + K_num_migrating_inverts;
	nprey = nprey_id;   // Number of Invertebrate prey + detritus and availfish


	prey = bm->K_num_vert_sp + bm->K_num_tot_sp;
	printf("output BM data \n");
	if(recreateFiles)
	{
		// Write out misc bm data.
		if ((fp = fopen(fileName, "w")) == NULL)
		{
			CU_FAIL( "Cannot open MiscBMFileName params output. \n");
			return;
		}
	
		/* Set up arrays for fisheries processes and parameters. */
		if(bm->K_num_reg > bm->K_num_stocks_per_sp)
			nreg = bm->K_num_reg;
		else
			nreg = bm->K_num_stocks_per_sp;
		
	
		//bm->wctr = (FPTYPE ***)d_alloc3d(bm->ntracer,bm->wcnz,bm->nbox);
		output3DArray(fp, bm->wctr, bm->ntracer,bm->wcnz,bm->nbox, "bm->wctr");

		//bm->sedtr = (FPTYPE ***)d_alloc3d(bm->ntracer,bm->sednz,bm->nbox)
		output3DArray(fp, bm->sedtr, bm->ntracer,bm->sednz,bm->nbox, "bm->sedtr");

		//bm->epi = (FPTYPE **)d_alloc2d(bm->nepi,bm->nbox);
		output2DArray(fp, bm->epi, bm->nepi,bm->nbox, "bm->epi");

		//bm->nsboxes = (int *)i_alloc1d(bm->nsbox); //number of sampling locations
		output1DArrayInt(fp, bm->nsboxes, bm->nsbox, "bm->nsboxes");

		// Biology arrays

		//bm->VERTind = AllocInit3DArrayInt(3, ncohorts, nvertsp, 0.0);
		//output3DArrayInt(fp, bm->VERTind, 3, ncohorts, nvertsp, "bm->VERTind");

		//bm->pSPeat = AllocInit2DArrayDouble(bm->K_num_tot_sp,bm->K_num_tot_sp, 0.0);
		output2DArray(fp, bm->pSPeat, bm->K_num_tot_sp,bm->K_num_tot_sp, "bm->pSPeat");

		//bm->pFLEET = AllocInit2DArrayDouble(bm->K_num_fisheries,bm->K_num_tot_sp, 0.0);
		output2DArray(fp, bm->pFLEET, bm->K_num_fisheries,bm->K_num_tot_sp, "bm->pFLEET");

		//bm->stock_struct_prop = (double ***)d_alloc3d(nstock, ncohorts, nvertsp);
		output3DArray(fp, bm->stock_struct_prop, nstock, ncohorts, nvertsp, "bm->stock_struct_prop");

		//bm->v_stock_struct = AllocInit2DArrayInt(bm->K_num_vert_sp,bm->wcnz, 0.0);
		output2DArrayInt(fp, bm->v_stock_struct, bm->K_num_vert_sp,bm->wcnz, "bm->v_stock_struct");

		//bm->SPnid2guild =  AllocInit1DArrayInt(prey, 0.0);
		output1DArrayInt(fp, bm->SPnid2guild, prey, "bm->SPnid2guild");
		
		//bm->SPmove2guild = AllocInit1DArrayInt(K_num_inv_move, 0.0);
		output1DArrayInt(fp, bm->SPmove2guild, K_num_inv_move, "bm->SPmove2guild");

		//bm->coveramt = AllocInit2DArrayDouble(bm->nbox, bm->K_num_cover_types, 0.0);
		output2DArray(fp, bm->coveramt, bm->nbox, bm->K_num_cover_types, "bm->coveramt");

		//bm->totbiom = AllocInit1DArrayDouble(ntotsp+1, 0.0);
		output1DArray(fp, bm->totbiom, ntotsp+1, "bm->totbiom");

		//bm->regID = AllocInit1DArrayInt(bm->nbox, 0.0);
		output1DArrayInt(fp, bm->regID,bm->nbox , "bm->regID");
		
		//bm->reg_prop = AllocInit2DArrayDouble(bm->K_num_reg, ntotsp+1, 0.0);
		output2DArray(fp, bm->reg_prop, bm->K_num_reg, ntotsp+1, "bm->reg_prop");
	
		//bm->initreg_prop = AllocInit2DArrayDouble(bm->K_num_reg, ntotsp+1, 0.0);
		output2DArray(fp, bm->initreg_prop, bm->K_num_reg, ntotsp+1, "bm->initreg_prop");

		//bm->lastreg_prop = AllocInit2DArrayDouble(bm->K_num_reg, ntotsp+1, 0.0);
		output2DArray(fp,bm->lastreg_prop, bm->K_num_reg, ntotsp+1, "bm->lastreg_prop");

		//bm->PREYid = AllocInit1DArrayInt(K_num_prey, 0.0);
		output1DArrayInt(fp,  bm->PREYid, K_num_prey , "bm->PREYid");

		//bm->calcMnum = AllocInit2DArrayDouble(2, bm->K_num_vert_sp, 0.0);
		output2DArray(fp, bm->calcMnum, 2, bm->K_num_vert_sp, "bm->calcMnum");

		//bm->calcFnum = AllocInit2DArrayDouble(2, bm->K_num_vert_sp, 0.0);
		output2DArray(fp, bm->calcFnum, 2, bm->K_num_vert_sp, "bm->calcFnum");

		//bm->calcNstart = AllocInit2DArrayDouble(2, bm->K_num_vert_sp, 0.0);
		output2DArray(fp, bm->calcNstart, 2, bm->K_num_vert_sp, "bm->calcNstart");

		//bm->CatchTS_agedistribOrig = AllocInit3DArrayDouble(bm->K_num_cohorts,bm->K_num_fished_sp,bm->K_num_fisheries, 0.0);
		output3DArray(fp, bm->CatchTS_agedistribOrig, bm->K_num_cohorts,bm->K_num_fished_sp,bm->K_num_fisheries, "bm->CatchTS_agedistribOrig");

		//bm->DiscardTS_agedistribOrig = AllocInit3DArrayDouble(bm->K_num_cohorts,bm->K_num_fished_sp,bm->K_num_fisheries, 0.0);
		output3DArray(fp, bm->DiscardTS_agedistribOrig, bm->K_num_cohorts,bm->K_num_fished_sp,bm->K_num_fisheries, "bm->DiscardTS_agedistribOrig");

		//bm->Fisheries_Indices = (int **)i_alloc2d(tot_target_id+2, bm->K_num_impacted_sp);
		output2DArrayInt(fp, bm->Fisheries_Indices, tot_target_id+2, bm->K_num_impacted_sp, "bm->Fisheries_Indices");

		//bm->FisheriesID = (int **)i_alloc2d(bm->K_num_fisheries, bm->K_num_impacted_sp);
		output2DArrayInt(fp, bm->FisheriesID, bm->K_num_fisheries, bm->K_num_impacted_sp, "bm->FisheriesID");

		//bm->tscatchid = AllocInit1DArrayInt(bm->K_num_fished_sp, 0.0);
		output1DArrayInt(fp, bm->tscatchid, bm->K_num_fished_sp , "bm->tscatchid");

		//bm->tsdiscardid = AllocInit1DArrayInt(bm->K_num_fished_sp, 0.0);
		output1DArrayInt(fp, bm->tsdiscardid, bm->K_num_fished_sp , "bm->tsdiscardid");

		//bm->tseffortid = (int *)i_alloc1d(bm->K_num_fisheries);
		output1DArrayInt(fp, bm->tseffortid, bm->K_num_fisheries , "bm->tseffortid");

		//bm->tsMPAid = (int *)i_alloc1d(bm->K_num_fisheries);
		output1DArrayInt(fp, bm->tsMPAid, bm->K_num_fisheries , "bm->tsMPAid");

		//bm->FUELprms = AllocInit1DArrayDouble(K_num_fuel_prm, 0.0);
		output1DArray(fp, bm->FUELprms, K_num_fuel_prm, "bm->FUELprms");
		
		//bm->SUBFISHERYtarget = (int ***)AllocInit3DArrayDouble(bm->K_num_fished_sp, bm->K_num_subfleet, bm->K_num_fisheries, 0.0);
		output3DArrayInt(fp, bm->SUBFISHERYtarget, bm->K_num_fished_sp, bm->K_num_subfleet, bm->K_num_fisheries, "bm->SUBFISHERYtarget");

		// Check that this file is the same as the orginal file.
		fclose(fp);

		CU_ASSERT(fileCompare(fileName, originalFileName) == 0);
	}
}
