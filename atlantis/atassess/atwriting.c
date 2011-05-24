/**************************************************************************//**
\file
\brief Routines to write output
\ingroup atassess

    File:           atwriting.c

    Created:        8/18/2004

    Author:         Beth Fulton

    Purpose:        Routines to write output
					Modified from general bay version of sampling model

    Arguments:      bm    - Pointer to box model.

    Returns:        void

    Revisions:		8/8/2004 Created from southeast writing.c

					20/9/2004 Removed redundant file creations and
					added WriteAssessOut(), initAssessFile() and
					writeAssessResults()

					7/10/2004 Added write out for additional bioloigcal groups
					(PWN, BFF, BML, FBP, FDE, FDF, FVB, SHR, SSK, REP, SP, WDG)

					22/10/2004 Replaced K_num_tot with K_num_tot_assess

*********************************************************************/

#include <stdio.h>
#include <ctype.h>
#include <math.h>
#include <sjwlib.h>
#include "atsample.h"

/**************************************************************************//**
 *	\brief This writes out all the sample output
 *
 *****************************************************************************/
void WriteIndexOut(MSEBoxModel *bm, int ij)
{
//    static FILE *stocknumfp = NULL;
//	static FILE *stockepfp = NULL;
//	static FILE *stockszfp = NULL;
//	static FILE *stockffp = NULL;
//	static FILE *individfp = NULL;
//	static FILE *agefp = NULL;
//	static FILE *physfp = NULL;
//	static FILE *biomfp = NULL;
//	static FILE *catchfp = NULL;
//	static FILE *prodfp = NULL;
//	static FILE *eatfp = NULL;
//	static FILE *discardfp = NULL;
//	static FILE *pbrfp = NULL;
//	static FILE *binbiomfp = NULL;
//	static FILE *binabundfp = NULL;
//	static FILE *abcfp = NULL;
//	static FILE *cvtfp = NULL;
//	static FILE *divfp = NULL;
//	static FILE *habfp = NULL;
//	static FILE *fledgefp = NULL;
//	static FILE *monbetfp = NULL;
//	static FILE *pdfp = NULL;
//	static FILE *nppbfp = NULL;
//	static FILE *avgtlfp = NULL;
//	static FILE *trophspectfp = NULL;
//	static FILE *popfractfp = NULL;
//	static FILE *nifp = NULL;
//	static FILE *TLfp = NULL;
//	static FILE *soifp = NULL;
//	static FILE *mortfp = NULL;
//	static FILE *totbiomfp = NULL;
//	static FILE *maxlfp = NULL;

	if( verbose )
		fprintf(stderr,"Writing output\n");

	/* Initialise files if necessary */
    if( !bm->atAssessModule->stocknumfp )
    	bm->atAssessModule->stocknumfp = initStockNumFile(bm);
    if( !bm->atAssessModule->stockepfp )
    	bm->atAssessModule->stockepfp = initStockEPFile(bm);
    if( !bm->atAssessModule->stockszfp )
    	bm->atAssessModule->stockszfp = initStockSzFile(bm);
    if( !bm->atAssessModule->stockffp )
    	bm->atAssessModule->stockffp = initStockFFile(bm);
	if( !bm->atAssessModule->individfp )
		bm->atAssessModule->individfp = initIndividFile(bm);
	if( !bm->atAssessModule->agefp && bm->ageout)
		bm->atAssessModule->agefp = initAgeFile(bm);
	if( !bm->atAssessModule->physfp )
		bm->atAssessModule->physfp = initPhysFile(bm);
	if( !bm->atAssessModule->biomfp )
		bm->atAssessModule->biomfp = initBiomFile(bm);
	if( !bm->atAssessModule->catchfp )
		bm->atAssessModule->catchfp = initCatchFile(bm);
	if( !bm->atAssessModule->prodfp )
		bm->atAssessModule->prodfp = initProdFile(bm);
	if( !bm->atAssessModule->eatfp )
		bm->atAssessModule->eatfp = initEatFile(bm);
	if( !bm->atAssessModule->TLfp )
		bm->atAssessModule->TLfp = initTLFile(bm);
	if( !bm->atAssessModule->soifp )
		bm->atAssessModule->soifp = initSoiFile(bm);
	if( !bm->atAssessModule->discardfp )
		bm->atAssessModule->discardfp = initDiscardFile(bm);
	if( !bm->atAssessModule->pbrfp )
		bm->atAssessModule->pbrfp = initPbrFile(bm);
	if( !bm->atAssessModule->binbiomfp )
		bm->atAssessModule->binbiomfp = initBinbiomFile(bm);
	if( !bm->atAssessModule->binabundfp )
		bm->atAssessModule->binabundfp = initBinabundFile(bm);
	if( !bm->atAssessModule->abcfp )
		bm->atAssessModule->abcfp = initAbcFile(bm);
	if( !bm->atAssessModule->cvtfp )
		bm->atAssessModule->cvtfp = initCvtFile(bm);
	if( !bm->atAssessModule->divfp )
		bm->atAssessModule->divfp = initDivFile(bm);
	if( !bm->atAssessModule->habfp )
		bm->atAssessModule->habfp = initHabFile(bm);
	if( !bm->atAssessModule->fledgefp )
		bm->atAssessModule->fledgefp = initFledgeFile(bm);
	if( !bm->atAssessModule->monbetfp )
		bm->atAssessModule->monbetfp = initMonbetFile(bm);
	if( !bm->atAssessModule->pdfp )
		bm->atAssessModule->pdfp = initPdFile(bm);
	if( !bm->atAssessModule->nppbfp )
		bm->atAssessModule->nppbfp = initNppbFile(bm);
	if( !bm->atAssessModule->avgtlfp )
		bm->atAssessModule->avgtlfp = initAvgtlFile(bm);
	if( !bm->atAssessModule->trophspectfp )
		bm->atAssessModule->trophspectfp = initTrophSpectraFile(bm);
	if( !bm->atAssessModule->popfractfp )
		bm->atAssessModule->popfractfp = initPopFractFile(bm);
	if( !bm->atAssessModule->nifp )
		bm->atAssessModule->nifp = initNetwkFile(bm);
	if( !bm->atAssessModule->mortfp )
		bm->atAssessModule->mortfp = initMortFile(bm);
	if( !bm->atAssessModule->totbiomfp )
		bm->atAssessModule->totbiomfp = initTotBiomFile(bm);
	if( !bm->atAssessModule->maxlfp )
		bm->atAssessModule->maxlfp = initMaxLFile(bm);

	/* Write files */
	writeStockNums(bm->atAssessModule->stocknumfp,bm,ij,sample_id);
	writeStockEP(bm->atAssessModule->stockepfp,bm,ij,sample_id);
	writeStockSize(bm->atAssessModule->stockszfp,bm,ij,sample_id);
	writeStockF(bm->atAssessModule->stockffp,bm,ij,sample_id);
	writeIndivids(bm->atAssessModule->individfp,bm,ij,sample_id);
	writePhyss(bm->atAssessModule->physfp,bm,ij,sample_id);
	writeBioms(bm->atAssessModule->biomfp,bm,ij,sample_id);
	writeCatchs(bm->atAssessModule->catchfp,bm,ij,sample_id);
	writeProds(bm->atAssessModule->prodfp,bm,ij,sample_id);
	writeEats(bm->atAssessModule->eatfp,bm,ij,sample_id);
	writeDiscards(bm->atAssessModule->discardfp,bm,ij);
	writePbrs(bm->atAssessModule->pbrfp,bm,ij);
	writeBinbioms(bm->atAssessModule->binbiomfp,bm,ij);
	writeBinabunds(bm->atAssessModule->binabundfp,bm,ij);
	writeAbcs(bm->atAssessModule->abcfp,bm,ij);
	writeCvts(bm->atAssessModule->cvtfp,bm,ij);
	writeDivs(bm->atAssessModule->divfp,bm,ij);
	writeHabs(bm->atAssessModule->habfp,bm,ij);
	writeFledges(bm->atAssessModule->fledgefp,bm,ij);
	writeMonbets(bm->atAssessModule->monbetfp,bm,ij);
	writePds(bm->atAssessModule->pdfp,bm,ij);
	writeNppbs(bm->atAssessModule->nppbfp,bm,ij);
	writeAvgtls(bm->atAssessModule->avgtlfp,bm,ij);
	writeTrophSpec(bm->atAssessModule->trophspectfp,bm,ij);
	writePopFracts(bm->atAssessModule->popfractfp,bm,ij);
	writeNetwkInfos(bm->atAssessModule->nifp,bm,ij);
	writeTLs(bm->atAssessModule->TLfp,bm,ij,TL);
	writeSois(bm->atAssessModule->soifp,bm,ij);
	writeMorts(bm->atAssessModule->mortfp,bm,ij);
	writeMaxLs(bm->atAssessModule->maxlfp,bm,ij);
	writeTotBioms(bm->atAssessModule->totbiomfp,bm,ij);

	if(bm->ageout)
		writeAges(bm->atAssessModule->agefp,bm,ij,sample_id);

	return;
}


/**************************************************************************//**
 *
 *	\brief Routine to initialise stock information file
 *
 *****************************************************************************/
