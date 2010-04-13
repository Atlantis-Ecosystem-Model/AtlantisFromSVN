/*
 * atAttributeIO.c
 *
 *  Created on: 13/04/2010
 *      Author: bec
 */


#include <stdio.h>
#include <ctype.h>
#include <math.h>
#include <sjwlib.h>
#include "atsample.h"

/**
 * Static variables that are local to this file.
 */

/**
 * @name The Attribute Files. These are opened in WriteAttributes
 * and left open. They are closed at the end of the model run in the function
 * Close_Attribute_Files().
 */
//@{
static FILE *stnumsfp;
static FILE *stepfp;
static FILE *stszfp;
static FILE *stffp;
static FILE *ifp;
static FILE *bfp;
static FILE *cfp;
static FILE *pfp;
static FILE *efp;
static FILE *bbfp;
static FILE *bafp;
static FILE *dfp;
static FILE *atlfp;
static FILE *tlsfp;
static FILE *TL2fp;
static FILE *sofp;
static FILE *phfp;
static FILE *popfp;
static FILE *netfp;
//@}

/* This writes out all the attribute output
 */
void WriteAttributes(MSEBoxModel *bm, int ij) {
	if (verbose)
		fprintf(stderr, "Writing attribute output\n");

	/* Write files */
	writeStockNums(stnumsfp, bm, ij, attrib_id);
	writeStockEP(stepfp, bm, ij, attrib_id);
	writeStockSize(stszfp, bm, ij, attrib_id);
	writeStockF(stffp, bm, ij, attrib_id);
	writeIndivids(ifp, bm, ij, attrib_id);
	writePhyss(phfp, bm, ij, attrib_id);
	writeBioms(bfp, bm, ij, attrib_id);
	writeCatchs(cfp, bm, ij, attrib_id);
	writeProds(pfp, bm, ij, attrib_id);
	writeEats(efp, bm, ij, attrib_id);

	writeBinbioms(bbfp, bm, ij);
	writeBinabunds(bafp, bm, ij);
	writeDivs(dfp, bm, ij);
	writeAvgtls(atlfp, bm, ij);
	writeTrophSpec(tlsfp, bm, ij);
	writeTLs(TL2fp, bm, ij, trueTL);
	writeSois(sofp, bm, ij);
	writePopFracts(popfp, bm, ij);
	writeNetwkInfos(netfp, bm, ij);

	return;
}

/**
 * \brief Open the attribute output files
 *
 */
void Open_Attribute_Files(MSEBoxModel *bm) {

	/* Initialise files if necessary */
	initStNumsFile(bm);
	initStEPFile(bm);
	initStSzFile(bm);
	initStFFile(bm);
	initIFile(bm);

	initPhFile(bm);
	initBFile(bm);
	initCFile(bm);
	initPFile(bm);
	initEFile(bm);
	initBbFile(bm);
	initBaFile(bm);
	initDFile(bm);
	initAtlFile(bm);
	initTLSFile(bm);
	//if( !rtfp )				Currently not calculating residence time
	//	rtfp = initRtFile(bm);
	initTFile(bm);
	initSoFile(bm);
	initPopFile(bm);
	initNetFile(bm);
}
/**
 * \brief Close the attribute output files.
 */
void Close_Attribute_Files(MSEBoxModel *bm) {

	closeAtlantisOutputFile(stnumsfp);
	closeAtlantisOutputFile(stepfp);
	closeAtlantisOutputFile(stszfp);
	closeAtlantisOutputFile(stffp);
	closeAtlantisOutputFile(ifp);

	closeAtlantisOutputFile(phfp);
	closeAtlantisOutputFile(bfp);
	closeAtlantisOutputFile(cfp);
	closeAtlantisOutputFile(pfp);
	closeAtlantisOutputFile(efp);

	closeAtlantisOutputFile(atlfp);
	closeAtlantisOutputFile(tlsfp);
	closeAtlantisOutputFile(TL2fp);
	closeAtlantisOutputFile(sofp);

	closeAtlantisOutputFile(popfp);
	closeAtlantisOutputFile(netfp);

	closeAtlantisOutputFile(bbfp);
	closeAtlantisOutputFile(bafp);
	closeAtlantisOutputFile(dfp);
}

