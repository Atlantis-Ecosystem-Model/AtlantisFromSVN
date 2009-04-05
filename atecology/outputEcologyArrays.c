/**************************************************************************//**
 * \file
 * \brief Output the ecology arrays to the given file pointer
 *
 *
 *****************************************************************************/
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <time.h>
#include <math.h>
#include <string.h>
#include <sjwlib.h>
#include <netcdf.h>

#include <atecology.h>
#include <atbiology.h>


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


void outputMigrateIOData(MSEBoxModel *bm, FILE *fp, int speciesIndex)
{
	int b, i;
	int param;

	for(param = 0; param < num_mig_param; param++)
	{
		b = (int)(bm->SP_prms[speciesIndex][num_migrate_id]);
		for(i=0; i<b; i++)
		{
			fprintf(fp, "%d %s %d %d %d %e\n",
				speciesIndex,
				bm->spNAME[speciesIndex],
				param,
				b,
				adult_id,
				MigrateIO[speciesIndex][adult_id][i][param]);


			fprintf(fp, "%d %s %d %d %d %e\n",
			speciesIndex,
			bm->spNAME[speciesIndex],
			param,
			b,
			juv_id,
			MigrateIO[speciesIndex][juv_id][i][param]);
		}
	}
}


void outputspPreyEatValues(MSEBoxModel *bm, FILE *fp, int vertGuild, int b, int guild, int preyID)
{
	int ageGuild;

	if(preyID == -1)
		ageGuild = Not_age_specific_id;
	else
		ageGuild = spAGE_PREYid[preyID];

	if(vertGuild < bm->K_num_vert_sp && guild >= bm->K_num_vert_sp && ageGuild != Not_age_specific_id)
	{
		fprintf(fp, "bm->pSPageeat %d %d %d %.15e\n", vertGuild, b, guild, bm->pSPageeat[vertGuild][b][ageGuild]);
//		printf("ageGuild = %d\n", ageGuild);
//		printf("preyID = %d\n", preyID);
//		printf("guild = %d\n", guild);
//
//		quit("");
	}
	else
	{
		fprintf(fp, "bm->pSPageeat %d %d %d %.15e\n", vertGuild, b, guild, 0.0);
	}

}
void outputEcologyData(MSEBoxModel *bm, FILE *fp)
{
	int speciesIndex, i, cohort;
	int nlayer = bm->wcnz;
	int ncells = bm->nbox;
	int ntotsp = bm->K_num_tot_sp;
	int nvertsp = bm->K_num_vert_sp;
	int ncohorts = bm->K_num_cohorts;
	int nstock = bm->K_num_stocks_per_sp;
	int ninvmig, ninvcohort, nummigsp, nprey;
	int totalNumberVars,  totalNumberDiagVars,  totalNumberDynVars;
	int vertGuild, b, guild;

	totalNumberVars = 2*numwcvar+numepivar+numdiagvar+numfstatvar;
	totalNumberDynVars = 2*numwcvar+numepivar;
	totalNumberDiagVars = numdiagvar+numfstatvar;

	ninvmig = bm->K_num_invmig;
	ninvcohort = bm->K_num_invcohorts;
	nummigsp = bm->K_num_vert_sp + K_num_migrating_inverts;
	nprey = nprey_id;   // Number of Invertebrate prey + detritus and availfish


	//write out the parameters bm->SP_prms values.
	//output2DArray( fp, bm->SP_prms, tot_prms, bm->K_num_tot_sp, "bm->SP_prms");


	//bm->pSPVERTeat = AllocInit4DArrayDouble(2,2,bm->K_num_tot_sp,bm->K_num_tot_sp, 0.0);
	output4DArray( fp, bm->pSPVERTeat, 2,2,bm->K_num_tot_sp,bm->K_num_tot_sp, "bm->pSPVERTeat");

	//for(speciesIndex = 0; speciesIndex < bm->K_num_vert_sp; speciesIndex++)
	for(speciesIndex = 0; speciesIndex < bm->K_num_tot_sp; speciesIndex++)
		if(strlen(FunctGroupArray[speciesIndex].name) > 0)
			outputMigrateIOData(bm, fp, speciesIndex);


	//distribVERT_VERTICAL = AllocInit4DArrayDouble(nvertsp, 2, bm->wcnz, 2, 0.0);
	//output4DArray( fp, distribVERT_VERTICAL,nvertsp, 2, bm->wcnz, 2, "distribVERT_VERTICAL");

	//bm->recruit_hdistrib = AllocInit2DArrayDouble(bm->K_num_vert_sp,bm->nbox,0.0);
	output2DArray( fp, bm->recruit_hdistrib,bm->K_num_vert_sp,bm->nbox, "bm->recruit_hdistrib");

	//bm->stock_struct = AllocInit2DArrayInt(bm->K_num_vert_sp,bm->nbox, 0.0);
	output2DArrayInt( fp, bm->stock_struct,bm->K_num_vert_sp,bm->nbox, "bm->stock_struct");

	//bm->v_stock_struct = AllocInit2DArrayInt(bm->K_num_vert_sp,bm->wcnz, 0.0);
	output2DArrayInt( fp, bm->v_stock_struct,bm->K_num_vert_sp,bm->wcnz, "bm->v_stock_struct");

	//	bm->distribINVERT = AllocInit3DArrayDouble(bm->K_num_invmig, 4, bm->nbox, 0.0);
	//output3DArray( fp, bm->distribINVERT, bm->K_num_invmig, 4, bm->nbox, "bm->distribINVERT");

	/** The eating values */

	//bm->pSPageeat = AllocInit3DArrayDouble(Not_age_specific_id,bm->K_num_cohorts,bm->K_num_vert_sp, 0.0);
	for(vertGuild = 0; vertGuild < bm->K_num_tot_sp; vertGuild++){

		for(b = 0; b < bm->K_num_cohorts; b++){
			for(guild = 0; guild < bm->K_num_vert_sp; guild++)
				outputspPreyEatValues(bm, fp, vertGuild, b, guild, 0);

			/* Now for the inverts */
			outputspPreyEatValues(bm, fp, vertGuild, b, CEPguild_id, CEPinv_id);
			outputspPreyEatValues(bm, fp, vertGuild, b, BFSguild_id, BFSinv_id);
			outputspPreyEatValues(bm, fp, vertGuild, b, BFFguild_id, BFFinv_id);
			outputspPreyEatValues(bm, fp, vertGuild, b, BFDguild_id, BFDinv_id);
			outputspPreyEatValues(bm, fp, vertGuild, b, BGguild_id, BGinv_id);

			outputspPreyEatValues(bm, fp, vertGuild, b, BMDguild_id, BMDinv_id);
			outputspPreyEatValues(bm, fp, vertGuild, b, BMLguild_id, BMLinv_id);
			outputspPreyEatValues(bm, fp, vertGuild, b, BMSguild_id, BMSinv_id);

			outputspPreyEatValues(bm, fp, vertGuild, b, PWNguild_id, PWNinv_id);
			outputspPreyEatValues(bm, fp, vertGuild, b, ZLguild_id, ZLinv_id);
			outputspPreyEatValues(bm, fp, vertGuild, b, BDguild_id, BDinv_id);
			outputspPreyEatValues(bm, fp, vertGuild, b, MAguild_id, MAinv_id);
			outputspPreyEatValues(bm, fp, vertGuild, b, MBguild_id, MBinv_id);
			outputspPreyEatValues(bm, fp, vertGuild, b, SGguild_id, SGinv_id);
			outputspPreyEatValues(bm, fp, vertGuild, b, BCguild_id, BCinv_id);
			outputspPreyEatValues(bm, fp, vertGuild, b, ZGguild_id, ZGinv_id);
			outputspPreyEatValues(bm, fp, vertGuild, b, PLguild_id, PLinv_id);

			outputspPreyEatValues(bm, fp, vertGuild, b, DFguild_id, DFinv_id);
			outputspPreyEatValues(bm, fp, vertGuild, b, PSguild_id, PSinv_id);
			outputspPreyEatValues(bm, fp, vertGuild, b, ZMguild_id, ZMinv_id);
			outputspPreyEatValues(bm, fp, vertGuild, b, ZSguild_id, ZSinv_id);
			outputspPreyEatValues(bm, fp, vertGuild, b, PBguild_id, PBinv_id);

			outputspPreyEatValues(bm, fp, vertGuild, b, BBguild_id, BBinv_id);
			outputspPreyEatValues(bm, fp, vertGuild, b, BOguild_id, BOinv_id);
			outputspPreyEatValues(bm, fp, vertGuild, b, DLguild_id, DLinv_id);
			outputspPreyEatValues(bm, fp, vertGuild, b, DRguild_id, DRinv_id);

			outputspPreyEatValues(bm, fp, vertGuild, b, DCguild_id, BBinv_id);
			outputspPreyEatValues(bm, fp, vertGuild, b, DLsedguild_id, DLsedinv_id);
			outputspPreyEatValues(bm, fp, vertGuild, b, DRsedguild_id, DRsedinv_id);
			outputspPreyEatValues(bm, fp, vertGuild, b, DCsedguild_id, DCsedinv_id);

			outputspPreyEatValues(bm, fp, vertGuild, b, jCEPguild_id, -1);
			outputspPreyEatValues(bm, fp, vertGuild, b, jPWNguild_id, -1);
		}

	}

	printEatDiagnostics(bm, fp, 0, WC, 3);
	printEatDiagnostics(bm, fp, 0, SED, 3);
	printEatDiagnostics(bm, fp, 0, EPIFAUNA, 3);
	
	//bm->distrib = AllocInit4DArrayDouble(bm->K_num_tot_sp, 2, 4, bm->nbox, 0.0);
	output4DArray(fp, bm->distrib , bm->K_num_tot_sp, 2, 4, bm->nbox, "bm->distrib");
	

	//output3DArray( fp, bm->pSPageeat, Not_age_specific_id,bm->K_num_cohorts,bm->K_num_vert_sp, "bm->pSPageeat");

	//bm->C_spVERT = AllocInit2DArrayDouble(bm->K_num_cohorts,bm->K_num_vert_sp,0.0);
	//output2DArray( fp, bm->C_spVERT,bm->K_num_cohorts,bm->K_num_vert_sp, "bm->C_spVERT");

	//bm->mum_spVERT = AllocInit2DArrayDouble(bm->K_num_cohorts,bm->K_num_vert_sp, 0.0);
	//output2DArray( fp, bm->mum_spVERT,bm->K_num_cohorts,bm->K_num_vert_sp, "bm->mum_spVERT");

	//bm->FSPB = AllocInit2DArrayDouble(bm->K_num_cohorts,bm->K_num_vert_sp, 0.0);
	output2DArray( fp, bm->FSPB,bm->K_num_cohorts,bm->K_num_vert_sp, "bm->FSPB");

	//bm->mS = AllocInit3DArrayDouble(2,4,bm->K_num_vert_sp, 0.0);
	output3DArray( fp, bm->mS, 2,4,bm->K_num_vert_sp, "bm->mS");

	//Init4DArrayDouble(MigIOBox, ncells, 3, 2, bm->K_num_migout, 0.0);
	//output4DArray( fp, MigIOBox, ncells, 3, 2, bm->K_num_migout, "MigIOBox");

	//recruit_vdistrib = AllocInit2DArrayDouble(nvertsp, bm->wcnz, 0.0);
	output2DArray( fp, recruit_vdistrib, nvertsp, bm->wcnz, "recruit_vdistrib");

	//distribINVERT_VERTICAL = AllocInit3DArrayDouble(ninvmig, bm->wcnz, 2, 0.0);
	//output3DArray( fp, distribINVERT_VERTICAL, ninvmig, bm->wcnz, 2, "distribINVERT_VERTICAL");

	//KMIGa_i = AllocInit3DArrayDouble(3,bm->K_num_cohorts,bm->K_num_vert_sp, 0.0);
	output3DArray( fp, KMIGa_i,3,bm->K_num_cohorts,bm->K_num_vert_sp, "KMIGa_i");

	//boxVERTpopratio = AllocInit5DArrayDouble(maxspage,ncohorts,nvertsp, nlayer, ncells, 0.0);
	output5DArray( fp, boxVERTpopratio,maxspage,ncohorts,nvertsp, nlayer, ncells, "boxVERTpopratio");

	//bm->tempVERTpopratio = (double ****)d_alloc4d(maxspage,ncohorts,nvertsp,nstock);
	output4DArray( fp, bm->tempVERTpopratio,maxspage,ncohorts,nvertsp,nstock, "bm->tempVERTpopratio");

	//KDENR = AllocInit2DArrayDouble(bm->K_num_stocks_per_sp, nvertsp, 0.0);
	output2DArray( fp, KDENR,bm->K_num_stocks_per_sp, nvertsp, "KDENR");

	//pSTOCK = AllocInit3DArrayDouble(2, bm->K_num_stocks_per_sp, nvertsp, 1.0);
	output3DArray( fp, pSTOCK,2, bm->K_num_stocks_per_sp, nvertsp, "pSTOCK");

	//recSTOCK  = AllocInit2DArrayDouble(bm->K_num_stocks_per_sp, nvertsp, 0.0);
	output2DArray( fp, recSTOCK, bm->K_num_stocks_per_sp, nvertsp, "recSTOCK");

	//bm->HABITATlike = AllocInit3DArrayInt(bm->K_num_cover_types,2,bm->K_num_tot_sp, 0.0);
	output3DArrayInt( fp, bm->HABITATlike, bm->K_num_cover_types,2,bm->K_num_tot_sp, "bm->HABITATlike");

	//spMinMax = AllocInit2DArrayInt(4, nvertsp, 0.0);
	output2DArrayInt( fp, spMinMax, 4, nvertsp, "spMinMax");

	//recover_help = AllocInit2DArrayInt(2,nvertsp, 0.0);
	output2DArrayInt( fp, recover_help, 2,nvertsp, "recover_help");

	//COVERid = (int *)i_alloc1d(K_num_cover_sp);
	output1DArrayInt( fp, COVERid, K_num_cover_sp, "COVERid");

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
	//output3DArray( fp, INVpopratio, 2,ninvcohort,K_num_inv_aging, "INVpopratio");

	for(speciesIndex=0; speciesIndex<bm->K_num_tot_sp; speciesIndex++){
		if(FunctGroupArray[speciesIndex].groupType == AGE_STRUCTURED_BIOMASS){
			for(cohort = 0; cohort < FunctGroupArray[speciesIndex].numCohorts; cohort++)
				for(i = 0; i < 2; i++)
					fprintf(fp, "INVpopratio %d %d %d %.15e\n", speciesIndex, cohort, i, INVpopratio[FunctGroupArray[speciesIndex].spawnID][cohort][i]);
		}
	}



	//MOVEid = AllocInit1DArrayInt(K_num_inv_move, 0.0);
	//output1DArrayInt( fp, MOVEid, K_num_inv_move, "MOVEid");

	//Migration = AllocInit4DArrayDouble(3, ncohorts, 3, nummigsp, 0.0);
	//output4DArray( fp, Migration, 3, ncohorts, 3, bm->K_num_tot_sp, "Migration");

	//Schange = (double **)d_alloc2d(3, Schange_max_num);
	output2DArray( fp, Schange, 3, Schange_max_num, "Schange");

	//sizeMinMax = AllocInit1DArrayDouble(4, 0.0);
	output1DArray( fp, sizeMinMax, 4, "sizeMinMax");

	//spAGE_PREYid = (int *)i_alloc1d(nprey);
	//output1DArrayInt( fp, spAGE_PREYid, nprey, "spAGE_PREYid");

	//spPREYid = (int *)i_alloc1d(nprey);
	//output1DArrayInt( fp, spPREYid, nprey, "spPREYid");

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

	//distrib_VERTICAL = AllocInit4DArrayDouble(bm->K_num_tot_sp, 2, bm->wcnz, 2, 0.0);
	output4DArray( fp, distrib_VERTICAL, bm->K_num_tot_sp, 2, bm->wcnz, 2, "distrib_VERTICAL");

	//bm->tinfo = bm->ntracer * TracerInfo
	for(i = 0; i < bm->ntracer; i++)
		printTracer(bm, fp, i);
}