FILE * initStockNumFile(MSEBoxModel *bm)
{
	int i = 0;
    FILE *fid;
    char *fname = "stocknuminfo.txt";

    /* Create file */
    if( (fid=Util_fopen(bm, fname, "w")) == NULL )
	quit("initStockNumsFile: Can't open %s\n",fname);

     /* Column definitions */
    fprintf(fid,"#Time Zone ");
	for(i=0; i<bm->K_num_vert_sp; i++){
		fprintf(fid,"%s_Biom ",bm->spNAME[i]);
	}
	for(i=0; i<bm->K_num_vert_sp; i++){
		fprintf(fid,"%s_NumStock ",bm->spNAME[i]);
	}
	for(i=0; i<bm->K_num_vert_sp; i++){
		fprintf(fid,"%s_NumCatch ",bm->spNAME[i]);
	}
	for(i=0; i<bm->K_num_vert_sp; i++){
		fprintf(fid,"%s_Discards ",bm->spNAME[i]);
	}
	fprintf(fid,"#\n");

    /* Return file pointer */
    return(fid);
}


/**************************************************************************//**
 *
 *	\brief Routine to write data to the stock information file
 *
 *****************************************************************************/
void writeStockNums(FILE *fid, MSEBoxModel *bm, int ij, int id)
{
    int z = 0, k = 0;
	double area_correct = 0.0;

	if( verbose > 1)
		fprintf(stderr,"Write stock numbers\n");

	for(z=0; z<bm->nfzones; z++){
		/* Write Time */
		fprintf(fid,"%d ",ij);

		/* Write Zone */
		fprintf(fid,"%d ",z);

		/* Write Info */
		if(bm->flagareacorrect)
			area_correct = (zonearea[z] / (1000.0*1000.0)) + small_num;			/* So can get output per km2 from m2 total areas*/
		else
			area_correct = 1.0;

		for(k=0; k<bm->K_num_vert_sp; k++)
			fprintf(fid,"%.8g ", stockinfo[sbiomass_id][k][z][id] * mg_2_tonne / area_correct);

		for(k=0; k<bm->K_num_vert_sp; k++)
			fprintf(fid,"%.8g ", stockinfo[sstocknums_id][k][z][id]);

		for(k=0; k<bm->K_num_vert_sp; k++)
			fprintf(fid,"%.8g ", stockinfo[scatchnums_id][k][z][id]);

		for(k=0; k<bm->K_num_vert_sp; k++)
			fprintf(fid,"%.8g ", stockinfo[sdiscardnums_id][k][z][id]);

		/* New line */
		fprintf(fid,"\n");
	}

	return;
}
/**************************************************************************//**
 *
 *	\brief Routine to initialise stock EP information file
 *
 *****************************************************************************/
FILE * initStockEPFile(MSEBoxModel *bm)
{
	int i = 0;
    FILE *fid;
    char *fname = "stockprodinfo.txt";

    /* Create file */
    if( (fid=Util_fopen(bm, fname, "w")) == NULL )
	quit("initStockEPFile: Can't open %s\n",fname);

    /* Column definitions */
	fprintf(fid,"#Time Zone ");
	for(i=0; i<bm->K_num_vert_sp; i++){
		fprintf(fid,"%s_Prod ",bm->spNAME[i]);
	}
	for(i=0; i<bm->K_num_vert_sp; i++){
		fprintf(fid,"%s_Eat ",bm->spNAME[i]);
	}
	fprintf(fid,"#\n");

    /* Return file pointer */
    return(fid);
}

/**************************************************************************//**
 *
 *	\brief Routine to write out the data to the EP stock information file
 *
 *****************************************************************************/
void writeStockEP(FILE *fid, MSEBoxModel *bm, int ij, int id)
{
    int z = 0, k = 0;

	if( verbose > 1)
		fprintf(stderr,"Write stock production\n");

	for(z=0; z<bm->nfzones; z++){
		/* Write Time */
		fprintf(fid,"%d ",ij);

		/* Write Zone */
		fprintf(fid,"%d ",z);

		/* Write Info */
		for(k=0; k<bm->K_num_vert_sp; k++)
			fprintf(fid,"%.8g ", stockinfo[sprod_id][k][z][id]);

		for(k=0; k<bm->K_num_vert_sp; k++)
			fprintf(fid,"%.8g ", stockinfo[seat_id][k][z][id]);

		/* New line */
		fprintf(fid,"\n");
	}

	return;
}

/**************************************************************************//**
 *
 *	\brief Routine to initialise the stock Sz information file
 *
 *****************************************************************************/
FILE * initStockSzFile(MSEBoxModel *bm)
{
	int i = 0;
    FILE *fid;
    char *fname = "stocksizeinfo.txt";

    /* Create file */
    if( (fid=Util_fopen(bm, fname, "w")) == NULL )
	quit("initStockSZFile: Can't open %s\n",fname);

    /* Column definitions */
	fprintf(fid,"#Time Zone ");
	for(i=0; i<bm->K_num_vert_sp; i++){
		fprintf(fid,"%s_Sizemat ",bm->spNAME[i]);
	}
	for(i=0; i<bm->K_num_vert_sp; i++){
		fprintf(fid,"%s_Condn ",bm->spNAME[i]);
	}
	fprintf(fid,"#\n");

    /* Return file pointer */
    return(fid);
}

/**************************************************************************//**
 *
 *	\brief Routine to write out data to the stock size information file
 *
 *****************************************************************************/
void writeStockSize(FILE *fid, MSEBoxModel *bm, int ij, int id)
{
    int z = 0, k = 0;

	if( verbose > 1)
		fprintf(stderr,"Write stock condition info\n");

	for(z=0; z<bm->nfzones; z++){
		/* Write Time */
		fprintf(fid,"%d ",ij);

		/* Write Zone */
		fprintf(fid,"%d ",z);

		/* Write Info */
		for(k=0; k<bm->K_num_vert_sp; k++)
			fprintf(fid,"%.8g ", stockinfo[ssizemat_id][k][z][id]);

		for(k=0; k<bm->K_num_vert_sp; k++)
			fprintf(fid,"%.8g ", stockinfo[scondn_id][k][z][id]);

		/* New line */
		fprintf(fid,"\n");
	}

	return;
}

/**************************************************************************//**
 *
 *	\brief Routine to initialise the stock F information file
 *
 *****************************************************************************/
FILE * initStockFFile(MSEBoxModel *bm)
{
	int i = 0;
    FILE *fid;
    char *fname = "stockcatchinfo.txt";

    /* Create file */
    if( (fid=Util_fopen(bm, fname, "w")) == NULL )
	quit("initStockFFile: Can't open %s\n",fname);

    /* Column definitions */
	fprintf(fid,"#Time Zone ");
	for(i=0; i<bm->K_num_vert_sp; i++){
		fprintf(fid,"%s_Catch ",bm->spNAME[i]);
	}
	for(i=0; i<bm->K_num_vert_sp; i++){
		fprintf(fid,"%s_Discards ",bm->spNAME[i]);
	}
	for(i=0; i<bm->K_num_vert_sp; i++){
		fprintf(fid,"%s_Effort ",bm->spNAME[i]);
	}
	for(i=0; i<bm->K_num_vert_sp; i++){
		fprintf(fid,"%s_CPUE ",bm->spNAME[i]);
	}
	fprintf(fid,"#\n");

    /* Return file pointer */
    return(fid);
}

/**************************************************************************//**
 *
 *	\brief Routine to write out data to the stock F information file
 *
 *****************************************************************************/
void writeStockF(FILE *fid, MSEBoxModel *bm, int ij, int id)
{
    int z = 0, k = 0;

	if( verbose > 1)
		fprintf(stderr,"Stock catch info\n");

	for(z=0; z<bm->nfzones; z++){
		/* Write Time */
		fprintf(fid,"%d ",ij);

		/* Write Zone */
		fprintf(fid,"%d ",z);

		/* Write Info */
		for(k=0; k<bm->K_num_vert_sp; k++)
			fprintf(fid,"%.8g ", stockinfo[stotcatch_id][k][z][id]);

		for(k=0; k<bm->K_num_vert_sp; k++)
			fprintf(fid,"%.8g ", stockinfo[sdiscards_id][k][z][id]);

		for(k=0; k<bm->K_num_vert_sp; k++)
			fprintf(fid,"%.8g ", stockinfo[stoteffort_id][k][z][id]);

		for(k=0; k<bm->K_num_vert_sp; k++)
			fprintf(fid,"%.8g ", stockinfo[stotcatch_id][k][z][id]/stockinfo[stoteffort_id][k][z][id]);

		/* New line */
		fprintf(fid,"\n");
	}

	return;
}

/**************************************************************************//**
 *
 *	\brief Routine to initialise individual stock information file
 *
 *****************************************************************************/
FILE *initIndividFile(MSEBoxModel *bm)
{
    FILE *fid;
    char *fname = "individinfo.txt";

    /* Create file */
    if( (fid=Util_fopen(bm, fname, "w")) == NULL )
	quit("initIndividFile: Can't open %s\n",fname);

    /* Column definitions */
    fprintf(fid,"#Time Zone Species Bin Weight NumStock NumCatch Biom Discards q condn #\n");

    /* Return file pointer */
    return(fid);
}