void WriteTrueDietOut(MSEBoxModel *bm, int ij)
/* This writes out all the attribute output
 */
{
	if (verbose)
		fprintf(stderr, "Writing attribute diet output\n");

	/* Initialise files if necessary */
	if (!bm->atAssessModule->indfp)
		bm->atAssessModule->indfp = initinDFile(bm);
	if (!bm->atAssessModule->offdfp)
		bm->atAssessModule->offdfp = initoffDFile(bm);
	if (!bm->atAssessModule->oofp)
		bm->atAssessModule->oofp = initOFile(bm);

	/* Write files */
	writeinDiets(bm->atAssessModule->indfp, bm, ij, intruediet);
	writeoffDiets(bm->atAssessModule->offdfp, bm, ij, offtruediet);
	writeOis(bm->atAssessModule->oofp, bm, ij);

	return;
}

/******************* Files ***********************/
FILE * initStNumsFile(MSEBoxModel *bm)
/* Routine to initialise information file */
{
	int i;
	FILE *fid;
	char *fname = "stocknumattribs.txt";

	/* Create file */
	if ((fid = fopen(fname, "w")) == NULL)
		quit("initStNumsFile: Can't open %s\n", fname);

	/* Column definitions */
	fprintf(fid, "#Time Zone ");
	for (i = 0; i < bm->K_num_vert_sp; i++) {
		fprintf(fid, "%s_Biom ", FunctGroupArray[i].groupCode);
	}
	for (i = 0; i < bm->K_num_vert_sp; i++) {
		fprintf(fid, "%s_NumStock ", FunctGroupArray[i].groupCode);
	}
	for (i = 0; i < bm->K_num_vert_sp; i++) {
		fprintf(fid, "%s_NumCatch ", FunctGroupArray[i].groupCode);
	}
	for (i = 0; i < bm->K_num_vert_sp; i++) {
		fprintf(fid, "%s_Discards ", FunctGroupArray[i].groupCode);
	}
	fprintf(fid, "#\n");

	/* Return file pointer */
	return (fid);
}

FILE * initStEPFile(MSEBoxModel *bm)
/* Routine to initialise information file */
{
	int i;
	FILE *fid;
	char *fname = "stockprodattribs.txt";

	/* Create file */
	if ((fid = fopen(fname, "w")) == NULL)
		quit("initStEPFile: Can't open %s\n", fname);

	/* Column definitions */
	fprintf(fid, "#Time Zone ");
	for (i = 0; i < bm->K_num_vert_sp; i++) {
		fprintf(fid, "%s_Prod ", FunctGroupArray[i].groupCode);
	}
	for (i = 0; i < bm->K_num_vert_sp; i++) {
		fprintf(fid, "%s_Eat ", FunctGroupArray[i].groupCode);
	}
	fprintf(fid, "#\n");

	/* Return file pointer */
	return (fid);
}

FILE * initStSzFile(MSEBoxModel *bm)
/* Routine to initialise information file */
{
	int i;
	FILE *fid;
	char *fname = "stocksizeattribs.txt";

	/* Create file */
	if ((fid = fopen(fname, "w")) == NULL)
		quit("initStSzFile: Can't open %s\n", fname);

	/* Column definitions */
	fprintf(fid, "#Time Zone ");
	for (i = 0; i < bm->K_num_vert_sp; i++) {
		fprintf(fid, "%s_Sizemat ", FunctGroupArray[i].groupCode);
	}
	for (i = 0; i < bm->K_num_vert_sp; i++) {
		fprintf(fid, "%s_Condn ", FunctGroupArray[i].groupCode);
	}
	fprintf(fid, "#\n");

	/* Return file pointer */
	return (fid);
}

FILE * initStFFile(MSEBoxModel *bm)
/* Routine to initialise information file */
{
	int i;
	FILE *fid;
	char *fname = "stockcatchattribs.txt";

	/* Create file */
	if ((fid = fopen(fname, "w")) == NULL)
		quit("initStFFile: Can't open %s\n", fname);

	/* Column definitions */
	fprintf(fid, "#Time Zone ");
	for (i = 0; i < bm->K_num_vert_sp; i++) {
		fprintf(fid, "%s_Catch ", FunctGroupArray[i].groupCode);
	}
	for (i = 0; i < bm->K_num_vert_sp; i++) {
		fprintf(fid, "%s_Discards ", FunctGroupArray[i].groupCode);
	}
	for (i = 0; i < bm->K_num_vert_sp; i++) {
		fprintf(fid, "%s_Effort ", FunctGroupArray[i].groupCode);
	}
	for (i = 0; i < bm->K_num_vert_sp; i++) {
		fprintf(fid, "%s_CPUE ", FunctGroupArray[i].groupCode);
	}
	fprintf(fid, "#\n");

	/* Return file pointer */
	return (fid);
}

