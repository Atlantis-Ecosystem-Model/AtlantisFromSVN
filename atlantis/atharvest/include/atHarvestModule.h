


/**
 *	\file The C header file containing the atHarvestModule definition.
 *
 *	Revisions:
 *
 *
 *	18-20-2009 Bec Gorton
 *	Moved many of the global arrays into this structure.
 *
 *
 */
typedef struct {
	/**
	 * @name Annual catch output files. These are opened in Report_Annual_Fisheries_Stats
	 * and closed in freeManageStruct
	 */
	//@{
	FILE *anncatchfp;
	FILE *annreccatchfp;
	FILE *anncpffp;
	FILE *anndpffp;
	FILE *anndiscardfp;
	FILE *anneffortfp;

	/* Arrays */

	FPTYPE **k_cover;
	FPTYPE **gear_conflict;


	FPTYPE k_pattern;
	FPTYPE k_patches;
	FPTYPE k_mismatch;

	FPTYPE ***selectivity;
	FPTYPE ***FFCDR;
	FPTYPE ***SELchange;
	FPTYPE ***Pchange;
	FPTYPE ****Qchange;
	FPTYPE ***SWEPTchange;
	FPTYPE ****mFCchange;

	FPTYPE ****DISCRDchange;
	FPTYPE **CatchSum;
	int *checkedbox;
	FPTYPE loadFC; /* The imposed catch loaded */
}atHarvestStructure;