/**************************************************************************//**
 *
 *	\brief Routine to write data to the individual stock information file
 *
 *****************************************************************************/
void writeIndivids(FILE *fid, MSEBoxModel *bm, int ij, int id)
{
    int j = 0, z = 0, k = 0, sp = 0;

	if( verbose > 1)
		fprintf(stderr,"Write individual info\n");

	for(sp=0; sp<bm->K_num_vert_sp; sp++){
		for(k=0; k<bm->K_num_size; k++){
			for(z=0; z<bm->nfzones; z++){
				/* Write Time */
				fprintf(fid,"%d ",ij);

				/* Write Zone */
				fprintf(fid,"%d ",z);

				/* Write Species */
				fprintf(fid,"%d ",sp);

				/* Write Bin */
				fprintf(fid,"%d ",k);

				/* Write Info */
				for(j=0; j<7; j++)
					fprintf(fid,"%.8g ",individVERTinfo[j][k][sp][z][id]);

				/* New line */
				fprintf(fid,"\n");
			}
		}
	}

	return;
}

/**************************************************************************//**
 *
 *	\brief Routine to initialise the Age Length stock information file
 *
 *****************************************************************************/
FILE * initAgeFile(MSEBoxModel *bm)
{
    FILE *fid;
    char *fname = "ageinfo.txt";

    /* Create file */
    if( (fid=Util_fopen(bm, fname, "w")) == NULL )
	quit("initAgeFile: Can't open %s\n",fname);

    /* Column definitions */
    fprintf(fid,"#Time Zone Species Age Bin0 Bin1 Bin2 Bin3 Bin4 Bin5 Bin6 Bin7 Bin8 Bin9 Bin10 #\n");

    /* Return file pointer */
    return(fid);
}


/**************************************************************************//**
 *
 *	\brief Routine to write data to the Age Length stock information file
 *
 *****************************************************************************/
void writeAges(FILE *fid, MSEBoxModel *bm, int ij, int id)
{
    int j = 0, z = 0, k = 0, sp = 0;

	if( verbose > 1)
		fprintf(stderr,"Write age info\n");

	for(sp=0; sp<bm->K_num_vert_sp; sp++){
		for(k=0; k<bm->maxage; k++){
			for(z=0; z<bm->nfzones; z++){
				/* Write Time */
				fprintf(fid,"%d ",ij);

				/* Write Zone */
				fprintf(fid,"%d ",z);

				/* Write Species */
				fprintf(fid,"%d ",sp);

				/* Write Age */
				fprintf(fid,"%d ",k);

				/* Write Info */
				for(j=0; j<bm->K_num_size; j++)
					fprintf(fid,"%.8g ",agelengthkey[j][k][sp][z][id]);

				/* New line */
				fprintf(fid,"\n");
			}
		}
	}

	return;
}

/**************************************************************************//**
 *
 *	\brief Routine to initialise the physical and nutrient information file
 *
 *****************************************************************************/
FILE * initPhysFile(MSEBoxModel *bm)
{
    FILE *fid;
    char *fname = "physinfo.txt";

    /* Create file */
    if( (fid=Util_fopen(bm, fname, "w")) == NULL )
	quit("initPhysFile: Can't open %s\n",fname);

    /* Column definitions */
    fprintf(fid,"#Time Zone Salt LightWc LightSed O2 DON DIN Chla nitrif denitrif #\n");

    /* Return file pointer */
    return(fid);
}

/**************************************************************************//**
 *
 *	\brief Routine to write data to the physical and nutrient information file
 *
 *****************************************************************************/
void writePhyss(FILE *fid, MSEBoxModel *bm, int ij, int id)
{
    int j = 0, z = 0;

	if( verbose > 1)
		fprintf(stderr,"Write physics\n");


	for(z=0; z<bm->nfzones; z++){

		/* Write Time */
		fprintf(fid,"%d ",ij);

		/* Write Zone */
		fprintf(fid,"%d ",z);

		/* Write Info */
		for(j=0; j<6; j++)
			fprintf(fid,"%.8g ",samplephys[j][z][id]);
		for(j=2; j>=0; j--)
			fprintf(fid,"%.8g ",sampleprocess[j][z][id]);

		/* New line */
		fprintf(fid,"\n");
	}

	return;
}

/**************************************************************************//**
 *
 *	\brief Routine to initialise the Invertebrate Biomass information file
 *
 *****************************************************************************/
FILE * initBiomFile(MSEBoxModel *bm)
{
	int i = 0;
    FILE *fid;
    char *fname = "biominfo.txt";

    /* Create file */
    if( (fid=Util_fopen(bm, fname, "w")) == NULL )
	quit("initBiomFile: Can't open %s\n",fname);

    /* Column definitions */
	fprintf(fid,"#Time Zone ");
	for(i=PLinv_id; i<DRsedinv_id; i++){
		fprintf(fid,"%s ",spInvName[i]);
	}
	fprintf(fid,"#\n");

    /* Return file pointer */
    return(fid);
}

/**************************************************************************//**
 *
 *	\brief Routine to write data to the Invertebrate Biomass information file
 *
 *****************************************************************************/
void writeBioms(FILE *fid, MSEBoxModel *bm, int ij, int id)
{
    int j = 0, z = 0;
	double area_correct = 0.0;

	if( verbose > 1)
		fprintf(stderr,"Write biomasses\n");


	for(z=0; z<bm->nfzones; z++){

		/* Write Time */
		fprintf(fid,"%d ",ij);

		/* Write Zone */
		fprintf(fid,"%d ",z);

		/* Write Info */
		if(bm->flagareacorrect)
			area_correct = (zonearea[z] / (1000.0*1000.0)) + small_num;			/* So can get output per km2 from m2 total areas*/
		else
			area_correct = 1.0;

		for(j=0; j<bm->K_num_invert; j++)
			fprintf(fid,"%.8g ",samplebiom[j][z][id] * mg_2_tonne / area_correct);

		for(j=DLinv_id; j<bm->K_num_invert+bm->K_num_detritus; j++)
			fprintf(fid,"%.8g ",samplebiom[j][z][id] * mg_2_tonne / area_correct);

		/* New line */
		fprintf(fid,"\n");
	}

	return;
}

/**************************************************************************//**
 *
 *	\brief Routine to initialise the Invertebrate Catch information file
 *
 *****************************************************************************/
FILE * initCatchFile(MSEBoxModel *bm)
{
	int i;
    FILE *fid;
    char *fname = "catchinfo.txt";

    /* Create file */
    if( (fid=Util_fopen(bm, fname, "w")) == NULL )
	quit("initCatchFile: Can't open %s\n",fname);

    /* Column definitions */
	fprintf(fid,"#Time Zone ");
	for(i=CEPguild_id; i<MAguild_id; i++){
		fprintf(fid,"Catch%s ",bm->spNAME[i]);
	}
	for(i=CEPguild_id; i<MAguild_id; i++){
		fprintf(fid,"Eff%s ",bm->spNAME[i]);
	}
	for(i=CEPguild_id; i<MAguild_id; i++){
		fprintf(fid,"Dis%s ",bm->spNAME[i]);
	}
	for(i=CEPguild_id; i<MAguild_id; i++){
		fprintf(fid,"CPUE%s ",bm->spNAME[i]);
	}
	fprintf(fid,"#\n");

    /* Return file pointer */
    return(fid);
}

/**************************************************************************//**
 *
 *	\brief Routine to write data to the Invertebrate Biomass information file
 *
 *****************************************************************************/
void writeCatchs(FILE *fid, MSEBoxModel *bm, int ij, int id)
{
    int j = 0, z = 0, sp = 0;

	if( verbose > 1)
		fprintf(stderr,"Write invertebrate catches\n");


	for(z=0; z<bm->nfzones; z++){

		/* Write Time */
		fprintf(fid,"%d ",ij);

		/* Write Zone */
		fprintf(fid,"%d ",z);

		/* Write Info */
		for(sp=0; sp<bm->K_num_invfished; sp++){
			for(j=0; j<3; j++){
				fprintf(fid,"%.8g ",invstockinfo[j][sp][z][id]);
			}
			fprintf(fid,"%.8g ",invstockinfo[0][sp][z][id]/(invstockinfo[1][sp][z][id] + small_num));
		}

		/* New line */
		fprintf(fid,"\n");
	}

	return;
}

/**************************************************************************//**
 *
 *	\brief Routine to initialise the Invertebrate Production information file
 *
 *****************************************************************************/
FILE * initProdFile(MSEBoxModel *bm)
{
	int i = 0;
    FILE *fid;
    char *fname = "prodinfo.txt";

    /* Create file */
    if( (fid=Util_fopen(bm, fname, "w")) == NULL )
	quit("initProdFile: Can't open %s\n",fname);

    /* Column definitions */
	fprintf(fid,"#Time Zone ");
	for(i=PLinv_id; i<DLinv_id; i++){
		fprintf(fid,"%sp ",spInvName[i]);
	}
	fprintf(fid,"#\n");

    /* Return file pointer */
    return(fid);
}