FILE *
initIFile(MSEBoxModel *bm)
/* Routine to initialise information file */
{
	FILE *fid;
	char *fname = "individattribs.txt";

	/* Create file */
	if ((fid = fopen(fname, "w")) == NULL)
		quit("initIFile: Can't open %s\n", fname);

	/* Column definitions */
	fprintf(fid, "#Time Zone Species Bin Weight NumStock NumCatch Biom Discards q #\n");

	/* Return file pointer */
	return (fid);
}

FILE * initAFile(MSEBoxModel *bm)
/* Routine to initialise information file */
{
	FILE *fid;
	char *fname = "ageattribs.txt";

	/* Create file */
	if ((fid = fopen(fname, "w")) == NULL)
		quit("initAFile: Can't open %s\n", fname);

	/* Column definitions */
	fprintf(fid, "#Time Zone Species Age Bin0 Bin1 Bin2 Bin3 Bin4 Bin5 Bin6 Bin7 Bin8 Bin9 Bin10 #\n");

	/* Return file pointer */
	return (fid);
}

FILE * initBFile(MSEBoxModel *bm)
/* Routine to initialise information file */
{
	int i;
	FILE *fid;
	char *fname = "biomattribs.txt";

	/* Create file */
	if ((fid = fopen(fname, "w")) == NULL)
		quit("initBFile: Can't open %s\n", fname);

	/* Column definitions */
	fprintf(fid, "#Time Zone ");
	for (i = PLinv_id; i < DRsedinv_id; i++) {
		fprintf(fid, "%s ", spInvName[i]);
	}
	fprintf(fid, "#\n");

	/* Return file pointer */
	return (fid);
}

FILE * initCFile(MSEBoxModel *bm)
/* Routine to initialise information file */
{
	int i, sp;
	FILE *fid;
	char *fname = "catchattribs.txt";

	/* Create file */
	if ((fid = fopen(fname, "w")) == NULL)
		quit("initCFile: Can't open %s\n", fname);

	/* Column definitions */
	fprintf(fid, "#Time Zone ");
	for (i = CEPguild_id; i < MAguild_id; i++) {
		sp = i - CEPguild_id;
		fprintf(fid, "Catch%s ", spNetName[sp]);
	}
	for (i = CEPguild_id; i < MAguild_id; i++) {
		sp = i - CEPguild_id;
		fprintf(fid, "Eff%s ", spNetName[sp]);
	}
	for (i = CEPguild_id; i < MAguild_id; i++) {
		sp = i - CEPguild_id;
		fprintf(fid, "Dis%s ", spNetName[sp]);
	}
	for (i = CEPguild_id; i < MAguild_id; i++) {
		sp = i - CEPguild_id;
		fprintf(fid, "CPUE%s ", spNetName[sp]);
	}
	fprintf(fid, "#\n");

	/* Return file pointer */
	return (fid);
}

FILE * initPFile(MSEBoxModel *bm)
/* Routine to initialise information file */
{
	int i;
	FILE *fid;
	char *fname = "prodattribs.txt";

	/* Create file */
	if ((fid = fopen(fname, "w")) == NULL)
		quit("initPFile: Can't open %s\n", fname);

	/* Column definitions */
	fprintf(fid, "#Time Zone ");
	for (i = PLinv_id; i < DLinv_id; i++) {
		fprintf(fid, "%sp ", spInvName[i]);
	}
	fprintf(fid, "#\n");

	/* Return file pointer */
	return (fid);
}

