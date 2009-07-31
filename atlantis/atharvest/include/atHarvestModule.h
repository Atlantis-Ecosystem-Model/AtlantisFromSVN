


/**
 *	\file The C header file containing the atHarvestModule definition.
 *
 *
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
	FILE *anndiscardfp;
	FILE *anneffortfp;

	/* Arrays */

	FPTYPE **k_cover;


	FPTYPE k_pattern;
	FPTYPE k_patches;
	FPTYPE k_mismatch;

	FPTYPE ***selectivity;


}atHarvestStructure;