/**************************************************************************//**
 *
 *	\brief Routine to write data to the Invertebrate Production  information file
 *
 *****************************************************************************/
void writeProds(FILE *fid, MSEBoxModel *bm, int ij, int id)
{
    int j = 0, z = 0;

	if( verbose > 1)
		fprintf(stderr,"Write production\n");


	for(z=0; z<bm->nfzones; z++){

		/* Write Time */
		fprintf(fid,"%d ",ij);

		/* Write Zone */
		fprintf(fid,"%d ",z);

		/* Write Info */
		for(j=0; j<bm->K_num_prod; j++)
			fprintf(fid,"%.8g ",sampleprod[j][z][id]);

		/* New line */
		fprintf(fid,"\n");
	}

	return;
}

/**************************************************************************//**
 *
 *	\brief Routine to initialise the Invertebrate Consumption information file
 *
 *****************************************************************************/
FILE * initEatFile(MSEBoxModel *bm)
{
	int i = 0;
    FILE *fid;
    char *fname = "eatinfo.txt";

    /* Create file */
    if( (fid=Util_fopen(bm, fname, "w")) == NULL )
	quit("initEatFile: Can't open %s\n",fname);

    /* Column definitions */
	fprintf(fid,"#Time Zone ");
	for(i=ZSinv_id; i<MAinv_id; i++){
		fprintf(fid,"%se ",spInvName[i]);
	}
	fprintf(fid,"#\n");

    /* Return file pointer */
    return(fid);
}

/**************************************************************************//**
 *
 *	\brief Routine to write data to the Invertebrate Consumption information file
 *
 *****************************************************************************/
void writeEats(FILE *fid, MSEBoxModel *bm, int ij, int id)
{
    int j = 0, z = 0;

	if( verbose > 1)
		fprintf(stderr,"Write consumption\n");


	for(z=0; z<bm->nfzones; z++){

		/* Write Time */
		fprintf(fid,"%d ",ij);

		/* Write Zone */
		fprintf(fid,"%d ",z);

		/* Write Info */
		for(j=0; j<bm->K_num_eat; j++)
			fprintf(fid,"%.8g ",sampleeat[j][z][id]);

		/* New line */
		fprintf(fid,"\n");
	}

	return;
}

/**************************************************************************//**
 *
 *	\brief Routine to initialise the Inshore Data Matrix information file
 *
 *****************************************************************************/
FILE * initinDietFile(MSEBoxModel *bm)
{
	int i = 0;
    FILE *fid;
    char *fname = "indietinfo.txt";

    /* Create file */
    if( (fid=Util_fopen(bm, fname, "w")) == NULL )
	quit("initinDietFile: Can't open %s\n",fname);

    /* Column definitions */
    fprintf(fid,"#Time Location ");
	for(i=PLpred_id; i<DCsedpred_id+1; i++){
		fprintf(fid,"%s ",spNetName[i]);
	}
    fprintf(fid,"#\n");

    /* Return file pointer */
    return(fid);
}

/**************************************************************************//**
 *
 *	\brief Routine to write data to the Inshore Data Matrix information file
 *
 *****************************************************************************/
void writeinDiets(FILE *fid, MSEBoxModel *bm, int ij, double **indiet)
{
    int j = 0, i = 0;

	if( verbose > 1)
		fprintf(stderr,"Write inshore diet information\n");

	if( verbose > 1)
		fprintf(stderr,"Writing inshore diets\n");


	for(i=0; i<bm->K_num_tot_assess; i++){

		/* Write Time */
		fprintf(fid,"%d ",ij);

		/* Write Prey */
		fprintf(fid,"%d ",i);

		/* Write Info */
		for(j=0; j<bm->K_num_tot_assess; j++)
			fprintf(fid,"%.8g ",indiet[j][i]);

		/* New line */
		fprintf(fid,"\n");
	}

	return;
}

/**************************************************************************//**
 *
 *	\brief Routine to initialise the Offshore Data Matrix information file
 *
 *****************************************************************************/
FILE * initoffDietFile(MSEBoxModel *bm)
{
	int i = 0;
    FILE *fid;
    char *fname = "offdietinfo.txt";

    /* Create file */
    if( (fid=Util_fopen(bm, fname, "w")) == NULL )
	quit("initoffDietFile: Can't open %s\n",fname);

    /* Column definitions */
    fprintf(fid,"#Time Location ");
	for(i=PLpred_id; i<DCsedpred_id+1; i++){
		fprintf(fid,"%s ",spNetName[i]);
	}
    fprintf(fid,"#\n");

    /* Return file pointer */
    return(fid);
}


/**************************************************************************//**
 *
 *	\brief Routine to write data to the Offshore Data Matrix information file
 *
 *****************************************************************************/
void writeoffDiets(FILE *fid, MSEBoxModel *bm, int ij, double **offdiet)
{
    int j = 0, i = 0;

	if( verbose > 1)
		fprintf(stderr,"offshore diet information\n");

	if( verbose > 1)
		fprintf(stderr,"Writing offshore diets\n");


	for(i=0; i<bm->K_num_tot_assess; i++){

		/* Write Time */
		fprintf(fid,"%d ",ij);

		/* Write Prey */
		fprintf(fid,"%d ",i);

		/* Write Info */
		for(j=0; j<bm->K_num_tot_assess; j++)
			fprintf(fid,"%.8g ",offdiet[j][i]);

		/* New line */
		fprintf(fid,"\n");
	}

	return;
}

/**************************************************************************//**
 *
 *	\brief Routine to initialise the Trophic level information file
 *
 *****************************************************************************/
FILE * initTLFile(MSEBoxModel *bm)
{
	int i = 0;
    FILE *fid;
    char *fname = "TLinfo.txt";

    /* Create file */
    if( (fid=Util_fopen(bm, fname, "w")) == NULL )
	quit("initTLFile: Can't open %s\n",fname);

    /* Column definitions */
    fprintf(fid,"#Time Location ");
	for(i=PLpred_id; i<DCsedpred_id+1; i++){
		fprintf(fid,"%s ",spNetName[i]);
	}
    fprintf(fid,"#\n");

    /* Return file pointer */
    return(fid);
}


/**************************************************************************//**
 *
 *	\brief Routine to write data to the Trophic level information file
 *
 *****************************************************************************/
void writeTLs(FILE *fid, MSEBoxModel *bm, int ij, double **tl)
{
    int j = 0;

	if( verbose > 1)
		fprintf(stderr,"Write trophic level information\n");

	/* Write Time */
	fprintf(fid,"%d ",ij);

	/* Write Location */
	fprintf(fid,"In ");

	/* Write Inshore Info */
	for(j=0; j<bm->K_num_tot_assess; j++)
		fprintf(fid,"%.8g ",tl[0][j]);

	/* New line */
	fprintf(fid,"\n");

	/* Write Time */
	fprintf(fid,"%d ",ij);

	/* Write Location */
	fprintf(fid,"Off ");

	/* Write Offshore Info */
	for(j=0; j<bm->K_num_tot_assess; j++)
		fprintf(fid,"%.8g ",tl[1][j]);

	/* New line */
	fprintf(fid,"\n");

	/* Write Time */
	fprintf(fid,"%d ",ij);

	/* Write Location */
	fprintf(fid,"Tot ");

	/* Write Offshore Info */
	for(j=0; j<bm->K_num_tot_assess; j++)
		fprintf(fid,"%.8g ",tl[2][j]);

	/* New line */
	fprintf(fid,"\n");

	return;
}

/**************************************************************************//**
 *
 *	\brief Routine to initialise the Discard information file
 *
 *****************************************************************************/
FILE * initDiscardFile(MSEBoxModel *bm)
{
    FILE *fid;
    char *fname = "discardindex.txt";

    /* Create file */
    if( (fid=Util_fopen(bm, fname, "w")) == NULL )
	quit("initDiscardFile: Can't open %s\n",fname);

    /* Column definitions */
    fprintf(fid,"#Time Zone DiscardRate#\n");

    /* Return file pointer */
    return(fid);
}

/**************************************************************************//**
 *
 *	\brief Routine to write data to the Discard information file
 *
 *****************************************************************************/
void writeDiscards(FILE *fid, MSEBoxModel *bm, int ij)
{
    int z = 0;

	if( verbose > 1)
		fprintf(stderr,"Write discards\n");


	for(z=0; z<bm->nfzones+1; z++){

		/* Write Time */
		fprintf(fid,"%d ",ij);

		/* Write Zone */
		fprintf(fid,"%d ",z);

		/* Write Index */
		fprintf(fid,"%.8g\n",disrate[z]);

	}

	return;
}


/**************************************************************************//**
 *
 *	\brief Routine to initialise the PBR indices information file
 *
 *****************************************************************************/
FILE * initPbrFile(MSEBoxModel *bm)
{
	int i = 0;
    FILE *fid;
    char *fname = "pbrindex.txt";

    /* Create file */
    if( (fid=Util_fopen(bm, fname, "w")) == NULL )
	quit("initPbrFile: Can't open %s\n",fname);

	    /* Column definitions */
    fprintf(fid,"#Time Zone ");
	for(i=0; i<bm->K_num_vert_sp; i++){
		fprintf(fid,"PBR_%s ",bm->spNAME[i]);
	}
	fprintf(fid,"PBR_CEP #\n");

    /* Return file pointer */
    return(fid);
}