FILE * initEFile(MSEBoxModel *bm)
/* Routine to initialise information file */
{
	int i;
	FILE *fid;
	char *fname = "eatattribs.txt";

	/* Create file */
	if ((fid = fopen(fname, "w")) == NULL)
		quit("initEFile: Can't open %s\n", fname);

	/* Column definitions */
	fprintf(fid, "#Time Zone ");
	for (i = ZSinv_id; i < MAinv_id; i++) {
		fprintf(fid, "%se ", spInvName[i]);
	}
	fprintf(fid, "#\n");

	/* Return file pointer */
	return (fid);
}

FILE * initinDFile(MSEBoxModel *bm)
/* Routine to initialise information file */
{
	FILE *fid;
	char *fname = "indietattribs.txt";

	/* Create file */
	if ((fid = fopen(fname, "w")) == NULL)
		quit("initinDFile: Can't open %s\n", fname);

	/* Column definitions */
	fprintf(fid, "#Time Location ");

	Write_Assessed_Group_Names(bm, fid);

	//	for (i = PLpred_id; i < DCsedpred_id + 1; i++) {
	//		fprintf(fid, "%s ", spNetName[i]);
	//	}
	fprintf(fid, "#\n");

	/* Return file pointer */
	return (fid);
}

FILE * initoffDFile(MSEBoxModel *bm)
/* Routine to initialise information file */
{
	FILE *fid;
	char *fname = "offdietattribs.txt";

	/* Create file */
	if ((fid = fopen(fname, "w")) == NULL)
		quit("initoffDFile: Can't open %s\n", fname);

	/* Column definitions */
	fprintf(fid, "#Time Location ");

	Write_Assessed_Group_Names(bm, fid);

	//	for (i = PLpred_id; i < DCsedpred_id + 1; i++) {
	//		fprintf(fid, "%s ", spNetName[i]);
	//	}
	fprintf(fid, "#\n");

	/* Return file pointer */
	return (fid);
}

FILE * initTFile(MSEBoxModel *bm)
/* Routine to initialise information file */
{
	FILE *fid;
	char *fname = "TLattribs.txt";

	/* Create file */
	if ((fid = fopen(fname, "w")) == NULL)
		quit("initTFile: Can't open %s\n", fname);

	/* Column definitions */
	fprintf(fid, "#Time Location ");

	Write_Assessed_Group_Names(bm, fid);

	//	for (i = PLpred_id; i < DCsedpred_id + 1; i++) {
	//		fprintf(fid, "%s ", spNetName[i]);
	//	}
	fprintf(fid, "#\n");

	/* Return file pointer */
	return (fid);
}

FILE * initBbFile(MSEBoxModel *bm)
/* Routine to initialise information file */
{
	FILE *fid;
	char *fname = "biombinattribs.txt";

	/* Create file */
	if ((fid = fopen(fname, "w")) == NULL)
		quit("initBbFile: Can't open %s\n", fname);

	/* Column definitions */
	fprintf(fid,
			"#Time Zone p0 p1 p2 p3 p4 p5 p6 p7 p8 p9 p10 p11 p12 p13 p14 p15 p16 p17 p18 p19 p20 p21 p22 p23 p24 p25 p26 p27 p28 p29 p30 p31 p32 p33 p34 s0 s1 s2 s3 #\n");

	/* Return file pointer */
	return (fid);
}

FILE * initBaFile(MSEBoxModel *bm)
/* Routine to initialise information file */
{
	FILE *fid;
	char *fname = "abundbinattribs.txt";

	/* Create file */
	if ((fid = fopen(fname, "w")) == NULL)
		quit("initBaFile: Can't open %s\n", fname);

	/* Column definitions */
	fprintf(fid,
			"#Time Zone p0 p1 p2 p3 p4 p5 p6 p7 p8 p9 p10 p11 p12 p13 p14 p15 p16 p17 p18 p19 p20 p21 p22 p23 p24 p25 p26 p27 p28 p29 p30 p31 p32 p33 p34 #\n");

	/* Return file pointer */
	return (fid);
}

FILE * initDFile(MSEBoxModel *bm)
/* Routine to initialise information file */
{
	FILE *fid;
	char *fname = "divattribs.txt";

	/* Create file */
	if ((fid = fopen(fname, "w")) == NULL)
		quit("initDFile: Can't open %s\n", fname);

	/* Column definitions */
	fprintf(fid, "#Time Zone GroupDiv FnDiv #\n");

	/* Return file pointer */
	return (fid);
}

