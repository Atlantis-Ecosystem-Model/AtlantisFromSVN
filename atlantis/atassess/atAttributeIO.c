/**
 * atAttributeIO.c
 *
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

static FILE *indfp;
static FILE *offdfp;
static FILE *oofp;
//@}


/* This writes out all the attribute output
 */
void WriteAttributes(MSEBoxModel *bm, int ij) {
	if (verbose)
		fprintf(stderr, "Writing attribute output\n");

	/* Write files */
	Write_StockNums(stnumsfp, bm, ij, attrib_id);
	Write_StockEP(stepfp, bm, ij, attrib_id);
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
	stnumsfp = Init_Stock_File(bm, "stocknumattribs.txt");
	stepfp = Init_EP_File(bm, "stockprodattribs.txt");
	stszfp = Init_StockSize_File(bm, "stocksizeattribs.txt");
	stffp = Init_StockCatch_File(bm, "stockcatchattribs.txt");
	ifp = Init_Individ_File(bm, "individattribs.txt");

	//if( !afp )
	//	afp = Init_Age_File(bm, "ageattribs.txt");

	phfp = Init_Phys_File(bm, "physattrib.txt");
	bfp = Init_Biom_File(bm, "biomattribs.txt");
	cfp = Init_Catch_File(bm, "catchattribs.txt");
	pfp = Init_Prod_File(bm, "prodattribs.txt");
	efp = Init_Eat_File(bm, "eatattribs.txt");
	bbfp = Init_Binbiom_File(bm, "biombinattribs.txt");
	bafp = Init_Binabund_File(bm, "abundbinattribs.txt");
	dfp = Init_Div_File(bm, "divattribs.txt");
	atlfp = Init_Avgtl_File(bm, "avgtlattribs.txt");
	tlsfp = Init_TrophSpectra_File(bm, "trophspecattrib.txt");
	//if( !rtfp )				Currently not calculating residence time
	//	rtfp = initRtFile(bm);

	TL2fp = Init_TL_File(bm, "TLattribs.txt");
	sofp = Init_Soi_File(bm, "soiattribs.txt");
	popfp = Init_PopFract_File(bm, "popfractattrib.txt");
	netfp = Init_Netwk_File(bm, "netwkattrib.txt");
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

	/* close the diet out files */
	closeAtlantisOutputFile(offdfp);
	closeAtlantisOutputFile(oofp);
	closeAtlantisOutputFile(indfp);
}
/**
 * \brief This writes out all the attribute output
 */
void WriteTrueDietOut(MSEBoxModel *bm, int ij) {
	if (verbose)
		fprintf(stderr, "Writing attribute diet output\n");

	/* Initialise files if necessary */
	if (!indfp)
		indfp = Init_InDiet_File(bm, "indietattribs.txt");
	if (!offdfp)
		offdfp = Init_OffDiet_File(bm, "offdietattribs.txt");
	if (!oofp)
		oofp = Init_Oi_File(bm, "oiattribs.txt");

	/* Write files */
	writeinDiets(indfp, bm, ij, intruediet);
	writeoffDiets(offdfp, bm, ij, offtruediet);
	writeOis(oofp, bm, ij);

	return;
}
/**
 * \brief Routine to initialise information file
 * */
FILE * initRtFile(MSEBoxModel *bm)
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