/**************************************************************************//**
 *
 *	\brief Routine to write data to the Discard information file
 *
 *****************************************************************************/
void writePbrs(FILE *fid, MSEBoxModel *bm, int ij)
{
    int j = 0, z = 0;

	if( verbose > 1)
		fprintf(stderr,"Write PBR\n");


	for(z=0; z<bm->nfzones+1; z++){

		/* Write Time */
		fprintf(fid,"%d ",ij);

		/* Write Zone */
		fprintf(fid,"%d ",z);

		/* Write Info */
		for(j=0; j<bm->K_num_vert_sp; j++)
			fprintf(fid,"%.8g ",PBRcat[j][z]);

		fprintf(fid,"%.8g ",PBRcat[CEPguild_id][z]);

		/* New line */
		fprintf(fid,"\n");

	}

	return;
}

/**************************************************************************//**
 *
 *	\brief Routine to initialise the Biomass size spectra indices file
 *
 *****************************************************************************/
FILE * initBinbiomFile(MSEBoxModel *bm)
{
    FILE *fid;
    char *fname = "biombinindex.txt";

    /* Create file */
    if( (fid=Util_fopen(bm, fname, "w")) == NULL )
	quit("initBinbiomsFile: Can't open %s\n",fname);

    /* Column definitions */
    fprintf(fid,"#Time Zone p0 p1 p2 p3 p4 p5 p6 p7 p8 p9 p10 p11 p12 p13 p14 p15 p16 p17 p18 p19 p20 p21 p22 p23 p24 p25 p26 p27 p28 p29 p30 p31 p32 p33 p34 s0 s1 s2 s3 #\n");

    /* Return file pointer */
    return(fid);
}

/**************************************************************************//**
 *
 *	\brief Routine to write data to the Biomass size spectra indices file
 *
 *****************************************************************************/
void writeBinbioms(FILE *fid, MSEBoxModel *bm, int ij)
{
    int j = 0, z = 0;

	if( verbose > 1)
		fprintf(stderr,"Write biomass bins\n");


	for(z=0; z<bm->nfzones+1; z++){

		/* Write Time */
		fprintf(fid,"%d ",ij);

		/* Write Zone */
		fprintf(fid,"%d ",z);

		/* Write Biomass Bin Info */
		for(j=0; j<bm->K_num_pelbin; j++)
			fprintf(fid,"%.8g ",pelbin[j][0][z]);
		for(j=0; j<bm->K_num_sedbin; j++)
			fprintf(fid,"%.8g ",sedbin[j][z]);

		/* New line */
		fprintf(fid,"\n");

	}

	return;
}

/**************************************************************************//**
 *
 *	\brief Routine to initialise the Abundance size spectra indices file
 *
 *****************************************************************************/
FILE * initBinabundFile(MSEBoxModel *bm)
{
    FILE *fid;
    char *fname = "abundbinindex.txt";

    /* Create file */
    if( (fid=Util_fopen(bm, fname, "w")) == NULL )
	quit("initBinabundFile: Can't open %s\n",fname);

    /* Column definitions */
    fprintf(fid,"#Time Zone p0 p1 p2 p3 p4 p5 p6 p7 p8 p9 p10 p11 p12 p13 p14 p15 p16 p17 p18 p19 p20 p21 p22 p23 p24 p25 p26 p27 p28 p29 p30 p31 p32 p33 p34 #\n");

    /* Return file pointer */
    return(fid);
}


/**************************************************************************//**
 *
 *	\brief Routine to write data to the Abundance size spectra indices file
 *
 *****************************************************************************/
void writeBinabunds(FILE *fid, MSEBoxModel *bm, int ij)
{
    int j = 0, z = 0;

	if( verbose > 1)
		fprintf(stderr,"Write avundance bins\n");


	for(z=0; z<bm->nfzones+1; z++){

		/* Write Time */
		fprintf(fid,"%d ",ij);

		/* Write Zone */
		fprintf(fid,"%d ",z);

		/* Write Abundance Bin Info */
		for(j=0; j<bm->K_num_pelbin; j++)
			fprintf(fid,"%.8g ",pelbin[j][1][z]);

		/* New line */
		fprintf(fid,"\n");

	}

	return;
}

/**************************************************************************//**
 *
 *	\brief Routine to initialise the ABC curve indices file
 *
 *****************************************************************************/
FILE * initAbcFile(MSEBoxModel *bm)
{
    FILE *fid;
    char *fname = "abcindex.txt";
	int j = 0;

    /* Create file */
    if( (fid=Util_fopen(bm, fname, "w")) == NULL )
	quit("initAbcFile: Can't open %s\n",fname);

    /* Column definitions */
    fprintf(fid,"#Time Zone");
	for(j=0; j<bm->K_num_abcbin; j++)
		fprintf(fid," B%d", j+1);
	for(j=0; j<bm->K_num_abcbin; j++)
		fprintf(fid," A%d", j+1);
	for(j=0; j<bm->K_num_abcbin-bm->K_num_microfauna; j++)
		fprintf(fid," BB%d", j+1);
	for(j=0; j<bm->K_num_abcbin-bm->K_num_microfauna; j++)
		fprintf(fid," BA%d", j+1);
	
    /* Return file pointer */
    return(fid);
}

/**************************************************************************//**
 *
 *	\brief Routine to write data to the ABC curve indices file
 *
 *****************************************************************************/
void writeAbcs(FILE *fid, MSEBoxModel *bm, int ij)
{
    int j = 0, z = 0;

	if( verbose > 1)
		fprintf(stderr,"Write abc bins\n");


	for(z=0; z<bm->nfzones+1; z++){

		/* Write Time */
		fprintf(fid,"%d ",ij);

		/* Write Zone */
		fprintf(fid,"%d ",z);

		for(j=0; j<bm->K_num_abcbin; j++)
			/* Write Biomass Info */
			fprintf(fid,"%.8g ",endnums[j][1][z]);

		for(j=0; j<bm->K_num_abcbin; j++)
			/* Write Abundance Info */
			fprintf(fid,"%.8g ",endnums[j][0][z]);

		for(j=0; j<bm->K_num_abcbin-bm->K_num_microfauna; j++)
			/* Write Biomass Info */
			fprintf(fid,"%.8g ",endnumsbig[j][1][z]);

		for(j=0; j<bm->K_num_abcbin-bm->K_num_microfauna; j++)
			/* Write Abundance Info */
			fprintf(fid,"%.8g ",endnumsbig[j][0][z]);

		/* New line */
		fprintf(fid,"\n");
	}

	return;
}

/**************************************************************************//**
 *
 *	\brief Routine to initialise the Coefficient of Variation indices file
 *
 *****************************************************************************/
FILE * initCvtFile(MSEBoxModel *bm)
{
    FILE *fid;
    char *fname = "cvtindex.txt";

    /* Create file */
    if( (fid=Util_fopen(bm, fname, "w")) == NULL )
	quit("initCvtFile: Can't open %s\n",fname);

    /* Column definitions */
    fprintf(fid,"#Time Zone CVt #\n");

    /* Return file pointer */
    return(fid);
}


/**************************************************************************//**
 *
 *	\brief Routine to write data to the Coefficient of Variation indices file
 *
 *****************************************************************************/
void writeCvts(FILE *fid, MSEBoxModel *bm, int ij)
{
    int z = 0;

	if( verbose > 1)
		fprintf(stderr,"Write CVt information\n");


	for(z=0; z<bm->nfzones+1; z++){

		/* Write Time */
		fprintf(fid,"%d ",ij);

		/* Write Zone */
		fprintf(fid,"%d ",z);

		/* Write Coefficient of Variation Info */
		fprintf(fid,"%.8g ",cvt[z]);

		/* New line */
		fprintf(fid,"\n");

	}

	return;
}

/**************************************************************************//**
 *
 *	\brief Routine to initialise Diversity indices file
 *
 *****************************************************************************/
FILE * initDivFile(MSEBoxModel *bm)
{
    FILE *fid;
    char *fname = "divindex.txt";

    /* Create file */
    if( (fid=Util_fopen(bm, fname, "w")) == NULL )
	quit("initDivFile: Can't open %s\n",fname);

    /* Column definitions */
    fprintf(fid,"#Time Zone GroupDiv FnDiv #\n");

    /* Return file pointer */
    return(fid);
}

/**************************************************************************//**
 *
 *	\brief Routine to write data to the Diversity indices file
 *
 *****************************************************************************/
void writeDivs(FILE *fid, MSEBoxModel *bm, int ij)
{
    int j = 0, z = 0;

	if( verbose > 1)
		fprintf(stderr,"Write diversity information\n");


	for(z=0; z<bm->nfzones+1; z++){

		/* Write Time */
		fprintf(fid,"%d ",ij);

		/* Write Zone */
		fprintf(fid,"%d ",z);

		/* Write Diversity Info */
		for(j=0; j<2; j++)
			fprintf(fid,"%d ",divindx[j][z]);

		/* New line */
		fprintf(fid,"\n");

	}

	return;
}