FILE * initAtlFile(MSEBoxModel *bm)
/* Routine to initialise information file */
{
	FILE *fid;
	char *fname = "avgtlattribs.txt";

	/* Create file */
	if ((fid = fopen(fname, "w")) == NULL)
		quit("initAtlFile: Can't open %s\n", fname);

	/* Column definitions */
	fprintf(fid, "#Time Zone avgtlcat avgtl avgtlcatstat avgtlstat avgtlcatvert avgtlcatvertstat avgtlvert avgtlvertstat #\n");

	/* Return file pointer */
	return (fid);
}

FILE * initTLSFile(MSEBoxModel *bm)
/* Routine to initialise information file */
{
	FILE *fid;
	char *fname = "trophspecattrib.txt";

	/* Create file */
	if ((fid = fopen(fname, "w")) == NULL)
		quit("initTLSFile: Can't open %s\n", fname);

	/* Column definitions */
	fprintf(fid, "#Time Zone StaticTL bin1 bin15 bin2 bin25 bin3 bin35 bin4 bin45 bin5 bin55 bin6 bin65 bin7 bin75 bin8 bin85 bin9 bin95 bin10 #\n");

	/* Return file pointer */
	return (fid);
}

FILE * initSoFile(MSEBoxModel *bm)
/* Routine to initialise information file */
{
	FILE *fid;
	char *fname = "soiattribs.txt";

	/* Create file */
	if ((fid = fopen(fname, "w")) == NULL)
		quit("initSoFile: Can't open %s\n", fname);

	/* Column definitions */
	fprintf(fid, "#Time Zone soi #\n");

	/* Return file pointer */
	return (fid);
}

FILE * initOFile(MSEBoxModel *bm)
/* Routine to initialise information file */
{
	int i;
	FILE *fid;
	char *fname = "oiattribs.txt";

	/* Create file */
	if ((fid = fopen(fname, "w")) == NULL)
		quit("initTLFile: Can't open %s\n", fname);

	/* Column definitions */
	fprintf(fid, "#Time Location ");
	for (i = PLinv_id; i < DLpred_id; i++) {
		fprintf(fid, "%s ", spNetName[i]);
	}
	fprintf(fid, "#\n");

	/* Return file pointer */
	return (fid);
}

FILE * initRtFile(MSEBoxModel *bm)
/* Routine to initialise information file */
{
	FILE *fid;
	char *fname = "restimeattribs.txt";

	/* Create file */
	if ((fid = fopen(fname, "w")) == NULL)
		quit("initRtFile: Can't open %s\n", fname);

	/* Column definitions */
	fprintf(fid, "#Time Zone Resid_Time #\n");

	/* Return file pointer */
	return (fid);
}

FILE * initPhFile(MSEBoxModel *bm)
/* Routine to initialise information file */
{
	FILE *fid;
	char *fname = "physattrib.txt";

	/* Create file */
	if ((fid = fopen(fname, "w")) == NULL)
		quit("initPhFile: Can't open %s\n", fname);

	/* Column definitions */
	fprintf(fid, "#Time Zone Salt LightWc LightSed O2 DON DIN Chla nitrif denitrif #\n");

	/* Return file pointer */
	return (fid);
}

FILE * initPopFile(MSEBoxModel *bm)
/* Routine to initialise information file */
{
	int i;
	FILE *fid;
	char *fname = "popfractattrib.txt";

	/* Create file */
	if ((fid = fopen(fname, "w")) == NULL)
		quit("initPopFile: Can't open %s\n", fname);

	/* Column definitions */
	fprintf(fid, "#Time Zone ");
	for (i = 0; i < bm->K_num_vert_sp; i++) {
		fprintf(fid, "%s_stock ", FunctGroupArray[i].groupCode);
	}
	fprintf(fid, "#\n");

	/* Return file pointer */
	return (fid);
}

FILE * initNetFile(MSEBoxModel *bm)
/* Routine to initialise information file */
{
	FILE *fid;
	char *fname = "netwkattrib.txt";

	/* Create file */
	if ((fid = fopen(fname, "w")) == NULL)
		quit("initNetFile: Can't open %s\n", fname);

	/* Column definitions */
	fprintf(fid, "#Time Zone totcons totprod totbiom totex totresp totpp totim #\n");

	/* Return file pointer */
	return (fid);
}
