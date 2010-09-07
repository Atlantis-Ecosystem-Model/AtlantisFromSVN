/**
 *	\file The C header file containing the atAssessStructure definition.
 *
 *
 *
 *
 */
typedef struct {
//	/**
//	 * @name The Attribute Files. These are opened in WriteAttributes
//	 * and left open. They are closed at the end of the model run in the function
//	 * Free_Assess_Structure().
//	 */
//	//@{
//	FILE *stnumsfp;
//	FILE *stepfp;
//	FILE *stszfp;
//	FILE *stffp;
//	FILE *ifp;
//	FILE *bfp;
//	FILE *cfp;
//	FILE *pfp;
//	FILE *efp;
//	FILE *bbfp;
//	FILE *bafp;
//	FILE *dfp;
//	FILE *atlfp;
//	FILE *tlsfp;
//	FILE *TL2fp;
//	FILE *sofp;
//	FILE *phfp;
//	FILE *popfp;
//	FILE *netfp;
//	//@}

	/**
	 * @name The diet out files
	 */
	//@{
//
//	FILE *indfp;
//	FILE *offdfp;
//	FILE *oofp;
//
//	FILE *indietfp;
//	FILE *offdietfp;
//	FILE *oifp;
//
//
//	FILE *stocknumfp;
//	FILE *stockepfp;
//	FILE *stockszfp;
//	FILE *stockffp;
//	FILE *individfp;
//	FILE *agefp;
//	FILE *physfp;
//	FILE *biomfp;
//	FILE *catchfp;
//	FILE *prodfp;
//	FILE *eatfp;
//	FILE *discardfp;
//	FILE *pbrfp;
//	FILE *binbiomfp;
//	FILE *binabundfp;
//	FILE *abcfp;
//	FILE *cvtfp;
//	FILE *divfp;
//	FILE *habfp;
//	FILE *fledgefp;
//	FILE *monbetfp;
//	FILE *pdfp;
//	FILE *nppbfp;
//	FILE *avgtlfp;
//	FILE *trophspectfp;
//	FILE *popfractfp;
//	FILE *nifp;
//	FILE *TLfp;
//	FILE *soifp;
//	FILE *mortfp;
//	FILE *totbiomfp;
//	FILE *maxlfp;

	/* The random number output file */
	FILE *randoutfp;


	/*
	 * The assessment results output file. This includes all the sample output.
	 */
	FILE *assessfp;



}atAssessStructure;