/**************************************************************************//**
 *
 *	\brief Routine to initialise the Habitat complexity indices file
 *
 *****************************************************************************/
FILE * initHabFile(MSEBoxModel *bm)
{
    FILE *fid;
    char *fname = "habindex.txt";

    /* Create file */
    if( (fid=Util_fopen(bm, fname, "w")) == NULL )
	quit("initHabFile: Can't open %s\n",fname);

    /* Column definitions */
    fprintf(fid,"#Time Zone inf/epi totepi #\n");

    /* Return file pointer */
    return(fid);
}

/**************************************************************************//**
 *
 *	\brief Routine to write data to the Habitat complexity indices file
 *
 *****************************************************************************/
void writeHabs(FILE *fid, MSEBoxModel *bm, int ij)
{
    int j = 0, z = 0;

	if( verbose > 1)
		fprintf(stderr,"Write habitat information\n");

	for(z=0; z<bm->nfzones+1; z++){

		/* Write Time */
		fprintf(fid,"%d ",ij);

		/* Write Zone */
		fprintf(fid,"%d ",z);

		/* Write Habitat Complexity Info */
		for(j=0; j<2; j++)
			fprintf(fid,"%.8g ",habindx[j][z]);

		/* New line */
		fprintf(fid,"\n");

	}

	return;
}

/**************************************************************************//**
 *
 *	\brief Routine to initialise the Reproductive success indices file
 *
 *****************************************************************************/
FILE * initFledgeFile(MSEBoxModel *bm)
{
	int i = 0;
    FILE *fid;
    char *fname = "fledgeindex.txt";

    /* Create file */
    if( (fid=Util_fopen(bm, fname, "w")) == NULL )
	quit("initFledgeFile: Can't open %s\n",fname);

    /* Column definitions */
	fprintf(fid,"#Time Zone ");
	for(i=0; i<bm->K_num_vert_sp; i++){
		if((bm->SP_prms[i][isbird_id] > 0) || (bm->SP_prms[i][ismammal_id] > 0)){
			fprintf(fid,"%smat ",bm->spNAME[i]);
		}
	}
	for(i=0; i<bm->K_num_vert_sp; i++){
		if((bm->SP_prms[i][isbird_id] > 0) || (bm->SP_prms[i][ismammal_id] > 0)){
			fprintf(fid,"%swean ",bm->spNAME[i]);
		}
	}
	fprintf(fid,"#\n");

    /* Return file pointer */
    return(fid);
}


/**************************************************************************//**
 *
 *	\brief Routine to write data to the Reproductive success indices file
 *
 *****************************************************************************/
void writeFledges(FILE *fid, MSEBoxModel *bm, int ij)
{
    int j = 0, z = 0;

	if( verbose > 1)
		fprintf(stderr,"Write fledge information\n");


	for(z=0; z<bm->nfzones+1; z++){

		/* Write Time */
		fprintf(fid,"%d ",ij);

		/* Write Zone */
		fprintf(fid,"%d ",z);

		/* Write Fledge Info */
		for(j=0; j<bm->K_num_charis*2; j++)
			fprintf(fid,"%.8g ",fledge[j][z]);

		/* New line */
		fprintf(fid,"\n");

	}

	return;
}

/**************************************************************************//**
 *
 *	\brief Routine to initialise the Monbet indices file
 *
 *****************************************************************************/
FILE * initMonbetFile(MSEBoxModel *bm)
{
    FILE *fid;
    char *fname = "monbetindex.txt";

    /* Create file */
    if( (fid=Util_fopen(bm, fname, "w")) == NULL )
	quit("initMonbetFile: Can't open %s\n",fname);

    /* Column definitions */
    fprintf(fid,"#Time Zone Chl DIN #\n");

    /* Return file pointer */
    return(fid);
}


/**************************************************************************//**
 *
 *	\brief Routine to write data to the Monbet indices file
 *
 *****************************************************************************/
void writeMonbets(FILE *fid, MSEBoxModel *bm, int ij)
{
    int j = 0, z = 0;

	if( verbose > 1)
		fprintf(stderr,"Write monbet information\n");


	for(z=0; z<bm->nfzones+1; z++){

		/* Write Time */
		fprintf(fid,"%d ",ij);

		/* Write Zone */
		fprintf(fid,"%d ",z);

		/* Write Monbet Info */
		for(j=0; j<2; j++)
			fprintf(fid,"%.8g ",monbet[j][z]);

		/* New line */
		fprintf(fid,"\n");

	}

	return;
}


/**************************************************************************//**
 *
 *	\brief Routine to initialise the PD ratio indices file
 *
 *****************************************************************************/
FILE * initPdFile(MSEBoxModel *bm)
{
    FILE *fid;
    char *fname = "pdindex.txt";

    /* Create file */
    if( (fid=Util_fopen(bm, fname, "w")) == NULL )
	quit("initPdFile: Can't open %s\n",fname);

    /* Column definitions */
    fprintf(fid,"#Time Zone pd fpfv fpfvfd pdcat fpfvcat fpfvfdcat #\n");

    /* Return file pointer */
    return(fid);
}

/**************************************************************************//**
 *
 *	\brief Routine to write data to the PD ratio indices file
 *
 *****************************************************************************/
void writePds(FILE *fid, MSEBoxModel *bm, int ij)
{
    int j = 0, z = 0;

	if( verbose > 1)
		fprintf(stderr,"Write p:d ratio information\n");


	for(z=0; z<bm->nfzones+1; z++){

		/* Write Time */
		fprintf(fid,"%d ",ij);

		/* Write Zone */
		fprintf(fid,"%d ",z);

		/* Write Pd Info */
		for(j=0; j<3; j++)
			fprintf(fid,"%.8g ",pd[j][z]);
		for(j=0; j<3; j++)
			fprintf(fid,"%.8g ",pdcat[j][z]);

		/* New line */
		fprintf(fid,"\n");

	}

	return;
}

/**************************************************************************//**
 *
 *	\brief Routine to initialise the NPP/B indices file
 *
 *****************************************************************************/
FILE * initNppbFile(MSEBoxModel *bm)
{
    FILE *fid;
    char *fname = "nppbindex.txt";

    /* Create file */
    if( (fid=Util_fopen(bm, fname, "w")) == NULL )
	quit("initNppbFile: Can't open %s\n",fname);

    /* Column definitions */
    fprintf(fid,"#Time Zone NppB #\n");

    /* Return file pointer */
    return(fid);
}


/**************************************************************************//**
 *
 *	\brief Routine to write data to the NPP/B indices file
 *
 *****************************************************************************/
void writeNppbs(FILE *fid, MSEBoxModel *bm, int ij)
{
    int z = 0;

	if( verbose > 1)
		fprintf(stderr,"Write NPP/B information\n");


	for(z=0; z<bm->nfzones+1; z++){

		/* Write Time */
		fprintf(fid,"%d ",ij);

		/* Write Zone */
		fprintf(fid,"%d ",z);

		/* Write NPP/B Info */
		fprintf(fid,"%.8g ",nppb[z]);

		/* New line */
		fprintf(fid,"\n");

	}

	return;
}

/**************************************************************************//**
 *
 *	\brief Routine to initialise the Average Trophic Level indices file
 *
 *****************************************************************************/
FILE * initAvgtlFile(MSEBoxModel *bm)
{
    FILE *fid;
    char *fname = "avgtlindex.txt";

    /* Create file */
    if( (fid=Util_fopen(bm, fname, "w")) == NULL )
	quit("initAvgtlFile: Can't open %s\n",fname);

    /* Column definitions */
    fprintf(fid,"#Time Zone avgtlcat avgtl avgtlcatstat avgtlstat avgtlcatvert avgtlcatvertstat avgtlvert avgtlvertstat #\n");

    /* Return file pointer */
    return(fid);
}


/**************************************************************************//**
 *
 *	\brief Routine to write data to the Average Trophic Level indices file
 *
 *****************************************************************************/
void writeAvgtls(FILE *fid, MSEBoxModel *bm, int ij)
{
    int j = 0, z = 0;

	if( verbose > 1)
		fprintf(stderr,"Write average trophic level information\n");


	for(z=0; z<bm->nfzones+1; z++){

		/* Write Time */
		fprintf(fid,"%d ",ij);

		/* Write Zone */
		fprintf(fid,"%d ",z);

		/* Write Average Trophic Level Info */
		for(j=0; j<8; j++)
			fprintf(fid,"%.8g ",avgtl[j][z]);

		/* New line */
		fprintf(fid,"\n");

	}

	return;
}


/**************************************************************************//**
 *
 *	\brief Routine to initialise the Trophic spectra indices indices file
 *
 *****************************************************************************/
FILE * initTrophSpectraFile(MSEBoxModel *bm)
{
    FILE *fid;
    char *fname = "trophspecindex.txt";

    /* Create file */
    if( (fid=Util_fopen(bm, fname, "w")) == NULL )
	quit("initTrophSpectraFile: Can't open %s\n",fname);

    /* Column definitions */
    fprintf(fid,"#Time Zone StaticTL bin1 bin15 bin2 bin25 bin3 bin35 bin4 bin45 bin5 bin55 bin6 bin65 bin7 bin75 bin8 bin85 bin9 bin95 bin10 #\n");

    /* Return file pointer */
    return(fid);
}


/**************************************************************************//**
 *
 *	\brief Routine to write data to the Trophic spectra indices indices file
 *
 *****************************************************************************/
void writeTrophSpec(FILE *fid, MSEBoxModel *bm, int ij)
{
    int j = 0, z = 0, k = 0;

	if( verbose > 1)
		fprintf(stderr,"Write average trophic level information\n");


	for(z=0; z<bm->nfzones+2; z++){
		for(k=0; k<2; k++){

			/* Write Time */
			fprintf(fid,"%d ",ij);

			/* Write Zone */
			fprintf(fid,"%d ",z);

			/* Write Static or Dynamic trophic levels used */
			fprintf(fid,"%d ",k);

			/* Write Trophic Spectra Info */
			for(j=0; j<bm->K_num_trophbin; j++)
				fprintf(fid,"%.8g ",trophspect[j][k][z]);

			/* New line */
			fprintf(fid,"\n");
		}
	}

	return;
}

/**************************************************************************//**
 *
 *	\brief Routine to initialise the Population fractions as indices file
 *
 *****************************************************************************/
FILE * initPopFractFile(MSEBoxModel *bm)
{
	int i = 0;
    FILE *fid;
    char *fname = "popfractsindex.txt";

    /* Create file */
    if( (fid=Util_fopen(bm, fname, "w")) == NULL )
	quit("initPopFractFile: Can't open %s\n",fname);

        /* Column definitions */
    fprintf(fid,"#Time Zone ");
	for(i=0; i<bm->K_num_vert_sp; i++){
		fprintf(fid,"%s_stock ",bm->spNAME[i]);
	}
	fprintf(fid,"#\n");

    /* Return file pointer */
    return(fid);
}


/**************************************************************************//**
 *
 *	\brief Routine to write data to the Population fractions as indices file
 *
 *****************************************************************************/
void writePopFracts(FILE *fid, MSEBoxModel *bm, int ij)
{
    int z = 0, i = 0, j = 0;

	if( verbose > 1)
		fprintf(stderr,"Write population fractions\n");


	for(z=0; z<bm->nfzones; z++){

		/* Write Time */
		fprintf(fid,"%d ",ij);

		/* Write Zone */
		fprintf(fid,"%d ",z);

		/* Write Population fraction Info */
		for(j=0; j<2; j++)
			for(i=0; i<bm->K_num_vert_sp; i++)
				fprintf(fid,"%.8g ", pop_fraction[j][i][z]);

		/* New line */
		fprintf(fid,"\n");

	}

	return;
}

/**************************************************************************//**
 *
 *	\brief Routine to initialise the Network indices file
 *
 *****************************************************************************/
FILE * initNetwkFile(MSEBoxModel *bm)
{
    FILE *fid;
    char *fname = "netwkindex.txt";

    /* Create file */
    if( (fid=Util_fopen(bm, fname, "w")) == NULL )
	quit("initNetwkFile: Can't open %s\n",fname);

    /* Column definitions */
    fprintf(fid,"#Time Zone totcons totprod totbiom totex totresp totflowdet totpp totim #\n");

	/* Return file pointer */
    return(fid);
}

/**************************************************************************//**
 *
 *	\brief Routine to write data to the Network indices file
 *
 *****************************************************************************/
void writeNetwkInfos(FILE *fid, MSEBoxModel *bm, int ij)
{
    int z = 0, i = 0;

	if( verbose > 1)
		fprintf(stderr,"Write totalnetwork information\n");


	for(z=0; z<bm->nfzones+1; z++){

		/* Write Time */
		fprintf(fid,"%d ",ij);

		/* Write Zone */
		fprintf(fid,"%d ",z);

		/* Write Network Info */
		for(i=0; i<K_netwk_properties; i++)
			fprintf(fid,"%.8g ", netwkindx[i][z]);

		/* New line */
		fprintf(fid,"\n");

	}

	return;
}

/**************************************************************************//**
 *
 *	\brief Routine to initialise the System Omnivory indices file
 *
 *****************************************************************************/
FILE * initSoiFile(MSEBoxModel *bm)
{
    FILE *fid;
    char *fname = "soiindex.txt";

    /* Create file */
    if( (fid=Util_fopen(bm, fname, "w")) == NULL )
	quit("initSoiFile: Can't open %s\n",fname);

    /* Column definitions */
    fprintf(fid,"#Time Zone soi #\n");

    /* Return file pointer */
    return(fid);
}


/**************************************************************************//**
 *
 *	\brief Routine to write data to the System Omnivory indices file
 *
 *****************************************************************************/
void writeSois(FILE *fid, MSEBoxModel *bm, int ij)
{
    int z = 0;

	if( verbose > 1)
		fprintf(stderr,"Write SOI\n");


	for(z=0; z<bm->nfzones+1; z++){

		/* Write Time */
		fprintf(fid,"%d ",ij);

		/* Write Zone */
		fprintf(fid,"%d ",z);

		/* Write SOI Info */
		fprintf(fid,"%.8g ",soi[z]);

		/* New line */
		fprintf(fid,"\n");

	}

	return;
}


/**************************************************************************//**
 *
 *	\brief Routine to initialise the Omnivory index information file
 *
 *****************************************************************************/
FILE * initOiFile(MSEBoxModel *bm){
	int i = 0;
    FILE *fid;
    char *fname = "oiinfo.txt";

    /* Create file */
    if( (fid=Util_fopen(bm, fname, "w")) == NULL )
	quit("initTLFile: Can't open %s\n",fname);

    /* Column definitions */
    fprintf(fid,"#Time Location ");
	for(i=PLinv_id; i<DLpred_id; i++){
		fprintf(fid,"%s ",spNetName[i]);
	}
    fprintf(fid,"#\n");

    /* Return file pointer */
    return(fid);
}
/**************************************************************************//**
 *
 *	\brief Routine to write data to the Omnivory index information file
 *
 *****************************************************************************/
void writeOis(FILE *fid, MSEBoxModel *bm, int ij)
{
    int j = 0;

	if( verbose > 1)
		fprintf(stderr,"Write OI\n");

	/* Write Time */
	fprintf(fid,"%d ",ij);

	/* Write Location */
	fprintf(fid,"In ");

	/* Write Inshore Info */
	for(j=0; j<DLpred_id; j++)
		fprintf(fid,"%.8g ",oi[0][j]);

	/* New line */
	fprintf(fid,"\n");

	/* Write Time */
	fprintf(fid,"%d ",ij);

	/* Write Location */
	fprintf(fid,"Off ");

	/* Write Offshore Info */
	for(j=0; j<DLpred_id; j++)
		fprintf(fid,"%.8g ",oi[1][j]);

	/* New line */
	fprintf(fid,"\n");

	/* Write Time */
	fprintf(fid,"%d ",ij);

	/* Write Location */
	fprintf(fid,"Tot ");

	/* Write Offshore Info */
	for(j=0; j<DLpred_id; j++)
		fprintf(fid,"%.8g ",oi[2][j]);

	/* New line */
	fprintf(fid,"\n");

	return;
}


/**************************************************************************//**
 *
 *	\brief Routine to initialise the Mortality information file
 *
 *****************************************************************************/
FILE * initMortFile(MSEBoxModel *bm)
{
	int i = 0;
    FILE *fid;
    char *fname = "mortinfo.txt";

    /* Create file */
    if( (fid=Util_fopen(bm, fname, "w")) == NULL )
	quit("initmortFile: Can't open %s\n",fname);

    /* Column definitions */
    fprintf(fid,"#Time Location ");
	for(i=PLinv_id; i<DLpred_id; i++){
		fprintf(fid,"%s ",spNetName[i]);
	}
    fprintf(fid,"#\n");

    /* Return file pointer */
    return(fid);
}

/**************************************************************************//**
 *
 *	\brief Routine to write data to the Mortality information file
 *
 *****************************************************************************/
void writeMorts(FILE *fid, MSEBoxModel *bm, int ij)
{
    int j = 0, z = 0;

	if( verbose > 1)
		fprintf(stderr,"Write mortality information\n");


	for(z=0; z<bm->nfzones+1; z++){

		/* Write Time */
		fprintf(fid,"%d ",ij);

		/* Write Zone */
		fprintf(fid,"%d ",z);

		/* Write Info */
		for(j=1; j<bm->K_num_tot_assess+1; j++)
			fprintf(fid,"%.8g ",mortnetwk[j][z]);

		/* New line */
		fprintf(fid,"\n");
	}

	return;
}

/**************************************************************************//**
 *
 *	\brief Routine to initialise the Total biomass indices information file
 *
 *****************************************************************************/
FILE * initTotBiomFile(MSEBoxModel *bm)
{
    FILE *fid;
    char *fname = "totbiomindex.txt";

    /* Create file */
    if( (fid=Util_fopen(bm, fname, "w")) == NULL )
	quit("initTotBiomFile: Can't open %s\n",fname);

    /* Column definitions */
    fprintf(fid,"#Time Zone inv_totbiom vert_totbiom tot_totbiom_nodetrit #\n");

    /* Return file pointer */
    return(fid);
}


/**************************************************************************//**
 *
 *	\brief Routine to write data to the Total biomass indices information file
 *
 *****************************************************************************/
void writeTotBioms(FILE *fid, MSEBoxModel *bm, int ij)
{
    int z = 0, j = 0;

	if( verbose > 1)
		fprintf(stderr,"Write total biomass information\n");


	for(z=0; z<bm->nfzones+1; z++){

		/* Write Time */
		fprintf(fid,"%d ",ij);

		/* Write Zone */
		fprintf(fid,"%d ",z);

		/* Write Total Biomass Info */
		for(j=0; j<3; j++)
			fprintf(fid,"%.8g ",totsamplebiom[j][z]);

		/* New line */
		fprintf(fid,"\n");

	}

	return;
}


/**************************************************************************//**
 *
 *	\brief Routine to initialise the Maximum length caught information information file
 *
 *****************************************************************************/
FILE * initMaxLFile(MSEBoxModel *bm)
{
    FILE *fid;
    char *fname = "maxlinfo.txt";

    /* Create file */
    if( (fid=Util_fopen(bm, fname, "w")) == NULL )
	quit("initMaxLFile: Can't open %s\n",fname);

    /* Column definitions */
    fprintf(fid,"#Time Zone fixed var avg #\n");

    /* Return file pointer */
    return(fid);
}

/**************************************************************************//**
 *
 *	\brief Routine to write out data to the Maximum length caught information information file
 *
 *****************************************************************************/
void writeMaxLs(FILE *fid, MSEBoxModel *bm, int ij)
{
    int z = 0, i = 0;

	if( verbose > 1)
		fprintf(stderr,"Write maximum length information\n");


	for(z=0; z<bm->nfzones+1; z++){

		/* Write Time */
		fprintf(fid,"%d ",ij);

		/* Write Zone */
		fprintf(fid,"%d ",z);

		/* Write Info */
		for(i=0; i<3; i++)
			fprintf(fid,"%.8g ", max_lngth[z][i]);

		/* New line */
		fprintf(fid,"\n");

	}

	return;
}


/**************************************************************************//**
 *
 *	\brief Routine to write out data to the diet out information file
 *
 *	This writes out all the sample output - don't write sampled diet out
 *
 *****************************************************************************/
void WriteDietOut(MSEBoxModel *bm, int ij)
{
	//static FILE *indietfp = NULL;
	//static FILE *offdietfp = NULL;
	//static FILE *oifp = NULL;

	if( verbose )
		fprintf(stderr,"Writing diet output\n");

	/* Initialise files if necessary */
    if( !bm->atAssessModule->indietfp && bm->samplediet)
    	bm->atAssessModule->indietfp = initinDietFile(bm);
	if( !bm->atAssessModule->offdietfp && bm->samplediet)
		bm->atAssessModule->offdietfp = initoffDietFile(bm);
	if( !bm->atAssessModule->oifp )
		bm->atAssessModule->oifp = initOiFile(bm);

	/* Write files */
	if(bm->samplediet){
		writeinDiets(bm->atAssessModule->indietfp,bm,ij,inshorediet);
		writeoffDiets(bm->atAssessModule->offdietfp,bm,ij,offshorediet);
	}
	writeOis(bm->atAssessModule->oifp,bm,ij);

	return;
}

/**************************************************************************//**
 *	Write out results of this assessment
 *	This writes out all the sample output
 *
 ******************************************************************************/
void WriteAssessOut(MSEBoxModel *bm, int ij)
{
   // static FILE *assessfp = NULL;

	if( verbose )
		fprintf(stderr,"Writing assessment output\n");

	/* Initialise files if necessary */
    if( !bm->atAssessModule->assessfp )
    	bm->atAssessModule->assessfp = initAssessFile(bm);

	/* Write files */
	writeAssessResults(bm->atAssessModule->assessfp,bm,ij);

	return;
}

/**************************************************************************//**
 *	Initialise assess output file
 *
 ******************************************************************************/
FILE * initAssessFile(MSEBoxModel *bm)
{
    FILE *fid;
    char *fname = "assessinfo.txt";
	int i = 0;

    /* Create file */
    if( (fid=Util_fopen(bm, fname, "w")) == NULL )
	quit("initAssessFile: Can't open %s\n",fname);

    /* Column definitions */
	fprintf(fid,"#Prm2 stands for different things in different models\n");
	fprintf(fid,"#Schaefer production model: Prm2 = K\n");
	fprintf(fid,"#VPA: Prm2 = plus group estimate\n");
    fprintf(fid,"#Time Species");
	for(i=0; i<K_num_assess_prms; i++)
		fprintf(fid," %s", bm->NAssessNAME[i]);
	fprintf(fid,"#\n");

    /* Return file pointer */
    return(fid);
}

/**************************************************************************//**
 *	Write out data to the assess output file
 *
 ******************************************************************************/
void writeAssessResults(FILE *fid, MSEBoxModel *bm, int ij)
{
    int sp = 0, k = 0, indx = 0, assess_flag_sp = 0;

	if( verbose > 1)
		fprintf(stderr,"Write stock numbers\n");

	for(indx=0; indx<bm->K_num_fished_sp; indx++){

		sp = bm->SPid[indx];

		/* Only write assessment results if actually assessed */
		assess_flag_sp = (int)(bm->SP_prms[sp][assess_flag_id]);
		if(!assess_flag_sp)
			continue;

		/* Write Time */
		fprintf(fid,"%d ",ij);

		/* Write Species */
		fprintf(fid,"%s ",bm->spNAME[sp]);

		/* Write Info */
		for(k=est_med_recruit_id; k<K_num_assess_prms; k++)
			fprintf(fid,"%.8g ", bm->NAssess[sp][k]);

		/* New line */
		fprintf(fid,"\n");
	}

	return;
}

/**************************************************************************//**
 *
 *	\brief Write out random number
 *	This writes out all of the random numbers generated for use in the sampling and assesment model
 *
 *****************************************************************************/
void WriteRandom(MSEBoxModel *bm, int numyr, int numsamples)
{
   // static FILE *randoutfp = NULL;

	if( verbose )
		fprintf(stderr,"Writing random number log file\n");

	/* Initialise files if necessary */
    if( !bm->atAssessModule->randoutfp )
    	bm->atAssessModule->randoutfp = initRandFile(bm);

	/* Write files */
	writeRandNum(bm->atAssessModule->randoutfp,bm,numyr,numsamples);

	return;
}

/**************************************************************************//**
 *
 *	\brief Initialise the random number information file
 *
 *****************************************************************************/
FILE * initRandFile(MSEBoxModel *bm)
{
    FILE *fid;
    char *fname = "rand_num_log.txt";

    /* Create file */
    if( (fid=Util_fopen(bm, fname, "w")) == NULL )
	quit("initRandFile: Can't open %s\n",fname);

    /* Column definitions */
    fprintf(fid,"#Random numbers used in run of Atlantis");

    /* Return file pointer */
    return(fid);
}

/**************************************************************************//**
 *
 *	\brief Write out the random numbers to the initialise output file.
 *
 *****************************************************************************/
void writeRandNum(FILE *fid, MSEBoxModel *bm, int numyr, int numsamples)
{
    int b = 0, i = 0, sp = 0;

	if( verbose > 1)
		fprintf(stderr,"Write rand number log file\n");

	fprintf(fid,"# Frequency of sampling scalars (multiply tassessinc by these to get frequency of sampling)\n");
	for(b=0; b<numsamples; b++){
		fprintf(fid,"%e ", bm->tassPatchy[b][tass_id]);
	}
	fprintf(fid,"\n");
	fprintf(fid,"# Frequency of sampling scalars (multiply teatassessinc by these to get frequency of diet sampling)\n");
	for(b=0; b<numsamples; b++){
		fprintf(fid,"%e ", bm->tassPatchy[b][tasseat_id]);
	}
	fprintf(fid,"\n");
	for(i=0; i<bm->K_num_fished_sp; i++){
		sp = bm->SPid[i];
		fprintf(fid,"# Assessment errors for %s\n", bm->spNAME[sp]);
		fprintf(fid,"# %s Numbers errors\n", bm->spNAME[sp]);
		for(b=0; b<numyr; b++){
			fprintf(fid,"%e ", bm->rand[i][startN_id][b]);
		}
		fprintf(fid,"\n");
		fprintf(fid,"# %s F errors\n", bm->spNAME[sp]);
		for(b=0; b<numyr; b++){
			fprintf(fid,"%e ", bm->rand[i][calcF_id][b]);
		}
		fprintf(fid,"\n");
		fprintf(fid,"# %s M errors\n", bm->spNAME[sp]);
		for(b=0; b<numyr; b++){
			fprintf(fid,"%e ", bm->rand[i][calcM_id][b]);
		}
		fprintf(fid,"\n");
	}
	return;
}
